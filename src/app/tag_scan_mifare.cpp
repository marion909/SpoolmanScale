// A 4-byte UID: a MIFARE Classic tag. The App Edition reads no MIFARE
// contents (Bambu, Creality, Snapmaker): the UID alone finds the spool the
// app linked it to, the same way an NTAG without a record does.
#include <Arduino.h>
#include <lvgl.h>
#include <cstring>

#include "app/app_loop.h"
#include "app/app_loop_shared.h"
#include "app/app_state.h"
#include "app/tag_scan_internal.h"
#include "hardware/display_power.h"
#include "hardware/sd_logger.h"
#include "services/location_state.h"
#include "ui/main_screen_helpers.h"
#include "ui/second_tag_popup.h"
#include "ui/spool_flow.h"
#include "ui/spoolman_lookup.h"
#include "ui/theme.h"
#include "lang.h"

using namespace apploop;
using namespace tagscan;

void tagscan::tagScanMifare(uint8_t *uid, uint8_t uidLen) {
  (void)uidLen;
  last_tag_seen_ms = millis();
  const bool newly_placed = !tag_present;
  tag_present = true;
  nfc_absent_count = 0;
  if (newly_placed && !weightSaysSpoolStayed()) resetActivityTimer();
  if (newly_placed && loc_left_pad) g_loc_popup_shown_for_id = -1;
  if (newly_placed && loc_left_pad) beeped_uid[0] = '\0';   // back after it left
  if (newly_placed) loc_left_pad = false;

  char uid_str[24];
  snprintf(uid_str, sizeof(uid_str), "%02X:%02X:%02X:%02X",
    uid[0], uid[1], uid[2], uid[3]);

  const bool uid_changed = new_placement || (strcmp(uid_str, ntag_handled_uid) != 0);
  new_placement = false;
  beepOnNewTag(uid_str);
  TagSeen::note(uid_str, "MIFARE", TV_OTHER);

  lv_label_set_text(lbl_nfc_dot, LV_SYMBOL_BULLET);
  lv_obj_set_style_text_color(lbl_nfc_dot, lv_color_hex(UI_COL_GOOD), 0);

  if (!uid_changed) {
    paintTagStatus();
    return;
  }
  logSDf("NFC: MIFARE UID=%s", uid_str);
  resetActivityTimer();   // a different tag is always news
  snprintf(ntag_handled_uid, sizeof(ntag_handled_uid), "%s", uid_str);
  memset(&g_tag, 0, sizeof(g_tag));
  memcpy(g_tag.uid, uid, 4);
  snprintf(g_tag.uid_str, sizeof(g_tag.uid_str), "%s", uid_str);
  spoolman_queried_uid[0] = '\0';
  lv_label_set_text(lbl_uid, uid_str);
  lv_label_set_text(lbl_tray_uuid, "-");
  lv_label_set_text(lbl_material, "-");
  lv_label_set_text(lbl_filament_name, "-");
  lv_label_set_text(lbl_vendor, "-");
  lv_label_set_text(lbl_detail, "-");
  lv_label_set_text(lbl_last_used, "-");
  lv_label_set_text(lbl_spoolman_dried_val, "-");
  if (lbl_dried_sym) lv_obj_add_flag(lbl_dried_sym, LV_OBJ_FLAG_HIDDEN);
  mainSwatchPaint(SpoolColor{}, nullptr);
  lv_timer_handler();

  if (wifi_ok && !isSpoolFlowIdInputOpen() && !isSecondTagPopupOpen()) {
    querySpoolman(uid_str, LOOKUP_FROM_UID);
    snprintf(spoolman_queried_uid, sizeof(spoolman_queried_uid), "%s", uid_str);
    if (!lookupPending()) lookupFollowUp(LOOKUP_FROM_UID, uid_str);
  } else {
    lv_label_set_text(lbl_status, T(STR_TAG_FOUND));
    lv_obj_set_style_text_color(lbl_status, lv_color_hex(UI_COL_GOOD), 0);
  }
}
