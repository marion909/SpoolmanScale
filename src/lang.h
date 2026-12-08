// ============================================================
//  SpoolmanScale – Localization (i18n)
//  lang.h - String IDs, enum, T() macro
//  Languages: DE (0) | EN (1) | FR (2)
// ============================================================
#pragma once
#include <stdint.h>
#include <stdio.h>
#include <stddef.h>

// LANG_COUNT is the sentinel loadPrefs() clamps against: the NVS byte is not
// trustworthy, and an out-of-range value would index a column that is not there.
// The same three languages as the Anycubic NFC app. Czech took French's
// place in the App Edition, at the same stored value.
enum Lang { LANG_DE = 0, LANG_EN = 1, LANG_CS = 2, LANG_COUNT };
extern Lang g_lang;

// Date format, the NVS byte "date_fmt". Unknown values read as DD.MM.YYYY.
enum DateFormat : uint8_t { DATE_FMT_DMY = 0, DATE_FMT_ISO = 1, DATE_FMT_US = 2 };
extern uint8_t g_date_fmt;

enum StringID {
  // Navigation
  STR_CANCEL,
  STR_BACK,
  STR_ENTER_NEW_ID,

  // Mainscreen Labels
  STR_LBL_SPOOLMAN,
  STR_LBL_LAST_USED,
  STR_LBL_LAST_DRIED,
  STR_LBL_TEMP,
  STR_LBL_VENDOR,

  // Mainscreen Status
  STR_WAIT_SCAN,
  STR_TAG_FOUND,
  STR_NO_WIFI,
  STR_WAIT,
  STR_WAIT_SCAN_SM,
  STR_UNKNOWN,
  STR_NOT_READABLE,
  STR_TODAY,
  STR_YESTERDAY,
  STR_DAYS_AGO,
  STR_ERR_SAVE,
  STR_NOT_IN_SPOOLMAN,
  STR_ARCHIVED,
  STR_READING_TAG,
  // The long phase after the tag is read: the fast lookups missed and the
  // whole inventory is being pulled. Without a line of its own the display
  // sits on "reading tag" for seconds and looks like a failed read.
  STR_SEARCHING_INVENTORY,
  STR_SEARCHING_INVENTORY_KB,

  // Mainscreen Buttons
  STR_BTN_WEIGHT,
  STR_BTN_DRIED,
  STR_BTN_LINK,

  // Welcome Screen

  // WiFi Setup
  STR_WIFI_TITLE,
  STR_WIFI_SCAN,
  STR_WIFI_NO_NET,
  STR_WIFI_PASS_HINT,
  STR_WIFI_PASS_PLACEHOLDER,
  STR_WIFI_CONNECTING,

  // Spoolman IP

  // Settings
  STR_SETTINGS_TITLE,
  STR_TILE_CONNECTION,
  STR_TILE_CONN_SUB,
  STR_TILE_SCALE,
  STR_TILE_SCALE_SUB,
  STR_TILE_DISPLAY,
  STR_TILE_DISPLAY_SUB,
  STR_TILE_SYSTEM,
  STR_TILE_SYSTEM_SUB,

  // Connection
  STR_BTN_WIFI_SETTINGS,
  STR_BTN_WIFI_NONE,
  STR_BTN_WIFI_STATUS,
  STR_BTN_WIFI_STATUS_SUB,

  // Scale
  STR_SCALE_TITLE,
  STR_BTN_CALIBRATE,
  STR_BTN_BAGWEIGHT,

  // Calibration
  STR_CAL_TITLE,
  STR_CAL_ZERO_ERR,
  STR_BTN_CALCULATE,

  // Bag weight
  STR_BAG_DESC,
  STR_BAG_INVALID,

  // Display
  STR_DISPLAY_TITLE,
  STR_BRIGHT_LABEL,
  STR_DIM_LABEL,
  STR_SLEEP_LABEL,

  // System
  STR_SYSTEM_TITLE,
  STR_BTN_LANG_SUB,
  STR_BTN_FW_UPDATE,
  STR_BTN_FW_SUB,
  STR_BTN_INFO,
  STR_BTN_INFO_SUB,

  // Language screen
  STR_LANG_TITLE,
  STR_LANG_HINT,
  STR_DATE_FMT_LABEL,

  // OTA

  // QR Popups
  STR_QR_KOFI_DESC,
  STR_QR_GITHUB_DESC,
  STR_QR_DISCORD_DESC,
  STR_QR_MAKER_DESC,

  // Weight popup
  STR_BTN_CONFIRMED,

  // Spool weight sub-popup
  // Link Flow
  STR_LINK_BAMBU_TITLE,
  STR_LINK_NTAG_TITLE,
  STR_BTN_ENTER_ID,
  STR_BTN_FROM_LIST,
  STR_LINK_CHECKING,
  STR_LINK_ID_NOT_FOUND,
  STR_LINK_HTTP_ERR,
  STR_LINK_JSON_ERR,
  STR_LINK_NO_WIFI,
  STR_WARN_A_TITLE,
  STR_BTN_OVERWRITE,
  STR_VENDOR_TITLE,
  STR_MAT_TITLE,
  STR_NO_VENDORS,
  STR_NO_MATERIALS,
  STR_NO_SPOOLS,
  STR_CONFIRM_LINK,
  STR_LINK_OK,

  // Tare
  STR_TARE_NOT_READY,

  STR_API_ERROR,

  // Reboot popup
  STR_REBOOT_TITLE,
  STR_REBOOT_MSG,
  STR_REBOOT_BTN,

  // WiFi quality
  STR_WIFI_QUAL_EXCELLENT,
  STR_WIFI_QUAL_GOOD,
  STR_WIFI_QUAL_MEDIUM,
  STR_WIFI_QUAL_WEAK,
  STR_WIFI_STATUS_CONNECTED,
  STR_WIFI_STATUS_DISCONNECTED,

  // Numpad buttons
  STR_BTN_SAVE,

  // Spool list title
  STR_SPOOLS_ALL,

  // Settings calibration sub
  STR_CAL_FACTOR_SHORT,

  // Archive confirm
  STR_ARCHIVE_CONFIRM,

