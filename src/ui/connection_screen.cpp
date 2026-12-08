#include "connection_screen.h"
#include "navigation.h"
#include "app/app_state.h"
#include "app/deferred_actions.h"

#include <Arduino.h>
#include <lvgl.h>

#include "app_link_screen.h"
#include "hardware/sd_logger.h"
#include "services/app_store.h"
#include "services/wifi_manager.h"
#include "theme.h"
#include "ui_common.h"
// Last: T() is a macro, ArduinoJson (via app_store.h) uses T as a name.
#include "lang.h"

#define CONN_BTN_W  456
#define CONN_BTN_H   96
#define CONN_BTN_X   12

void closeConnectionScreen() {
  if (scr_connection) { lv_obj_del(scr_connection); scr_connection = nullptr; }
}

// One tile: icon, title, and a quiet line under it that says the state.
static lv_obj_t *connTile(int y, const char *icon, const char *title, const char *sub) {
  lv_obj_t *btn = lv_btn_create(scr_connection);
  lv_obj_set_size(btn, CONN_BTN_W, CONN_BTN_H);
  lv_obj_set_pos(btn, CONN_BTN_X, y);
  lv_obj_set_style_bg_color(btn, lv_color_hex(UI_COL_ROW), 0);
  lv_obj_set_style_bg_color(btn, lv_color_hex(UI_COL_ROW_PRESS_FILL), LV_STATE_PRESSED);
  lv_obj_set_style_radius(btn, UI_RADIUS_ROW, 0);
  lv_obj_set_style_shadow_width(btn, 0, 0);
  lv_obj_set_style_border_width(btn, 1, 0);
  lv_obj_set_style_border_color(btn, lv_color_hex(UI_COL_ROW_PRESSED), 0);
  lv_obj_t *ico = lv_label_create(btn);
  lv_label_set_text(ico, icon);
  lv_obj_set_style_text_color(ico, lv_color_hex(UI_COL_ACCENT), 0);
  lv_obj_set_style_text_font(ico, UI_FONT_ICON, 0);
  lv_obj_align(ico, LV_ALIGN_CENTER, 0, -26);
  lv_obj_t *lbl = lv_label_create(btn);
  lv_label_set_text(lbl, title);
  lv_obj_set_style_text_color(lbl, lv_color_hex(UI_COL_INK), 0);
  lv_obj_set_style_text_font(lbl, UI_FONT_TITLE, 0);
  lv_obj_align(lbl, LV_ALIGN_CENTER, 0, 4);
  lv_obj_t *s = lv_label_create(btn);
  lv_label_set_text(s, sub);
  lv_obj_set_style_text_color(s, lv_color_hex(UI_COL_CAPTION), 0);
  lv_obj_set_style_text_font(s, UI_FONT_SMALL, 0);
  lv_obj_set_style_text_align(s, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_set_width(s, CONN_BTN_W - 16);
  lv_label_set_long_mode(s, LV_LABEL_LONG_DOT);   // an SSID can be 32 characters
  lv_obj_align(s, LV_ALIGN_CENTER, 0, 28);
  return btn;
}

void buildConnectionScreen() {
  logSD("BUILD: ConnectionScreen");
  releaseScreen(&scr_connection);
  scr_connection = buildOverlayScreen();
  buildSubHeader(scr_connection, T(STR_TILE_CONNECTION),
    [](lv_event_t *e){ logSD("BTN: Back -> Settings"); showSettingsScreen(); });

  lv_obj_t *wifi = connTile(60, LV_SYMBOL_WIFI, T(STR_BTN_WIFI_SETTINGS),
                            cfg_wifi_ssid[0] ? cfg_wifi_ssid : T(STR_BTN_WIFI_NONE));
  lv_obj_add_event_cb(wifi, [](lv_event_t *e){
    logSD("BTN: Conn -> WiFi menu");
    show_wifi_menu_pending = true;
  }, LV_EVENT_CLICKED, NULL);

  // The app tile says where the app finds the scale and what it holds.
  char sub[64];
  AppStoreInfo info;
  appStoreInfo(&info);
  const String ip = wifi_ok ? wifiManagerLocalIP().toString() : String("-");
  if (info.ready && info.spools > 0)
    snprintf(sub, sizeof(sub), "%s  \xE2\x80\xA2  %d %s", ip.c_str(), info.spools, T(STR_SPOOLS_WORD));
  else
    snprintf(sub, sizeof(sub), "%s", ip.c_str());
  lv_obj_t *app = connTile(168, LV_SYMBOL_REFRESH, T(STR_APP_LINK_TILE), sub);
  lv_obj_add_event_cb(app, [](lv_event_t *e){
    logSD("BTN: Conn -> App link");
    showAppLinkScreen();
  }, LV_EVENT_CLICKED, NULL);
}

void showConnectionScreen() {
  buildConnectionScreen();
  hideAllOverlays();
  lv_obj_clear_flag(scr_connection, LV_OBJ_FLAG_HIDDEN);
}
