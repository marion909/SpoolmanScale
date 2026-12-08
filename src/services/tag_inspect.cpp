// What lies on the reader, as the tag page, the tag view and FilaMan's scan
// see it: the description cached from the loop, the JSON the web page reads,
// and the preview a write is compared against. It reads, never writes.
#include "tag_write.h"

#include <ArduinoJson.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>

#include "hardware/nfc.h"
#include "hardware/sd_logger.h"
#include "app/app_state.h"
#include "services/backend.h"
#include "services/backend_api.h"
#include "services/material_family.h"
#include "services/spool_color.h"
#include "services/tag_field.h"
#include "services/tag_uid.h"
#include "services/tag_write_internal.h"
#include "bambu/material_match.h"

using namespace tagw;

static char      cached_uid[26] = "";
static char      cached_kind[34] = "";
// The same statement as a number, because cached_kind is English prose and the
// web page is translated. 0 nothing, 1 MIFARE Classic, 2 NTAG, 3 ISO 15693.
static uint8_t   cached_kindcode = TAG_KIND_NONE;
static char      cached_content[128] = "";
static TagInfo   cached_info;
static uint16_t  cached_bytes = 0;
static bool      cache_dirty = false;

const char* tagCachedUid()     { return cached_uid; }
const TagInfo* tagCachedInfo() { return &cached_info; }
uint16_t tagCachedBytes()      { return cached_bytes; }
uint8_t  tagCachedKindCode()   { return cached_kindcode; }

// "blank" and "unknown" are answers, not records: one says the pages are
// empty, the other that they hold something no format claims. Neither has a
// brand or a material to show, and both are asked about in three places.
//
// A MIFARE tag never counts. Its fields are cached for the pages that show
// them, but scanTick() would otherwise answer FilaMan for a Bambu tag from
// here rather than from g_tag: "PETG Basic" instead of "PETG", black for a
// clear filament, and no spool id.
bool tagCachedHasRecord() {
  return cached_kindcode == TAG_KIND_NTAG &&
         cached_info.fmt[0] && strcmp(cached_info.fmt, "blank") != 0 &&
         strcmp(cached_info.fmt, "unknown") != 0;
}

void tagw::tagCacheMarkDirty() { cache_dirty = true; }

// snprintf returns the length it *would* have written, so adding that up walks
// the cursor past the end of the buffer the moment anything is truncated:
// out + n then points outside it and out_len - n underflows to a huge size_t.
// This returns what was actually written instead.
//
// The buffers callers pass are big enough for real field sizes, so this was
// latent rather than live - but it is ten appends in a row in tagInfoJson()
// and the same shape again in scanTick(), and the data comes off a tag.
size_t tagw::appendf(char *out, size_t out_len, size_t n, const char *fmt, ...) {
  if (out_len == 0) return 0;
  if (n >= out_len - 1) return out_len - 1;   // already full, nothing more fits
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(out + n, out_len - n, fmt, ap);
  va_end(ap);
  return strnlen(out, out_len);
}

// The pages of an ACE record. False when one of the number pages did not
// read: a zero colour and weight would describe a black spool of 0 g, and a
// new spool could be created from that.
static bool readAceFields(AceFields *f) {
  memset(f, 0, sizeof(*f));
  readText(ACE_P_SKU, f->sku, sizeof(f->sku));
  readText(ACE_P_BRAND, f->brand, sizeof(f->brand));
  readText(ACE_P_MATERIAL, f->material, sizeof(f->material));
  uint8_t col[4] = {0}, ext[4] = {0};
  // Bed, diameter/length and weight sit on three pages in a row: one READ.
  static_assert(ACE_P_DIALEN == ACE_P_BED + 1 && ACE_P_WEIGHT == ACE_P_BED + 2,
                "the ACE number pages 29 to 31 are read in one go");
  uint8_t tail[3 * NTAG_BYTES_PER_PAGE] = {0};
  if (!readPages(ACE_P_COLOR, 1, col) || !readPages(ACE_P_EXTRUDER, 1, ext) ||
      !readPages(ACE_P_BED, 3, tail)) {
    logSD("Tag: an ACE number page did not read, the record is not taken");
    return false;
  }
  const uint8_t *bed = tail;
  const uint8_t *dl  = tail + NTAG_BYTES_PER_PAGE;
  const uint8_t *wt  = tail + 2 * NTAG_BYTES_PER_PAGE;
  f->r = col[3]; f->g = col[2]; f->b = col[1];
  f->weight_g = rdU16(wt);
  f->et_lo = rdU16(ext);     f->et_hi = rdU16(ext + 2);
  f->bed_lo = rdU16(bed);    f->bed_hi = rdU16(bed + 2);
  f->dia_x100 = rdU16(dl);   f->length_m = rdU16(dl + 2);
  return true;
}

