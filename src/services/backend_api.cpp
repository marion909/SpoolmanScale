#include "backend_api.h"

#include <ctype.h>
#include <esp_mac.h>
#include <math.h>
#include <string.h>

#include "app/app_state.h"
#include "app_config.h"
#include "hardware/sd_logger.h"
#include "services/spool_link_rules.h"
#include "services/app_store.h"
#include "services/backend.h"
#include "services/backend_profiles.h"
#include "services/http_progress.h"
#include "services/list_limits.h"
#include "services/native_tag_probe.h"
#include "services/device_name.h"
#include "services/spoolman_api.h"
#include "services/spoolman_filament.h"
#include "services/spoolman_filament_db.h"
#include "services/tag_field.h"
#include "services/tag_uid.h"
#include "services/text_util.h"
#include "services/time_service.h"
#include "services/user_options.h"

// Rows per request when FilaMan lists spools. The render limit is applied by
// the caller; this used to be "spool_list_limit if above 100, else 100", and
// the limit is clamped to 100, so it was always 100.
#define FILAMAN_LIST_PAGE_ROWS  100
// Creating a missing extra field before its first write: one small POST.
#define FIELD_CREATE_TIMEOUT_MS 4000

// A missing backend path must show up in the log instead of looking like a
// silent failure, but the periodic health check would repeat the same line
// every 30 seconds and bury everything else. Each call site is therefore
// logged only once per boot. The names are string literals, so comparing
// pointers is enough to tell them apart.
static int notSupported(const char* fn) {
  static const char* logged[32] = { nullptr };
  static uint8_t logged_count = 0;
  static uint8_t logged_mode  = 0xFF;

  // Once per call site and per backend: a switch starts the table over, so a
  // support log from a user who changed backends still names the gaps of the
  // one they are on.
  if (logged_mode != (uint8_t)backendMode()) {
    logged_mode  = (uint8_t)backendMode();
    logged_count = 0;
  }
  for (uint8_t i = 0; i < logged_count; i++) {
    if (logged[i] == fn) return BACKEND_NOT_SUPPORTED;
  }
  // A full table stays quiet rather than logging every call: the health
  // check would otherwise write the same line every 30 seconds.
  if (logged_count >= (sizeof(logged) / sizeof(logged[0]))) return BACKEND_NOT_SUPPORTED;
  logged[logged_count++] = fn;
  logSDf("Backend: %s has no %s implementation yet", fn, backendName());
  return BACKEND_NOT_SUPPORTED;
}

bool backendLastListPartial() { return false; }

void backendRefreshMode() {}

void backendAfterConnect() {}

// ============================================================
//  READING
// ============================================================

int backendGetSpoolJson(const char* base_url, int spool_id, JsonDocument& doc,
                        uint32_t timeout_ms, DeserializationError* out_err) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  switch (backendMode()) {
    default:
      return spoolmanGetSpoolJson(base_url, spool_id, doc, timeout_ms, out_err);
  }
}

int backendGetSpoolListJson(const char* base_url, bool allow_archived, JsonDocument& doc,
                            uint32_t timeout_ms, JsonDocument* filter,
                            DeserializationError* out_err, bool archived_only) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  // Spoolman and BamBuddy have no such filter (allow_archived / include_archived
  // is all or active only): they are asked for everything.
  if (archived_only) allow_archived = true;
  switch (backendMode()) {
    default:
      return spoolmanGetSpoolListJson(base_url, allow_archived, doc, timeout_ms, filter, out_err);
  }
}

int backendFindSpoolByTag(const char* base_url, const char* tag_uuid, JsonDocument& doc,
                          uint32_t timeout_ms, DeserializationError* out_err,
                          JsonDocument* filter) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  // Without a tag both backends would drop the search term and answer with
  // the whole inventory, which callers would then treat as a successful
  // lookup. Spoolman is worse still: an empty value there means "spools with
  // no tag" and matches most of the library.
  if (!tag_uuid || !tag_uuid[0]) return BACKEND_NOT_SUPPORTED;

  switch (backendMode()) {
    default:
      // Spoolman goes through whichever extra field the user selected. The
      // field filter is passed along because a server that ignores the query
      // parameter answers with everything: that case still works, and this
      // keeps it from costing more memory than the normal full scan would.
      return backendFindSpoolByTagField(tagFieldEffective(), base_url, tag_uuid, doc,
                                        timeout_ms, out_err, filter);
  }
}

