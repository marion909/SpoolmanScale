#pragma once

#include <lvgl.h>

// "Mit der App verbinden": the scale's address, large, to type into the app
// (Einstellungen > Filamentwaage), and whether the app has synced since. The
// same screen is the second step of the first setup, where it waits for the
// first sync, and the app tile of the connection menu, where it also holds
// the optional sync password.
extern lv_obj_t *scr_app_link;

void showAppLinkScreen();
// Refreshes address and sync state while the screen stands. Cheap: reads
// values held in memory and only touches a label whose text changed. Loop only.
void appLinkScreenTick();
void closeAppLinkScreen();