// false when a page read came back short: the caller must not cache that.
static bool tagDescribe(char *out, size_t out_len, TagInfo *ti) {
  out[0] = 0;
  if (ti) memset(ti, 0, sizeof(*ti));
  uint8_t p4[4] = {0};
  if (!nfcReadNtagPage(4, p4)) return false;

  if (p4[0] == 0x7B && p4[1] == 0x00 && p4[2] == 0x65 && p4[3] == 0x00) {
    AceFields f;
    if (!readAceFields(&f)) return false;
    describeAce(&f, out, out_len);
    if (ti) aceToInfo(&f, ti);
    return f.material[0] && f.brand[0];
  }
  // A page that will not read is not an empty page. Reporting blank here let
  // a badly seated tag look erased, and the result was cached as trusted.
  // Pages 5 to 8 come in one READ, the one a read of page 5 always was.
  uint8_t d[4 * NTAG_BYTES_PER_PAGE] = {0};
  if (!readPages(5, 4, d)) return false;
  bool blank = true;
  for (size_t i = 0; i < sizeof(d); i++) if (d[i]) { blank = false; break; }
  snprintf(out, out_len, "%s", blank ? "blank" : "unrecognised data");
  if (ti) snprintf(ti->fmt, sizeof(ti->fmt), "%s", blank ? "blank" : "unknown");
  return true;
}

bool tagw::spoolBindsId(JsonObjectConst sp, const char* id) {
  if (!id || !id[0]) return false;
  JsonObjectConst extra = sp["extra"];
  for (uint8_t i = 0; i < TAG_FIELD_EXTRA_COUNT; i++) {
    const char* raw = extra[tagFieldSpec(i).key] | "";
    if (raw[0] && cardUidsContain(raw, id)) return true;
  }
  JsonArrayConst tags = sp["tags"];
  if (tags.isNull()) return false;
  for (JsonObjectConst t : tags) {
    const char* raw = t["uid"] | "";
    if (raw[0] && cardUidsContain(raw, id)) return true;
  }
  return false;
}