int backendFindSpoolByTagField(uint8_t field_id, const char* base_url, const char* uid,
                               JsonDocument& doc, uint32_t timeout_ms,
                               DeserializationError* out_err, JsonDocument* filter) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  if (!uid || !uid[0]) return BACKEND_NOT_SUPPORTED;
  // The tag field conventions are agreements between programs that write into
  // Spoolman. FilaMan has its native rfid_uid column and BamBuddy a fixed
  // schema, so there is no extra field to search there.
  if (backendMode() != BACKEND_SPOOLMAN) return notSupported("FindSpoolByTagField");

  const TagFieldSpec& spec = tagFieldSpec(field_id);

  // The gate that keeps the fast path fast. Spoolman ignores a filter on a
  // field it does not have and answers with the whole inventory - which looks
  // like a hit, costs the full transfer, and would quietly undo the entire
  // point of searching server side.
  if (!backendHasExtraField(spec.key)) return BACKEND_NOT_SUPPORTED;

  // Formatted for the field it is going to: plain hex where the field stores
  // plain hex, verbatim where it does not. Sending the colon form at a field
  // that holds none would never match the ilike.
  char value[CARD_UIDS_MAX];
  tagFieldFormat(spec, uid, value, sizeof(value));
  if (!value[0]) return BACKEND_NOT_SUPPORTED;

  return spoolmanFindSpoolByExtraField(base_url, spec.key, value, doc,
                                       timeout_ms, filter, out_err);
}

// Which of the fields the scale knows a key is, or -1 for one it never asks
// about. The probe below fills one bit per entry, so this ordering is the
// only thing tying the mask to the keys.
static int knownFieldIndex(const char* key) {
  if (!key || !key[0]) return -1;
  for (uint8_t i = 0; i < TAG_FIELD_EXTRA_COUNT; i++)
    if (strcmp(key, tagFieldSpec(i).key) == 0) return (int)i;
  if (strcmp(key, LAST_DRIED_FIELD) == 0) return TAG_FIELD_EXTRA_COUNT;
  // Probed like a tag field without being one: the companion write is gated on
  // it, and a key the probe does not know reads as absent for the whole
  // session, so the write would never happen and never say why. It would also
  // make every successful write throw the field cache away, see
  // backendPatchExtraField() below.
  if (strcmp(key, RFID_TAG_FIELD)   == 0) return TAG_FIELD_EXTRA_COUNT + 1;
  return -1;
}

// Cached against the URL it was probed for, so pointing the scale at another
// instance re-probes without anyone having to remember to invalidate.
static char    s_fields_probed_for[96] = {0};
static uint8_t s_fields_mask = 0;

// Every text field the server has, not just the three this firmware writes.
// A spool can carry a tag UID in any of them - active_tray gets one from
// OpenSpoolman, and people invent their own - and the full inventory scan
// compares against all of them so a spool is found whatever field it sits in.
//
// Capped rather than grown: this is read into a fixed filter and a fixed
// comparison, and a server with a hundred custom fields must not be able to
// turn one tag lookup into an unbounded one.
#define BACKEND_TEXT_FIELDS_MAX  16
#define BACKEND_FIELD_KEY_MAX    40
static char    s_text_fields[BACKEND_TEXT_FIELDS_MAX][BACKEND_FIELD_KEY_MAX] = {};
static uint8_t s_text_field_count = 0;

// Same idea for the native tag API, kept beside the field cache because both
// answer "what can this server do" and both go stale for the same reason.
//
// Which answers to a probe say "this server does not have it": see
// native_tag_probe.h. Anything else is asked again later.
static char s_tagapi_probed_for[96] = {0};
static bool s_tagapi_present = false;

void backendInvalidateExtraFieldCache() {
  s_fields_probed_for[0] = '\0';
  s_fields_mask = 0;
  s_text_field_count = 0;
  s_tagapi_probed_for[0] = '\0';
  s_tagapi_present = false;
}

int backendNativeTagsCached() {
  if (backendMode() != BACKEND_SPOOLMAN) return 0;
  const char* base = backendBaseUrl();
  if (!base || !base[0]) return -1;
  if (strncmp(s_tagapi_probed_for, base, sizeof(s_tagapi_probed_for) - 1) != 0)
    return -1;                       // nobody has asked this server yet
  return s_tagapi_present ? 1 : 0;
}

// out_code gets the probe's code when the answer is NATIVE_PROBE_UNSURE.
static NativeProbeAnswer nativeTagsAsk(int* out_code) {
  if (backendMode() != BACKEND_SPOOLMAN) return NATIVE_PROBE_ABSENT;

  const char* base = backendBaseUrl();
  if (!base || !base[0]) return NATIVE_PROBE_ABSENT;

  if (strncmp(s_tagapi_probed_for, base, sizeof(s_tagapi_probed_for) - 1) == 0)
    return s_tagapi_present ? NATIVE_PROBE_PRESENT : NATIVE_PROBE_ABSENT;

  const int code = spoolmanHasTagApi(base);
  const NativeProbeAnswer answer = nativeProbeAnswer(code);
  if (answer == NATIVE_PROBE_UNSURE) {
    // An unreachable server, a proxy in the way, a timeout. Caching that as a
    // no would keep the native path off for the whole session over one bad
    // moment.
    logSDf("native tags: probe inconclusive, code=%d", code);
    if (out_code) *out_code = code;
    return answer;
  }
  s_tagapi_present = (answer == NATIVE_PROBE_PRESENT);

  strncpy(s_tagapi_probed_for, base, sizeof(s_tagapi_probed_for) - 1);
  s_tagapi_probed_for[sizeof(s_tagapi_probed_for) - 1] = '\0';
  logSDf("native tags: %s on %s", s_tagapi_present ? "supported" : "absent", base);
  return answer;
}