  // Weight popup archive button
  // Bag weight current label
  STR_BAG_CURRENT,

  // Warn popup A fields
  STR_WARN_A_SPOOL_INFO,
  STR_WARN_A_SPOOL_SHORT,

  // Link entry context
  STR_LINK_CTX_NOT_IN_SM,

  // Weight popup buttons (with snprintf)
  // First boot welcome screen
  STR_FIRSTBOOT_TITLE,

  // Extra fields screen

  // Calibration reminder screen (end of first setup)
  STR_CAL_REMINDER_TITLE,
  STR_CAL_REMINDER_NOW,

  // Calibration TARE hint

  // Extra fields test button

  // Spoolman IP validation

  // More info filament screen
  STR_BTN_MORE_INFO,

  // GitHub OTA check screen
  STR_GH_OTA_TITLE,
  STR_GH_OTA_CHECK_BTN,
  STR_GH_OTA_CHECKING,
  STR_GH_OTA_NO_WIFI,
  STR_GH_OTA_UP_TO_DATE,
  STR_GH_OTA_UPDATE_AVAIL,
  STR_GH_OTA_UPDATE_BTN,
  STR_GH_OTA_FLASHING,
  STR_GH_OTA_FLASH_OK,
  STR_GH_OTA_FLASH_FAIL,
  STR_GH_OTA_INSTALLED,
  STR_GH_OTA_PRERELEASE,
  STR_GH_OTA_AUTOCHECK,
  STR_GH_OTA_OLDER,
  STR_GH_OTA_DOWNGRADE_BTN,
  STR_GH_OTA_DOWNGRADE_ASK,

  // Last Used Mode screen
  STR_BTN_LASTUSED_MODE,
  STR_BTN_LASTUSED_MODE_SUB,
  STR_LASTUSED_TITLE,
  STR_LASTUSED_OPT_OSM,
  STR_LASTUSED_OPT_WEIGHED,
  STR_LASTUSED_DESC_OSM,
  STR_LASTUSED_DESC_WEIGHED,
  STR_BB_CAP_TITLE,
  STR_BB_CAP_BODY,
  STR_BB_CAP_RAISE,
  STR_BB_CAP_KEEP,

  // AMS view
  STR_AMSV_BTN,

  // Factory Reset
  STR_BTN_FACTORY_RESET,
  STR_BTN_FACTORY_RESET_SUB,
  STR_FACTORY_RESET_TITLE,
  STR_FACTORY_RESET_MSG,
  STR_FACTORY_RESET_CONFIRM,

  // Copy spool flow
  STR_BTN_COPY_SPOOL,
  STR_COPY_TITLE,
  STR_COPY_ID_BTN,
  STR_COPY_ACTIVE_BTN,
  STR_COPY_ARCHIVED_BTN,
  STR_COPY_CONFIRM_TITLE,
  STR_COPY_OK,
  STR_COPY_FAIL,
  STR_COPY_NO_SPOOLS,

  // First boot skip button

  // Unlink spool
  STR_UNLINK_BTN,
  STR_UNLINK_TITLE,
  STR_UNLINK_MSG,
  STR_UNLINK_CONFIRM,

  // Scale boot status
  STR_WIFI_CONNECTING_BOOT,
  STR_BOOTING,

  // Reboot button in system screen
  STR_BTN_REBOOT,
  STR_BTN_REBOOT_SUB,

  // Whole gram toggle
  STR_WHOLE_GRAM,

  // List limit info items
  STR_LIST_MORE_SPOOLS,
  STR_LIST_MORE_VENDORS,
  STR_LIST_MORE_MATS,

  // Auto-Weight
  STR_AUTO_WEIGHT_INFO,
  // Location
  STR_BTN_LOCATION,
  STR_LOCATION_TITLE,
  STR_LOCATION_NONE,
  STR_LOCATION_LOADING,
  STR_LOCATION_NO_WIFI,
  STR_LOCATION_NO_LOCATIONS,
  STR_LOCATION_HINT_EMPTY,
  STR_LOCATION_LIMIT_HIT,

  // No spools hint (link flow)

  // Auto location popup toggle
  STR_BTN_AUTO_LOC_POPUP,

  // Drying reminder

  // Drying Reminder Screen

  // Backend selection (Spoolman / FilaMan)

  // Web interface, shared by the firmware upload and the credential entry
  STR_BTN_NEXT,
  STR_ON,
  STR_OFF,
  STR_NOT_AFFILIATED,
  STR_LINK_NO_TAG,

  // Main screen weight box and More-info detail grid. These were inline
  // g_lang ternaries until they moved into the table.
  STR_LBL_SCALE_SPOOL_CAP,
  STR_LBL_TOTAL_CAP,
  STR_LBL_WO_BAG_CAP,
  STR_LBL_HEX_COLOR,
  STR_LBL_PRODUCTION_DATE,
  STR_LBL_ARTICLE_NO_SHORT,
  STR_LBL_SPOOL_WEIGHT_EMPTY,

  // Status bar address selector on the WiFi status screen. The third state
  // labels itself with backendName() and needs no entry of its own.
  STR_BTN_IP_STATUSBAR,
  STR_IP_BAR_DEVICE,

  // Remote link, triggered from the FilaMan web UI
  STR_REMOTE_LINK_CONFIRM,

  // Tag versus spool comparison, shown in the remote link popup on a mismatch
  STR_REMOTE_LINK_COL_TAG,
  STR_REMOTE_LINK_COL_SPOOL,
  STR_REMOTE_LINK_ROW_MATERIAL,
  STR_REMOTE_LINK_ROW_COLOR,

  // FilaMan options sub screen
  // Snapmaker U1 / SpoolLink: writing to Spoolman's card_uids list
  STR_CU_NOT_WRITTEN,
  STR_TAG_ON_OTHER_SPOOL,
  STR_WARN_A_ADD_TITLE,
  STR_WARN_A_ADD_INFO,
  STR_WARN_A_ADD_SHORT,
  STR_BTN_ADD_UID,
  STR_UNLINK_MULTI_MSG,
  STR_BTN_UNLINK_ONE,
  STR_BTN_UNLINK_ALL,

