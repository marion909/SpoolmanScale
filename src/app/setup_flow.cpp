#include "setup_flow.h"

#include <Arduino.h>
#include <cstring>

#include "app_config.h"
#include "app/app_state.h"
#include "hardware/sd_logger.h"
#include "services/prefs_store.h"
#include "services/user_options.h"

void setSetupActive(bool active, const char *reason) {
  if (setup_active == active) return;
  setup_active = active;
  logSDf("SETUP: %s (%s)", active ? "active" : "ended", reason ? reason : "?");
  Serial.printf("SETUP: %s (%s)\n", active ? "active" : "ended", reason ? reason : "?");
  // Finished, skipped or closed: neither a first setup nor anything to resume.
  if (!active) setupForgetFresh();
  if (!active && cfg_setup_resume) {
    cfg_setup_resume = false;
    prefsPutBool("setup_resume", false);
  }
}

void logSetupBootState(const char *branch) {
  // Everything needed to tell a real first boot from menu navigation, in one
  // line: which firmware is actually running, which branch the boot logic
  // took, and the values that branch depends on.
  logSDf("BOOT: %s branch=%s lang_set=%d first_boot=%d ssid=%s setup_resume=%d setup=%d",
         FW_VERSION, branch,
         cfg_lang_set ? 1 : 0,
         cfg_first_boot ? 1 : 0,
         strlen(cfg_wifi_ssid) > 0 ? "set" : "empty",
         cfg_setup_resume ? 1 : 0,
         setup_active ? 1 : 0);
  Serial.printf("BOOT: %s branch=%s lang_set=%d first_boot=%d ssid=%s setup_resume=%d setup=%d\n",
         FW_VERSION, branch,
         cfg_lang_set ? 1 : 0,
         cfg_first_boot ? 1 : 0,
         strlen(cfg_wifi_ssid) > 0 ? "set" : "empty",
         cfg_setup_resume ? 1 : 0,
         setup_active ? 1 : 0);
}

int setupStepCount() { return 2 + (g_scale_fitted ? 1 : 0); }

int setupStepTotal(SetupStep step) { (void)step; return setupStepCount(); }

int setupStepNumber(SetupStep step) {
  switch (step) {
    case SETUP_STEP_WIFI:  return 1;
    case SETUP_STEP_APP:   return 2;
    case SETUP_STEP_SCALE: return setupStepCount();
    default:               return 0;
  }
}

// In flash, not in RAM: first_boot goes off at the same Start, so a power cut
// before the WiFi is stored brings the setup back through the WiFi branch,
// and it is still the first one.
#define PREF_SETUP_FRESH "setup_fresh"   // bool, only while a first setup runs

void setupNoteFresh() { prefsPutBool(PREF_SETUP_FRESH, true); }

void setupForgetFresh() {
  if (prefsHasKey(PREF_SETUP_FRESH)) prefsRemoveKey(PREF_SETUP_FRESH);
}
