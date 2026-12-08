#include "app_link_screen.h"
#include "navigation.h"
#include "app/app_state.h"
#include "app/deferred_actions.h"

#include <Arduino.h>
#include <lvgl.h>
#include <cstring>

#include "hardware/sd_logger.h"
#include "info_popup.h"
#include "services/app_store.h"
#include "services/device_name.h"
#include "services/wifi_manager.h"
#include "num_pad.h"
#include "setup_frame.h"
#include "connection_screen.h"
#include "wifi_setup_screen.h"
#include "ui_common.h"
#include "web/web_access.h"
#include "web/web_server.h"
#include "theme.h"
// Last: T() is a macro, ArduinoJson (via app_store.h) uses T as a name.
#include "lang.h"

#define AL_X          12
#define AL_W         456
#define AL_HOWTO_Y    56
#define AL_CARD_Y     98
#define AL_CARD_H     96
#define AL_IP_Y       10
#define AL_NAME_Y     62
#define AL_STATUS_Y  204
#define AL_PENDING_Y 226
#define AL_PASS_Y    248
#define AL_PASS_H     66
#define AL_TEXT_MAX   96

lv_obj_t *scr_app_link = nullptr;

static lv_obj_t *s_lbl_ip      = nullptr;
static lv_obj_t *s_lbl_name    = nullptr;
static lv_obj_t *s_lbl_status  = nullptr;
static lv_obj_t *s_lbl_pending = nullptr;
static SetupBar  s_bar         = {};

// The sync seen when the screen opened: a newer one is what the setup waits for.
static uint32_t s_synced_at_open = 0;

static void forgetLabels() {
  s_lbl_ip = s_lbl_name = s_lbl_status = s_lbl_pending = nullptr;
  s_bar = {};
}

void closeAppLinkScreen() {
  if (scr_app_link) { lv_obj_del(scr_app_link); scr_app_link = nullptr; }
  forgetLabels();
}

static lv_obj_t *alLabel(lv_obj_t *parent, const lv_font_t *font, uint32_t col) {
  lv_obj_t *l = lv_label_create(parent);
  lv_label_set_text(l, "");
  lv_obj_set_style_text_font(l, font, 0);
  lv_obj_set_style_text_color(l, lv_color_hex(col), 0);
  return l;
}

// Rewrites a label only when its text changed: this runs every loop pass.
static void setIfChanged(lv_obj_t *l, const char *text) {
  if (!l) return;
  const char *cur = lv_label_get_text(l);
  if (cur && strcmp(cur, text) == 0) return;
  lv_label_set_text(l, text);
}

static void whenText(uint32_t synced_at, char *out, size_t n) {
  const uint32_t age = millis() / 1000 - synced_at;
  if (age < 60)        snprintf(out, n, "%s", T(STR_APP_LINK_NOW));
  else if (age < 3600) snprintf(out, n, T(STR_APP_LINK_MIN), (int)(age / 60));
  else                 snprintf(out, n, T(STR_APP_LINK_HOURS), (int)(age / 3600));
}

static bool syncedSinceOpen() {
  AppStoreInfo info;
  appStoreInfo(&info);
  return info.synced_at != 0 && info.synced_at != s_synced_at_open;
}

