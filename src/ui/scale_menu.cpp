#include "scale_menu.h"
#include "navigation.h"
#include "app/app_state.h"
#include "app/deferred_actions.h"

#include <Arduino.h>
#include <lvgl.h>

#include "hardware/sd_logger.h"
// Before lang.h: it pulls in ArduinoJson, whose template parameter T
// collides with the T() macro.
#include "services/backend_api.h"
#include "lang.h"
#include "services/settings_registry.h"
#include "ui_common.h"

// The list of this screen, kept so the scroll position can be put back after a
// rebuild. A toggle row rebuilds the whole screen, and a freshly built flex
// container starts at the top - which threw the user back to the first row
// every time they changed something further down.
static lv_obj_t *s_scale_list = nullptr;
static lv_coord_t s_scale_scroll = 0;

// Taken before the screen is deleted, put back after it is built. The layout
// has to have run first, otherwise the content height is still zero and LVGL
// clamps the offset away.
void scaleSubScrollRemember() {
  s_scale_scroll = (s_scale_list && scr_scale_sub) ? lv_obj_get_scroll_y(s_scale_list) : 0;
  // Dropped straight away: the caller deletes the screen next, and a pointer
  // to a freed list is worth nothing and dangerous to keep.
  s_scale_list = nullptr;
}

void scaleSubScrollForget() {
  s_scale_list   = nullptr;
  s_scale_scroll = 0;
}

static void scaleSubScrollRestore() {
  if (!s_scale_list || s_scale_scroll <= 0) return;
  lv_obj_update_layout(s_scale_list);
  lv_obj_scroll_to_y(s_scale_list, s_scale_scroll, LV_ANIM_OFF);
}

void buildScaleSubScreen() {
  logSD("BUILD: ScaleSubScreen");
  if (sd_verbose) logSD("[verbose] buildScaleSubScreen: start");
  s_scale_list = nullptr;            // the old list goes with the old screen
  releaseScreen(&scr_scale_sub);
  scr_scale_sub = buildOverlayScreen();
  buildSubHeader(scr_scale_sub, T(STR_SCALE_TITLE),
    [](lv_event_t *e){ logSD("BTN: Back -> Settings"); showSettingsScreen(); });

  lv_obj_t *list = buildOptionList(scr_scale_sub);
  s_scale_list = list;

  // Everything else comes from the table, section Spools & scale
  // (services/settings_registry.cpp): the same rows in the same order as the
  // section of that name in the browser, so the two cannot drift. Order,
  // names, the load cell block and what each tap opens are decided there.
  addSettingRows(list, SEC_SCALE);

  scaleSubScrollRestore();

  if (sd_verbose) logSD("[verbose] buildScaleSubScreen: done");
}
