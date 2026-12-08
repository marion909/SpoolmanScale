// The one way onto an NFC tag: the jobs the device, the web page and FilaMan
// park here, carried out from the loop by tagWriteTick(), and FilaMan's scan
// answered. The pages, the records and what is read back off a tag live in
// the files beside it (services/tag_write_internal.h).
#include "tag_write.h"
#include "hardware/sound.h"

#include <ArduinoJson.h>
#include <lvgl.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "hardware/nfc.h"
#include "hardware/sd_logger.h"
#include "app/app_state.h"
#include "services/backend.h"
#include "services/backend_api.h"
#include "services/spoolman_actions.h"
#include "services/tag_pending.h"
#include "services/tag_uid.h"
#include "services/tag_write_internal.h"

using namespace tagw;


static bool      pending = false;
static int       pending_id = 0;
static TagFormat pending_fmt = TAG_FMT_ACE;
static char      pending_uid[26] = "";   // the job's tag, "" for whichever lies there
static char      state[12] = "idle";
static char      message[96] = "";
static uint8_t   result = TW_NONE;
static int       linked_spool = 0;

// Raised by a successful erase, taken once by the UI. A flag rather than a
// call into the screens, because this module belongs to the service layer and
// runs from the loop task - and because the web interface erases through the
// very same tick, so both ways out are covered by one signal instead of the
// popup carrying half of it.
static bool      erased_flag = false;
// The same answer as `message`, in parts, so a translated caller can build its
// own sentence - see TagWriteReport in the header.
static TagWriteReport report;

const TagWriteReport* tagWriteReportData() { return &report; }

const char* tagWriteState()   { return state; }
const char* tagWriteMessage() { return message; }
uint8_t     tagWriteResultCode() { return result; }

int tagWriteTakeLinkedSpool() {
  const int id = linked_spool;
  linked_spool = 0;
  return id;
}

bool tagWriteTakeErased() {
  const bool was = erased_flag;
  erased_flag = false;
  return was;
}

// The tag the main poll is looking at, judged the same way refreshCache()
// judges it: a 7 byte UID prints as 20 characters, a 4 byte one as 11, an 8
// byte ISO 15693 one as 23 and is no NTAG. Reading
// the cached scan rather than selecting the tag again is the point - a select
// here would race the main poll, and the loser gets nothing back.
bool tagIsWritableNtag() {
  return tag_present && strlen(g_tag.uid_str) == TAG_UID_STR_LEN_NTAG;
}

static void finish(const char *st, const char *msg, uint8_t code) {
  // A write that fails and then still links reports "error" twice for the
  // same job; the job sounds once.
  const bool repeated = (strcmp(state, st) == 0);
  snprintf(state, sizeof(state), "%s", st);
  snprintf(message, sizeof(message), "%s", msg);
  result = code;
  report.code = code;
  logSDf("TagWrite: %s - %s", st, msg);
  // Every write and erase ends here, whoever asked for it: the device, the
  // web page or a FilaMan remote trigger.
  if (repeated) return;
  if (strcmp(st, "ok") == 0)         soundPlay(SND_WRITE_OK);
  else if (strcmp(st, "error") == 0) soundPlay(SND_WRITE_FAIL);
}

// Every job starts here, also one that does not wait for tagWriteTick(), so
// finish() tells it from the one before and the web page builds its sentence
// from this job's parts. Without it a FilaMan write after an earlier success
// found "ok" still standing and played no tone, and after a web erase the tag
// page called that write "Tag erased" (22.11.2026).
static void jobStart(int spool_id, TagFormat fmt) {
  memset(&report, 0, sizeof(report));
  report.code     = TW_BUSY;
  report.erase    = (fmt == TAG_FMT_ERASE);
  report.spool_id = spool_id;
  report.fmt      = (uint8_t)fmt;
  result = TW_BUSY;
  snprintf(state, sizeof(state), "pending");
}

bool tagWriteRequest(int spool_id, TagFormat fmt, bool link) {
  if (pending) return false;
  if (fmt != TAG_FMT_ERASE && spool_id <= 0) return false;
  pending_id   = spool_id;
  pending_fmt  = fmt;
  pending_uid[0] = 0;
  pending     = true;
  jobStart(spool_id, fmt);
  if (fmt == TAG_FMT_ERASE)
    snprintf(message, sizeof(message), "Erasing the tag...");
  else
    snprintf(message, sizeof(message), "Writing spool %d...", spool_id);
  return true;
}

bool tagWriteRequestErase(const char* uid_expected) {
  if (!tagWriteRequest(0, TAG_FMT_ERASE, false)) return false;
  snprintf(pending_uid, sizeof(pending_uid), "%s", uid_expected ? uid_expected : "");
  return true;
}

bool tagWriteRequestFor(int spool_id, TagFormat fmt, const char* uid_expected) {
  if (!tagWriteRequest(spool_id, fmt, false)) return false;
  snprintf(pending_uid, sizeof(pending_uid), "%s", uid_expected ? uid_expected : "");
  return true;
}

// "04:A2:..:7F", the spelling g_tag.uid_str and the cache use.
static void uidToStr(const uint8_t *uid, uint8_t uid_len, char *out, size_t n) {
  int u = 0;
  out[0] = 0;
  for (int i = 0; i < uid_len && u < (int)n - 3; i++)
    u += snprintf(out + u, n - u, i ? ":%02X" : "%02X", uid[i]);
}

static char    write_err[80] = "";
static uint8_t write_code = TW_ERR_WRITE;
void tagw::tagWriteFail(uint8_t code, const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(write_err, sizeof(write_err), fmt, ap);
  va_end(ap);
  write_code = code;
}