bool backendHasNativeTags() {
  return nativeTagsAsk(nullptr) == NATIVE_PROBE_PRESENT;
}

bool backendNativeTagsAbsent() {
  if (backendMode() != BACKEND_SPOOLMAN) return false;

  const char* base = backendBaseUrl();
  if (!base || !base[0]) return false;

  // Never asked, or asked about a different server. Both mean "no answer", and
  // an answer is what this is for.
  if (strncmp(s_tagapi_probed_for, base, sizeof(s_tagapi_probed_for) - 1) != 0)
    return false;

  return !s_tagapi_present;
}

// The last answer below, for callers that must not reach the network - the
// tag page asks every three seconds from a web handler. -1 until the first.
static int8_t s_second_tag_known = -1;
int backendSecondTagKnown() { return s_second_tag_known; }

static bool secondTagAnswer();
bool backendCanHoldSecondTag() {
  const bool can = secondTagAnswer();
  s_second_tag_known = can ? 1 : 0;
  return can;
}

static bool secondTagAnswer() {
  // The structural half first, because it needs no network and rules out the
  // two cases that no server version will ever change.
  if (!tagFieldHoldsSeveral()) return false;

  // Spoolman, and the list field really is settled by the field alone: it is a
  // text field this scale writes itself, so no server version can refuse it.
  //
  // The relation is not. It arrived in v0.27, and tagFieldEffective() answers
  // "native" on every Spoolman because it is not allowed to reach the network
  // - so on an older server the source reads as selected while the endpoints
  // do not exist. Asking here is what keeps the question off a scale that
  // could not act on the answer; it was the missing half of this check.
  if (!tagFieldIsNative()) return true;
  if (backendHasNativeTags()) return true;
  logSD("Second tag: this Spoolman has no tag relation, not asking");
  return false;
}

// A stable id for this scale in Spoolman's reader list, derived from the MAC
// so it survives reboots and tells two scales apart.
const char* backendReaderId() {
  static char id[32] = {0};
  if (!id[0]) {
    uint8_t mac[6] = {0};
    esp_read_mac(mac, ESP_MAC_WIFI_STA);
    snprintf(id, sizeof(id), "spoolmanscale-%02X%02X%02X", mac[3], mac[4], mac[5]);
  }
  return id;
}

bool backendReportsScans() {
  return backendHasNativeTags() || backendMode() == BACKEND_FILAMAN;
}

int backendTagScan(const char* base_url, const char* uid, const char* alt_uid,
                   const char* format, JsonDocument& doc, uint32_t timeout_ms,
                   DeserializationError* out_err) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  if (!backendHasNativeTags()) return notSupported("TagScan");
  // The name is what Spoolman's reader picker shows. Two scales would
  // otherwise sit there under one label, distinguishable only by the reader id
  // nobody sees, so the name the user gave this device goes out instead.
  // deviceLabel() is never empty and falls back to the product name itself.
  const char* name = deviceLabel();
  return spoolmanTagScan(base_url, uid, backendReaderId(),
                         (name && name[0]) ? name : "SpoolmanScale",
                         format, doc, timeout_ms, out_err);
}

int backendLinkTag(const char* base_url, int spool_id, const char* uid,
                   const char* format, int* out_conflict_spool_id, uint32_t timeout_ms,
                   int* out_conflict_filament_id) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  // "Not supported" sends the caller to an extra field, which only a server
  // that said no may get: this one may have the relation after all.
  int probe_code = 0;
  const NativeProbeAnswer answer = nativeTagsAsk(&probe_code);
  if (answer == NATIVE_PROBE_UNSURE) return nativeProbeLinkCode(probe_code);
  if (answer == NATIVE_PROBE_ABSENT) return notSupported("LinkTag");
  return spoolmanLinkTag(base_url, spool_id, uid, format, out_conflict_spool_id, timeout_ms,
                         out_conflict_filament_id);
}

int backendUnlinkTag(const char* base_url, int spool_id, const char* uid,
                     uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  if (!backendHasNativeTags()) return notSupported("UnlinkTag");
  return spoolmanUnlinkTag(base_url, spool_id, uid, timeout_ms);
}

int backendFindSpoolByNativeTag(const char* base_url, const char* uid,
                                JsonDocument& doc, uint32_t timeout_ms,
                                JsonDocument* filter, DeserializationError* out_err) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  if (!uid || !uid[0]) return BACKEND_NOT_SUPPORTED;
  if (!backendHasNativeTags()) return notSupported("FindSpoolByNativeTag");
  return spoolmanFindSpoolByNativeTag(base_url, uid, doc, timeout_ms, filter, out_err);
}