void appLinkScreenTick() {
  if (!scr_app_link || lv_obj_has_flag(scr_app_link, LV_OBJ_FLAG_HIDDEN)) return;
  static unsigned long last_ms = 0;
  if (last_ms && millis() - last_ms < 1000) return;
  last_ms = millis();

  char buf[AL_TEXT_MAX];
  const bool online = wifi_ok && wifiManagerIsConnected();
  setIfChanged(s_lbl_ip, online ? wifiManagerLocalIP().toString().c_str() : "-");
  if (online) snprintf(buf, sizeof(buf), "%s", deviceFqdn());
  else        copyT(buf, sizeof(buf), STR_APP_LINK_NO_IP);
  setIfChanged(s_lbl_name, buf);

  AppStoreInfo info;
  appStoreInfo(&info);
  bool ok = false;
  if (info.synced_at != 0) {
    char when[24];
    whenText(info.synced_at, when, sizeof(when));
    snprintf(buf, sizeof(buf), T(STR_APP_LINK_SYNCED), when, info.spools);
    ok = true;
  } else if (info.ready && info.spools > 0) {
    snprintf(buf, sizeof(buf), T(STR_APP_LINK_STORED), info.spools);
  } else {
    copyT(buf, sizeof(buf), STR_APP_LINK_WAIT);
  }
  setIfChanged(s_lbl_status, buf);
  if (s_lbl_status) {
    lv_obj_set_style_text_color(s_lbl_status,
      lv_color_hex(ok ? UI_COL_OK_TEXT_2 : UI_COL_INK_2), 0);
  }

  if (info.dirty > 0) snprintf(buf, sizeof(buf), T(STR_APP_LINK_PENDING), info.dirty);
  else                buf[0] = '\0';
  setIfChanged(s_lbl_pending, buf);

  // The setup goes on once the app has synced; "Later" skips it.
  if (s_bar.main) {
    if (syncedSinceOpen()) lv_obj_clear_state(s_bar.main, LV_STATE_DISABLED);
    else                   lv_obj_add_state(s_bar.main, LV_STATE_DISABLED);
  }
}

// ---- the password, settings only -------------------------------------
static void rebuild() { showAppLinkScreen(); }

static bool onPinDone(const char *text) {
  webSetPassword(text);
  rebuild();
  return true;
}

static void showPinPad() {
  NumPadSpec spec = {};
  spec.title      = T(STR_WEB_PASS);
  spec.hint       = T(STR_APP_LINK_PASS_HINT);
  spec.unit       = "";
  spec.primary    = T(STR_BTN_SAVE);
  spec.initial    = "";
  spec.max_chars  = WEB_PASS_MAX;
  spec.secret     = true;
  spec.help_title = -1;
  spec.on_done    = onPinDone;
  spec.on_leave   = [] { logSD("App link: password untouched"); rebuild(); };
  hideAllOverlays();
  showNumPad(spec);
}

static void addPasswordRow(lv_obj_t *scr) {
  lv_obj_t *list = lv_obj_create(scr);
  lv_obj_remove_style_all(list);
  lv_obj_set_size(list, AL_W, AL_PASS_H);
  lv_obj_set_pos(list, AL_X, AL_PASS_Y);
  lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
  lv_obj_clear_flag(list, LV_OBJ_FLAG_SCROLLABLE);

  char title[40];
  copyT(title, sizeof(title), STR_WEB_PASS);
  char sub[72];
  copyT(sub, sizeof(sub), webHasPassword() ? STR_APP_LINK_PASS_SUB_SET : STR_APP_LINK_PASS_SUB_UNSET);
  lv_obj_t *help = nullptr;
  lv_obj_t *btn = makeListBtn(list, LV_SYMBOL_KEYBOARD, title, sub, webHasPassword(), &help);
  if (help) lv_obj_add_event_cb(help, infoPopupEventCb, LV_EVENT_CLICKED,
                                INFO_POPUP_ARG(STR_WEB_PASS, STR_APP_LINK_PASS_INFO));
  lv_obj_add_event_cb(btn, [](lv_event_t *e) {
    logSD("BTN: App link -> password numpad");
    showPinPad();
  }, LV_EVENT_CLICKED, NULL);
}