  STR_TARE_FROM_FILAMENT,
  STR_TARE_FROM_BRAND,
  STR_SPOOL_WEIGHT_BAG_HINT,
  STR_SCREENOFF_LABEL,
  STR_SCREENOFF_NEVER,
  // Auto AMS assignment (FilaMan)

  // Creating a spool from the tag itself, when no template fits
  STR_NEWTAG_BTN,
  STR_NEWTAG_TITLE,
  STR_NEWTAG_LABEL_W,
  STR_NEWTAG_OK,

  // Which Spoolman extra field holds the tag UID. Every project in the
  // ecosystem picked a different one, so the scale lets the user say.
  STR_TF_NATIVE,
  STR_TF_NATIVE_SUB,
  STR_TF_NATIVE_INFO,
  STR_TF_TAG,
  STR_TF_TAG_SUB,
  STR_TF_TAG_INFO,
  STR_TF_NFCID,
  STR_TF_NFCID_SUB,
  STR_TF_NFCID_INFO,
  STR_TF_CARDUIDS,
  STR_TF_CARDUIDS_SUB,
  STR_TF_CARDUIDS_INFO,
  // The extra fields menu the choice lives in
  // Shown while a list flow is loading the inventory, which blocks for
  // seconds on a large one.
  STR_LOADING_SPOOLS,
  STR_LOADING_FILTER,

  // Web interface. Prefixed STR_W_ so the block stays together and a web
  // string is recognisable at the call site.
  STR_W_OFF_BODY,
  STR_W_TAG_UNKNOWN,
  STR_W_TAG_SKU,
  STR_W_TAG_NOZZLE,
  STR_W_TAG_BED,
  STR_W_TAG_WEIGHT,
  STR_W_TAG_DIA,
  STR_W_TAG_LENGTH,
  STR_OTA_KEEP_POWER,
  STR_TZ_TITLE,
  STR_TZ_HINT,

  // FilaMan fields: what the scale writes, and what it leaves to the Bambu
  // Lab plugin
  STR_TAG_FOUND_DUP,

  // Device name: the whole name rather than a label with ".local" nailed on,
  // and what the network makes of it

  // Spool status (FilaMan). Six fixed ids on the server, no CRUD endpoint,
  // so the labels are static here. Id 6 reuses STR_ARCHIVED.
  STR_STATUS_UNKNOWN,

  // Writing a tag. The remote trigger offers the write next to the link, the
  // device asks after a link of its own, and the results come back as ids
  // because tag_write.cpp cannot include lang.h - T() collides with
  // ArduinoJson's template parameter.
  STR_TW_ASK_TITLE,
  STR_TW_ASK_HINT,
  STR_TW_BTN_WRITE,
  STR_TW_BTN_SKIP,
  STR_TW_OK,
  STR_TW_ERR_NO_TAG,
  STR_TW_ERR_NOT_NTAG,
  STR_TW_ERR_BACKEND,
  STR_TW_ERR_SPACE,
  STR_TW_ERR_WRITE,
  // Results of a write or an erase, shown as their own modal: the status line
  // is repainted by the NFC poll later in the same loop pass, so anything put
  // there is gone before it can be read.
  STR_TW_FAILED,
  STR_TW_OK_INFO,
  STR_TW_ERASE_ASK_TITLE,
  STR_TW_ERASE_ASK_HINT,
  STR_TW_BTN_ERASE,
  STR_TW_BTN_KEEP,
  STR_TW_ERASED,
  STR_TW_ERASED_INFO,
  STR_TW_ERASE_FAILED,
  STR_BTN_OK,

  // A device screen that points at a web page opens the switch that page
  // needs and says so. The web footer names the same menu on every page, so
  // the line on the device stays short enough for one row at font 12 - and
  // it spells the path with ">" rather than the entity the web strings use.

  // Replaces the archive button on a spool that is already archived. Carries
  // the weight in its subtitle, so the button says what it will write.
  // The backend options, mirrored in the browser from the one registry.
  // Appended rather than grouped with the other web strings: the array in
  // lang.cpp is positional, so inserting in the middle moves every entry
  // after it - and this table gets appended to from two branches at once.

  // Waking on load. Documented in user_options.h from the day it was written
  // and never switchable - loadPrefs() read it, display_power.cpp acted on it,
  // and nothing ever wrote it.

  // The scale saying what it actually knows. A calibration taken while the ADC
  // was off the bus stores a factor built from -1 samples, and until now the
  // only way back was erasing NVS.
  STR_CAL_RESET_CONFIRM,
  STR_CAL_RANGE_ERR,
  STR_CAL_IMPLAUSIBLE,

  // Writing a tag after a link. Backend independent: what goes on a tag is an
  // agreement between the tag and whoever reads it, and no backend sees it.
  STR_TW_OPT_ASK,
  STR_TW_OPT_ASK_INFO,
  STR_TW_OPT_FMT,
  // Same in both languages: it labels a 68px button and "Kalibrierung
  // zuruecksetzen" does not fit on one.
  // Shown at the top of the link list when nothing matched the tag's material
  // and the filter was dropped to keep the list from being empty.
  STR_LIST_MAT_IGNORED,
  // The tag disagrees with the spool it is bound to. The hint carries one %s,
  // which is both sides of the comparison already laid out over two lines.
  STR_TW_OPT_MISM,
  STR_TW_OPT_MISM_SUB,
  STR_TW_OPT_MISM_INFO,
  STR_TW_MISM_TITLE,
  STR_TW_MISM_HINT,
  STR_TW_BTN_REWRITE,
  STR_TW_MISM_TAG,
  STR_TW_MISM_SERVER,
  // The tag page says in German what tag_write.cpp reports in English. That
  // file cannot reach lang.h - T() collides with ArduinoJson's template
  // parameter - so it hands out the parts and page_tags.cpp assembles them.
  STR_W_TAG_KIND_BYTES,
  // What the unlink is about to clear, listed by name.
  STR_UNLINK_SOURCES,
  // Writing after a link: off, ask, or straight away.
  STR_TW_MODE_OFF,
  STR_TW_MODE_ASK,
  STR_TW_MODE_ALWAYS,

