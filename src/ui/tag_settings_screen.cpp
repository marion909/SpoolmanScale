#include "tag_settings_screen.h"

#include <Arduino.h>
#include <lvgl.h>
#include <stdio.h>

#include "app/app_state.h"
#include "app/deferred_actions.h"
#include "hardware/sd_logger.h"
#include "info_popup.h"
#include "navigation.h"
#include "option_picker.h"
#include "services/prefs_store.h"
#include "services/tag_write.h"
#include "services/user_options.h"
#include "theme.h"
#include "ui_common.h"
#include "lang.h"

// ---- Names of the values -------------------------------------------------

// Indexed by value: TAGWRITE_OFF, _ASK, _ALWAYS.
static const StringID MODE_NAME[]  = { STR_TW_MODE_OFF, STR_TW_MODE_ASK, STR_TW_MODE_ALWAYS };
static const StringID MODE_SUB[]   = { STR_TWM_OFF_SUB, STR_TWM_ASK_SUB, STR_TWM_ALWAYS_SUB };
static constexpr uint8_t THREE_WAY = 3;

static const char* nameOf(const StringID* names, uint8_t value) {
  return T(names[value < THREE_WAY ? value : 0]);
}

void tagWriteSummary(char* out, size_t n) {
  if (g_tagwrite_mode == TAGWRITE_OFF) { snprintf(out, n, "%s", T(STR_TW_MODE_OFF)); return; }
  snprintf(out, n, "%s", nameOf(MODE_NAME, g_tagwrite_mode));
}

// ---- Rows ----------------------------------------------------------------

// A value row: its title, the help behind its "?", the value it shows, whether
// that value does something (border and value green), the picker it opens.
struct ValueRow {
  StringID    title;
  StringID    info;
  const char* value;
  bool        active;
  TagPicker   picker;
};

// A setting of more than on and off: its value as the subtitle, the arrow to
// its picker.
static void addValueRow(lv_obj_t* list, const char* icon, const ValueRow& row) {
  lv_obj_t* help = nullptr;
  lv_obj_t* btn = makeListBtn(list, icon, T(row.title), row.value, row.active, &help);
  if (help) lv_obj_add_event_cb(help, infoPopupEventCb, LV_EVENT_CLICKED,
                                INFO_POPUP_ARG(row.title, row.info));
  lv_obj_set_user_data(btn, (void*)(intptr_t)row.picker);
  lv_obj_add_event_cb(btn, [](lv_event_t* e) {
    show_tagpick_pending = (uint8_t)(intptr_t)lv_obj_get_user_data(lv_event_get_target(e));
  }, LV_EVENT_CLICKED, NULL);
}

// The three texts of a switch row: title, subtitle, and the help behind its "?".
struct SwitchText {
  StringID title;
  StringID sub;
  StringID info;
};

// A row that turns one setting on and off, its state in the place of the arrow.
static void addSwitchRow(lv_obj_t* list, const char* icon, const SwitchText& txt, bool on,
                         lv_event_cb_t on_tap) {
  lv_obj_t* help = nullptr;
  lv_obj_t* btn = makeListBtn(list, icon, T(txt.title), T(txt.sub), on, &help);
  if (help) lv_obj_add_event_cb(help, infoPopupEventCb, LV_EVENT_CLICKED,
                                INFO_POPUP_ARG(txt.title, txt.info));
  lv_obj_t* arr_lbl = lv_obj_get_child(btn, -1);
  if (arr_lbl) {
    lv_label_set_text(arr_lbl, T(on ? STR_ON : STR_OFF));
    lv_obj_set_style_text_color(arr_lbl, lv_color_hex(on ? UI_COL_ACCENT : UI_COL_CAPTION), 0);
    lv_obj_set_style_text_font(arr_lbl, &lv_font_montserrat_ext_14, 0);
  }
  lv_obj_add_event_cb(btn, on_tap, LV_EVENT_CLICKED, NULL);
}

// Both screens go back to "Spools & scale", rebuilt for the new subtitles.
static void backToScale(lv_event_t*) {
  logSD("BTN: Back -> Scale");
  hideAllOverlays();
  scale_sub_rebuild_pending = true;
}

// ---- Write ---------------------------------------------------------------

static void addWriteSwitches(lv_obj_t* list) {
  // The question about a tag that has been lying around since something
  // changed: its own switch, wanting it is not wanting the one after a link.
  addSwitchRow(list, LV_SYMBOL_REFRESH, { STR_TW_OPT_MISM, STR_TW_OPT_MISM_SUB, STR_TW_OPT_MISM_INFO },
               g_tagmismatch_ask, [](lv_event_t*) {
    g_tagmismatch_ask = !g_tagmismatch_ask;
    prefsPutBool("tagmism_ask", g_tagmismatch_ask);
    logSDf("BTN: Tag mismatch -> ask %s", g_tagmismatch_ask ? "on" : "off");
    show_tagwrite_pending = true;
  });
}

void buildTagWriteScreen() {
  logSD("BUILD: TagWriteScreen");
  releaseScreen(&scr_tagwrite);
  scr_tagwrite = buildOverlayScreen();
  buildSubHeader(scr_tagwrite, T(STR_TW_OPT_ASK), backToScale);
  lv_obj_t* list = buildOptionList(scr_tagwrite);

  char mode[32];
  snprintf(mode, sizeof(mode), "%s", nameOf(MODE_NAME, g_tagwrite_mode));
  addValueRow(list, LV_SYMBOL_EDIT, { STR_TW_ROW_AFTER_LINK, STR_TW_OPT_ASK_INFO, mode,
                                     g_tagwrite_mode != TAGWRITE_OFF, TAGPICK_WRITE_MODE });
  addWriteSwitches(list);
  releaseOptionPicker();
}

// ---- Pickers -------------------------------------------------------------

static void backWrite() { show_tagwrite_pending = true; }

static void pickMode(uint8_t v) {
  if (v > TAGWRITE_ALWAYS) return;
  g_tagwrite_mode = v;
  prefsPutUChar("tagwr_mode", v);
  logSDf("BTN: Tag write -> mode %u", (unsigned)v);
}

// A three way choice whose names and lines are indexed by value.
static void openThreeWay(StringID title, const StringID* names, const StringID* subs,
                         uint8_t chosen, const PickerSpec& how) {
  PickerEntry e[THREE_WAY];
  for (uint8_t v = 0; v < THREE_WAY; v++) e[v] = { v, T(names[v]), T(subs[v]) };
  PickerSpec spec = how;
  spec.title = T(title);
  spec.entries = e;
  spec.count = THREE_WAY;
  spec.chosen = chosen;
  showOptionPicker(spec);
}

static void openPicker(uint8_t which) {
  switch (which) {
    case TAGPICK_WRITE_MODE:
      openThreeWay(STR_TW_ROW_AFTER_LINK, MODE_NAME, MODE_SUB, g_tagwrite_mode,
                   { nullptr, nullptr, 0, 0, nullptr, pickMode, backWrite });
      break;
    default: break;
  }
}

void tagSettingsTick() {
  if (show_tagpick_pending) {
    const uint8_t which = show_tagpick_pending;
    show_tagpick_pending = TAGPICK_NONE;
    openPicker(which);
  }
}