bool backendHasExtraField(const char* key) {
  if (backendMode() != BACKEND_SPOOLMAN) return false;

  const char* base = backendBaseUrl();
  if (!base || !base[0]) return false;

  const int idx = knownFieldIndex(key);
  if (idx < 0) return false;

  if (strncmp(s_fields_probed_for, base, sizeof(s_fields_probed_for) - 1) != 0) {
    // One GET returns every field definition, so all of them are settled at
    // once. Probing per key would cost a request each and could answer
    // inconsistently halfway through.
    //
    // Plain document on purpose: the field list holds a handful of
    // definitions, a few hundred bytes, and is nothing like the spool
    // inventory that needs PSRAM.
    JsonDocument doc;
    DeserializationError err = DeserializationError::Ok;
    int code = spoolmanGetSpoolFieldsJson(base, doc, 5000, &err);
    if (backendAnswerMeansAbsent(code)) {
      // A server that has no field list has no fields either. Cached like an
      // empty list, so the scan does not ask again for every spool it reads.
      logSDf("extra fields: %s has no field list (HTTP %d), none assumed", base, code);
      s_fields_mask = 0;
      s_text_field_count = 0;
      strncpy(s_fields_probed_for, base, sizeof(s_fields_probed_for) - 1);
      s_fields_probed_for[sizeof(s_fields_probed_for) - 1] = '\0';
      return false;
    }
    if (code != 200 || err) {
      // Not cached: an unreachable server now says nothing about the fields,
      // and caching a "no" here would keep them off for the whole session.
      logSDf("extra fields: probe failed, code=%d err=%s", code, err.c_str());
      return false;
    }

    uint8_t mask = 0;
    s_text_field_count = 0;
    for (JsonObjectConst f : doc.as<JsonArrayConst>()) {
      const char* key = f["key"] | "";
      const int i = knownFieldIndex(key);
      if (i >= 0) mask |= (uint8_t)(1u << i);

      // Text only, and short enough to be a field key rather than a value that
      // wandered into one. Anything longer is skipped rather than truncated:
      // a shortened key would filter on a field that does not exist.
      if (strcmp(f["field_type"] | "", "text") != 0) continue;
      if (!key[0] || strlen(key) >= BACKEND_FIELD_KEY_MAX) continue;
      if (s_text_field_count >= BACKEND_TEXT_FIELDS_MAX) continue;
      strncpy(s_text_fields[s_text_field_count], key, BACKEND_FIELD_KEY_MAX - 1);
      s_text_fields[s_text_field_count][BACKEND_FIELD_KEY_MAX - 1] = '\0';
      s_text_field_count++;
    }
    s_fields_mask = mask;
    strncpy(s_fields_probed_for, base, sizeof(s_fields_probed_for) - 1);
    s_fields_probed_for[sizeof(s_fields_probed_for) - 1] = '\0';
    logSDf("extra fields on %s: tag=%d nfc_id=%d card_uids=%d last_dried=%d rfid_tag=%d",
           base,
           (mask >> TAG_FIELD_TAG)       & 1, (mask >> TAG_FIELD_NFC_ID)  & 1,
           (mask >> TAG_FIELD_CARD_UIDS) & 1, (mask >> TAG_FIELD_EXTRA_COUNT) & 1,
           (mask >> (TAG_FIELD_EXTRA_COUNT + 1)) & 1);
    logSDf("extra fields on %s: %d text field(s) to compare against",
           base, (int)s_text_field_count);
  }

  return ((s_fields_mask >> idx) & 1u) != 0;
}

uint8_t backendSpoolTextFieldCount() {
  // Extra fields are a Spoolman convention. Guarded explicitly rather than
  // left to the probe: backendHasExtraField() answers false for the other
  // backends without touching the list, so a count filled while pointed at a
  // Spoolman server would survive the switch and leak into their filters.
  if (backendMode() != BACKEND_SPOOLMAN) return 0;
  // The probe lives in backendHasExtraField(); asking it anything fills the
  // list as a side effect, so one call settles both. The key is one this
  // firmware knows, so the answer itself is not what matters here.
  (void)backendHasExtraField(tagFieldSpec(TAG_FIELD_TAG).key);
  return s_text_field_count;
}

const char* backendSpoolTextFieldKey(uint8_t index) {
  return index < s_text_field_count ? s_text_fields[index] : "";
}

// A field the scale writes is created the first time it writes to it, in
// place of the setup step that used to ask for it (Nikolai, 25.09.2026).
// Spoolman answers a PATCH on an unknown field with 400, so without this the
// first drying date or tag would simply be lost. Only when the probe answered
// and said "absent": an unreachable server gets no create, and only the keys
// the scale knows, never whatever a caller passes.
static void ensureSpoolmanField(const char* key) {
  if (backendMode() != BACKEND_SPOOLMAN || knownFieldIndex(key) < 0) return;
  if (backendHasExtraField(key)) return;
  const char* base = backendBaseUrl();
  if (!base || !base[0] ||
      strncmp(s_fields_probed_for, base, sizeof(s_fields_probed_for) - 1) != 0) return;
  const int c = backendCreateSpoolField(base, key, FIELD_CREATE_TIMEOUT_MS);
  logSDf("extra fields: '%s' was missing, created on first write, HTTP %d", key, c);
}