  // Hardware self diagnosis. One banner string, one title and one body per
  // finding - the banner has to fit a 480 px strip, the body explains the
  // cause and names the wire to look at.
  STR_DIAG_TAP,
  STR_DIAG_BTN_LATER,
  STR_DIAG_BTN_RECHECK,
  STR_DIAG_BUS_EMPTY_BANNER,
  STR_DIAG_BUS_EMPTY_TITLE,
  STR_DIAG_BUS_EMPTY_TEXT,
  STR_DIAG_NAU_MISSING_BANNER,
  STR_DIAG_NAU_MISSING_TITLE,
  STR_DIAG_NAU_MISSING_TEXT,
  STR_DIAG_PN532_MISSING_BANNER,
  STR_DIAG_PN532_MISSING_TITLE,
  STR_DIAG_PN532_MISSING_TEXT,
  STR_DIAG_PN532_MUTE_BANNER,
  STR_DIAG_PN532_MUTE_TITLE,
  STR_DIAG_PN532_MUTE_TEXT,
  STR_DIAG_UNCAL_BANNER,
  STR_DIAG_UNCAL_TITLE,
  STR_DIAG_UNCAL_TEXT,
  STR_DIAG_INVERTED_BANNER,
  STR_DIAG_INVERTED_TITLE,
  STR_DIAG_INVERTED_TEXT,
  STR_DIAG_NOISY_BANNER,
  STR_DIAG_NOISY_TITLE,
  STR_DIAG_NOISY_TEXT,
  // The full instruction behind the "?" on the calibration screen. The screen
  // itself has room for one line and a numpad, not for four steps.
  STR_CAL_HELP_TITLE,
  STR_CAL_HELP_TEXT,
  // The same finding on the status page in the browser.

  // ---- PN532 reset line, the optional hardware modification ----
  STR_NFCRST_HINT_TITLE,
  STR_NFCRST_HINT_TEXT,
  STR_NFCRST_LATER,
  STR_NFCRST_NEVER,
  STR_NFCRST_ROW,
  STR_NFCRST_ROW_SUB,
  STR_NFCRST_ROW_DONE,
  STR_NFCRST_OK_TITLE,
  STR_NFCRST_OK_TEXT,
  STR_NFCRST_FAIL_TITLE,
  STR_NFCRST_FAIL_TEXT,

  // Copying the chip's hardware uid into extra.rfid_tag, for Happy Hare

  // A link that had to go somewhere else than the selected source
  STR_TF_NOREL_TITLE,
  STR_TF_NOREL_TEXT,

  // Asking for the tag on the other flange right after a link
  STR_TAG2_ASK,
  STR_TAG2_ASK_SUB,
  STR_TAG2_ASK_INFO,
  STR_TAG2_TITLE,
  STR_TAG2_PROMPT,
  STR_TAG2_CLOSES_IN,
  STR_TAG2_BTN_DONE,
  STR_TAG2_LINKED,

  // A device built without a load cell: the switch, what the home screen says
  // in its place, and how the other two interfaces name the state.
  STR_NO_SCALE,
  STR_SCALE_FITTED,
  STR_SCALE_FITTED_INFO,
  STR_TILE_SCALE_SUB_OFF,

  // The web interface's lock: a numeric password for the two writing gates,
  // typed on the device, asked for by the browser. And the two refusals a
  // browser can run into on the way in.
  STR_WEB_PASS,
  STR_W_AUTH_NEEDED,
  STR_W_BAD_HOST,
  STR_W_BAD_ORIGIN,

  // The address test's result line. "%d spools" used to be English on both
  // sides.

  // The second tag's outcome, said in a modal because the status line is
  // repainted by the NFC poll a moment later - and the offer to move a tag
  // that another spool holds.
  STR_TAG2_LINKED_INFO,
  STR_TAG2_FAILED,
  STR_TAGMOVE_HINT,
  STR_TAGMOVE_BTN,
  STR_TAGMOVE_FAILED,
  STR_TAGMOVE_FROM,
  STR_TAGMOVE_TO,

  // Format strings that were literals in the screens: minutes on the display
  // screen, days in the drying table, the fresh weight in the spool lists.
  STR_MINUTES_FMT,
  STR_NEW_SPOOL_WEIGHT_FMT,
  STR_LBL_DIFF_CAP,           // zone 4, the scale-minus-backend difference

  // Web: the styled file input on the firmware page, and the access card's
  // name for the maintenance gate.

  // The AMS question's third answer, and the AMS view in window mode.
  STR_BTN_WIFI_CHANGE,
  STR_BTN_WIFI_PORTAL,        // WiFi setup by phone: button, screen, page
  STR_PORTAL_TITLE,
  STR_PORTAL_STEP_JOIN,
  STR_PORTAL_STEP_OPEN,
  STR_PORTAL_NET_FMT,
  STR_PORTAL_PASS_FMT,
  STR_PORTAL_OPENS_ITSELF,
  STR_PORTAL_ANDROID_HINT,
  STR_PORTAL_WAITING,
  STR_PORTAL_RECEIVED,
  STR_PORTAL_START_FAILED,
  STR_PORTAL_PAGE_INTRO,
  STR_PORTAL_PAGE_NETWORK,
  STR_PORTAL_PAGE_CHOOSE,
  STR_PORTAL_PAGE_OTHER,
  STR_PORTAL_PAGE_PASS,
  STR_PORTAL_PAGE_SUBMIT,
  STR_PORTAL_PAGE_DONE,
  STR_PORTAL_PAGE_ERR_SSID,
  STR_PORTAL_PAGE_ERR_PASS,

