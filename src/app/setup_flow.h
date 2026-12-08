#pragma once

#include <stdint.h>

// Central point for the first time setup state.
//
// The flag itself lives in app_state, but nothing should assign it directly:
// going through here means every change lands in the log with the reason. The
// setup chain spans a reboot (choosing German restarts the device) and half a
// dozen screens, so a wrong value is otherwise very hard to trace after the
// fact.
void setSetupActive(bool active, const char *reason);

// One line at boot saying which branch was taken and what the flag ended up
// as. Answers "was this a real first boot or menu navigation" without
// guesswork.
void logSetupBootState(const char *branch);

// The numbered steps of the first setup, shown as "n of N" in each step's
// header. Language and welcome come before the count, the closing screen
// after it.
enum SetupStep : uint8_t {
  SETUP_STEP_NONE = 0,
  SETUP_STEP_WIFI,
  SETUP_STEP_APP,           // the address for the app, waiting for its first sync
  SETUP_STEP_SCALE
};

// How many numbered steps there are, and where a step falls in them; 0 for a
// step that is not counted. Without a load cell the scale step is left out.
int setupStepCount();
int setupStepTotal(SetupStep step);
int setupStepNumber(SetupStep step);

// In flash while a first setup runs, so a restart in its middle comes back
// to it. Noted by the welcome screen's Start, dropped when the setup ends.
void setupNoteFresh();
void setupForgetFresh();
