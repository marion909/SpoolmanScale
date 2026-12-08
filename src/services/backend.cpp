#include "backend.h"

#include <Arduino.h>
#include <string.h>

#include "app/app_state.h"
#include "hardware/sd_logger.h"
#include "services/app_store.h"

void backendLoadSettings() {
  // Kept in the old globals as well: code that formats the address for a log
  // line reads them.
  snprintf(cfg_spoolman_base, sizeof(cfg_spoolman_base), "%s", APP_STORE_BASE);
  cfg_spoolman_ip[0] = '\0';
  char line[96];
  backendStatusLine(line, sizeof(line));
  logSDf("Backend: %s", line);
  Serial.printf("Backend: %s\n", line);
}

const char* backendBaseUrl() { return APP_STORE_BASE; }

bool backendIsConfigured() {
  AppStoreInfo info;
  appStoreInfo(&info);
  return info.ready;
}

const char* backendName() { return "App"; }

void backendText(const char* src, char* out, size_t out_size) {
  if (!out || out_size == 0) return;
  snprintf(out, out_size, "%s", src ? src : "");
}

void backendStatusLine(char* out, size_t out_size) {
  if (!out || out_size == 0) return;
  AppStoreInfo info;
  appStoreInfo(&info);
  snprintf(out, out_size, "App inventory | ready=%s | spools=%d",
           info.ready ? "yes" : "no", (int)info.spools);
}