  // The AMS view's info mode, and the detail card behind a bay.
  STR_AMSD_WRITE_FAIL,
  // The main screen and More Info spelled this caption out as the literal
  // "Material", which reads the same in German and English and so never needed
  // the table. It is not a French word, so in French it stood out as the one
  // untranslated label on the busiest screen. Appended here rather than filed
  // with the other main screen labels: the table is positional.
  STR_LBL_MATERIAL,
  // The same story for these: each was a literal because German and English
  // happen to agree on it, and French does not. The number pads still compare
  // their keys against "DEL"; only the label on the key comes from here.
  STR_WIFI_ROW_STATUS,        // WiFi info row
  STR_WIFI_ROW_GATEWAY,       // WiFi info and WiFi connected rows
  STR_IP_BAR_NAME,            // IP bar mode that shows the device name
  STR_BACKEND_UUID,           // "%s UUID": More Info caption
  STR_LANG_SCREEN_TITLE,      // language screen title
  STR_PART_HINT_TITLE,        // device popup: the old partition table
  STR_PART_HINT_TEXT,
  STR_LINK_NO_CONNECTION,     // status line: the link request never got an answer
  STR_UNLINK_NO_CONNECTION,   // status line: the unlink never reached the server
  STR_NO_CONNECTION,          // weight line and id entry: the server did not answer
  STR_NO_CONNECTION_TO,       // status line, with the backend's name in it
  STR_SERVER_DOWN_TITLE,      // popup after an action found no server
  STR_SERVER_DOWN_TEXT,


  // The link flow's spool list, when it was handed out by the list cache
  STR_LIST_SPOOL_CHANGED,     // on top of a list rebuilt because a tapped spool had changed
  STR_LIST_AS_OF,             // under such a list: the clock time it was loaded, %02d:%02d
  STR_LIST_RELOAD,            // and the button beside it
  STR_TW_BUSY_WRITE,          // the card that stands while a tag is being written
  STR_TW_BUSY_ERASE,          // the same while it is being erased
  STR_TW_BUSY_HINT,           // below either: the spool has to stay where it is

  // Tag page in the browser: a MIFARE tag, and the spool the scale shows
  STR_W_TAG_NOREC,            // a MIFARE tag that is neither Bambu's nor Snapmaker's
  STR_W_TAG_TRAY,             // row caption, Bambu's tray UUID

  // Tag view on the device, from the NFC chip in the header
  STR_TV_TITLE,               // header of the card
  STR_TV_UID,                 // caption
  STR_TV_CHIP,                // caption over NTAG215, 496 bytes
  STR_TV_FMT_BLANK,           // the format cell of a blank NTAG
  STR_TV_FMT_UNKNOWN,         // of an NTAG holding something unreadable
  STR_TV_FMT_NONE,            // of a MIFARE tag that is neither Bambu's nor Snapmaker's
  STR_TV_BLANK_NOTE,          // in place of the fields, blank NTAG
  STR_TV_PLACE,               // the whole card, no tag on the reader
  STR_TV_READER_DOWN,         // the whole card, reader not answering
  STR_TV_WRITE,               // button, %d = spool id
  STR_TV_NOSPOOL,             // the same button, disabled: no spool to write
  STR_TV_ERASE_TITLE,         // the question behind the erase button
  STR_TV_ERASE_HINT,          // and its consequence

  // Tag page in the browser: linking the tag on the reader without writing it
  STR_COPY_CARD_TEMPLATE,     // copy confirmation: %s vendor, %d template spool id
  STR_COPY_CARD_WEIGHT,       // copy confirmation: %.0f net on the scale, %.0f empty spool
  STR_COPY_CARD_CREATE,       // copy confirmation: the confirming button

  // Bluetooth: the Connection tile, the screen behind it, the device scan
  STR_BT_CLOSE,               // the card's way out

  // The label printer: its screen, its rows, what a print came back with

  // The printer page in the browser
  // The captions on a printed label, short: the lines are 16 px on a 40 mm roll
  STR_LBL_L_COLOR,

  // The print card, while the raster is drawn
  // Result card titles
  // Below the device list while it hides the nameless ones

  // The info screen's fifth code, the manual
  STR_QR_DOCS_TITLE,
  STR_QR_DOCS_DESC,

  // Tag page: Simon's cards, translated
  STR_W_TAG_SPOOLID,
  // Tag page: status while writing
  // Tag page: the second tag, driving the scale's own flow
  STR_W_T2_DONE_BTN,
  // Tag page: the scale's write question, answered here
  // Tag page: a write the scale did not take
  // Label: the date line, and the test label
  // Extra fields screen: the verdict at the top
  // The old partition table: an update that no longer fits
  STR_PART_HINT_BLOCKED,
  STR_PART_HINT_LATER,
  STR_PART_HINT_QR,
  STR_GH_OTA_TOO_BIG,
  // Firmware page: the upload with its own progress
  STR_INIT_W_FAIL_TEXT,
  // Empty spool weight, weighed or typed in (issue #40)
  STR_TARE_ENTER_TITLE,
  STR_TARE_ENTER_REST,
  STR_TARE_ENTER_RANGE,
  STR_TARE_ENTER_OVER,
  // What else a Bambu tag says, on the tag card and the tags page
  STR_W_TAG_DRY,
  STR_W_TAG_CODE,
  STR_W_TAG_COLOR2,
  // The Bambu catalog's card on the tags page
  // https to the backend
  // The address screen on the device
  // The printer page's print position card, and the calibration page
  // The print position screen on the device
  // Thermal labels and the dryer
  // A Bambu tag that does not describe the spool it is linked to
  STR_LINK_MISMATCH_TITLE,
  STR_BTN_LINK_ANYWAY,
  STR_TAG_MISMATCH_STATUS,
  STR_TAG_VIEW_SPOOL,
  STR_TAG_ON_FILAMENT,
  STR_THEME_RESET_OWN,
  STR_THEME_RESET_OWN_SUB,
  STR_TAGNEW_SEARCHING,
  STR_TAGNEW_FOUND,
  STR_TAGNEW_FROM_DB,
  STR_TAGNEW_FROM_TAG,
  STR_TAGNEW_BAMBUDDY,
  STR_TAGNEW_NEEDS_CATALOG,
  STR_TAGNEW_FAILED,
  STR_TAGNEW_CREATING,
  STR_TAGNEW_CREATE_FAIL,
  STR_TAGNEW_FILAMENT_ONLY,
  STR_TAGNEW_OK_BOTH,
  STR_TAGNEW_SPOOL_UNSURE,
  STR_TAGNEW_PRICE_BTN,
  STR_PRICE_PAD_TITLE,
  STR_PRICE_PAD_INFO,
  STR_TAGNEW_PRICE_LOST,
  STR_TAGDB_TITLE,
  STR_TAGDB_TAG,
  STR_TAGDB_DB,
  STR_TAGDB_COLOR,
  STR_TAGDB_NOZZLE_MIN,
  STR_TAGDB_NOZZLE_MAX,
  STR_TAGDB_WEIGHT,
  STR_TAGDB_KEEP,
  STR_TAGDB_TAKE,
  STR_TAGNEW_TAG_PLUS_DB,