bool tagPreview(int spool_id, TagFormat fmt, char *out, size_t out_len,
                char *linked, size_t linked_len, TagInfo *info, uint16_t *need) {
  out[0] = 0;
  linked[0] = 0;
  if (info) memset(info, 0, sizeof(*info));
  if (need) *need = 0;
  if (spool_id <= 0) return false;

  JsonDocument doc;
  if (backendGetSpoolJson(backendBaseUrl(), spool_id, doc) != 200 || doc.isNull())
    return false;
  JsonObjectConst sp = doc.as<JsonObjectConst>();

  // Which tag the spool already carries, and only when that is a *different*
  // tag than the one on the reader. The caller warns that writing here makes
  // the old binding stale, and a warning about the tag lying in front of the
  // user is how that warning stopped meaning anything.
  //
  // Every source, not just extra.tag: nfc_id, card_uids and Spoolman's own
  // relation bind a spool just as well. Normalised on the way out, because
  // extra fields arrive JSON encoded and still carry their quotes, and because
  // a UID is written with or without colons depending on who wrote it.
  linked[0] = 0;
  {
    #define TAG_UID_NORM_MAX 48
    JsonObjectConst extra = sp["extra"];
    JsonArrayConst  tags  = sp["tags"];
    const char* here = cached_uid;
    // A Bambu spool is bound by the tray uuid both of its chips carry, not by
    // the chip on the reader. Checked as well, or the page calls the very tag
    // lying there "another tag" - and the link button would ask to replace it.
    const char* tray = (tag_present && strlen(g_tag.tray_uuid) == 32) ? g_tag.tray_uuid : "";
    const bool bound_here = (here[0] && spoolBindsId(sp, here)) ||
                            (tray[0] && spoolBindsId(sp, tray));

    if (!bound_here) {
      char norm[TAG_UID_NORM_MAX];
      for (uint8_t i = 0; i < TAG_FIELD_EXTRA_COUNT && !linked[0]; i++) {
        tagUidNormalize(extra[tagFieldSpec(i).key] | "", norm, sizeof(norm));
        if (norm[0]) snprintf(linked, linked_len, "%s", norm);
      }
      if (!linked[0] && !tags.isNull()) {
        for (JsonObjectConst t : tags) {
          tagUidNormalize(t["uid"] | "", norm, sizeof(norm));
          if (norm[0]) { snprintf(linked, linked_len, "%s", norm); break; }
        }
      }
    }
  }

  if (fmt == TAG_FMT_ERASE) {
    snprintf(out, out_len, "blank");
    if (info) snprintf(info->fmt, sizeof(info->fmt), "blank");
    return true;
  }
  AceFields f;
  buildAce(sp, &f);
  if (info) aceToInfo(&f, info);
  if (need) *need = ACE_BYTES;
  describeAce(&f, out, out_len);
  return true;
}

// The threshold the link flow and the remote link popup already judge a colour
// pair by, so the same two spools are called a mismatch everywhere.
#define TAG_MISMATCH_COLOR_DIST  120

bool tagDiffersFromSpool(int spool_id, TagFormat fmt, TagInfo *want) {
  if (!want || spool_id <= 0) return false;
  if (!tagCachedHasRecord()) return false;

  char out[128], linked[26];
  if (!tagPreview(spool_id, fmt, out, sizeof(out), linked, sizeof(linked), want))
    return false;

  const TagInfo *have = &cached_info;

  // Family against family where both are known, so "PLA" and "PLA Basic" agree
  // and asking about that would be asking about nothing. Where either side is
  // outside the family list, the names themselves decide - two unknowns are
  // only the same filament if they are spelled the same.
  if (have->material[0] && want->material[0]) {
    const MatFamily* fh = matchFamily(have->material);
    const MatFamily* fw = matchFamily(want->material);
    const bool differs = (fh && fw)
                       ? (fh != fw)
                       : (strcasecmp(have->material, want->material) != 0);
    if (differs) return true;
  }

  // "Generic" is buildAce()'s stand-in for a spool with no vendor. Treating it
  // as a brand would report every tag that names one as a mismatch.
  if (have->brand[0] && want->brand[0] && strcasecmp(want->brand, "Generic") != 0 &&
      strcasecmp(have->brand, want->brand) != 0) return true;

  if (have->has_color && want->has_color && (want->r || want->g || want->b)) {
    char a[8], b[8];
    snprintf(a, sizeof(a), "#%02X%02X%02X", have->r, have->g, have->b);
    snprintf(b, sizeof(b), "#%02X%02X%02X", want->r, want->g, want->b);
    if (colorDistance(a, b) > TAG_MISMATCH_COLOR_DIST) return true;
  }

  return false;
}

// How many reads in a row may describe nothing before a tag is left alone.
static constexpr uint8_t TAG_UNREADABLE_LIMIT = 3;