int backendPatchExtraField(const char* base_url, int spool_id, const char* key,
                           const char* value, uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  if (backendMode() != BACKEND_SPOOLMAN) return notSupported("PatchExtraField");
  // Not for an empty value: clearing a field that does not exist is no reason
  // to create it.
  if (value && value[0]) ensureSpoolmanField(key);
  int code = spoolmanPatchExtraField(base_url, spool_id, key, value, timeout_ms);

  // A write that succeeds against a field the cache calls absent means the
  // cache is wrong - the field came into existence somewhere other than our
  // assistant. Left alone it would keep saying "absent" for the whole session,
  // and everything gated on it stays off: the server side search for that
  // field, and the append path. Both would fail quietly, which is the worst
  // way for them to fail.
  if (code >= 200 && code < 300 && !backendHasExtraField(key)) {
    logSDf("extra fields: '%s' accepted a write but was cached as absent, re-probing", key);
    backendInvalidateExtraFieldCache();
  }
  return code;
}

int backendGetLocationsJson(const char* base_url, JsonDocument& doc,
                            uint32_t timeout_ms, DeserializationError* out_err) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  switch (backendMode()) {
    default:
      return spoolmanGetLocationsJson(base_url, doc, timeout_ms, out_err);
  }
}

int backendGetSpoolFieldsJson(const char* base_url, JsonDocument& doc,
                              uint32_t timeout_ms, DeserializationError* out_err) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  // FilaMan equivalent is /api/v1/system-extra-fields, different shape.
  // BamBuddy has a fixed schema and no extra fields at all.
  return spoolmanGetSpoolFieldsJson(base_url, doc, timeout_ms, out_err);
}

int backendGetHealthCode(const char* base_url, uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  // FilaMan serves /health outside the /api/v1 prefix and needs no
  // credentials for it, so this works before any token is stored.
  switch (backendMode()) {
    default:
      return spoolmanGetHealthCode(base_url, timeout_ms);
  }
}

bool backendGetVersion(const char* base_url, char* out_version, size_t out_size,
                       uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  switch (backendMode()) {
    default:
      return spoolmanGetVersion(base_url, out_version, out_size, timeout_ms);
  }
}

void backendTargetSnapshot(BackendTarget* out) {
  out->mode = backendMode();
  snprintf(out->base, sizeof(out->base), "%s", backendBaseUrl());
  out->key[0] = '\0';
}

int backendGetLinkBaseAt(const BackendTarget& at, char* out, size_t out_size, uint32_t timeout_ms) {
  switch (at.mode) {
    default:
      return spoolmanGetBaseUrlSetting(at.base, out, out_size, timeout_ms);
  }
}

int backendGetLinkBase(char* out, size_t out_size, uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  BackendTarget at;
  backendTargetSnapshot(&at);
  return backendGetLinkBaseAt(at, out, out_size, timeout_ms);
}

int backendCountActiveSpools(const char* base_url, uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  switch (backendMode()) {
    default:
      return spoolmanCountActiveSpools(base_url, timeout_ms);
  }
}

int backendInventoryStamp(const char* base_url, InventoryStamp* out, uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  if (!out) return -1;
  out->count      = -1;
  out->witness_id = 0;

  int code;
  switch (backendMode()) {
    default:
      code = spoolmanInventoryStamp(base_url, &out->count, &out->witness_id, timeout_ms);
      break;
  }
  // The server answered and had no count to give - a Spoolman from before
  // the header. Not a failure of the connection, so not one of its codes.
  // Said once: the caller asks again before every list.
  if (code == 200 && out->count < 0) {
    static bool said = false;
    if (!said) {
      said = true;
      logSDf("Backend: %s sends no spool count, no inventory stamp", backendName());
    }
    return BACKEND_NOT_SUPPORTED;
  }
  return code;
}

bool backendGetLastWeighedAt(const char* base_url, int spool_id,
                             char* out_iso, size_t out_size, uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  if (out_iso && out_size > 0) out_iso[0] = '\0';
  // Spoolman has no event log. In weighed mode the scale writes the date into
  // last_used on every weight update, so it is already in the spool object.
  // BamBuddy carries last_weighed_at on the spool itself, so the answer comes
  // out of the spool JSON there as well and needs no second request.
  (void)base_url; (void)spool_id; (void)timeout_ms;
  return false;
}

bool backendGetLastUsedAt(const char* base_url, int spool_id,
                          char* out_iso, size_t out_size, uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  if (out_iso && out_size > 0) out_iso[0] = '\0';
  // The other two keep a usable date on the spool itself, so there is nothing
  // to look up: Spoolman has last_used, BamBuddy stamps it when a print
  // consumes. Only FilaMan books the consumption into a log and leaves the
  // field null.
  (void)base_url; (void)spool_id; (void)timeout_ms;
  return false;
}

bool backendCanTareSpool() {
  return true;
}

bool backendCanTareFilamentOrVendor() {
  // BamBuddy has no filament type and no vendor as objects - brand and
  // material are plain strings on the spool, so there is nothing to write to.
  return backendMode() != BACKEND_BAMBUDDY;
}

// ============================================================
//  CREATING
// ============================================================

int backendCreateSpool(const char* base_url, int template_spool_id, int filament_id,
                       float initial_weight, float spool_weight, float remaining_weight,
                       int* out_spool_id, uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  switch (backendMode()) {
    default:
      return spoolmanCreateSpool(base_url, filament_id, initial_weight, spool_weight,
                                 remaining_weight, out_spool_id, timeout_ms);
  }
}