  // Auto-tare while the pad is empty
  STR_BTN_AUTO_TARE,
  STR_BTN_AUTO_TARE_INFO,

  // The mark on the TARE button while auto-tare is on
  STR_TARE_AUTO_MARK,

  // The bag weight at 0: the menu row says so, and the weight popup has one
  // button instead of two
  STR_BAG_OFF_SUB,
  STR_LBL_SPOOL_TARE_CAP,
  STR_BAG_HELP_TEXT,
  STR_DATE_FMT_DMY,
  STR_DATE_FMT_ISO,
  STR_DATE_FMT_US,
  // Releasing the tags after a spool is archived
  STR_FREE_TAG_ASK,
  STR_FREE_TAG_ERASE_LINE,
  STR_BTN_FREE_TAG,
  // Label editor: more arrangements, upright labels, a line budget
  // Label editor: more fields, an own line
  // Label editor: the filament's label
  // The print sheet on the scale
  // A fact on a printed label, caption and value on one line
  // Label editor: the drying, and the switches that print nothing
  // Printer page: how a model prints, and the recommended printers
  STR_W_P_SHOP_TITLE,
  STR_W_P_SHOP_HINT,
  // Bluetooth screen: the way to the recommended printers
  // Printer page: the box worded for the printer at hand
  // Tag erase refused: another tag than the one asked about lies on the reader
  STR_TW_ERR_OTHER_TAG,
  // Printer screen: the model and label stock grids
  // Spoolman: the companion field beside the native tags
  // Printer page: only BLE printers, and the way to what a printer needs
  // Printer page: the Bluetooth bar, the device tile and the model cards

  // The card for a spool the inventory does not know
  STR_UNK_ASK,           // the settings row
  STR_UNK_ASK_SUB,       // its subtitle
  STR_UNK_ASK_INFO,      // its help text
  STR_UNK_SUGGEST_ONE,   // caption over the one matching spool
  STR_UNK_SUGGEST_MANY,  // caption over the chips, %d spools
  STR_UNK_SUGGEST_NEW,   // caption over the create note
  STR_UNK_STORED_HIT,    // the grams on file (%s, as the list row), equal to the scale
  STR_UNK_STORED,        // the grams on file (%s, as the list row)
  STR_UNK_NONE_LINE,     // the create note, first line
  STR_UNK_NONE_SUB,      // the create note, second line
  STR_UNK_MORE,          // the last chip, %d further spools
  STR_UNK_BTN_ALL,       // button: the whole link list
  STR_UNK_BTN_OTHER,     // button: the tiles with every way
  STR_UNK_BTN_WEIGH,     // button: close and only weigh
  STR_UNK_TILE_COPY,     // tile: the copy entry
  STR_UNK_NET,           // what lies on the pad, without the empty spool
  STR_UNK_GROSS,         // what lies on the pad, all of it
  STR_UNK_UID,           // an NTAG without data, by its chip
  STR_UNK_NO_COLOR,      // the swatch of a tag that names no colour

  // What a spool created off the pad starts with (ui_common.cpp spoolStartText)
  STR_TAGNEW_W_OF,        // what is left of the label: used, or full on a default core
  STR_TAGNEW_W_FULL,      // a full spool filing its measured weight
  STR_TAGNEW_W_NOT,       // nothing on the pad: filed as full
  STR_TAGNEW_W_NO_TARE,   // on the pad, but no empty spool weight to subtract
  STR_TAGNEW_W_OVER,      // more than a full spool can weigh: filed as full
  STR_TAGNEW_W_OVER_TARE, // the same, with an inherited empty spool to check
  STR_COPY_CARD_TARE,     // copy card line 3: the weight line and the template's empty spool

  // Printing on the PC through FilaMan (ui/pc_print_popup.cpp)

  // Spool by ID (ui/spool_id_pad.cpp, app/id_spool.cpp)
  STR_BTN_SPOOL_BY_ID,        // the main screen's left slot while empty, and the pad's title
  STR_IDPAD_INFO,             // beside the keys: where the id is, and that nothing saves on its own
  STR_IDPAD_SEARCH,           // the pad's action button before a spool was found
  STR_IDPAD_SEARCHING,        // in the answer column while the server is asked
  STR_IDPAD_THIS_SPOOL,       // the action button once the spool is shown
  STR_IDPAD_NOT_FOUND,        // %d: the id that was typed
  STR_IDPAD_NOT_FOUND_HINT,   // under it
  STR_ID_SPOOL_STATUS,        // the status line while a spool is shown by its id
  // Creality CFS tags
  STR_TW_ERR_NOT_BLANK,
  STR_TW_CFS_REPLACE,
  // Backend page: a second, parked server set
  STR_COLOR_TILE_TWO,
  STR_COLOR_TILE_CLEAR,
  STR_GH_OTA_NOT_CHECKED,
  STR_INFO_PRODUCT,
  STR_INFO_SUB_KOFI,
  STR_INFO_SUB_GITHUB,
  STR_INFO_SUB_DISCORD,
  STR_INFO_SUB_MAKER,
  STR_QR_SCAN_HINT,
  STR_WB_SENT,
  STR_WB_UNCHANGED,
  STR_WB_RISE,
  STR_WP_RISE_LINE,
  STR_WP_SEND,
  STR_WP_SEND_ANYWAY,
  STR_WP_BAG_MINUS,
  STR_WP_REACTIVATE,
  STR_WP_REACT_SUB,
  STR_WP_BAG_ROW,
  STR_WP_BAG_SUB,
  STR_WP_BAG_HINT,
  STR_WP_AUTO_ROW,
  STR_WP_AUTO_SUB,
  STR_WP_ARCHIVE,
  STR_WP_OPTIONS,
  STR_WP_FULL,
  STR_WP_FULL_SUB,
  STR_WP_WEIGH_EMPTY,
  STR_WP_WEIGH_EMPTY_SUB,
  STR_WP_TYPE_EMPTY,
  STR_WP_TYPE_EMPTY_SUB,
  STR_SW_SCOPE_TITLE,
  STR_SW_ONLY_SPOOL,
  STR_SW_ALL_FILAMENT,
  STR_SW_ALL_VENDOR,
  STR_SW_CURRENT,