// ---- the screen --------------------------------------------------------
static void buildBody(lv_obj_t *scr) {
  lv_obj_t *howto = alLabel(scr, UI_FONT_SMALL, UI_COL_INK_2);
  lv_label_set_text(howto, T(STR_APP_LINK_HOWTO));
  lv_label_set_long_mode(howto, LV_LABEL_LONG_WRAP);
  lv_obj_set_width(howto, AL_W);
  lv_obj_set_pos(howto, AL_X, AL_HOWTO_Y);

  lv_obj_t *card = lv_obj_create(scr);
  lv_obj_set_size(card, AL_W, AL_CARD_H);
  lv_obj_set_pos(card, AL_X, AL_CARD_Y);
  lv_obj_set_style_bg_color(card, lv_color_hex(UI_COL_ROW), 0);
  lv_obj_set_style_border_width(card, 1, 0);
  lv_obj_set_style_border_color(card, lv_color_hex(UI_COL_ROW_PRESSED), 0);
  lv_obj_set_style_radius(card, UI_RADIUS_ROW, 0);
  lv_obj_set_style_pad_all(card, 0, 0);
  lv_obj_clear_flag(card, LV_OBJ_FLAG_SCROLLABLE);

  s_lbl_ip = alLabel(card, &lv_font_montserrat_ext_36, UI_COL_ACCENT);
  lv_obj_set_width(s_lbl_ip, AL_W - 4);
  lv_obj_set_style_text_align(s_lbl_ip, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_set_pos(s_lbl_ip, 0, AL_IP_Y);
  s_lbl_name = alLabel(card, UI_FONT_SMALL, UI_COL_CAPTION);
  lv_obj_set_width(s_lbl_name, AL_W - 4);
  lv_obj_set_style_text_align(s_lbl_name, LV_TEXT_ALIGN_CENTER, 0);
  lv_label_set_long_mode(s_lbl_name, LV_LABEL_LONG_DOT);
  lv_obj_set_pos(s_lbl_name, 0, AL_NAME_Y);

  s_lbl_status = alLabel(scr, UI_FONT_BODY, UI_COL_INK_2);
  lv_obj_set_width(s_lbl_status, AL_W);
  lv_obj_set_style_text_align(s_lbl_status, LV_TEXT_ALIGN_CENTER, 0);
  lv_label_set_long_mode(s_lbl_status, LV_LABEL_LONG_DOT);
  lv_obj_set_pos(s_lbl_status, AL_X, AL_STATUS_Y);
  s_lbl_pending = alLabel(scr, UI_FONT_CAPTION, UI_COL_WARN);
  lv_obj_set_width(s_lbl_pending, AL_W);
  lv_obj_set_style_text_align(s_lbl_pending, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_set_pos(s_lbl_pending, AL_X, AL_PENDING_Y);
}

static void onSetupBack(lv_event_t *e) {
  logSD("BTN: App link -> Back (WiFi)");
  hideAllOverlays();
  showWifiConnectedScreen();
}

static void onSetupOn(lv_event_t *e) {
  logSD("BTN: App link -> Next (Scale)");
  cal_reminder_pending = true;   // the scale step, or the summary without one
}

void showAppLinkScreen() {
  logSD("SHOW: AppLinkScreen");
  hideAllOverlays();
  releaseScreen(&scr_app_link);
  forgetLabels();
  scr_app_link = buildOverlayScreen();
  AppStoreInfo info;
  appStoreInfo(&info);
  s_synced_at_open = info.synced_at;

  if (setup_active) {
    setupHeader(scr_app_link, T(STR_APP_LINK_TITLE), SETUP_STEP_APP, onSetupBack);
    buildBody(scr_app_link);
    s_bar = setupActionBar(scr_app_link, T(STR_SETUP_LATER), onSetupOn,
                           T(STR_BTN_NEXT), onSetupOn);
  } else {
    buildSubHeader(scr_app_link, T(STR_APP_LINK_TITLE),
      [](lv_event_t *e){ logSD("BTN: App link -> Back (Connection)");
                         showConnectionScreen(); });
    buildBody(scr_app_link);
    addPasswordRow(scr_app_link);
  }
  // The server may only now come up (WiFi just joined): settle it at once,
  // so the address on screen answers the moment it appears.
  webServerSyncState();
  appLinkScreenTick();
  lv_obj_clear_flag(scr_app_link, LV_OBJ_FLAG_HIDDEN);
}