// Uses what the main NFC poll already found. Selecting the tag again here
// would compete with that poll, and the loser gets nothing back.
//
// force skips the retry gap, for the one caller that runs immediately after a
// poll and needs the answer in the same pass rather than half a second later.
void tagw::refreshCache(bool force) {
  static unsigned long last_ms = 0;
  static char last_uid[26] = "";
  static uint8_t unreadable = 0;   // reads in a row that described nothing

  if (!tag_present) {
    cached_uid[0] = 0; cached_kind[0] = 0; cached_content[0] = 0;
    cached_bytes = 0;
    cached_kindcode = TAG_KIND_NONE;
    memset(&cached_info, 0, sizeof(cached_info));
    last_uid[0] = 0;
    unreadable = 0;
    return;
  }

  const bool is_ntag = strlen(g_tag.uid_str) == TAG_UID_STR_LEN_NTAG;
  snprintf(cached_uid, sizeof(cached_uid), "%s", g_tag.uid_str);
  // The branches below for other tags overwrite cached_info: an NTAG that
  // comes back after one of them is read again, not taken for described.
  if (!is_ntag) last_uid[0] = 0;

  if (!is_ntag) {
    // A MIFARE tag is identified by its UID only, nothing on it is read.
    snprintf(cached_kind, sizeof(cached_kind), "MIFARE Classic, read-only");
    cached_kindcode = TAG_KIND_MIFARE;
    cached_content[0] = 0;
    cached_bytes = 0;
    memset(&cached_info, 0, sizeof(cached_info));
    snprintf(cached_info.fmt, sizeof(cached_info.fmt), "unsupported");
    return;
  }

  const bool uid_changed = strcmp(last_uid, g_tag.uid_str) != 0;
  const bool changed = uid_changed || cache_dirty;
  // What the cache holds describes the tag before this one: kept, a failed
  // first read would show the old record under the new UID.
  if (uid_changed) {
    unreadable = 0;
    cached_content[0] = 0;
    memset(&cached_info, 0, sizeof(cached_info));
  }
  if (!changed && cached_content[0]) return;
  // A blank NTAG, or one written by something this firmware does not know,
  // never yields a description. Returning only on content meant such a tag had
  // its pages read again every 500 ms for as long as it lay there, next to the
  // main poll and on the same reader. A few tries cover a read that merely
  // failed, then it is left alone until the tag changes or is written to.
  if (!changed && unreadable >= TAG_UNREADABLE_LIMIT) return;
  // Retry gap after a failed read. A forced read has just been handed a freshly
  // selected tag, so there is nothing to back off from.
  if (!force && millis() - last_ms < 500) return;
  last_ms = millis();
  if (changed) snprintf(last_uid, sizeof(last_uid), "%s", g_tag.uid_str);

  const uint16_t bytes = tagUserBytes();
  cached_bytes = bytes;
  cached_kindcode = TAG_KIND_NTAG;
  if (bytes) snprintf(cached_kind, sizeof(cached_kind), "NTAG, writable, %u bytes",
                      (unsigned)bytes);
  else       snprintf(cached_kind, sizeof(cached_kind), "NTAG, writable");

  // A page read that loses the reader returns a short or empty result, so keep
  // the last good description rather than blanking the page.
  char tmp[128];
  TagInfo ti;
  if (tagDescribe(tmp, sizeof(tmp), &ti) && tmp[0]) {
    snprintf(cached_content, sizeof(cached_content), "%s", tmp);
    // Every field, once per tag: a tag that was on the reader only once
    // (another maker's spool at a fair stand) can be read back from the log.
    if (changed) logSDf("Tag: record %s", tmp);
    cached_info = ti;
    cache_dirty = false;
    unreadable = 0;
  } else if (unreadable < TAG_UNREADABLE_LIMIT && ++unreadable >= TAG_UNREADABLE_LIMIT &&
             cache_dirty) {
    // Written or erased, and nothing readable came back since. What the cache
    // still holds describes the tag as it was before, so it goes rather than
    // being shown as current, and the retrying ends here as well.
    cached_content[0] = 0;
    memset(&cached_info, 0, sizeof(cached_info));
    cache_dirty = false;
  }
}

void tagReadInfoNow() { refreshCache(true); }