  // First setup frame and welcome (setup redesign)
  STR_SETUP_STEP_OF,
  STR_WELCOME_TRILINGUAL,
  STR_WELCOME_STEPS_AHEAD,
  STR_SETUP_TILE_WIFI,
  STR_SETUP_TILE_BACKEND,
  STR_SETUP_TILE_SCALE,
  STR_SETUP_SKIP,
  STR_SETUP_START,
  STR_WIFI_RESCAN,
  STR_WIFI_CONNECTED_TO,
  STR_WIFI_CONN_DETAIL,
  STR_WIFI_NO_LINK,
  STR_WIFI_FAIL_HINT,
  STR_WIFI_PASS_AGAIN,
  STR_WIFI_24_ONLY,
  STR_SETUP_LATER,
  STR_CAL_STEP_EMPTY,
  STR_CAL_STEP_PLACE,
  STR_CAL_STEP_CHECK,
  STR_CAL_EMPTY_PAN,
  STR_CAL_SCALE_NOW,
  STR_CAL_LATER_WHERE,
  STR_CAL_CUR_FACTOR,
  STR_CAL_ZERO_BTN,
  STR_CAL_PLACE_KNOWN,
  STR_CAL_ABOUT_1KG,
  STR_CAL_SHOWS_NOW,
  STR_CAL_ENTERED,
  STR_CAL_NEW_FACTOR,
  STR_CAL_AGAIN,
  STR_CAL_LOOKS_RIGHT,
  STR_WHOLE_GRAM_SUB,
  STR_CAL_RESET_ROW,
  STR_CAL_RESET_ROW_SUB,
  STR_SETUP_DONE_TITLE,
  STR_SETUP_DONE_PATH,
  STR_SETUP_DONE_UNCAL,
  STR_SETUP_DONE_HINT,
  STR_SETUP_GO,
  STR_CAL_LIVE_G,
  STR_CAL_LIVE_RAW,
  STR_ID_PAD_LINK_TITLE,
  STR_ID_PAD_COPY_TITLE,
  STR_ID_PAD_WHERE,
  STR_TAGNEW_NEEDS_DENSITY,
  STR_TAGNEW_DENSITY_BTN,
  STR_DENSITY_PAD_TITLE,
  STR_DENSITY_PAD_HINT,
  STR_TAGNEW_DENSITY_TYPICAL,
  STR_DENSITY_PAD_TYPICAL,
  STR_DENSITY_TAKE,
  STR_DENSITY_CHANGE,
  STR_TARE_MISSING,
  STR_TARE_MISSING_TEXT,
  STR_TARE_MISSING_ENTER,
  STR_WEIGHT_NOT_SAVED,
  STR_WEIGHT_NOT_SAVED_TEXT,


  STR_IDPAD_NEW,              // the pad's action while the field is empty, after a plus sign
  STR_COPY_CTX_TAGLESS,       // New / Copy opened for a spool without a tag
  STR_CTX_NO_TAG,             // the copy-by-id pad's first hint line without a tag
  STR_NEWSPOOL_DONE,          // title of the card after a spool without a tag was created
  STR_NEWSPOOL_HINT_WRITE,    // its sentence without a printer
  STR_NEWSPOOL_HINT_NOT_SHOWN,// its sentence when the new spool is not on the display
  // Weight button: a tag is read but the pad is too light for its spool
  STR_WB_NO_SPOOL,
  // Busy card while a MIFARE (CFS) tag is written: title and hint
  STR_TW_HANDS_OFF,
  STR_TW_HANDS_OFF_HINT,
  STR_TW_UNF_TITLE,
  STR_TW_UNF_HINT,
  STR_TW_BTN_LEAVE,
  STR_TW_ERR_OTHER_TAG_W,
  // Logs page: the session log card, its toolbar and full screen view
  STR_TAG2_UNCLEAR,
  STR_TAG2_READING,
  STR_WIFI_KNOWN_WORD,
  STR_WIFI_SAVED_TITLE,
  STR_WIFI_SAVED_COUNT,
  STR_WIFI_ST_CONN_PREF,
  STR_WIFI_ST_PREFERRED,
  STR_WIFI_ST_SAVED,
  STR_WIFI_CONNECT_NOW,
  STR_WIFI_FORGET,
  STR_WIFI_PREF_KEEP,
  STR_WIFI_SAVED_NONE,
  STR_OPT_PRICE_NONE,
  STR_OPT_SPOOL,
  STR_OPT_SPOOL_SUB,
  STR_OPT_DENSITY,
  STR_OPT_DONE,
  STR_SPICK_TITLE,
  STR_SPICK_AUTO,
  STR_SPICK_FROM_TAG,
  STR_SPICK_FROM_DB,
  STR_SPICK_FROM_FILAMENT,
  STR_SPICK_FROM_VENDOR,
  STR_SPICK_FROM_TEMPLATE,
  STR_SPICK_UNKNOWN,
  STR_SPICK_RECENT,
  STR_SPICK_TYPED_NAME,
  STR_SPICK_MAKERS,
  STR_SPICK_TYPE_BTN,
  STR_SPICK_MAKERS_HINT,
  STR_SPICK_MAKER_HINT,
  STR_SPICK_SPOOLS,
  STR_SPOOL_KIND_ANY,
  STR_SPOOL_KIND_PLASTIC,
  STR_SPOOL_KIND_CARDBOARD,
  STR_SPOOL_KIND_METAL,
  STR_SPICK_MINE,
  STR_SPICK_SERVER,
  STR_WP_PICK_EMPTY,
  STR_WP_PICK_EMPTY_SUB,
  STR_SPICK_FROM_SPOOL,
  STR_SPICK_NO_OFFSET,
  // Sound tab of the Display/Sound screen (ui/display_screen.cpp)
  STR_SOUND_TITLE,            // the tab, and the master switch row
  STR_SOUND_SUB,              // under the master switch: where the speaker goes
  STR_SND_NFC,
  STR_SND_WRITE,
  STR_SND_WEIGHT,
  STR_SND_VOLUME_LABEL,
  STR_SND_SET,                // which tone set plays
  STR_SND_SET_BEEP,
  STR_SND_SET_CHIME,
  STR_SND_ASK,                // a write request from FilaMan or the browser
  STR_SND_PRINT,
  STR_SND_UPDATE,
  STR_SND_LINK,
  STR_TAG2_OTHER_SPOOL,       // a Bambu chip of another spool, not linked as the second tag