bool backendCanCreateFromTag() {
  return true;
}



const char* backendFdbBaseUrl() {
  return backendBaseUrl();
}

bool backendCanBrowseFilamentDb() {
  return true;
}

int backendFdbLoadIndex(const char* base_url) {
  if (backendMode() != BACKEND_SPOOLMAN) return notSupported("FdbLoadIndex");
  return spoolmanFdbLoadIndex(base_url);
}

int backendFdbLoadPairs(const char* base_url, const char* maker) {
  return notSupported("FdbLoadPairs");
}

int backendFdbLoadEntries(const char* base_url, const char* maker, const char* material) {
  if (backendMode() != BACKEND_SPOOLMAN) return notSupported("FdbLoadEntries");
  return spoolmanFdbLoadEntries(base_url, maker, material);
}

void backendFdbCompleteInput(TagCreateInput* in) {
  // A SpoolmanDB entry brings its own names; only the colour catalogue
  // leaves them to the scale.
  (void)in;
}

void backendLookupColorName(const char* hex6, const char* material,
                            char* out_name, size_t out_size) {
  if (out_name && out_size) out_name[0] = '\0';
  // Only BamBuddy keeps such a catalogue. The other two backends leave the
  // name empty, which their create paths do not need anyway.
  return;
}



void backendPlanTagFilament(const TagCreateInput& in, TagFilamentPlan* plan) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  tagFilamentPlanClear(plan);
  // The app backend has no filament database and no density to ask for: the
  // spool is created from the tag alone and the app files it under a type.
  if (appStoreUrl(backendBaseUrl())) {
    tagCreateSpoolmanName(in, plan->name, sizeof(plan->name));
    plan->spool_weight_g = in.spool_weight_g;
    plan->state = TFS_CREATE_TAG;
    logSDf("Tag create plan: %s %s for the app inventory", in.vendor, in.material);
    return;
  }
  switch (backendMode()) {
    default:
      spoolmanPlanTagFilament(backendBaseUrl(), in, plan);
      break;
  }
  // A maker's fixed core gives way to an empty spool the brand has on file:
  // the filament is then created without one and inherits the brand's, the
  // way the lookup's chain reads it (spoolTare()).
  if (in.spool_weight_default && plan->vendor_spool_weight_g > 0) plan->spool_weight_g = 0;
  logSDf("Tag create plan: %s %s %s art=%s -> state %d, filament %d \"%s\" (%d g), tare %d/%d/%d g",
         in.vendor, in.material, in.subtype, in.article, (int)plan->state,
         plan->filament_id, plan->name, plan->found_net_weight_g, plan->found_spool_weight_g,
         plan->vendor_spool_weight_g, plan->spool_weight_g);
}

// The filament the new spool goes under: the one the plan found, or a new
// one. 200 with *out_id set, or the failing request's code.
static int filamentForSpool(const TagCreateInput& in, const TagFilamentPlan& plan,
                            TagCreateResult* out, int* out_id) {
  *out_id = plan.filament_id;
  if (plan.state == TFS_FOUND) return 200;
  if (plan.state != TFS_CREATE_DB && plan.state != TFS_CREATE_TAG) return -1;
  const int code = spoolmanCreateTagFilament(backendFdbBaseUrl(), in, plan, out_id);
  out->filament_id = *out_id;
  if (*out_id > 0) return 200;
  // A success without an id is no filament either.
  return (code == 200 || code == 201) ? -1 : code;
}

int backendPatchSpoolPrice(int spool_id, float price, float label_weight_g, uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  if (price <= 0.0f || spool_id <= 0) return 200;
  switch (backendMode()) {
    default:
      return spoolmanPatchSpoolPrice(backendBaseUrl(), spool_id, price, timeout_ms);
  }
}

// The price on a spool that exists now. Its own request: the create calls
// know no price.
static void patchSpoolPrice(int spool_id, float price, TagCreateResult* out) {
  if (price <= 0.0f || spool_id <= 0) return;
  const int code = spoolmanPatchSpoolPrice(backendBaseUrl(), spool_id, price);
  out->price_lost = !backendWriteOk(code);
  if (out->price_lost) logSDf("Tag create: price %.2f for spool %d -> HTTP %d", price, spool_id, code);
}


// The app backend: the spool goes into the scale's copy of the app
// inventory, which hands it to the app at the next sync.
static int appCreateFromTag(const TagCreateInput& in, const TagFilamentPlan& plan,
                            const TagSpoolValues& v, TagCreateResult* out) {
  AppNewSpool ns;
  ns.vendor         = in.vendor;
  ns.material       = in.material;
  ns.name           = plan.name;
  ns.color_hex      = in.color_hex;
  ns.diameter_mm    = in.diameter_mm;
  ns.initial_g      = v.label_weight;
  ns.remaining_g    = v.remaining;
  ns.spool_weight_g = v.chosen_tare_g > 0 ? v.chosen_tare_g : tagCreateTare(in, plan, nullptr, nullptr);
  ns.nozzle_temp_c  = in.temp_max;
  out->spool_sent = true;
  return appStoreCreateFromTag(ns, &out->spool_id);
}

