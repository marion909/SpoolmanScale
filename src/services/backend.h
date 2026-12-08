#pragma once

#include <stddef.h>
#include <stdio.h>
#include <stdint.h>

// ============================================================
//  THE INVENTORY THE SCALE WORKS WITH
//
//  The Anycubic NFC Waage has one source: the inventory the Anycubic NFC
//  app keeps on the phone. The app pushes it to the scale, the scale keeps
//  a copy in flash (services/app_store.h) and answers every spool question
//  from that copy. The copy speaks Spoolman's REST shape, which is why the
//  calls below still carry a base URL: it is always app://local.
// ============================================================

// The one mode left. Kept as a type so the scale code that switches on it
// reads the same; nothing can select another one.
enum BackendMode : uint8_t {
  BACKEND_SPOOLMAN = 0,
};

// Returned where the inventory cannot do what was asked.
#define BACKEND_NOT_SUPPORTED  (-90)

void backendLoadSettings();
inline BackendMode backendMode() { return BACKEND_SPOOLMAN; }
inline bool backendIsFilaMan()  { return false; }
inline bool backendIsBamBuddy() { return false; }
// The app keeps the tags of a spool itself, in the spool's own list: there is
// no extra field to choose, no companion field and no chip uid to write.
inline bool backendFixedTags()  { return true; }
// The header chip and the caption over the inventory values on the main screen.
inline const char* backendBadge() { return "APP"; }
inline void backendCaption(char* out, size_t out_size) {
  if (out && out_size) snprintf(out, out_size, "App");
}

// Always app://local.
const char* backendBaseUrl();
// Nothing to show: the inventory lives on the scale itself.
inline const char* backendHost() { return ""; }

// The inventory exists once the app has sent its first snapshot.
bool backendIsConfigured();
// "App", for log lines and the few places that name the source.
const char* backendName();

// Texts are written for the app already; kept as a copy for the callers that
// still pass every text through here.
void backendText(const char* src, char* out, size_t out_size);
inline void backendTextOnline(const char* src, char* out, size_t out_size) {
  backendText(src, out, out_size);
}
void backendStatusLine(char* out, size_t out_size);