  // Remembered WiFi networks: the connected one becomes the preferred one
  STR_WIFI_PREFER,            // saved networks popup and the browser's WiFi card

  // Tag page: unlink and move
  // Status and backend pages: the backend's own web interface
  // Settings page: the fuel gauge's battery in the header
  // Tag view: the first colour as its value
  STR_W_TAG_COLOR_HEX,
  STR_TV_CONSUMED,
  STR_TV_LEFT,
  STR_TV_PREHEAT,
  STR_TV_SERIAL,
  STR_TV_BATCH,
  STR_TV_WORKGROUP,
  STR_TV_PROPS,
  STR_TV_CODE,
  STR_TAGNEW_W_ASSUMED,
  STR_OPT_FULL,
  STR_OPT_FULL_ASSUMED,
  STR_OPT_FULL_RANGE,
  // Self diagnosis: a stored zero that held a load (Issue #102)
  STR_DIAG_ZERO_BANNER,
  STR_DIAG_ZERO_TITLE,
  STR_DIAG_ZERO_TEXT,
  // ---- Room climate on the web drying page ----
  // ---- Room climate in the drying reminder ----
  // ---- Web drying page, mode as on the scale ----
  // ---- TigerTag ----
  STR_W_TAG_COLOR3,           // tag view and web: the third colour of a tricolour spool
  // ---- Tag screens: write and read, with their pickers ----
  STR_TW_ROW_AFTER_LINK,      // value row: what happens after a link
  STR_TWM_OFF_SUB,            // picker line under Off
  STR_TWM_ASK_SUB,            // ... Ask
  STR_TWM_ALWAYS_SUB,         // ... Always
  // TigerTag: what a tag that is no filament holds, and the question before
  // overwriting or erasing a maker's TigerTag, whose signature goes with it.
  STR_W_NFCRST_PN7160,       // Web settings: the check does not apply to a PN7160
  STR_NFCRST_NOREADER_TITLE, // NFC reset check: the reader did not come back
  STR_NFCRST_NOREADER_TEXT,
  STR_APP_LINK_TITLE,        // App link: screen title and setup step
  STR_APP_LINK_TILE,         // Connection menu: the tile to the app link
  STR_APP_LINK_HOWTO,        // App link: what to do with the address
  STR_APP_LINK_WAIT,         // App link: no sync yet
  STR_APP_LINK_SYNCED,       // App link: %s = when, %d = spools
  STR_APP_LINK_STORED,       // App link: stored copy, no sync this boot
  STR_APP_LINK_NOW,          // App link: synced less than a minute ago
  STR_APP_LINK_MIN,          // App link: synced %d minutes ago
  STR_APP_LINK_HOURS,        // App link: synced %d hours ago
  STR_APP_LINK_PENDING,      // App link: dirty count
  STR_APP_LINK_PASS_SUB_SET, // App link: password row, set
  STR_APP_LINK_PASS_SUB_UNSET, // App link: password row, unset
  STR_APP_LINK_PASS_HINT,    // App link: numpad hint
  STR_APP_LINK_PASS_INFO,    // App link: password info popup
  STR_APP_LINK_NO_IP,        // App link: no address to show
  STR_SPOOLS_WORD,           // Plural word after a count
  STR_SETUP_DONE_APP_LATER,  // Setup summary: app row, no sync yet
  STR_INFO_CREDIT,           // Info: credit for the original firmware
  STR_THEME_ROW,             // System: the dark/light row
  STR_THEME_ROW_DARK,        // System: colour scheme row, dark now
  STR_THEME_ROW_LIGHT,       // System: colour scheme row, light now
  STR_COUNT
};

// Deliberately without a bound: it comes from the initializer in lang.cpp, so
// the static_assert there can compare the two. Spelled [STR_COUNT][3] here,
// the definition inherits that bound, a short initializer is padded with
// nullptr, and nothing complains.
extern const char* const STRINGS[][3];

// Which string explains a TagWriteResult. Lives here rather than in either
// caller: the device popup and the tag page in the browser say the same thing
// about the same code, and two tables would have drifted apart.
StringID tagWriteResultString(uint8_t code);

// The row in the current language, or in English when that cell is empty. A row
// written with German and English only still compiles into the three-column
// table - C pads the missing cell with nullptr - and a %s handed nullptr
// restarts this board rather than printing "(null)". Falling back keeps such a
// row readable until its Czech is added.
static inline const char* langText(int id) {
  const char* s = STRINGS[id][g_lang];
  return s ? s : STRINGS[id][LANG_EN];
}

// Macro: T(STR_XXX) -> returns the string in the current language. LVGL can
// take it directly; lv_label_set_text() copies.
#define T(id) langText(id)

// A table string into a buffer, terminated - for the places that go on to
// format or append. It replaces strncpy(buf, T(id), sizeof(buf) - 1), which
// left the last byte to chance whenever a translation filled the buffer.
static inline void copyT(char* dst, size_t n, int id) {
  snprintf(dst, n, "%s", langText(id));
}