int backendCreateFromTag(const TagCreateInput& in, const TagFilamentPlan& plan,
                         const TagSpoolValues& v, TagCreateResult* out) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  *out = TagCreateResult{};
  if (appStoreUrl(backendBaseUrl())) return appCreateFromTag(in, plan, v, out);
  int filament_id = 0;
  int code = filamentForSpool(in, plan, out, &filament_id);
  if (code != 200) return code;
  // What the new spool is weighed against. Spoolman keeps the chain itself
  // (spoolTare()): a tare inherited from the filament or the brand is not
  // copied onto the spool, so a later correction there still reaches it.
  // FilaMan subtracts the spool's own empty weight on its side, so it gets
  // the value whichever level it came from.
  // An empty spool picked under Options goes to this spool in every case,
  // never to the filament or the brand: there it would become the default of
  // every spool of theirs.
  uint8_t tare_from = TARE_NONE;
  int tare = tagCreateTare(in, plan, &tare_from, nullptr);
  if (v.chosen_tare_g > 0) { tare = v.chosen_tare_g; tare_from = TARE_SPOOL; }
  const bool inherited = tare_from == TARE_FILAMENT || tare_from == TARE_VENDOR;
  const float spool_w = (inherited && !backendIsFilaMan()) ? 0.0f : (float)tare;
  out->spool_sent = true;
  code = spoolmanCreateSpool(backendBaseUrl(), filament_id, (float)v.label_weight,
                          spool_w, v.remaining, &out->spool_id);
  if (backendWriteOk(code)) patchSpoolPrice(out->spool_id, v.price, out);
  return code;
}

int backendCreateSpoolField(const char* base_url, const char* field_name,
                            uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  // Creating system extra fields in FilaMan appears to need admin rights,
  // so this may stay unsupported on purpose. See integration doc.
  // BamBuddy has no extra fields to create.
  int code = spoolmanCreateSpoolField(base_url, field_name, timeout_ms);
  // The probe cache would otherwise keep answering "absent" for the rest of
  // the session, and the field the user just created would stay unusable.
  if (code == 200 || code == 201) backendInvalidateExtraFieldCache();
  return code;
}

// ============================================================
//  WRITING
// ============================================================

int backendPatchSpoolTag(const char* base_url, int spool_id, const char* uuid,
                         uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  switch (backendMode()) {
    default: {
      // Whichever extra field the user picked, in that field's own notation.
      // A list field reached through here gets a one entry list, which is
      // exactly what it should hold for a spool with a single tag; the merge
      // for a second one happens in patchSpoolTag() before this is called.
      const TagFieldSpec& spec = tagFieldSelected();
      char value[CARD_UIDS_MAX];
      if (uuid && uuid[0]) tagFieldFormat(spec, uuid, value, sizeof(value));
      else                 value[0] = '\0';   // an empty value is the unlink
      return backendPatchExtraField(base_url, spool_id, spec.key, value, timeout_ms);
    }
  }
}

int backendPatchSpoolTagSlot2(const char* base_url, int spool_id, const char* uuid,
                              uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  (void)base_url;   // FilaMan reads its address and key from its own module
  switch (backendMode()) {
    default:
      // Spoolman appends inside patchSpoolTag() - the relation and the list
      // field both take a further tag through the ordinary write - and
      // BamBuddy has nowhere to put one. Neither should ever get here.
      return notSupported("backendPatchSpoolTagSlot2");
  }
}

int backendLinkSpoolTag(const char* base_url, int spool_id, const char* uuid,
                        char* out_note, size_t note_size, uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  if (out_note && note_size) out_note[0] = '\0';
  // Only FilaMan's rfid_uid is unique. The rest take the ordinary write,
  // which already knows how to reach each backend.
  return backendPatchSpoolTag(base_url, spool_id, uuid, timeout_ms);
}

int backendPatchSpoolRemaining(const char* base_url, int spool_id, float remaining,
                               const char* last_used_iso, const char* tag_uuid,
                               float measured_g, uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  switch (backendMode()) {
    default: {
      (void)tag_uuid;    // Spoolman identifies the spool by id only

      // Hand Spoolman the gross weight and let it do the arithmetic, the same
      // way FilaMan and BamBuddy already get it. That is what /measure is for,
      // it stamps first_used and last_used on its own, and it makes all three
      // backends behave alike.
      //
      // The gross value is `remaining + sm_spool_weight`, so it is exactly what
      // the pad showed. Handing it over is only safe while Spoolman resolves
      // the same tare we did, which not every server version does for a tare
      // only on the vendor or for a stored 0 (tareMeasureAgrees()). In those
      // cases the explicit PATCH stays, where this firmware has already
      // subtracted the right number.
      if (measured_g >= 0.0f && tareMeasureAgrees(sm_tare_source, sm_spool_weight)) {
        int code = spoolmanMeasureSpool(base_url, spool_id, measured_g, timeout_ms);
        // 404 or 405 is a server that predates the endpoint, 501 one that
        // speaks Spoolman's API without it (Spoolman itself answers an unknown
        // spool with 400 here). All of them mean "not this way", and the spool
        // still needs its weight, so fall through rather than report a failure.
        if (!backendAnswerMeansAbsent(code)) return code;
        logSDf("measure not available (HTTP %d), falling back to PATCH", code);
      }
      return spoolmanPatchSpoolRemaining(base_url, spool_id, remaining, last_used_iso, timeout_ms);
    }
  }
}