// What the format is called where a person reads it: display, log and the
// web page's write report alike.
const char* tagFormatLabel(uint8_t fmt) {
  return fmt == TAG_FMT_ERASE ? "erase" : "Anycubic ACE";
}

// Selects the tag and says whether it can be written at all. Both write paths
// start here, so the two refusals read the same wherever they came from.
static bool selectWritableTag(uint8_t *uid, uint8_t *uid_len) {
  *uid_len = 0;
  if (!nfcReadPassiveTarget(uid, uid_len, 600)) {
    finish("error", "No tag on the reader", TW_ERR_NO_TAG);
    return false;
  }
  if (*uid_len != 7) {
    finish("error", "Not a writable NTAG, this tag can only be read",
           TW_ERR_NOT_NTAG);
    return false;
  }
  ntagPagesSelect(uid, *uid_len);
  return true;
}

// Builds the record from the spool and puts it on the already selected tag.
// On failure it reports the reason itself and returns false; on success it
// leaves the filament name in name[] and lets the caller word the message,
// because only the caller knows whether a link is going to be appended to it.
static bool writeSpoolRecord(int spool_id, TagFormat fmt,
                             char *name, size_t name_len) {
  name[0] = 0;
  write_err[0] = 0;
  write_code = TW_ERR_WRITE;

  // Not querySpoolmanById(): that also repaints the main screen and would
  // change which spool the scale believes is loaded.
  JsonDocument doc;
  int code = backendGetSpoolJson(backendBaseUrl(), spool_id, doc);
  if (code != 200 || doc.isNull()) {
    char m[96];
    snprintf(m, sizeof(m), "Spool %d not found on %s (HTTP %d)",
             spool_id, backendName(), code);
    finish("error", m, TW_ERR_BACKEND);
    return false;
  }
  JsonObjectConst sp = doc.as<JsonObjectConst>();

  AceFields f;
  buildAce(sp, &f);
  tagPendingArm(spool_id, (uint8_t)fmt);
  const bool ok = writeAce(&f);
  if (ok) tagPendingDone(ntagPagesUid(), ntagPagesUidLen());
  tagPendingDisarm();

  tagCacheMarkDirty();   // the tag changed under a UID that did not

  if (!ok) {
    finish("error", write_err[0] ? write_err
                                 : "Write failed - keep the tag still on the reader",
           write_code);
    return false;
  }
  const char *n = sp["filament"]["name"] | "spool";
  snprintf(name, name_len, "%s", n[0] ? n : "spool");
  return true;
}

// The whole write for a caller that has no parking slot to go through - the
// device screen and the FilaMan trigger both land here when no record came
// with the request.
bool tagWriteSpoolNow(int spool_id, TagFormat fmt) {
  if (spool_id <= 0) return false;
  jobStart(spool_id, fmt);
  char name[48];
  uint8_t uid[NFC_UID_MAX], uid_len = 0;
  if (!selectWritableTag(uid, &uid_len)) return false;
  if (!writeSpoolRecord(spool_id, fmt, name, sizeof(name))) return false;

  char m[128];
  snprintf(m, sizeof(m), "Wrote spool %d (%s) as %s", spool_id, name,
           tagFormatLabel(fmt));
  snprintf(report.name, sizeof(report.name), "%s", name);
  finish("ok", m, TW_OK);
  return true;
}

void tagWriteTick() {
  refreshCache();
  if (!pending) return;
  pending = false;
  // Again here: a remote or direct write that ran since the request was
  // parked has ended on a state of its own, and this job must not end silent
  // on the same one.
  jobStart(pending_id, pending_fmt);

  uint8_t uid[NFC_UID_MAX], uid_len = 0;
  if (!selectWritableTag(uid, &uid_len)) return;

  if (pending_fmt == TAG_FMT_ERASE) {
    char here[26];
    uidToStr(uid, uid_len, here, sizeof(here));
    if (pending_uid[0] && strcmp(pending_uid, here) != 0) {
      logSDf("TagWrite: erase was for %s, %s lies on the reader - not erased", pending_uid, here);
      finish("error", "A different tag is on the reader - nothing erased", TW_ERR_OTHER_TAG);
      return;
    }
    const bool erased = eraseTag();
    tagCacheMarkDirty();
    report.erase = true;
    // The screen is still showing the record that was just wiped, whoever
    // asked for the erase. Only on success: a failed erase left the tag as it
    // was, and what is on screen is then still the truth.
    if (erased) erased_flag = true;
    // Nothing half written is left on it either.
    if (erased) tagPendingDone(uid, uid_len);
    finish(erased ? "ok" : "error",
           erased ? "Tag erased" : "Erase failed - keep the tag still",
           erased ? TW_OK : TW_ERR_WRITE);
    return;
  }

  if (pending_uid[0]) {
    char here[26];
    uidToStr(uid, uid_len, here, sizeof(here));
    if (strcmp(pending_uid, here) != 0) {
      logSDf("TagWrite: write was for %s, %s lies on the reader - not written", pending_uid, here);
      finish("error", "A different tag is on the reader - nothing written", TW_ERR_OTHER_TAG_WRITE);
      return;
    }
  }

  char name[48];
  const bool wrote = writeSpoolRecord(pending_id, pending_fmt, name, sizeof(name));
  snprintf(report.name, sizeof(report.name), "%s", name);
  // writeSpoolRecord() has already reported why, and finish() below would
  // overwrite the code, so keep it.
  const uint8_t code = wrote ? TW_OK : result;

  if (!wrote) return;
  char m[160];
  snprintf(m, sizeof(m), "Wrote spool %d (%s) as %s", pending_id, name,
           tagFormatLabel(pending_fmt));
  finish(wrote ? "ok" : "error", m, code);
}