int backendPatchInitialWeight(const char* base_url, int spool_id, float initial_weight,
                              uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  switch (backendMode()) {
    default:
      return spoolmanPatchInitialWeight(base_url, spool_id, initial_weight, timeout_ms);
  }
}

int backendPatchArchiveSpool(const char* base_url, int spool_id, uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  switch (backendMode()) {
    default:
      return spoolmanPatchArchiveSpool(base_url, spool_id, timeout_ms);
  }
}

int backendReactivateSpool(const char* base_url, int spool_id, float remaining,
                           float gross, uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  switch (backendMode()) {
    default:
      // One request: unarchiving and the weight belong together, and a second
      // call that fails would leave the spool back but reading as empty.
      return spoolmanReactivateSpool(base_url, spool_id, remaining, timeout_ms);
  }
}

int backendSetSpoolStatus(const char* base_url, int spool_id, const char* status_key,
                          uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  (void)base_url;
  return notSupported("SetSpoolStatus");
}

int backendPatchSpoolWeight(const char* base_url, int spool_id, float spool_weight,
                            uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  switch (backendMode()) {
    default:
      return spoolmanPatchSpoolWeight(base_url, spool_id, spool_weight, timeout_ms);
  }
}

int backendPatchFilamentSpoolWeight(const char* base_url, int filament_id, float spool_weight,
                                    uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  switch (backendMode()) {
    default:
      return spoolmanPatchFilamentSpoolWeight(base_url, filament_id, spool_weight, timeout_ms);
  }
}

int backendPatchVendorEmptySpoolWeight(const char* base_url, int vendor_id, float spool_weight,
                                       uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  switch (backendMode()) {
    default:
      return spoolmanPatchVendorEmptySpoolWeight(base_url, vendor_id, spool_weight, timeout_ms);
  }
}

int backendPatchSpoolLocation(const char* base_url, int spool_id, const char* location_name,
                              uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  switch (backendMode()) {
    default:
      return spoolmanPatchSpoolLocation(base_url, spool_id, location_name, timeout_ms);
  }
}

const char* backendSpoolLink(JsonObjectConst spool) {
  if (backendMode() != BACKEND_SPOOLMAN) return "";
  const char* url = spool["url"] | "";
  return spoolLinkOk(url, SPOOL_LINK_LEN - 1) ? url : "";
}

int backendPatchSpoolLastDried(const char* base_url, int spool_id, const char* iso_datetime,
                               uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  switch (backendMode()) {
    default:
      ensureSpoolmanField(LAST_DRIED_FIELD);
      return spoolmanPatchSpoolLastDried(base_url, spool_id, iso_datetime, timeout_ms);
  }
}

// The drying a Bambu tag recommends, on the filament where there is one. One
// text field, "55 °C, 8 h", so temperature and time cannot drift apart.
int backendPatchFilamentDryingNative(int filament_id, const DryingFill& fill, uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  return notSupported("PatchFilamentDryingNative");
}

int backendPatchFilamentDrying(int filament_id, int spool_id, const char* value,
                               uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  switch (backendMode()) {
    default: {
      // Spoolman refuses an extra key it has no field for. The field is made
      // on that answer and the write tried once more, which costs nothing on
      // every later write - no probe up front.
      int code = spoolmanPatchFilamentExtra(backendBaseUrl(), filament_id, DRYING_FIELD,
                                            value, timeout_ms);
      if (code == 400) {
        const int c = spoolmanCreateFilamentField(backendBaseUrl(), DRYING_FIELD,
                                                  DRYING_FIELD_NAME, timeout_ms);
        logSDf("extra fields: filament field '%s' was missing, created, HTTP %d", DRYING_FIELD, c);
        if (c == 200 || c == 201) {
          code = spoolmanPatchFilamentExtra(backendBaseUrl(), filament_id, DRYING_FIELD,
                                            value, timeout_ms);
        }
      }
      return code;
    }
  }
}

bool backendHasNativeLastDried() {
  switch (backendMode()) {
    default:               return false;
  }
}


int backendMigrateLastDried(int spool_id, uint32_t timeout_ms) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  switch (backendMode()) {
    default:
      return notSupported("MigrateLastDried");
  }
}

// Mirrors the switch above, branch for branch, minus the request.
bool backendCanPatchLastDried() {
  switch (backendMode()) {
    default:
      return true;
  }
}


int backendServerSpools(SpoolChoice* out, int max, int* n) {
  HttpStallTime stall(__func__);   // the loop stands still for this call
  *n = 0;
  return spoolmanVendorSpools(backendBaseUrl(), out, max, n);
}
