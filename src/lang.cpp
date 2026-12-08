// ============================================================
//  SpoolmanScale – Localization (i18n)
//  lang.cpp - String table DE / EN / FR
// ============================================================
#include <lvgl.h>
#include "services/tag_write.h"   // the TagWriteResult codes
#include "lang.h"

Lang   g_lang     = LANG_EN;
uint8_t g_date_fmt = DATE_FMT_DMY;

// Order MUST exactly match the StringID enum in lang.h!
// Format: { "Deutsch", "English", "Francais" }
const char* const STRINGS[][3] = {

  // Navigation
  { "Abbrechen",
    "Cancel",
    "Zrušit" },  // STR_CANCEL
  { "Zurück",
    "Back",
    "Zpět" },  // STR_BACK
  { "ID neu eingeben",
    "Enter new ID",
    "Zadat nové ID" },  // STR_ENTER_NEW_ID

  // Mainscreen Labels
  { "App",
    "App",
    "Aplikace" },  // STR_LBL_SPOOLMAN
  { "Letzte Benutzung",
    "Last used",
    "Naposledy použito" },  // STR_LBL_LAST_USED
  { "Letzte Trocknung",
    "Last dried",
    "Naposledy sušeno" },  // STR_LBL_LAST_DRIED
  { "Temperatur",
    "Temperature",
    "Teplota" },  // STR_LBL_TEMP
  { "Hersteller",
    "Vendor",
    "Výrobce" },  // STR_LBL_VENDOR

  // Mainscreen Status
  { "Spule an Reader halten...",
    "Hold spool near reader...",
    "Přiložte cívku ke čtečce..." },  // STR_WAIT_SCAN
  { "NFC Tag erkannt",
    "NFC tag detected",
    "NFC tag rozpoznán" },  // STR_TAG_FOUND
  { "Kein WLAN",
    "No WiFi",
    "Žádná Wi-Fi" },  // STR_NO_WIFI
  { "Warte...",
    "Please wait...",
    "Čekejte prosím..." },  // STR_WAIT
  { "Warte auf Scan...",
    "Waiting for scan...",
    "Čekám na sken..." },  // STR_WAIT_SCAN_SM
  { "unbekannt",
    "unknown",
    "neznámé" },  // STR_UNKNOWN
  { "nicht lesbar",
    "not readable",
    "nečitelné" },  // STR_NOT_READABLE
  { "heute",
    "today",
    "dnes" },  // STR_TODAY
  { "gestern",
    "yesterday",
    "včera" },  // STR_YESTERDAY
  { "vor %d Tagen",
    "%d days ago",
    "před %d dny" },  // STR_DAYS_AGO
  { "Fehler beim Speichern",
    "Error saving",
    "Chyba při ukládání" },  // STR_ERR_SAVE
  { "Nicht in der App",
    "Not in the app",
    "Není v aplikaci" },  // STR_NOT_IN_SPOOLMAN
  { "Archiviert",
    "Archived",
    "Archivováno" },  // STR_ARCHIVED
  { "Lese Tag...",
    "Reading tag...",
    "Čtu tag..." },  // STR_READING_TAG
  { "Durchsuche Inventar...",
    "Searching inventory...",
    "Hledám v inventáři..." },  // STR_SEARCHING_INVENTORY
  { "Durchsuche Inventar... %u KB",
    "Searching inventory... %u KB",
    "Hledám v inventáři... %u KB" },  // STR_SEARCHING_INVENTORY_KB

  // Mainscreen Buttons
  { "Gewicht updaten",
    "Update Weight",
    "Uložit hmotnost" },  // STR_BTN_WEIGHT
  { "Heute getrocknet",
    "Dried today",
    "Dnes sušeno" },  // STR_BTN_DRIED
  { "Spule verknüpfen",
    "Link Spool",
    "Propojit cívku" },  // STR_BTN_LINK

  // Welcome Screen

  // WiFi Setup
  { "WLAN einrichten",
    "WiFi setup",
    "Nastavení Wi-Fi" },  // STR_WIFI_TITLE
  { "Netzwerke suchen...",
    "Scanning networks...",
    "Hledám sítě..." },  // STR_WIFI_SCAN
  { "Keine Netzwerke gefunden",
    "No networks found",
    "Žádné sítě nenalezeny" },  // STR_WIFI_NO_NET
  { "Passwort für: %s",
    "Password for: %s",
    "Heslo pro: %s" },  // STR_WIFI_PASS_HINT
  { "Passwort...",
    "Password...",
    "Heslo..." },  // STR_WIFI_PASS_PLACEHOLDER
  { "Verbinde mit %s...",
    "Connecting to %s...",
    "Připojuji k %s..." },  // STR_WIFI_CONNECTING

  // Settings
  { "Einstellungen",
    "Settings",
    "Nastavení" },  // STR_SETTINGS_TITLE
  { "Verbindung",
    "Connection",
    "Připojení" },  // STR_TILE_CONNECTION
  { "WLAN | App-Verbindung",
    "WiFi | App connection",
    "Wi-Fi | Připojení aplikace" },  // STR_TILE_CONN_SUB
  { "Spulen & Waage",
    "Spools & scale",
    "Cívky a váha" },  // STR_TILE_SCALE
  { "Tags | Wiegen | Kalibrieren",
    "Tags | Weighing | Calibration",
    "Tagy | Vážení | Kalibrace" },  // STR_TILE_SCALE_SUB
  { "Display/Ton",
    "Display/Sound",
    "Displej/Zvuk" },  // STR_TILE_DISPLAY
  { "Helligkeit | Schlaf | Ton",
    "Brightness | Sleep | Sound",
    "Jas | Spánek | Zvuk" },  // STR_TILE_DISPLAY_SUB
  { "System",
    "System",
    "Systém" },  // STR_TILE_SYSTEM
  { "Update | Sprache | Info",
    "Update | Language | Info",
    "Aktualizace | Jazyk | Info" },  // STR_TILE_SYSTEM_SUB

  // Connection
  { "WLAN-Einstellungen",
    "WiFi settings",
    "Nastavení Wi-Fi" },  // STR_BTN_WIFI_SETTINGS
  { "Nicht konfiguriert",
    "Not configured",
    "Nenastaveno" },  // STR_BTN_WIFI_NONE
  { "WLAN-Status",
    "WiFi status",
    "Stav Wi-Fi" },  // STR_BTN_WIFI_STATUS
  { "Nicht verbunden",
    "Not connected",
    "Nepřipojeno" },  // STR_BTN_WIFI_STATUS_SUB

  // Scale
  { "Spulen & Waage",
    "Spools & scale",
    "Cívky a váha" },  // STR_SCALE_TITLE
  { "Kalibrierung",
    "Calibration",
    "Kalibrace" },  // STR_BTN_CALIBRATE
  { "Beutelgewicht",
    "Bag weight",
    "Hmotnost sáčku" },  // STR_BTN_BAGWEIGHT

  // Calibration
  { "Kalibrierung",
    "Calibration",
    "Kalibrace" },  // STR_CAL_TITLE
  { "Fehler: Gewicht = 0",
    "Error: weight = 0",
    "Chyba: hmotnost = 0" },  // STR_CAL_ZERO_ERR
  { LV_SYMBOL_OK "  Berechnen",
    LV_SYMBOL_OK "  Calculate",
    LV_SYMBOL_OK "  Vypočítat" },  // STR_BTN_CALCULATE

  // Bag weight
  { "Vakuumbeutel inkl. Silikagelpack in Gramm, 0 = kein Beutel",
    "Vacuum bag incl. silica gel pack in grams, 0 = no bag",
    "Vakuový sáček vč. silikagelu v gramech, 0 = bez sáčku" },  // STR_BAG_DESC
  { "Ungültiger Wert",
    "Invalid value",
    "Neplatná hodnota" },  // STR_BAG_INVALID

  // Display
  { "Display",
    "Display",
    "Displej" },  // STR_DISPLAY_TITLE
  { LV_SYMBOL_IMAGE "  Helligkeit",
    LV_SYMBOL_IMAGE "  Brightness",
    LV_SYMBOL_IMAGE "  Jas" },  // STR_BRIGHT_LABEL
  { LV_SYMBOL_EYE_OPEN "  Dimmen nach (Min.)",
    LV_SYMBOL_EYE_OPEN "  Dim after (min.)",
    LV_SYMBOL_EYE_OPEN "  Ztlumit po (min.)" },  // STR_DIM_LABEL
  { LV_SYMBOL_POWER "  Tiefschlaf nach (Min.)",
    LV_SYMBOL_POWER "  Deep sleep after (min.)",
    LV_SYMBOL_POWER "  Hluboký spánek po (min.)" },  // STR_SLEEP_LABEL

  // System
  { "System",
    "System",
    "Systém" },  // STR_SYSTEM_TITLE
  { "Sprache, Datum, Zeitzone",
    "Language, date, time zone",
    "Jazyk, datum, časové pásmo" },  // STR_BTN_LANG_SUB
  { "Firmware Update",
    "Firmware Update",
    "Aktualizace firmwaru" },  // STR_BTN_FW_UPDATE
  { "Neue Version direkt von GitHub",
    "New version straight from GitHub",
    "Nová verze přímo z GitHubu" },  // STR_BTN_FW_SUB
  { "Info & Unterstützung",
    "Info & Support",
    "Info a podpora" },  // STR_BTN_INFO
  { "Anleitung - Ko-fi - GitHub - Discord - MakerWorld",
    "Manual - Ko-fi - GitHub - Discord - MakerWorld",
    "Návod - Ko-fi - GitHub - Discord - MakerWorld" },  // STR_BTN_INFO_SUB

  // Language screen
  { "Sprache / Language",
    "Sprache / Language",
    "Jazyk / Language" },  // STR_LANG_TITLE
  { "Sprache und Datumsformat starten das Gerät neu.",
    "Language and date format restart the device.",
    "Jazyk a formát data restartují zařízení." },  // STR_LANG_HINT
  { "Datum / Date format:",
    "Datum / Date format:",
    "Formát data / Date format:" },  // STR_DATE_FMT_LABEL

  // QR Popups
  { "Projekt gefällt dir? Kauf mir einen Kaffee!",
    "Support this project!",
    "Podpořte tento projekt!" },  // STR_QR_KOFI_DESC
  { "Quellcode, Releases & Dokumentation",
    "Source code, releases & docs",
    "Zdrojový kód, verze a dokumentace" },  // STR_QR_GITHUB_DESC
  { "Community, Fragen & Support",
    "Community, questions & support",
    "Komunita, dotazy a podpora" },  // STR_QR_DISCORD_DESC
  { "3D-Modelle & Designs auf MakerWorld",
    "3D models & designs on MakerWorld",
    "3D modely a návrhy na MakerWorld" },  // STR_QR_MAKER_DESC
  { "Ja, bestätigen",
    "Yes, confirm",
    "Ano, potvrdit" },  // STR_BTN_CONFIRMED


  // Link Flow
  { "Bambu-Spule verknüpfen",
    "Link Bambu spool",
    "Propojit cívku Bambu" },  // STR_LINK_BAMBU_TITLE
  { "Unbekannte Spule",
    "Unknown spool",
    "Neznámá cívka" },  // STR_LINK_NTAG_TITLE
  { "Spool-ID eingeben",
    "Enter Spool-ID",
    "Zadat ID cívky" },  // STR_BTN_ENTER_ID
  { "Aus Liste wählen",
    "Choose from list",
    "Vybrat ze seznamu" },  // STR_BTN_FROM_LIST
  { "Prüfe...",
    "Checking...",
    "Kontroluji..." },  // STR_LINK_CHECKING
  { "ID nicht gefunden",
    "ID not found",
    "ID nenalezeno" },  // STR_LINK_ID_NOT_FOUND
  { "HTTP Fehler %d",
    "HTTP Error %d",
    "Chyba HTTP %d" },  // STR_LINK_HTTP_ERR
  { "JSON Fehler",
    "JSON error",
    "Chyba JSON" },  // STR_LINK_JSON_ERR
  { "Kein WLAN",
    "No WiFi",
    "Žádná Wi-Fi" },  // STR_LINK_NO_WIFI
  { LV_SYMBOL_WARNING "  Spule bereits verknüpft",
    LV_SYMBOL_WARNING "  Tag already assigned!",
    LV_SYMBOL_WARNING "  Tag je už přiřazen!" },  // STR_WARN_A_TITLE
  { LV_SYMBOL_WARNING "  Trotzdem verknüpfen",
    LV_SYMBOL_WARNING "  Link anyway",
    LV_SYMBOL_WARNING "  Přesto propojit" },  // STR_BTN_OVERWRITE
  { "Hersteller wählen  (%d Spulen)",
    "Choose vendor  (%d spools)",
    "Vyberte výrobce  (%d cívek)" },  // STR_VENDOR_TITLE
  { "Material wählen",
    "Choose material",
    "Vyberte materiál" },  // STR_MAT_TITLE
  { "Keine Spulen ohne Tag\nin der App gefunden.",
    "No unlinked spools\nfound in the app.",
    "V aplikaci nejsou\ncívky bez tagu." },  // STR_NO_VENDORS
  { "Keine Materialien gefunden.",
    "No materials found.",
    "Žádné materiály nenalezeny." },  // STR_NO_MATERIALS
  { "Keine passenden Spulen.\nBitte per ID verknüpfen.",
    "No matching spools.\nPlease link via ID.",
    "Žádné odpovídající cívky.\nPropojte prosím přes ID." },  // STR_NO_SPOOLS
  { "Verknüpfen?",
    "Link this spool?",
    "Propojit tuto cívku?" },  // STR_CONFIRM_LINK
  { LV_SYMBOL_OK "  Verknüpfen",
    LV_SYMBOL_OK "  Link",
    LV_SYMBOL_OK "  Propojit" },  // STR_LINK_OK

  // Tare
  { LV_SYMBOL_WARNING "  Waage nicht bereit",
    LV_SYMBOL_WARNING "  Scale not ready",
    LV_SYMBOL_WARNING "  Váha není připravena" },  // STR_TARE_NOT_READY
  { "API Fehler",
    "API Error",
    "Chyba API" },  // STR_API_ERROR

  // Reboot popup
  { "Neustart erforderlich",
    "Restart required",
    "Nutný restart" },  // STR_REBOOT_TITLE
  { "Einstellung wird nach\ndem Neustart aktiv.",
    "Setting takes effect\nafter restart.",
    "Nastavení se projeví\npo restartu." },  // STR_REBOOT_MSG
  { LV_SYMBOL_REFRESH "  Jetzt neu starten",
    LV_SYMBOL_REFRESH "  Restart now",
    LV_SYMBOL_REFRESH "  Restartovat" },  // STR_REBOOT_BTN

  // WiFi quality
  { "Ausgezeichnet",
    "Excellent",
    "Výborný" },  // STR_WIFI_QUAL_EXCELLENT
  { "Gut",
    "Good",
    "Dobrý" },  // STR_WIFI_QUAL_GOOD
  { "Mittel",
    "Medium",
    "Střední" },  // STR_WIFI_QUAL_MEDIUM
  { "Schwach",
    "Weak",
    "Slabý" },  // STR_WIFI_QUAL_WEAK
  { "Verbunden",
    "Connected",
    "Připojeno" },  // STR_WIFI_STATUS_CONNECTED
  { "Getrennt",
    "Disconnected",
    "Odpojeno" },  // STR_WIFI_STATUS_DISCONNECTED

  // Numpad buttons
  { LV_SYMBOL_OK "  Speichern",
    LV_SYMBOL_OK "  Save",
    LV_SYMBOL_OK "  Uložit" },  // STR_BTN_SAVE

  // Spool list title
  { "Alle",
    "All",
    "Vše" },  // STR_SPOOLS_ALL

  // Settings calibration sub
  { "Faktor: %.2f",
    "Factor: %.2f",
    "Faktor: %.2f" },  // STR_CAL_FACTOR_SHORT

  // Archive confirm
  { "Spule wirklich\narchivieren?",
    "Really archive\nthis spool?",
    "Opravdu archivovat\ntuto cívku?" },  // STR_ARCHIVE_CONFIRM


  // Bag weight current label
  { "Aktuell: %.0f g",
    "Current: %.0f g",
    "Aktuálně: %.0f g" },  // STR_BAG_CURRENT

  // Warn popup A fields
  { "Spule #%d  |  %s %s\nAkt. Tag: %s",
    "Spool #%d  |  %s %s\nCur. tag: %s",
    "Cívka #%d  |  %s %s\nAkt. tag: %s" },  // STR_WARN_A_SPOOL_INFO
  { "Spule #%d\nAkt. Tag: %s",
    "Spool #%d\nCur. tag: %s",
    "Cívka #%d\nAkt. tag: %s" },  // STR_WARN_A_SPOOL_SHORT

  // Link entry context
  { "%s | nicht in der App",
    "%s | not in the app",
    "%s | není v aplikaci" },  // STR_LINK_CTX_NOT_IN_SM


  // First boot welcome screen
  { "Willkommen!",
    "Welcome!",
    "Vítejte!" },  // STR_FIRSTBOOT_TITLE

  // Calibration reminder screen
  { "Waage kalibrieren",
    "Calibrate scale",
    "Kalibrace váhy" },  // STR_CAL_REMINDER_TITLE
  { LV_SYMBOL_EDIT "  Jetzt kalibrieren",
    LV_SYMBOL_EDIT "  Calibrate now",
    LV_SYMBOL_EDIT "  Kalibrovat" },  // STR_CAL_REMINDER_NOW

  // More info filament screen
  { "Mehr Info",
    "More info",
    "Více informací" },  // STR_BTN_MORE_INFO

  // GitHub OTA check screen
  { "GitHub Update",
    "GitHub Update",
    "Aktualizace z GitHubu" },  // STR_GH_OTA_TITLE
  { "Auf Updates prüfen",
    "Check for Updates",
    "Zkontrolovat aktualizace" },  // STR_GH_OTA_CHECK_BTN
  { "Prüfen...",
    "Checking...",
    "Kontroluji..." },  // STR_GH_OTA_CHECKING
  { "Kein WLAN - bitte zuerst verbinden",
    "No WiFi - please connect first",
    "Žádná Wi-Fi - nejprve se připojte" },  // STR_GH_OTA_NO_WIFI
  { "Bereits aktuell",
    "Already up to date",
    "Aktuální verze" },  // STR_GH_OTA_UP_TO_DATE
  { "Update verfügbar: %s",
    "Update available: %s",
    "Dostupná aktualizace: %s" },  // STR_GH_OTA_UPDATE_AVAIL
  { "Jetzt installieren",
    "Install Now",
    "Instalovat" },  // STR_GH_OTA_UPDATE_BTN
  { "Installiere... bitte warten",
    "Installing... please wait",
    "Instaluji... čekejte prosím" },  // STR_GH_OTA_FLASHING
  { "Update erfolgreich - startet neu...",
    "Update successful - restarting...",
    "Aktualizace hotova - restartuji..." },  // STR_GH_OTA_FLASH_OK
  { "Update fehlgeschlagen",
    "Update failed",
    "Aktualizace selhala" },  // STR_GH_OTA_FLASH_FAIL
  { "Installiert: %s",
    "Installed: %s",
    "Nainstalováno: %s" },  // STR_GH_OTA_INSTALLED
  { "Vorabversionen",
    "Pre-release",
    "Předběžná verze" },  // STR_GH_OTA_PRERELEASE
  { "Automatisch suchen",
    "Auto check",
    "Automatická kontrola" },  // STR_GH_OTA_AUTOCHECK
  { "Ältere Version verfügbar: %s",
    "Older release available: %s",
    "Dostupná starší verze: %s" },  // STR_GH_OTA_OLDER
  { "Zurückstufen",
    "Downgrade",
    "Vrátit verzi" },  // STR_GH_OTA_DOWNGRADE_BTN
  { "Auf %s zurückstufen?\nDiese Version ist älter als die installierte.",
    "Downgrade to %s?\nThis release is older than the installed one.",
    "Vrátit na %s?\nTato verze je starší než nainstalovaná." },  // STR_GH_OTA_DOWNGRADE_ASK

  { "Last Used Modus",
    "Last Used Mode",
    "Režim „Naposledy použito“" },  // STR_BTN_LASTUSED_MODE
  { "Zuletzt benutzt oder zuletzt gewogen",
    "Last used or last weighed",
    "Naposledy použito nebo zváženo" },  // STR_BTN_LASTUSED_MODE_SUB
  { "Last Used Modus",
    "Last Used Mode",
    "Režim „Naposledy použito“" },  // STR_LASTUSED_TITLE
  { "OpenSpoolMan",
    "OpenSpoolMan",
    "OpenSpoolMan" },  // STR_LASTUSED_OPT_OSM
  { "Zuletzt gewogen",
    "Last Weighed",
    "Naposledy zváženo" },  // STR_LASTUSED_OPT_WEIGHED
  { "Wird die Nutzung deines Filaments in der App erfasst, zeigt der Hauptscreen das Datum der letzten Benutzung aus der App.",
    "If your filament usage is tracked in the app, the main screen shows the date of the last use from the app.",
    "Pokud aplikace sleduje spotřebu filamentu, hlavní obrazovka ukazuje datum posledního použití z aplikace." },  // STR_LASTUSED_DESC_OSM
  { "Die Waage speichert beim Wiegen das Datum im Feld 'Zuletzt benutzt' der Spule. Der Hauptscreen zeigt dann 'Zuletzt gewogen' statt 'Zuletzt benutzt'.",
    "When weighing, the scale stores the date in the spool's 'Last used' field. The main screen then shows 'Last weighed' instead of 'Last used'.",
    "Při vážení váha uloží datum do pole „Naposledy použito“ cívky. Hlavní obrazovka pak ukazuje „Naposledy zváženo“ místo „Naposledy použito“." },  // STR_LASTUSED_DESC_WEIGHED
  // BamBuddy's own inventory stores consumption and derives the rest, so it
  // cannot hold more filament than the label promises. Asked before writing
  // rather than letting the value snap back on the next scan.
  { "Mehr als das Etikett",
    "More than the label",
    "Víc než na štítku" },  // STR_BB_CAP_TITLE
  { "Gemessen: %.0f g. Das Etikett sagt %.0f g. Mehr, als das Etikett hergibt, lässt sich nicht speichern - der Rest stünde danach wieder auf voll.",
    "Measured: %.0f g. The label says %.0f g. No more than the label allows can be stored, so the remainder would read as full again.",
    "Naměřeno: %.0f g. Štítek uvádí %.0f g. Uložit lze nejvýš hodnotu ze štítku, zbytek by se pak znovu jevil jako plný." },  // STR_BB_CAP_BODY
  { "Etikett auf %.0f g anheben",
    "Raise label to %.0f g",
    "Zvýšit štítek na %.0f g" },  // STR_BB_CAP_RAISE
  { "Etikett behalten",
    "Keep the label",
    "Ponechat štítek" },  // STR_BB_CAP_KEEP
  { "AMS ansehen",
    "Show the AMS",
    "Zobrazit AMS" },  // STR_AMSV_BTN
  { "Werkseinstellungen",
    "Factory Reset",
    "Tovární nastavení" },  // STR_BTN_FACTORY_RESET
  { "Alle Einstellungen löschen",
    "Erase all settings",
    "Smazat všechna nastavení" },  // STR_BTN_FACTORY_RESET_SUB
  { "Werkseinstellungen?",
    "Factory Reset?",
    "Obnovit tovární nastavení?" },  // STR_FACTORY_RESET_TITLE
  { "Alle Einstellungen werden gelöscht:\nWLAN, Kalibrierung, Sprache\nund alle anderen Daten.\nDanach startet das Gerät neu.",
    "All settings will be erased:\nWiFi, calibration, language\nand all other data.\nThe device will restart afterwards.",
    "Všechna nastavení budou smazána:\nWi-Fi, kalibrace, jazyk\na všechna ostatní data.\nPoté se zařízení restartuje." },  // STR_FACTORY_RESET_MSG
  { "Ja, alles löschen",
    "Yes, erase everything",
    "Ano, smazat vše" },  // STR_FACTORY_RESET_CONFIRM
  { "Neu / Kopie",
    "New / Copy",
    "Nová / Kopie" },  // STR_BTN_COPY_SPOOL
  { "Spule kopieren",
    "Copy spool",
    "Kopírovat cívku" },  // STR_COPY_TITLE
  { "Spulen-ID eingeben",
    "Enter spool ID",
    "Zadat ID cívky" },  // STR_COPY_ID_BTN
  { "Aktive Spulen",
    "Active spools",
    "Aktivní cívky" },  // STR_COPY_ACTIVE_BTN
  { "Archivierte Spulen",
    "Archived spools",
    "Archivované cívky" },  // STR_COPY_ARCHIVED_BTN
  { "Neue Spule anlegen?",
    "Create new spool?",
    "Vytvořit novou cívku?" },  // STR_COPY_CONFIRM_TITLE
  { "Spule erstellt!",
    "Spool created!",
    "Cívka vytvořena!" },  // STR_COPY_OK
  { "Fehler beim Erstellen",
    "Error creating spool",
    "Chyba při vytváření cívky" },  // STR_COPY_FAIL
  { "Keine Spulen gefunden",
    "No spools found",
    "Žádné cívky nenalezeny" },  // STR_COPY_NO_SPOOLS
  { "Unlink",
    "Unlink",
    "Odpojit" },  // STR_UNLINK_BTN
  { "Spule unlinken?",
    "Unlink spool?",
    "Odpojit cívku?" },  // STR_UNLINK_TITLE
  { "Trennt den Tag von der Spule.\nDie Spule bleibt erhalten.",
    "Detaches the tag from the spool.\nThe spool itself is kept.",
    "Odpojí tag od cívky.\nCívka zůstane zachována." },  // STR_UNLINK_MSG
  { "Ja, unlinken",
    "Yes, unlink",
    "Ano, odpojit" },  // STR_UNLINK_CONFIRM
  { "Verbinde mit WLAN...",
    "Connecting to WiFi...",
    "Připojuji k Wi-Fi..." },  // STR_WIFI_CONNECTING_BOOT
  { "Gerät wird gestartet...",
    "Starting up, please wait...",
    "Spouštím, čekejte prosím..." },  // STR_BOOTING
  { "Neu starten",
    "Restart",
    "Restart" },  // STR_BTN_REBOOT
  { "Gerät neu starten",
    "Restart device",
    "Restartovat zařízení" },  // STR_BTN_REBOOT_SUB
  { "Ganze Gramm",
    "Whole grams",
    "Celé gramy" },  // STR_WHOLE_GRAM
  { "Mehr Spulen gefunden - nicht gelistet? Per Spool-ID verknüpfen",
    "More spools found - not listed? Use Spool-ID",
    "Nalezeno více cívek - chybí v seznamu? Použijte ID cívky" },  // STR_LIST_MORE_SPOOLS
  { "Mehr Hersteller gefunden - nicht gelistet? Per Spool-ID verknüpfen",
    "More vendors found - not listed? Use Spool-ID",
    "Nalezeno více výrobců - chybí v seznamu? Použijte ID cívky" },  // STR_LIST_MORE_VENDORS
  { "Mehr Materialien gefunden - nicht gelistet? Per Spool-ID verknüpfen",
    "More materials found - not listed? Use Spool-ID",
    "Nalezeno více materiálů - chybí v seznamu? Použijte ID cívky" },  // STR_LIST_MORE_MATS

  // Auto-Weight: the help text behind the switch in the scale menu
  { "Liegt eine erkannte Spule 4 Sekunden still, wird ihr Gewicht ohne Beutel gesendet. Unter 1 g Änderung wird nichts gesendet. Ist sie mehr als 5 g schwerer als gespeichert, sendet die Waage nicht und fragt nach.",
    "When a recognised spool lies still for 4 seconds, its weight is sent, without the bag. Under 1 g of change nothing is sent. If it is more than 5 g heavier than stored, the scale sends nothing and asks.",
    "Když rozpoznaná cívka leží 4 sekundy v klidu, odešle se její hmotnost bez sáčku. Při změně pod 1 g se nic neodešle. Je-li o víc než 5 g těžší než uložená hodnota, váha nic neodešle a zeptá se." },  // STR_AUTO_WEIGHT_INFO
  { "Lagerort",
    "Location",
    "Umístění" },  // STR_BTN_LOCATION
  { "Lagerort wählen",
    "Select location",
    "Vyberte umístění" },  // STR_LOCATION_TITLE
  { LV_SYMBOL_CLOSE " Kein Lagerort",
    LV_SYMBOL_CLOSE " No location",
    LV_SYMBOL_CLOSE " Bez umístění" },  // STR_LOCATION_NONE
  { "Lade...",
    "Loading...",
    "Načítám..." },  // STR_LOCATION_LOADING
  { "Kein WLAN",
    "No WiFi",
    "Žádná Wi-Fi" },  // STR_LOCATION_NO_WIFI
  { "Keine Lagerorte gefunden",
    "No locations found",
    "Žádná umístění nenalezena" },  // STR_LOCATION_NO_LOCATIONS
  { "Leere Lagerorte werden nicht angezeigt",
    "Empty locations are not shown",
    "Prázdná umístění se nezobrazují" },  // STR_LOCATION_HINT_EMPTY
  { "Zu viele Lagerorte - nicht alle angezeigt",
    "Too many locations - not all shown",
    "Příliš mnoho umístění - nejsou zobrazena všechna" },  // STR_LOCATION_LIMIT_HIT
  { "Ortsabfrage bei Entnahme",
    "Location on removal",
    "Umístění po sejmutí" },  // STR_BTN_AUTO_LOC_POPUP
  { "Weiter",
    "Next",
    "Dále" },  // STR_BTN_NEXT
  // Shown instead of a spool count when the server answered but the number
  // could not be asked for yet, which is the normal FilaMan setup case.
  { "AN",
    "ON",
    "ZAP" },  // STR_ON
  { "AUS",
    "OFF",
    "VYP" },  // STR_OFF
  // Names every product in both languages and in every backend mode. Not
  // passed through backendText(), see the comment at the call site.
  { "Kein offizielles Produkt von Anycubic",
    "Not an official Anycubic product",
    "Není oficiální produkt Anycubic" },  // STR_NOT_AFFILIATED
  { "Kein Tag erkannt, bitte neu auflegen",
    "No tag detected, place it again",
    "Tag nerozpoznán, přiložte jej znovu" },  // STR_LINK_NO_TAG

  // Main screen weight box and More-info detail grid
  { "Waage - Spule",
    "Scale - Spool",
    "Váha - cívka" },  // STR_LBL_SCALE_SPOOL_CAP
  { "Gesamt",
    "Total",
    "Celkem" },  // STR_LBL_TOTAL_CAP
  { "o. Beutel",
    "w/o bag",
    "bez sáčku" },  // STR_LBL_WO_BAG_CAP
  { "Farbe",
    "Hex Color",
    "Barva (hex)" },  // STR_LBL_HEX_COLOR
  { "Produktionsdatum",
    "Production date",
    "Datum výroby" },  // STR_LBL_PRODUCTION_DATE
  { "Artikelnr.",
    "Article no.",
    "Č. výrobku" },  // STR_LBL_ARTICLE_NO_SHORT
  { "Leergewicht Spule",
    "Spool weight (empty)",
    "Hmotnost cívky (prázdné)" },  // STR_LBL_SPOOL_WEIGHT_EMPTY

  // Status bar address selector
  { "Im Statusbalken zeigen",
    "Show in status bar",
    "Zobrazit ve stavovém řádku" },  // STR_BTN_IP_STATUSBAR
  { "Gerät",
    "Device",
    "Zařízení" },  // STR_IP_BAR_DEVICE
  { "Verknüpfen",
    "Link",
    "Propojit" },  // STR_REMOTE_LINK_CONFIRM

  // Tag versus spool comparison
  { "Tag",
    "Tag",
    "Tag" },  // STR_REMOTE_LINK_COL_TAG
  { "Spule",
    "Spool",
    "Cívka" },  // STR_REMOTE_LINK_COL_SPOOL
  { "Material",
    "Material",
    "Materiál" },  // STR_REMOTE_LINK_ROW_MATERIAL
  { "Farbe",
    "Colour",
    "Barva" },  // STR_REMOTE_LINK_ROW_COLOR
  { "UID nicht hinzugefügt",
    "UID not added",
    "UID nepřidáno" },  // STR_CU_NOT_WRITTEN
  { "Tag hängt schon an Spule #%d",
    "Tag already on spool #%d",
    "Tag už je na cívce #%d" },  // STR_TAG_ON_OTHER_SPOOL
  { LV_SYMBOL_WARNING "  Spule hat schon UIDs",
    LV_SYMBOL_WARNING "  Spool already has UIDs",
    LV_SYMBOL_WARNING "  Cívka už má UID" },  // STR_WARN_A_ADD_TITLE
  { "Spule #%d  |  %s %s\nHat bereits %d UID(s)",
    "Spool #%d  |  %s %s\nAlready has %d UID(s)",
    "Cívka #%d  |  %s %s\nUž má %d UID" },  // STR_WARN_A_ADD_INFO
  { "Spule #%d\nHat bereits %d UID(s)",
    "Spool #%d\nAlready has %d UID(s)",
    "Cívka #%d\nUž má %d UID" },  // STR_WARN_A_ADD_SHORT
  { "UID hinzufügen",
    "Add UID",
    "Přidat UID" },  // STR_BTN_ADD_UID
  { "Diese Spule ist mehrfach gebunden.\nNur den Tag auf der Waage lösen\noder die ganze Bindung?",
    "This spool is bound more than once.\nRemove only the tag on the scale\nor the whole binding?",
    "Tato cívka je propojena vícekrát.\nOdebrat jen tag na váze,\nnebo celé propojení?" },  // STR_UNLINK_MULTI_MSG
  { "Nur diesen Tag",
    "Only this tag",
    "Jen tento tag" },  // STR_BTN_UNLINK_ONE
  { "Alle lösen",
    "Unlink all",
    "Odpojit vše" },  // STR_BTN_UNLINK_ALL
  { " (Filament)",
    " (filament)",
    " (filament)" },  // STR_TARE_FROM_FILAMENT
  { " (Hersteller)",
    " (brand)",
    " (značka)" },  // STR_TARE_FROM_BRAND
  { "Ohne Beutel wiegen - sonst %.0f g zu viel",
    "Weigh without the bag - %.0f g too much otherwise",
    "Važte bez sáčku - jinak o %.0f g víc" },  // STR_SPOOL_WEIGHT_BAG_HINT
  { LV_SYMBOL_EYE_CLOSE "  Bildschirm aus nach (Min.)",
    LV_SYMBOL_EYE_CLOSE "  Screen off after (min.)",
    LV_SYMBOL_EYE_CLOSE "  Vypnout displej po (min.)" },  // STR_SCREENOFF_LABEL
  { "Nie",
    "Never",
    "Nikdy" },  // STR_SCREENOFF_NEVER
  { "Neu aus Tag anlegen",
    "Create from tag",
    "Vytvořit z tagu" },  // STR_NEWTAG_BTN
  { "Spule aus Tag anlegen?",
    "Create spool from tag?",
    "Vytvořit cívku z tagu?" },  // STR_NEWTAG_TITLE
  { "Nenngewicht",
    "Label weight",
    "Hmotnost na štítku" },  // STR_NEWTAG_LABEL_W
  { "Spule angelegt!",
    "Spool created!",
    "Cívka vytvořena!" },  // STR_NEWTAG_OK

  { "Spoolman NFC (nativ)",
    "Spoolman NFC (native)",
    "Spoolman NFC (native)" },  // STR_TF_NATIVE
  { "Vom Server unterstützt",
    "Supported by the server",
    "Supported by the server" },  // STR_TF_NATIVE_SUB
  { "Spoolman hat seit Version 0.27 ein eigenes Tag-Modell, statt einer UID in "
    "einem Extra-Feld. Diese Zeile ist wählbar, sobald der Server es kann.\n\n"
    "Was es besser macht: eine Spule kann mehrere Tags tragen, ohne Liste in "
    "einem Textfeld. Ein Scan ist eine einzige Anfrage, die die Spule gleich "
    "mitliefert, statt Suche plus Nachprüfung. Und ein Tag, der schon an einer "
    "anderen Spule hängt, wird als solcher gemeldet statt still "
    "überschrieben.\n\n"
    "Die Extra-Felder bleiben trotzdem wählbar: SpoolLink, SpoolSense und "
    "FilaMan schreiben weiter ihre eigenen, und wer eines davon parallel "
    "betreibt, braucht es.",
    "Since version 0.27 Spoolman has a tag model of its own, instead of a UID "
    "in an extra field. This entry is selectable once the server has it.\n\n"
    "What it does better: a spool can hold several tags with no list squeezed "
    "into a text field. A scan is one request that returns the spool with it, "
    "rather than a search plus a verification pass. And a tag that already "
    "belongs to another spool is reported as such instead of being silently "
    "overwritten.\n\n"
    "The extra fields stay selectable regardless: SpoolLink, SpoolSense and "
    "FilaMan keep writing their own, and anyone running one of them alongside "
    "still needs it.",
    "Since version 0.27 Spoolman has a tag model of its own, instead of a UID "
    "in an extra field. This entry is selectable once the server has it.\n\n"
    "What it does better: a spool can hold several tags with no list squeezed "
    "into a text field. A scan is one request that returns the spool with it, "
    "rather than a search plus a verification pass. And a tag that already "
    "belongs to another spool is reported as such instead of being silently "
    "overwritten.\n\n"
    "The extra fields stay selectable regardless: SpoolLink, SpoolSense and "
    "FilaMan keep writing their own, and anyone running one of them alongside "
    "still needs it." },  // STR_TF_NATIVE_INFO
  { "extra.tag",
    "extra.tag",
    "extra.tag" },  // STR_TF_TAG
  { "Diese Waage, OpenSpoolman",
    "This scale, OpenSpoolman",
    "Tato váha, OpenSpoolman" },  // STR_TF_TAG_SUB
  { "Das Feld, das diese Waage seit jeher benutzt, und das auch OpenSpoolman "
    "und spoolnymous schreiben.\n\n"
    "Ein Wert pro Spule, kein Listenformat. Die Waage legt die UID so ab, wie "
    "sie sie liest - als reines Hex ohne Trenner, bei Bambu-Tags die tray_uuid. "
    "OpenSpoolman legt dort eine eigene UUID ab, die Feldbelegung ist also "
    "gleich, der Inhalt nicht zwingend.\n\n"
    "Die richtige Wahl, wenn nichts dagegen spricht.",
    "The field this scale has always used, and the one OpenSpoolman and "
    "spoolnymous write as well.\n\n"
    "One value per spool, no list format. The scale stores the UID the way it "
    "reads it, as plain hex without separators, and the tray_uuid for Bambu tags. OpenSpoolman "
    "puts a UUID of its own in there, so the field matches but the contents "
    "need not.\n\n"
    "The right choice unless something speaks against it.",
    "The field this scale has always used, and the one OpenSpoolman and "
    "spoolnymous write as well.\n\n"
    "One value per spool, no list format. The scale stores the UID the way it "
    "reads it, as plain hex without separators, and the tray_uuid for Bambu tags. OpenSpoolman "
    "puts a UUID of its own in there, so the field matches but the contents "
    "need not.\n\n"
    "The right choice unless something speaks against it." },  // STR_TF_TAG_INFO

  { "extra.nfc_id",
    "extra.nfc_id",
    "extra.nfc_id" },  // STR_TF_NFCID
  { "FilaMan, nfc2klipper, SpoolSense",
    "FilaMan, nfc2klipper, SpoolSense",
    "FilaMan, nfc2klipper, SpoolSense" },  // STR_TF_NFCID_SUB
  { "Das Feld, auf das sich FilaMan, nfc2klipper und SpoolSense geeinigt "
    "haben.\n\n"
    "Ein Wert pro Spule, kein Listenformat. Erwartet wird reines Hex in "
    "Großbuchstaben ohne Trenner - die Waage schreibt hier also "
    "04A1B2C3D4E5F6 statt 04:A1:B2:C3:D4:E5:F6, sonst finden die anderen "
    "Programme die UID nicht.\n\n"
    "Sinnvoll, wenn eines davon parallel auf dieselbe Spoolman-Datenbank "
    "zugreift.",
    "The field FilaMan, nfc2klipper and SpoolSense settled on.\n\n"
    "One value per spool, no list format. It expects plain uppercase hex "
    "without separators, so the scale writes 04A1B2C3D4E5F6 rather than "
    "04:A1:B2:C3:D4:E5:F6 - otherwise the other tools will not find the "
    "UID.\n\n"
    "Useful when one of them works on the same Spoolman database.",
    "The field FilaMan, nfc2klipper and SpoolSense settled on.\n\n"
    "One value per spool, no list format. It expects plain uppercase hex "
    "without separators, so the scale writes 04A1B2C3D4E5F6 rather than "
    "04:A1:B2:C3:D4:E5:F6 - otherwise the other tools will not find the "
    "UID.\n\n"
    "Useful when one of them works on the same Spoolman database." },  // STR_TF_NFCID_INFO

  { "extra.card_uids",
    "extra.card_uids",
    "extra.card_uids" },  // STR_TF_CARDUIDS
  { "SpoolLink, Snapmaker U1",
    "SpoolLink, Snapmaker U1",
    "SpoolLink, Snapmaker U1" },  // STR_TF_CARDUIDS_SUB
  { "Das Feld, das SpoolLink in der Snapmaker-Firmware und Spool Studio "
    "benutzen.\n\n"
    "Das einzige Extra-Feld, das eine Liste aufnimmt: mehrere UIDs, "
    "kommagetrennt, reines Hex in Großbuchstaben. Beim Snapmaker U1 ist das "
    "die Regel, weil eine Spule je einen Tag pro Flansch trägt und auf beide "
    "Seiten des Druckers passen muss.\n\n"
    "Von den Extra-Feldern lässt nur dieses die Option \"Mehrere Tags "
    "verknüpfen\" zu. Spoolman NFC kann das ebenfalls und braucht keinen "
    "Schalter dafür, weil mehrere Tags dort der Normalfall sind statt eines "
    "Formats in einem Textfeld. Wer die Wahl hat, nimmt Spoolman NFC - dieses "
    "Feld ist die richtige Wahl, wenn SpoolLink daneben laufen soll.",
    "The field SpoolLink in the Snapmaker firmware and Spool Studio use.\n\n"
    "The only extra field that holds a list: several UIDs, comma separated, "
    "plain uppercase hex. On the Snapmaker U1 that is the rule, because a "
    "spool carries one tag per flange so it fits either side of the "
    "printer.\n\n"
    "Of the extra fields only this one allows \"Link multiple tags\". Spoolman "
    "NFC can do it too and needs no switch, because several tags are the "
    "normal case there rather than a format squeezed into a text field. Given "
    "the choice, take Spoolman NFC - this field is the right one when "
    "SpoolLink is to run alongside.",
    "The field SpoolLink in the Snapmaker firmware and Spool Studio use.\n\n"
    "The only extra field that holds a list: several UIDs, comma separated, "
    "plain uppercase hex. On the Snapmaker U1 that is the rule, because a "
    "spool carries one tag per flange so it fits either side of the "
    "printer.\n\n"
    "Of the extra fields only this one allows \"Link multiple tags\". Spoolman "
    "NFC can do it too and needs no switch, because several tags are the "
    "normal case there rather than a format squeezed into a text field. Given "
    "the choice, take Spoolman NFC - this field is the right one when "
    "SpoolLink is to run alongside." },  // STR_TF_CARDUIDS_INFO
  { "Lade Spulen ...",
    "Loading spools ...",
    "Načítám cívky ..." },  // STR_LOADING_SPOOLS
  { "%d Spulen, sortiere ...",
    "%d spools, sorting ...",
    "%d cívek, řadím ..." },  // STR_LOADING_FILTER
  { "Dieser Bereich ist am Gerät abgeschaltet und wird deshalb nicht ausgeliefert.",
    "This section is disabled on the device, so it is not being served.",
    "Tato část je na zařízení vypnutá, proto se neposkytuje." },  // STR_W_OFF_BODY
  { "Daten, die diese Firmware nicht lesen kann",
    "Data this firmware cannot read",
    "Data, která tento firmware neumí přečíst" },  // STR_W_TAG_UNKNOWN
  { "SKU",
    "SKU",
    "SKU" },  // STR_W_TAG_SKU
  { "Düse",
    "Nozzle",
    "Tryska" },  // STR_W_TAG_NOZZLE
  { "Bett",
    "Bed",
    "Podložka" },  // STR_W_TAG_BED
  { "Gewicht",
    "Weight",
    "Hmotnost" },  // STR_W_TAG_WEIGHT
  { "Durchmesser",
    "Diameter",
    "Průměr" },  // STR_W_TAG_DIA
  { "Länge",
    "Length",
    "Délka" },  // STR_W_TAG_LENGTH
  { "Strom nicht trennen",
    "Do not cut the power",
    "Neodpojujte napájení" },  // STR_OTA_KEEP_POWER
  { "Zeitzone",
    "Time zone",
    "Časové pásmo" },  // STR_TZ_TITLE
  { "Gilt für jeden Zeitstempel des Geräts und für die Zählung der Trocknungstage. Kein Neustart nötig.",
    "Applies to every timestamp the device writes and to the drying day count. No restart needed.",
    "Platí pro každý časový údaj, který zařízení zapisuje, a pro počet dní od sušení. Restart není nutný." },  // STR_TZ_HINT

  { "Tag gefunden - mehrere Spulen",
    "Tag found - several spools",
    "Tag nalezen - více cívek" },  // STR_TAG_FOUND_DUP
  // ---- device name --------------------------------------------------
  { "Unbekannt",
    "Unknown",
    "Neznámý" },  // STR_STATUS_UNKNOWN
  { "Tag beschreiben?",
    "Write tag?",
    "Zapsat tag?" },  // STR_TW_ASK_TITLE
  { "Der Tag wird im Format %s beschrieben. Was jetzt darauf steht, geht verloren.",
    "The tag is written as %s. Whatever is on it now is lost.",
    "Tag se zapíše jako %s. Jeho dosavadní obsah se ztratí." },  // STR_TW_ASK_HINT
  { "Beschreiben",
    "Write",
    "Zapsat" },  // STR_TW_BTN_WRITE
  { "Nicht jetzt",
    "Not now",
    "Teď ne" },  // STR_TW_BTN_SKIP
  { "Tag beschrieben",
    "Tag written",
    "Tag zapsán" },  // STR_TW_OK
  { "Kein Tag auf dem Leser",
    "No tag on the reader",
    "Na čtečce není tag" },  // STR_TW_ERR_NO_TAG
  { "Dieser Tag ist nur lesbar",
    "This tag can only be read",
    "Tento tag lze jen číst" },  // STR_TW_ERR_NOT_NTAG
  { "Spule nicht abrufbar",
    "Spool could not be fetched",
    "Cívku se nepodařilo načíst" },  // STR_TW_ERR_BACKEND
  { "Der Tag ist zu klein für dieses Format. OpenSpool braucht einen NTAG215 mit 496 Byte, TigerTag mindestens einen NTAG213 mit 144 Byte. Die Spule ist trotzdem mit dem Tag verknüpft - sie wird also erkannt, der Tag trägt nur keine Daten.",
    "This tag is too small for the format. OpenSpool wants an NTAG215 with 496 bytes, TigerTag at least an NTAG213 with 144. The spool is linked to the tag all the same, so it is still recognised - the tag just carries no data.",
    "Tento tag je pro formát příliš malý. OpenSpool potřebuje NTAG215 s 496 bajty, TigerTag aspoň NTAG213 se 144. Cívka je s tagem přesto propojena a bude rozpoznána - tag jen nenese data." },  // STR_TW_ERR_SPACE
  { "Fehlgeschlagen - Tag still halten",
    "Failed - keep the tag still",
    "Nezdařilo se - držte tag v klidu" },  // STR_TW_ERR_WRITE

  // Results of a write or an erase
  { "Tag nicht beschrieben",
    "Tag not written",
    "Tag nezapsán" },  // STR_TW_FAILED
  { "Die Spulendaten stehen jetzt im Format %s auf dem Tag.",
    "The spool data is now on the tag, as %s.",
    "Data cívky jsou teď na tagu, jako %s." },  // STR_TW_OK_INFO
  { "Tag auch löschen?",
    "Erase the tag too?",
    "Smazat i tag?" },  // STR_TW_ERASE_ASK_TITLE
  { "Die Verknüpfung ist gelöst. Der Tag trägt die Spulendaten aber weiter.",
    "The link is gone. The tag still carries the spool data though.",
    "Propojení je zrušeno. Tag ale stále nese data cívky." },  // STR_TW_ERASE_ASK_HINT
  { "Löschen",
    "Erase",
    "Smazat" },  // STR_TW_BTN_ERASE
  { "Behalten",
    "Keep",
    "Ponechat" },  // STR_TW_BTN_KEEP
  { "Tag gelöscht",
    "Tag erased",
    "Tag smazán" },  // STR_TW_ERASED
  { "Der Tag ist leer und kann neu beschrieben werden.",
    "The tag is empty and ready to be written again.",
    "Tag je prázdný a připravený k novému zápisu." },  // STR_TW_ERASED_INFO
  { "Tag nicht gelöscht",
    "Tag not erased",
    "Tag nesmazán" },  // STR_TW_ERASE_FAILED
  { "OK",
    "OK",
    "OK" },  // STR_BTN_OK

  // Resetting the calibration, and the two refusals that keep a bad one from
  // being stored in the first place.
  { "Kalibrierung und Tara zurücksetzen?",
    "Reset calibration and tare?",
    "Resetovat kalibraci a táru?" },  // STR_CAL_RESET_CONFIRM
  { "Referenz: 10 - 20000 g",
    "Reference: 10 - 20000 g",
    "Reference: 10 - 20000 g" },  // STR_CAL_RANGE_ERR
  { LV_SYMBOL_WARNING "  Messwert unplausibel, nicht gespeichert",
    LV_SYMBOL_WARNING "  Reading implausible, not saved",
    LV_SYMBOL_WARNING "  Nevěrohodná hodnota, neuloženo" },  // STR_CAL_IMPLAUSIBLE

  // ---- Writing a tag after a link ----
  { "Tags schreiben",
    "Write tags",
    "Zapisovat tagy" },  // STR_TW_OPT_ASK
  { "Was nach dem Verknüpfen einer Spule mit dem Tag geschieht. Beim Schreiben wird der ganze Tag ersetzt, sein bisheriger Inhalt geht verloren.\n\nAus: Nur die UID wird mit der Spule verknüpft, der Tag bleibt, wie er ist. Schreiben geht weiter über die Tag-Ansicht.\n\nFragen: Die Waage fragt jedes Mal.\n\nImmer: ohne Rückfrage, gemeldet wird nur das Ergebnis. Bei einem Tag mit Daten eines Herstellers fragt sie trotzdem, einen TigerTag ab Werk beschreibt sie gar nicht.\n\nWelcher Tag für welches Format reicht, steht unter Format. Bambu-Tags lassen sich nicht beschreiben.",
    "What happens to the tag once a spool is linked. Writing replaces the whole tag; whatever is on it now is lost.\n\nOff: only the UID is bound to the spool, the tag stays as it is. Writing is still available in the tag view.\n\nAsk: the scale asks every time.\n\nAlways: no question, only the result is reported. A tag holding a maker's data is still asked about, and a factory TigerTag is never written.\n\nWhich tag suits which format is under Format. Bambu tags cannot be written at all.",
    "Co se stane s tagem po propojení cívky. Zápis nahradí celý tag, jeho dosavadní obsah se ztratí.\n\nVyp: s cívkou se propojí jen UID, tag zůstane, jak je. Zapisovat lze dál v zobrazení tagu.\n\nPtát se: váha se zeptá pokaždé.\n\nVždy: bez dotazu, hlásí se jen výsledek. U tagu s daty výrobce se přesto zeptá a tovární TigerTag nepřepíše vůbec.\n\nKterý tag stačí pro který formát, najdete pod Formát. Tagy Bambu zapisovat nelze." },  // STR_TW_OPT_ASK_INFO
  { "Format",
    "Format",
    "Formát" },  // STR_TW_OPT_FMT
  { "Kein Material passte - Filter aufgehoben",
    "No material matched - filter dropped",
    "Žádný materiál neodpovídá - filtr zrušen" },  // STR_LIST_MAT_IGNORED
  { "Bei Abweichung fragen",
    "Ask on a mismatch",
    "Ptát se při neshodě" },  // STR_TW_OPT_MISM
  { "Wenn der Tag nicht zur Spule passt",
    "When the tag disagrees with the spool",
    "Když tag neodpovídá cívce" },  // STR_TW_OPT_MISM_SUB
  { "Trägt der Tag ein anderes Material, eine andere Marke oder eine deutlich "
    "andere Farbe als die verknüpfte Spule, bietet die Waage an, ihn neu zu "
    "beschreiben. Verglichen wird nur der Inhalt, nicht das Format. Aus "
    "bleibt der Tag unangetastet.",
    "If the tag carries a different material, brand or a clearly different "
    "colour than the spool it is bound to, the scale offers to write it again. "
    "Only the contents are compared, not the format. Off leaves the tag "
    "untouched.",
    "Nese-li tag jiný materiál, značku nebo zřetelně jinou barvu než cívka, ke které patří, váha nabídne nový zápis. Porovnává se jen obsah, ne formát. Vyp nechá tag beze změny." },  // STR_TW_OPT_MISM_INFO
  { "Tag weicht ab",
    "Tag disagrees",
    "Tag nesouhlasí" },  // STR_TW_MISM_TITLE
  { "%s",
    "%s",
    "%s" },  // STR_TW_MISM_HINT
  { "Neu beschreiben",
    "Write again",
    "Zapsat znovu" },  // STR_TW_BTN_REWRITE
  { "Tag",
    "Tag",
    "Tag" },  // STR_TW_MISM_TAG
  { "App",
    "App",
    "Aplikace" },  // STR_TW_MISM_SERVER
  { ", %u Byte",
    ", %u bytes",
    ", %u bajtů" },  // STR_W_TAG_KIND_BYTES
  { "Gebunden über: %s",
    "Bound through: %s",
    "Propojeno přes: %s" },  // STR_UNLINK_SOURCES
  { "Aus",
    "Off",
    "Vyp" },  // STR_TW_MODE_OFF
  { "Fragen",
    "Ask",
    "Ptát se" },  // STR_TW_MODE_ASK
  { "Immer",
    "Always",
    "Vždy" },  // STR_TW_MODE_ALWAYS

  // ---- Hardware self diagnosis -----------------------------------------
  { "  -  antippen",
    "  -  tap for help",
    "  -  klepněte pro nápovědu" },  // STR_DIAG_TAP
  { "Später",
    "Later",
    "Později" },  // STR_DIAG_BTN_LATER
  { "Erneut prüfen",
    "Check again",
    "Zkontrolovat znovu" },  // STR_DIAG_BTN_RECHECK

  { "Kein Modul am I2C-Bus",
    "Nothing on the I2C bus",
    "Na sběrnici I2C nic není" },  // STR_DIAG_BUS_EMPTY_BANNER
  { "Kein Modul am I2C-Bus",
    "Nothing on the I2C bus",
    "Na sběrnici I2C nic není" },  // STR_DIAG_BUS_EMPTY_TITLE
  { "Weder der NFC-Reader noch der Waagen-ADC antworten.\n\n"
    "Das 7-polige Kabel muss bündig links in der 8-poligen I/O-Buchse sitzen. "
    "Ein Pin daneben und beide Module sind stromlos.\n\n"
    "Prüfe Pin 1 (5V, rot), Pin 2 (GND, schwarz), Pin 3 (SDA, gelb) und "
    "Pin 4 (SCL, grün).",
    "Neither the NFC reader nor the scale ADC answers.\n\n"
    "The 7 pin cable has to sit flush to the left in the 8 pin I/O socket. "
    "One pin off and both modules are unpowered.\n\n"
    "Check pin 1 (5V, red), pin 2 (GND, black), pin 3 (SDA, yellow) and "
    "pin 4 (SCL, green).",
    "Neodpovídá ani čtečka NFC, ani převodník váhy.\n\n7pinový kabel musí v 8pinové zásuvce I/O sedět zarovnaný vlevo. Posun o jeden pin a oba moduly jsou bez napájení.\n\nZkontrolujte pin 1 (5V, červený), pin 2 (GND, černý), pin 3 (SDA, žlutý) a pin 4 (SCL, zelený)." },  // STR_DIAG_BUS_EMPTY_TEXT

  { "Waagen-ADC fehlt (NAU7802)",
    "Scale ADC missing (NAU7802)",
    "Chybí převodník váhy (NAU7802)" },  // STR_DIAG_NAU_MISSING_BANNER
  { "Waagen-ADC fehlt",
    "Scale ADC missing",
    "Chybí převodník váhy" },  // STR_DIAG_NAU_MISSING_TITLE
  { "Die NAU7802 antwortet nicht auf 0x2A. Der NFC-Reader schon, SDA und SCL "
    "sind also grundsätzlich in Ordnung.\n\n"
    "Prüfe VIN, GND, SDA und SCL an der NAU7802.\n\n"
    "Bei fertigen STEMMA-QT-Kabeln von Drittanbietern stimmt die "
    "Pinreihenfolge oft nicht mit der des WT32-Kabels überein.\n\n"
    "Ist dieses Gerät bewusst ohne Waage gebaut, schalte sie unter "
    "Einstellungen > Spulen & Waage ab - dann verschwindet diese Meldung.",
    "The NAU7802 does not answer on 0x2A. The NFC reader does, so SDA and SCL "
    "are basically fine.\n\n"
    "Check VIN, GND, SDA and SCL on the NAU7802.\n\n"
    "On third party STEMMA QT cables the pin order often does not match the "
    "WT32 cable.\n\n"
    "If this device was deliberately built without a scale, switch it off "
    "under Settings > Spools & scale and this finding goes away.",
    "NAU7802 neodpovídá na adrese 0x2A. Čtečka NFC ano, SDA a SCL jsou tedy v zásadě v pořádku.\n\nZkontrolujte VIN, GND, SDA a SCL na NAU7802.\n\nU kabelů STEMMA QT jiných výrobců často nesedí pořadí pinů s kabelem WT32.\n\nPokud bylo zařízení záměrně postaveno bez váhy, vypněte ji v Nastavení > Cívky a váha a toto hlášení zmizí." },  // STR_DIAG_NAU_MISSING_TEXT

  { "NFC-Reader fehlt (PN532)",
    "NFC reader missing (PN532)",
    "Chybí čtečka NFC (PN532)" },  // STR_DIAG_PN532_MISSING_BANNER
  { "NFC-Reader fehlt",
    "NFC reader missing",
    "Chybí čtečka NFC" },  // STR_DIAG_PN532_MISSING_TITLE
  { "Der PN532 antwortet nicht auf 0x24. Der Waagen-ADC schon, SDA und SCL "
    "sind also grundsätzlich in Ordnung.\n\n"
    "Prüfe zuerst die beiden DIP-Schalter auf dem Modul: für I2C muss "
    "SW1 = ON und SW2 = OFF stehen. In der HSU- oder SPI-Stellung meldet sich "
    "der Chip auf dem I2C-Bus überhaupt nicht - genau dieses Bild.\n\n"
    "Sonst braucht der PN532 5V von Pin 1 des I/O-Kabels. Schließe ihn nicht "
    "über den STEMMA-QT-Durchgang der NAU7802 an - der führt nur 3,3V.",
    "The PN532 does not answer on 0x24. The scale ADC does, so SDA and SCL "
    "are basically fine.\n\n"
    "Check the two DIP switches on the module first: I2C needs SW1 = ON and "
    "SW2 = OFF. Set to HSU or SPI the chip does not answer on the I2C bus at "
    "all - which is exactly what is happening here.\n\n"
    "Otherwise the PN532 needs 5V from pin 1 of the I/O cable. Do not daisy "
    "chain it through the NAU7802 STEMMA QT passthrough - that one only "
    "carries 3.3V.",
    "PN532 neodpovídá na adrese 0x24. Převodník váhy ano, SDA a SCL jsou tedy v zásadě v pořádku.\n\nNejprve zkontrolujte dva přepínače DIP na modulu: I2C vyžaduje SW1 = ON a SW2 = OFF. V režimu HSU nebo SPI čip na sběrnici I2C vůbec neodpovídá - přesně to se tu děje.\n\nJinak PN532 potřebuje 5V z pinu 1 kabelu I/O. Nenapájejte jej přes průchozí konektor STEMMA QT na NAU7802 - ten vede jen 3,3V." },  // STR_DIAG_PN532_MISSING_TEXT

  { "NFC-Reader antwortet nicht",
    "NFC reader does not answer",
    "Čtečka NFC neodpovídá" },  // STR_DIAG_PN532_MUTE_BANNER
  { "NFC-Reader meldet sich nicht",
    "NFC reader stays silent",
    "Čtečka NFC mlčí" },  // STR_DIAG_PN532_MUTE_TITLE
  { "Der PN532 bestätigt 0x24, beantwortet aber keinen Befehl. Er steht damit "
    "auf I2C - sonst würde er sich gar nicht melden - und SDA und SCL "
    "stimmen ebenfalls.\n\n"
    "Prüfe zuerst die beiden DIP-Schalter: für I2C muss SW1 = ON und SW2 = OFF "
    "stehen. Ein Schalter zwischen zwei Stellungen ist die häufigste Ursache.\n\n"
    "Prüfe dann die 5V an Pin 1. Zu wenig Spannung lässt den Chip sich am Bus "
    "melden, ohne dass er arbeiten kann.\n\n"
    "Einen Reset zum Ziehen gibt es hier nicht: der orange RST-Draht liegt auf "
    "einem Ausgang des Moduls statt auf dessen Reset-Eingang. Aus- und wieder "
    "einstecken ist der einzige harte Reset.",
    "The PN532 acknowledges 0x24 but answers no command. That means it is set "
    "to I2C - it would not answer at all otherwise - and SDA and SCL are "
    "right too.\n\n"
    "Check the two DIP switches first: I2C needs SW1 = ON and SW2 = OFF. A "
    "switch resting between positions is the most common cause.\n\n"
    "Then check the 5V on pin 1. Too little supply lets the chip announce "
    "itself on the bus without being able to work.\n\n"
    "There is no reset to pull here: the orange RST wire sits on an output of "
    "the module rather than its reset input. Unplugging and replugging is the "
    "only hard reset there is.",
    "PN532 potvrdí adresu 0x24, ale na žádný příkaz neodpoví. Je tedy nastavena na I2C - jinak by neodpověděla vůbec - a SDA i SCL jsou v pořádku.\n\nNejprve zkontrolujte oba přepínače DIP: I2C vyžaduje SW1 = ON a SW2 = OFF. Nejčastější příčinou je přepínač mezi polohami.\n\nPak zkontrolujte 5V na pinu 1. Při slabém napájení se čip na sběrnici ohlásí, ale nedokáže pracovat.\n\nReset tu vyvolat nelze: oranžový vodič RST vede na výstup modulu, ne na jeho reset. Jediný tvrdý reset je odpojit a znovu připojit." },  // STR_DIAG_PN532_MUTE_TEXT

  { "Nicht kalibriert: Gewicht stimmt nicht",
    "Not calibrated: weight is wrong",
    "Nekalibrováno: hmotnost nesedí" },  // STR_DIAG_UNCAL_BANNER
  { "Waage nicht kalibriert",
    "Scale not calibrated",
    "Váha není kalibrována" },  // STR_DIAG_UNCAL_TITLE
  { "Ohne Kalibrierung stimmt das Gewicht nicht: Es kann viel zu klein oder "
    "zu groß sein und schwanken. Das ist normal, kein Defekt und kein "
    "Verkabelungsfehler.\n\n"
    "Lege ein bekanntes Gewicht auf und kalibriere die Waage. Speichere bis "
    "dahin kein Gewicht im Inventar.\n\n"
    "Erst wenn das Gewicht nach der Kalibrierung noch falsch ist oder stark "
    "schwankt, lohnt sich die Fehlersuche.",
    "Without calibration the weight is wrong: it can be far too small or too "
    "large, and it may jump around. That is normal, not a defect and not a "
    "wiring mistake.\n\n"
    "Place a known weight on it and calibrate the scale. Until then, do not "
    "save a weight to your inventory.\n\n"
    "Only if the weight is still wrong or jumps a lot after calibrating is it "
    "worth looking for a fault.",
    "Bez kalibrace je hmotnost chybná: může být příliš malá i příliš velká a může skákat. To je normální, nejde o vadu ani chybu zapojení.\n\nPoložte známé závaží a váhu kalibrujte. Do té doby neukládejte hmotnost do inventáře.\n\nTeprve když je hmotnost i po kalibraci chybná nebo silně skáče, má smysl hledat závadu." },  // STR_DIAG_UNCAL_TEXT

  { "Wägezelle verpolt (A+/A-)",
    "Load cell reversed (A+/A-)",
    "Tenzometr přepólován (A+/A-)" },  // STR_DIAG_INVERTED_BANNER
  { "Wägezelle verpolt",
    "Load cell reversed",
    "Tenzometr přepólován" },  // STR_DIAG_INVERTED_TITLE
  { "Die Waage liest bei leerer Plattform stark negativ und hat seit dem Start "
    "nie ein positives Gewicht gesehen. Auflegen macht die Zahl kleiner statt "
    "größer.\n\n"
    "Tausche an der NAU7802 die beiden Signaladern: A+ (weiß) und A- (grün).\n\n"
    "Danach neu tarieren und kalibrieren.",
    "The scale reads far below zero with an empty platform and has never seen "
    "a positive weight since it started. Loading it makes the number go down "
    "instead of up.\n\n"
    "Swap the two signal wires on the NAU7802: A+ (white) and A- (green).\n\n"
    "Then tare and calibrate again.",
    "Váha ukazuje s prázdnou plochou hluboko pod nulou a od startu neviděla kladnou hmotnost. Při zatížení číslo klesá místo stoupá.\n\nProhoďte dva signálové vodiče na NAU7802: A+ (bílý) a A- (zelený).\n\nPak znovu vytárujte a kalibrujte." },  // STR_DIAG_INVERTED_TEXT

  { "Wägezelle unruhig",
    "Load cell unstable",
    "Tenzometr nestabilní" },  // STR_DIAG_NOISY_BANNER
  { "Wägezelle unruhig",
    "Load cell unstable",
    "Tenzometr nestabilní" },  // STR_DIAG_NOISY_TITLE
  { "Der Messwert schwankt dauerhaft um mehr als %d g, obwohl auf der "
    "Plattform nichts bewegt wird.\n\n"
    "Das ist typisch für eine lose Ader an der NAU7802. Prüfe E+ (rot), "
    "E- (schwarz), A+ (weiß) und A- (grün) auf kalte Lötstellen.\n\n"
    "Prüfe außerdem, ob ein Kabel gegen die Wiegeplattform drückt.",
    "The reading keeps swinging by more than %d g although nothing on the "
    "platform is moving.\n\n"
    "That is typical for a loose wire on the NAU7802. Check E+ (red), "
    "E- (black), A+ (white) and A- (green) for cold solder joints.\n\n"
    "Also check whether a cable is pressing against the weighing platform.",
    "Hodnota kolísá o více než %d g, i když se na ploše nic nehýbe.\n\nTo je typické pro uvolněný vodič na NAU7802. Zkontrolujte E+ (červený), E- (černý), A+ (bílý) a A- (zelený), zda nemají studené spoje.\n\nZkontrolujte také, zda na vážní plochu netlačí kabel." },  // STR_DIAG_NOISY_TEXT

  { "So kalibrierst du",
    "How to calibrate",
    "Jak kalibrovat" },  // STR_CAL_HELP_TITLE
  { "1. Plattform leer räumen und auf Nullen drücken. Die Anzeige muss auf 0 gehen.\n\n"
    "2. Ein Gewicht auflegen, das du genau kennst. Ideal sind etwa 1000 g - "
    "eine volle Spule, auf einer Küchenwaage nachgewogen, reicht völlig.\n\n"
    "3. Dieses Gewicht in Gramm eintippen und auf Berechnen drücken.\n\n"
    "Je genauer das Referenzgewicht, desto genauer misst die Waage danach.",
    "1. Clear the platform and press Zero. The reading has to go to 0.\n\n"
    "2. Place a weight you know exactly. Around 1000 g is ideal - a full spool "
    "checked on a kitchen scale is plenty.\n\n"
    "3. Type that weight in grams and press Calculate.\n\n"
    "The more precise the reference weight, the more accurate the scale is "
    "afterwards.",
    "1. Vyprázdněte plochu a stiskněte Nula. Hodnota musí jít na 0.\n\n2. Položte závaží, jehož hmotnost přesně znáte. Ideální je kolem 1000 g - plná cívka zvážená na kuchyňské váze stačí.\n\n3. Zadejte tuto hmotnost v gramech a stiskněte Vypočítat.\n\nČím přesnější referenční závaží, tím přesnější je pak váha." },  // STR_CAL_HELP_TEXT

  // ---- PN532 reset line, the optional hardware modification ----
  { "Hardware-Umbau möglich",
    "A hardware change is available",
    "Je k dispozici úprava hardwaru" },  // STR_NFCRST_HINT_TITLE
  { "Der NFC-Leser dieser Waage musste schon einmal neu gestartet werden.\n\n"
    "Dagegen gibt es einen optionalen Umbau: der orange RST-Draht gehört auf "
    "RSTPDN. Dann kann die Waage den Leser wirklich zurücksetzen.\n\n"
    "Anleitung in der Doku unter Verkabelung. Prüfen danach unter "
    "System > NFC-Reset prüfen. Es geht nichts kaputt, wenn du es lässt.",
    "The NFC reader on this scale has had to be restarted at least once.\n\n"
    "There is an optional change against it: the orange RST wire belongs on "
    "RSTPDN. The scale can then genuinely reset the reader.\n\n"
    "Guide in the docs under Wiring. Check afterwards under System > Check NFC "
    "reset. Nothing breaks if you leave it.",
    "Čtečku NFC na této váze bylo nutné aspoň jednou restartovat.\n\nExistuje volitelná úprava: oranžový vodič RST patří na RSTPDN. Váha pak umí čtečku skutečně resetovat.\n\nNávod je v dokumentaci v části Zapojení. Poté zkontrolujte v Systém > Zkontrolovat reset NFC. Pokud to necháte být, nic se nerozbije." },  // STR_NFCRST_HINT_TEXT
  { "Später",
    "Later",
    "Později" },  // STR_NFCRST_LATER
  { "Nicht mehr anzeigen",
    "Do not show again",
    "Už nezobrazovat" },  // STR_NFCRST_NEVER

  { "NFC-Reset prüfen",
    "Check NFC reset",
    "Zkontrolovat reset NFC" },  // STR_NFCRST_ROW
  { "Nach dem Umlöten",
    "After the rewiring",
    "Po přepojení" },  // STR_NFCRST_ROW_SUB
  { "Leitung geprüft, aktiv",
    "Line verified, in use",
    "Linka ověřena, používá se" },  // STR_NFCRST_ROW_DONE
  { "Reset-Leitung sitzt",
    "Reset line is there",
    "Resetovací linka funguje" },  // STR_NFCRST_OK_TITLE
  { "Der Leser hat auf die Leitung reagiert. Ab dem nächsten Start benutzt "
    "die Waage den Hardware-Reset.",
    "The reader responded to the line. From the next start the scale uses the "
    "hardware reset.",
    "Čtečka na linku zareagovala. Od příštího startu váha používá hardwarový reset." },  // STR_NFCRST_OK_TEXT
  { "Keine Wirkung",
    "No effect",
    "Bez účinku" },  // STR_NFCRST_FAIL_TITLE
  { "Der Leser hat nichts gemerkt: Der orange Draht liegt noch auf dem alten "
    "Pad, oder die Lötstelle hat keinen Kontakt. Die Waage arbeitet weiter wie bisher.",
    "The reader did not notice: the orange wire is still on the old pad, or "
    "the joint is not making contact. The scale carries on as before.",
    "Čtečka nic nezaznamenala: oranžový vodič je stále na staré plošce, nebo spoj nevede. Váha pracuje dál jako dosud." },  // STR_NFCRST_FAIL_TEXT

  // ── A link that could not use the selected source ──
  { "Tag-Quelle nicht verfügbar",
    "Tag source unavailable",
    "Zdroj tagů není k dispozici" },  // STR_TF_NOREL_TITLE
  { "Dieser Spoolman hat noch keine eigene Tag-Relation - die gibt es erst ab "
    "v0.27. Als Quelle sind aber die nativen Tags gewählt.\n\n"
    "Der Tag wurde deshalb in das Extra-Feld tag geschrieben. Die Spule wird "
    "damit gefunden, nur nicht auf dem schnellsten Weg.\n\n"
    "Dauerhaft besser: Spoolman auf v0.27 oder neuer aktualisieren. Dann zieht "
    "die Waage die Bindung beim nächsten Verknüpfen von selbst in die Relation "
    "um.",
    "This Spoolman has no tag relation of its own yet - that arrives in v0.27. "
    "The selected source is native tags all the same.\n\n"
    "The tag went into the extra field tag instead. The spool is found by it, "
    "just not by the fastest route.\n\n"
    "Better for good: update Spoolman to v0.27 or newer. The scale then moves "
    "the binding into the relation by itself, on the next link.",
    "Tag byl zapsán do pole navíc, protože server zatím nemá vlastní vazbu tagů. Cívka se podle něj najde, jen ne nejrychlejší cestou." },  // STR_TF_NOREL_TEXT

  // ── The tag on the other flange ──
  { "Zweiten Tag abfragen",
    "Ask for a second tag",
    "Ptát se na druhý tag" },  // STR_TAG2_ASK
  { "Nach dem Verknüpfen",
    "Right after a link",
    "Hned po propojení" },  // STR_TAG2_ASK_SUB
  { "An: nach jedem erfolgreichen Verknüpfen fragt die Waage nach einem "
    "zweiten Tag. Spule umdrehen, Tag auflegen, fertig - er geht an dieselbe "
    "Spule wie der erste.\n\n"
    "Der Wunsch dahinter war ein zweiter Leser, einer je Gehäuseseite. Das "
    "gibt die Hardware nicht her, also macht hier ein Ablauf, was sonst ein "
    "Bauteil täte.\n\n"
    "Bei einer Bambu-Spule tragen beide Chips dieselbe tray_uuid, die zweite "
    "Chip-UID käme also ohnehin irgendwann dazu. Die Frage sagt nur, wann der "
    "Moment dafür ist. Zwei NTAGs teilen dagegen gar nichts, und ohne die "
    "Frage müsste die Spule ein zweites Mal von Hand gesucht werden.\n\n"
    "Die Zeile erscheint nur, wo die gewählte Quelle mehr als einen Tag halten "
    "kann. Ob der zweite Tag auch beschrieben wird, entscheidet weiterhin die "
    "Einstellung „Beim Verknüpfen schreiben“.",
    "On: after every successful link the scale asks for a second tag. Turn the "
    "spool over, put the tag on the reader, done - it goes to the same spool "
    "as the first one.\n\n"
    "What was asked for was a second reader, one per side of the case. The "
    "hardware has one, so here a flow does what a part would have done.\n\n"
    "On a Bambu spool both chips carry the same tray uuid, so the second chip "
    "uid would turn up eventually anyway. The question only says when that "
    "moment is. Two NTAGs share nothing at all, and without it the spool has "
    "to be looked up by hand a second time.\n\n"
    "The row only appears where the selected source can hold more than one "
    "tag. Whether the second tag is written as well is still decided by the "
    "\"Write when linking\" setting.",
    "Zap: po každém úspěšném propojení se váha zeptá na druhý tag. Otočte cívku, přiložte tag ke čtečce, hotovo - patří ke stejné cívce jako první.\n\nOriginální cívky mají často tag na každé straně a aplikace si pamatuje oba.\n\nU cívky Bambu nesou oba čipy stejné tray uuid, druhý čip by se tedy časem objevil i tak. Dotaz jen určí, kdy to bude. Dva tagy NTAG nemají nic společného a bez dotazu by se cívka musela vyhledat ručně podruhé.\n\nZda se zapíše i druhý tag, dál rozhoduje nastavení „Zapisovat tagy“." },  // STR_TAG2_ASK_INFO
  { "Zweiter Tag",
    "Second tag",
    "Druhý tag" },  // STR_TAG2_TITLE
  { "Spule umdrehen und den zweiten Tag auflegen",
    "Turn the spool over and place the second tag",
    "Otočte cívku a přiložte druhý tag" },  // STR_TAG2_PROMPT
  { "Schließt in %d s",
    "Closes in %d s",
    "Zavře se za %d s" },  // STR_TAG2_CLOSES_IN
  { "Fertig",
    "Done",
    "Hotovo" },  // STR_TAG2_BTN_DONE
  { "Zweiter Tag verknüpft",
    "Second tag linked",
    "Druhý tag propojen" },  // STR_TAG2_LINKED

  // ── A device built without a load cell ──
  { "Keine Waage angeschlossen",
    "No scale connected",
    "Není připojena váha" },  // STR_NO_SCALE
  { "Waage vorhanden",
    "Scale fitted",
    "Váha osazena" },  // STR_SCALE_FITTED
  { "An: das Gerät hat eine Wiegezelle und verhält sich wie bisher.\n\n"
    "Aus: der ganze Waagenteil verschwindet. Der NAU7802 wird beim Start gar "
    "nicht erst gesucht, der Hauptbildschirm zeigt statt der Gewichte einen "
    "Hinweis und trägt an der Stelle von TARE nichts mehr, der Knopf "
    "\"Gewicht updaten\" wird zum Lagerort-Knopf, und Kalibrierung und "
    "Beutelgewicht verschwinden aus diesem Menü.\n\n"
    "Gedacht für ein Gerät, das nur aus Display und Leser gebaut ist: Tag "
    "auflegen, Spule sehen, Lagerort und Drucker zuordnen. Ohne diesen "
    "Schalter meldet so ein Gerät dauerhaft einen Defekt, den es nicht hat."
    "\n\n"
    "Die Umstellung braucht einen Neustart.",
    "On: the device has a load cell and behaves exactly as before.\n\n"
    "Off: the whole weighing side disappears. The NAU7802 is not even looked "
    "for at startup, the main screen carries a note instead of the weights and "
    "nothing where TARE used to be, the \"Update weight\" button becomes the "
    "location button, and calibration and bag weight leave this menu.\n\n"
    "Meant for a device built from display and reader alone: hold a tag "
    "against it, see the spool, give it a location and a printer. Without this "
    "switch such a device reports a fault it does not have, for good.\n\n"
    "Changing it needs a restart.",
    "Zap: zařízení má tenzometr a chová se přesně jako dosud.\n\nVyp: celá vážicí část zmizí. NAU7802 se při startu ani nehledá, hlavní obrazovka místo hmotností ukazuje poznámku a tam, kde bylo TARE, nic není, tlačítko „Uložit hmotnost“ se změní na tlačítko umístění a kalibrace a hmotnost sáčku z této nabídky zmizí.\n\nUrčeno pro zařízení jen z displeje a čtečky: přiložte tag, uvidíte cívku, přiřadíte jí umístění. Bez tohoto přepínače by takové zařízení trvale hlásilo závadu, kterou nemá.\n\nZměna vyžaduje restart." },  // STR_SCALE_FITTED_INFO
  { "Tags | Lagerort | Mehr",
    "Tags | Location | More",
    "Tagy | Umístění | Více" },  // STR_TILE_SCALE_SUB_OFF

  { "Passwort",
    "Password",
    "Heslo" },  // STR_WEB_PASS
  { "Passwort nötig: beliebiger Benutzername, das Sync-Passwort der Waage.",
    "Password required: any user name, the scale's sync password.",
    "Vyžadováno heslo: libovolné uživatelské jméno, heslo synchronizace váhy." },  // STR_W_AUTH_NEEDED
  { "Diese Adresse gehört nicht zur Waage. Bitte über die IP-Adresse oder den "
    "Gerätenamen aufrufen.",
    "This address does not belong to the scale. Open it by IP address or by "
    "its device name.",
    "Tato adresa nepatří váze. Otevřete ji přes IP adresu nebo název zařízení." },  // STR_W_BAD_HOST
  { "Anfrage von einer fremden Seite abgelehnt.",
    "Request from a foreign page refused.",
    "Požadavek z cizí stránky odmítnut." },  // STR_W_BAD_ORIGIN
  { "Beide Tags gehören jetzt zu dieser Spule.",
    "Both tags now belong to this spool.",
    "Oba tagy teď patří k této cívce." },  // STR_TAG2_LINKED_INFO
  { "Zweiter Tag nicht verknüpft",
    "Second tag not linked",
    "Druhý tag nepropojen" },  // STR_TAG2_FAILED
  { "Spule #%d verliert den Tag.",
    "Spool #%d loses the tag.",
    "Cívka #%d o tag přijde." },  // STR_TAGMOVE_HINT
  { "Umhängen",
    "Move",
    "Přesunout" },  // STR_TAGMOVE_BTN
  { "Umhängen fehlgeschlagen",
    "Move failed",
    "Přesun se nezdařil" },  // STR_TAGMOVE_FAILED
  { "Hängt an:",
    "On spool:",
    "Na cívce:" },  // STR_TAGMOVE_FROM
  { "Umhängen zu:",
    "Move to:",
    "Přesunout na:" },  // STR_TAGMOVE_TO
  { "%d Min",
    "%d min",
    "%d min" },  // STR_MINUTES_FMT
  { "%.0f g neu",
    "%.0f g new",
    "%.0f g nová" },  // STR_NEW_SPOOL_WEIGHT_FMT
  { "Diff",
    "Diff",
    "Rozdíl" },  // STR_LBL_DIFF_CAP
  { "WLAN ändern",
    "Change WiFi",
    "Změnit Wi-Fi" },  // STR_BTN_WIFI_CHANGE
  { "Per Handy einrichten",
    "Set up by phone",
    "Nastavit telefonem" },  // STR_BTN_WIFI_PORTAL
  { "WLAN per Handy einrichten",
    "Set up WiFi by phone",
    "Nastavit Wi-Fi telefonem" },  // STR_PORTAL_TITLE
  { "WLAN beitreten",
    "Join the WiFi",
    "Připojte se k Wi-Fi" },  // STR_PORTAL_STEP_JOIN
  { "Seite öffnen",
    "Open the page",
    "Otevřete stránku" },  // STR_PORTAL_STEP_OPEN
  { "WLAN: %s",
    "WiFi: %s",
    "Wi-Fi: %s" },  // STR_PORTAL_NET_FMT
  { "Passwort: %s",
    "Password: %s",
    "Heslo: %s" },  // STR_PORTAL_PASS_FMT
  { "Öffnet sich meist von selbst",
    "Usually opens by itself",
    "Obvykle se otevře sama" },  // STR_PORTAL_OPENS_ITSELF
  { "Meldet das Handy \"kein Internet\", verbunden bleiben.",
    "If the phone reports \"no internet\", stay connected.",
    "Pokud telefon hlásí „bez internetu“, zůstaňte připojeni." },  // STR_PORTAL_ANDROID_HINT
  { "Warte auf Eingabe am Handy...",
    "Waiting for the phone...",
    "Čekám na telefon..." },  // STR_PORTAL_WAITING
  { "Daten empfangen, verbinde gleich...",
    "Received, connecting in a moment...",
    "Přijato, za chvíli se připojím..." },  // STR_PORTAL_RECEIVED
  { LV_SYMBOL_WARNING "  Das WLAN der Waage konnte nicht starten.",
    LV_SYMBOL_WARNING "  The scale's WiFi could not start.",
    LV_SYMBOL_WARNING "  Wi-Fi váhy se nepodařilo spustit." },  // STR_PORTAL_START_FAILED
  { "Wähle das WLAN, mit dem sich die Waage verbinden soll.",
    "Choose the WiFi network the scale should join.",
    "Vyberte Wi-Fi síť, ke které se má váha připojit." },  // STR_PORTAL_PAGE_INTRO
  { "Netzwerk",
    "Network",
    "Síť" },  // STR_PORTAL_PAGE_NETWORK
  { "Bitte wählen",
    "Please choose",
    "Vyberte prosím" },  // STR_PORTAL_PAGE_CHOOSE
  { "Oder Namen eingeben (verstecktes Netz)",
    "Or type its name (hidden network)",
    "Nebo zadejte název (skrytá síť)" },  // STR_PORTAL_PAGE_OTHER
  { "Passwort",
    "Password",
    "Heslo" },  // STR_PORTAL_PAGE_PASS
  { "Verbinden",
    "Connect",
    "Připojit" },  // STR_PORTAL_PAGE_SUBMIT
  { "Die Waage verbindet sich jetzt mit %s. Das Ergebnis erscheint auf ihrem Display, dieses WLAN schaltet sich dabei ab.",
    "The scale is now connecting to %s. The result appears on its display, and this WiFi network switches off.",
    "Váha se teď připojuje k %s. Výsledek se objeví na jejím displeji a tato Wi-Fi síť se vypne." },  // STR_PORTAL_PAGE_DONE
  { "Bitte ein Netzwerk wählen oder seinen Namen eingeben (höchstens 32 Zeichen).",
    "Please choose a network or type its name (32 characters at most).",
    "Vyberte síť nebo zadejte její název (nejvýše 32 znaků)." },  // STR_PORTAL_PAGE_ERR_SSID
  { "Das Passwort hat 8 bis 64 Zeichen, bei einem offenen Netz bleibt es leer.",
    "The password has 8 to 64 characters, or stays empty for an open network.",
    "Heslo má 8 až 64 znaků, nebo zůstane prázdné u otevřené sítě." },  // STR_PORTAL_PAGE_ERR_PASS
  { "Speichern fehlgeschlagen",
    "Saving failed",
    "Uložení se nezdařilo" },  // STR_AMSD_WRITE_FAIL

  // The caption the main screen and More Info used to spell out as a literal.
  { "Material",
    "Material",
    "Materiál" },  // STR_LBL_MATERIAL
  { "Status",
    "Status",
    "Stav" },  // STR_WIFI_ROW_STATUS
  { "Gateway",
    "Gateway",
    "Brána" },  // STR_WIFI_ROW_GATEWAY
  { "Name",
    "Name",
    "Název" },  // STR_IP_BAR_NAME
  { "%s UUID",
    "%s UUID",
    "%s UUID" },  // STR_BACKEND_UUID
  { "Language / Sprache",
    "Language / Sprache",
    "Jazyk / Language" },  // STR_LANG_SCREEN_TITLE
  { "Einmalig kurz per USB aktualisieren",
    "A quick one-time update over USB",
    "Rychlá jednorázová aktualizace přes USB" },  // STR_PART_HINT_TITLE
  { "Für künftige Updates mit neuen Funktionen muss der Speicherbereich für die Firmware vergrößert werden. Das geht nur einmalig per USB-Kabel über den Web-Flasher: etwa 2 Minuten, alle Einstellungen bleiben erhalten. Danach kommen Updates wieder wie gewohnt drahtlos.",
    "For future updates with new features, the storage area for the firmware has to be enlarged. That only works once over a USB cable with the web flasher: about 2 minutes, every setting is kept. After that, updates arrive over the air as usual.",
    "Pro budoucí aktualizace s novými funkcemi je nutné zvětšit oblast paměti pro firmware. To jde jen jednou přes USB kabel webovým flasherem: asi 2 minuty, všechna nastavení zůstanou. Pak aktualizace přicházejí opět bezdrátově." },  // STR_PART_HINT_TEXT
  { "Nicht verknüpft: keine Verbindung",
    "Not linked: no connection",
    "Nepropojeno: bez spojení" },  // STR_LINK_NO_CONNECTION
  { "Unlink fehlgeschlagen: keine Verbindung",
    "Not unlinked: no connection",
    "Neodpojeno: bez spojení" },  // STR_UNLINK_NO_CONNECTION
  { "Keine Verbindung",
    "No connection",
    "Bez spojení" },  // STR_NO_CONNECTION
  { "Inventar nicht lesbar",
    "Inventory not readable",
    "Inventář nelze přečíst" },  // STR_NO_CONNECTION_TO
  { "Inventar nicht bereit",
    "Inventory not ready",
    "Inventář není připraven" },  // STR_SERVER_DOWN_TITLE
  { "Der Spulen-Speicher der Waage hat nicht geantwortet. Bitte die Waage neu starten und danach in der App abgleichen.",
    "The scale's spool storage did not answer. Please restart the scale, then sync from the app.",
    "Úložiště cívek ve váze neodpovědělo. Restartujte váhu a poté synchronizujte z aplikace." },  // STR_SERVER_DOWN_TEXT
  { "Spule hat sich geändert, Liste neu geladen",
    "That spool changed, the list was reloaded",
    "Cívka se změnila, seznam byl znovu načten" },  // STR_LIST_SPOOL_CHANGED
  { "Stand: %02d:%02d (vor %s min)",
    "As of %02d:%02d (%s min ago)",
    "Stav %02d:%02d (před %s min)" },  // STR_LIST_AS_OF
  { "Neu laden",
    "Reload",
    "Znovu načíst" },  // STR_LIST_RELOAD
  { "Tag wird beschrieben",
    "Writing the tag",
    "Zapisuji tag" },  // STR_TW_BUSY_WRITE
  { "Tag wird gelöscht",
    "Erasing the tag",
    "Mažu tag" },  // STR_TW_BUSY_ERASE
  { "Spule bitte liegen lassen, bis die Bestätigung kommt.",
    "Please leave the spool where it is until this is confirmed.",
    "Nechte cívku na místě, dokud se to nepotvrdí." },  // STR_TW_BUSY_HINT

  // Tag page in the browser: a MIFARE tag, and the spool the scale shows
  { "Nur lesbar, und nichts darauf, was die Waage kennt.",
    "Read-only, and nothing on it this scale knows.",
    "Jen ke čtení a nic, co by tato váha znala." },  // STR_W_TAG_NOREC
  { "Tray-UUID",
    "Tray UUID",
    "Tray UUID" },  // STR_W_TAG_TRAY

  // Tag view on the device, from the NFC chip in the header
  { "NFC-Tag",
    "NFC tag",
    "NFC tag" },  // STR_TV_TITLE
  { "UID",
    "UID",
    "UID" },  // STR_TV_UID
  { "Chip",
    "Chip",
    "Čip" },  // STR_TV_CHIP
  { "leer",
    "blank",
    "prázdný" },  // STR_TV_FMT_BLANK
  { "unbekannt",
    "unknown",
    "neznámý" },  // STR_TV_FMT_UNKNOWN
  { "keins",
    "none",
    "žádný" },  // STR_TV_FMT_NONE
  { "Auf dem Tag steht nichts. Er kann beschrieben werden.",
    "There is nothing on the tag. It can be written.",
    "Na tagu nic není. Lze jej zapsat." },  // STR_TV_BLANK_NOTE
  { "Kein Tag auf dem Leser. Leg einen auf, er erscheint hier sofort.",
    "No tag on the reader. Put one down and it shows up here right away.",
    "Na čtečce není tag. Přiložte jej a hned se tu zobrazí." },  // STR_TV_PLACE
  { "Der NFC-Leser antwortet gerade nicht. Tags werden erst wieder gelesen, wenn er zurück ist.",
    "The NFC reader is not answering right now. Tags are read again once it is back.",
    "Čtečka NFC teď neodpovídá. Tagy se budou číst znovu, až se vrátí." },  // STR_TV_READER_DOWN
  { "Spule #%d schreiben",
    "Write spool #%d",
    "Zapsat cívku #%d" },  // STR_TV_WRITE
  { "Keine Spule erkannt",
    "No spool recognised",
    "Cívka nerozpoznána" },  // STR_TV_NOSPOOL
  { "Tag löschen?",
    "Erase the tag?",
    "Smazat tag?" },  // STR_TV_ERASE_TITLE
  { "Was darauf steht, geht verloren. Eine Verknüpfung mit einer Spule bleibt bestehen.",
    "Whatever is on it is lost. A link to a spool stays as it is.",
    "Vše, co na něm je, se ztratí. Propojení s cívkou zůstane." },  // STR_TV_ERASE_HINT
  { "%s | Vorlage #%d",
    "%s | template #%d",
    "%s | vzor #%d" },  // STR_COPY_CARD_TEMPLATE
  { "Neue Spule: %.0f g netto | leer %.0f g",
    "New spool: %.0f g net | empty %.0f g",
    "Nová cívka: %.0f g netto | prázdná %.0f g" },  // STR_COPY_CARD_WEIGHT
  { "Anlegen",
    "Create",
    "Vytvořit" },  // STR_COPY_CARD_CREATE
  { "Schließen",
    "Close",
    "Zavřít" },  // STR_BT_CLOSE
  // The captions on a printed label, short: the lines are 16 px on a 40 mm roll
  { "Farbe",
    "Colour",
    "Barva" },  // STR_LBL_L_COLOR
  { "Anleitung",
    "Manual",
    "Návod" },  // STR_QR_DOCS_TITLE
  { "Einrichtung, Funktionen, häufige Fragen",
    "Setup, features, common questions",
    "Sestavení, funkce, časté dotazy" },  // STR_QR_DOCS_DESC
  { "Spulen-ID",
    "Spool ID",
    "ID cívky" },  // STR_W_TAG_SPOOLID
  { "Fertig",
    "Done",
    "Hotovo" },  // STR_W_T2_DONE_BTN
  { "Für das Update %s muss der Speicherbereich für die Firmware vergrößert werden. Das geht nur einmalig per USB-Kabel über den Web-Flasher: etwa 2 Minuten, alle Einstellungen bleiben erhalten. Danach kommen Updates wieder wie gewohnt drahtlos.",
    "For the update %s, the storage area for the firmware has to be enlarged. That only works once over a USB cable with the web flasher: about 2 minutes, every setting is kept. After that, updates arrive over the air as usual.",
    "Pro aktualizaci %s je nutné zvětšit oblast paměti pro firmware. To jde jen jednou přes USB kabel webovým flasherem: asi 2 minuty, všechna nastavení zůstanou. Pak aktualizace přicházejí opět bezdrátově." },  // STR_PART_HINT_BLOCKED
  { "Später",
    "Later",
    "Později" },  // STR_PART_HINT_LATER
  { "Web-Flasher",
    "Web flasher",
    "Webový flasher" },  // STR_PART_HINT_QR
  { "%s passt nicht mehr: einmal per USB flashen",
    "%s no longer fits: flash once over USB",
    "%s se už nevejde: jednou nahrát přes USB" },  // STR_GH_OTA_TOO_BIG
  { "Die Waage hat das Anfangsgewicht nicht gespeichert. Es gilt weiter der alte Wert.",
    "The scale did not store the initial weight. The old value still stands.",
    "Váha neuložila počáteční hmotnost. Platí dál stará hodnota." },  // STR_INIT_W_FAIL_TEXT
  // Empty spool weight typed in (issue #40)
  { "Leergewicht eingeben",
    "Enter empty spool weight",
    "Zadejte hmotnost prázdné cívky" },  // STR_TARE_ENTER_TITLE
  { "Waage %.0f g\n- Spule %.0f g\n= Rest %.0f g",
    "Scale %.0f g\n- spool %.0f g\n= %.0f g left",
    "Váha %.0f g\n- cívka %.0f g\n= zbývá %.0f g" },  // STR_TARE_ENTER_REST
  { "Leergewicht der Spule ohne Filament, %.0f bis %.0f g",
    "Weight of the spool without filament, %.0f to %.0f g",
    "Hmotnost cívky bez filamentu, %.0f až %.0f g" },  // STR_TARE_ENTER_RANGE
  { "Mehr als auf der Waage liegt",
    "More than is on the scale",
    "Víc, než je na váze" },  // STR_TARE_ENTER_OVER
  // What else a Bambu tag says, on the tag card and the tags page
  { "Trocknen",
    "Drying",
    "Sušení" },  // STR_W_TAG_DRY
  { "Bambu-Code",
    "Bambu code",
    "Kód Bambu" },  // STR_W_TAG_CODE
  { "Zweite Farbe",
    "Second colour",
    "Druhá barva" },  // STR_W_TAG_COLOR2
  // A Bambu tag that does not describe the spool it is linked to
  { "Passt nicht zum Tag",
    "Does not match the tag",
    "Neodpovídá tagu" },  // STR_LINK_MISMATCH_TITLE
  { "Trotzdem verknüpfen",
    "Link anyway",
    "Přesto propojit" },  // STR_BTN_LINK_ANYWAY
  { "Tag passt nicht zur Spule",
    "Tag does not match the spool",
    "Tag neodpovídá cívce" },  // STR_TAG_MISMATCH_STATUS
  { "Anzeige: Spule #%d",
    "Showing spool #%d",
    "Zobrazena cívka #%d" },  // STR_TAG_VIEW_SPOOL
  { "Tag gehört zu Filament #%d",
    "Tag belongs to filament #%d",
    "Tag patří k filamentu #%d" },  // STR_TAG_ON_FILAMENT
  { "Eigene Farben zurücksetzen",
    "Reset own colours",
    "Obnovit vlastní barvy" },  // STR_THEME_RESET_OWN
  { "Akzent und Grundton zurücksetzen",
    "Reset accent and ground tone",
    "Obnovit akcent a základní tón" },  // STR_THEME_RESET_OWN_SUB
  { "Filament wird gesucht ...",
    "Looking for the filament ...",
    "Hledám filament ..." },  // STR_TAGNEW_SEARCHING
  { "Filament vorhanden: #%d",
    "Filament exists: #%d",
    "Filament existuje: #%d" },  // STR_TAGNEW_FOUND
  { "Neues Filament",
    "New filament",
    "Nový filament" },  // STR_TAGNEW_FROM_DB
  { "Neues Filament aus dem Tag",
    "New filament from the tag",
    "Nový filament z tagu" },  // STR_TAGNEW_FROM_TAG
  { "Die Spule wird in der App angelegt",
    "The spool is created in the app",
    "Cívka se vytvoří v aplikaci" },  // STR_TAGNEW_BAMBUDDY
  { "Bambu-Katalog fehlt (Tags-Seite)",
    "Bambu catalog missing (tags page)",
    "Chybí katalog Bambu" },  // STR_TAGNEW_NEEDS_CATALOG
  { "Suche fehlgeschlagen (HTTP %d)",
    "Lookup failed (HTTP %d)",
    "Vyhledání selhalo (HTTP %d)" },  // STR_TAGNEW_FAILED
  { "Wird angelegt ...",
    "Creating ...",
    "Vytvářím ..." },  // STR_TAGNEW_CREATING
  { "Anlegen fehlgeschlagen (HTTP %d)",
    "Could not create (HTTP %d)",
    "Nelze vytvořit (HTTP %d)" },  // STR_TAGNEW_CREATE_FAIL
  { "Filament #%d angelegt, Spule nicht (HTTP %d)",
    "Filament #%d created, spool not (HTTP %d)",
    "Filament #%d vytvořen, cívka ne (HTTP %d)" },  // STR_TAGNEW_FILAMENT_ONLY
  { "Filament und Spule angelegt!",
    "Filament and spool created!",
    "Filament i cívka vytvořeny!" },  // STR_TAGNEW_OK_BOTH
  { "Ohne Antwort - erst Inventar prüfen",
    "No answer - check inventory first",
    "Bez odpovědi - nejprve zkontrolujte inventář" },  // STR_TAGNEW_SPOOL_UNSURE
  { "Preis",
    "Price",
    "Cena" },  // STR_TAGNEW_PRICE_BTN
  { "Preis der Spule",
    "Price of the spool",
    "Cena cívky" },  // STR_PRICE_PAD_TITLE
  { "Leer = kein Preis. Währung wie in der App.",
    "Empty = no price. Currency as in the app.",
    "Prázdné = bez ceny. Měna jako v aplikaci." },  // STR_PRICE_PAD_INFO
  { "Spule angelegt, Preis nicht gespeichert",
    "Spool created, price not saved",
    "Cívka vytvořena, cena neuložena" },  // STR_TAGNEW_PRICE_LOST
  { "Tag und Datenbank weichen ab",
    "Tag and database disagree",
    "Tag a databáze nesouhlasí" },  // STR_TAGDB_TITLE
  { "Tag",
    "Tag",
    "Tag" },  // STR_TAGDB_TAG
  { "Datenbank",
    "Database",
    "Databáze" },  // STR_TAGDB_DB
  { "Farbe",
    "Colour",
    "Barva" },  // STR_TAGDB_COLOR
  { "Düse min.",
    "Nozzle min",
    "Tryska min" },  // STR_TAGDB_NOZZLE_MIN
  { "Düse max.",
    "Nozzle max",
    "Tryska max" },  // STR_TAGDB_NOZZLE_MAX
  { "Gewicht",
    "Weight",
    "Hmotnost" },  // STR_TAGDB_WEIGHT
  { "Tag behalten",
    "Keep the tag",
    "Ponechat tag" },  // STR_TAGDB_KEEP
  { "Datenbank nehmen",
    "Use the database",
    "Použít databázi" },  // STR_TAGDB_TAKE
  { "Aus dem Tag, ergänzt aus der Datenbank",
    "From the tag, completed from the database",
    "Z tagu, doplněno z databáze" },  // STR_TAGNEW_TAG_PLUS_DB

  // Auto-tare while the pad is empty
  { "Auto-Tara (leere Waage)",
    "Auto-tare (empty pad)",
    "Auto-tára (prázdná plocha)" },  // STR_BTN_AUTO_TARE
  { "Korrigiert langsames Wegdriften des Nullpunkts, solange die Waage leer ist.\n\nLiegt das Gewicht 3 Sekunden lang ruhig zwischen 0,5 und 5 g (positiv oder negativ), wird dieser Wert als neuer Nullpunkt gespeichert. Sobald ein Tag erkannt wird oder eine Spule aufliegt, passiert nichts. Mehr als 5 g werden nie ausgeglichen, und zwischen zwei Korrekturen vergeht mindestens eine Minute.\n\nDie TARE-Taste funktioniert weiterhin wie gewohnt.",
    "Corrects slow drift of the zero point while the pad is empty.\n\nIf the weight sits steady between 0.5 and 5 g (positive or negative) for 3 seconds, that value is stored as the new zero. Nothing happens while a tag is detected or a spool is on the pad. More than 5 g is never corrected, and at least a minute passes between two corrections.\n\nThe TARE button still works as before.",
    "Opravuje pomalý posun nulového bodu, když je plocha prázdná.\n\nPokud hmotnost 3 sekundy stojí mezi 0,5 a 5 g (kladně i záporně), uloží se tato hodnota jako nová nula. Nic se neděje, když je rozpoznán tag nebo leží cívka na ploše. Více než 5 g se nikdy neopravuje a mezi dvěma opravami uplyne aspoň minuta.\n\nTlačítko TARE funguje jako dosud." },  // STR_BTN_AUTO_TARE_INFO
  // The mark on the TARE button while auto-tare is on
  { "A",
    "A",
    "A" },  // STR_TARE_AUTO_MARK
  // The bag weight at 0: the menu row says so, and the weight popup leaves
  // out its bag switch
  { "Aus - kein Beutel",
    "Off - no bag",
    "Vyp - bez sáčku" },  // STR_BAG_OFF_SUB
  // The empty spool weight the netto subtracts, shown in the live zone
  // without a bag
  { "Spule",
    "Spool",
    "Cívka" },  // STR_LBL_SPOOL_TARE_CAP
  // Behind the help circle on the bag screen: what the value does to the
  // main screen and the weight popup, and that crossing 0 needs a restart
  { "Für Spulen, die im Vakuumbeutel auf der Waage liegen. Der Wert ist das Gewicht des leeren Beutels samt Silikagelpack und wird von jeder Messung abgezogen.\n\nMit Beutel (Wert über 0 g): Der Hauptschirm zeigt vier Zeilen: Waage minus Spule, Diff, Gesamt und das Gewicht ohne Beutel mit eigener Diff. Beim Übertragen fragt die Waage, ob die Spule mit oder ohne Beutel aufliegt.\n\nOhne Beutel (0 g): Der Hauptschirm zeigt Waage minus Spule, Diff, Gesamt und das Spulengewicht, größer und mit mehr Platz. Übertragen geht mit einem Knopf, ohne Rückfrage.\n\nAb Werk steht hier 0 g. Ein neuer Wert wirkt sofort, auch der Wechsel zwischen 0 g und einem Wert: Der Hauptschirm stellt dann seine Zeilen um.",
    "For spools that sit on the scale in a vacuum bag. The value is the weight of the empty bag with its silica gel pack, and it is subtracted from every reading.\n\nWith a bag (value above 0 g): the main screen shows four lines: scale minus spool, diff, total and the weight without the bag with a diff of its own. When sending the weight, the scale asks whether the spool is on the pad with or without its bag.\n\nWithout a bag (0 g): the main screen shows scale minus spool, diff, total and the spool weight, larger and with more room. Sending takes one button, no question asked.\n\nThe factory setting is 0 g. A new value takes effect at once, the change between 0 g and a value too: the main screen then rearranges its lines.",
    "Pro cívky, které leží na váze ve vakuovém sáčku. Hodnota je hmotnost prázdného sáčku se silikagelem a odečítá se od každého měření.\n\nSe sáčkem (hodnota nad 0 g): hlavní obrazovka ukazuje čtyři řádky: váha minus cívka, rozdíl, celkem a hmotnost bez sáčku s vlastním rozdílem. Při odesílání se váha zeptá, zda leží cívka na ploše se sáčkem, nebo bez.\n\nBez sáčku (0 g): hlavní obrazovka ukazuje váha minus cívka, rozdíl, celkem a hmotnost cívky, větší a s více místem. Odeslání je jedno tlačítko bez dotazu.\n\nVýchozí hodnota je 0 g. Nová hodnota platí ihned, i změna mezi 0 g a hodnotou: hlavní obrazovka pak přeskupí své řádky." },  // STR_BAG_HELP_TEXT
  { "DD.MM.YYYY",
    "DD.MM.YYYY",
    "DD.MM.RRRR" },  // STR_DATE_FMT_DMY
  { "YYYY-MM-DD",
    "YYYY-MM-DD",
    "RRRR-MM-DD" },  // STR_DATE_FMT_ISO
  { "MM/DD/YYYY",
    "MM/DD/YYYY",
    "MM/DD/RRRR" },  // STR_DATE_FMT_US
  // Releasing the tags after a spool is archived
  { "Tag freigeben?\nAlle Tags werden von der Spule getrennt.",
    "Release the tag?\nAll tags of this spool are unlinked.",
    "Uvolnit tag?\nVšechny tagy této cívky budou odpojeny." },  // STR_FREE_TAG_ASK
  { "Der aufliegende Tag wird gelöscht.",
    "The tag on the reader is erased.",
    "Tag na čtečce bude smazán." },  // STR_FREE_TAG_ERASE_LINE
  { "Freigeben",
    "Release",
    "Uvolnit" },  // STR_BTN_FREE_TAG
  { "Empfohlene Drucker",
    "Recommended printers",
    "Doporučené tiskárny" },  // STR_W_P_SHOP_TITLE
  { "Welche Drucker wir selbst testen und welche Etiketten dazu passen.",
    "The printers we test ourselves and the labels that go with them.",
    "Tiskárny, které sami testujeme, a štítky k nim." },  // STR_W_P_SHOP_HINT
  { "Anderer Tag auf dem Leser - nicht gelöscht",
    "A different tag is on the reader - not erased",
    "Na čtečce je jiný tag - nesmazáno" },  // STR_TW_ERR_OTHER_TAG
  // ── The card for a spool the inventory does not know ──
  { "Bei unbekannter Spule fragen",
    "Ask about unknown spools",
    "Ptát se na neznámé cívky" },  // STR_UNK_ASK
  { "Beim Auflegen",
    "When one is put down",
    "Když se nějaká položí" },  // STR_UNK_ASK_SUB
  { "An: Legst du eine Spule auf, die das Inventar noch nicht kennt, schlägt die Waage den nächsten Schritt vor - eine passende Spule ohne Tag verknüpfen oder eine neue aus dem Tag anlegen. \"Nur wiegen\" schließt die Frage, bis die Spule wieder heruntergenommen wird.\n\nAus: Es wechseln nur die beiden Knöpfe auf dem Hauptscreen, wie bisher.",
    "On: when you put down a spool the inventory does not know yet, the scale suggests the next step - link a matching spool without a tag, or create a new one from the tag. \"Just weigh\" closes the question until the spool is taken off again.\n\nOff: only the two buttons on the main screen change, as before.",
    "Zap: když položíte cívku, kterou inventář ještě nezná, váha navrhne další krok - propojit odpovídající cívku bez tagu, nebo vytvořit novou z tagu. „Jen zvážit“ zavře dotaz, dokud cívku nesejmete.\n\nVyp: mění se jen dvě tlačítka na hlavní obrazovce, jako dosud." },  // STR_UNK_ASK_INFO
  { "Vorschlag: diese Spule ohne Tag",
    "Suggestion: this spool without a tag",
    "Návrh: tato cívka bez tagu" },  // STR_UNK_SUGGEST_ONE
  { "Vorschlag: %d Spulen ohne Tag passen",
    "Suggestion: %d spools without a tag match",
    "Návrh: odpovídá %d cívek bez tagu" },  // STR_UNK_SUGGEST_MANY
  { "Vorschlag: neu aus dem Tag",
    "Suggestion: new from the tag",
    "Návrh: nová z tagu" },  // STR_UNK_SUGGEST_NEW
  { "%s im Bestand, passt zur Waage",
    "%s on file, matches the scale",
    "%s uloženo, odpovídá váze" },  // STR_UNK_STORED_HIT
  { "%s im Bestand",
    "%s on file",
    "%s uloženo" },  // STR_UNK_STORED
  { "Noch keine Spule davon im Bestand",
    "No spool of it in the inventory yet",
    "V inventáři zatím žádná taková cívka" },  // STR_UNK_NONE_LINE
  { "Neue Spule aus den Daten des Tags",
    "A new spool from the tag's data",
    "Nová cívka z dat tagu" },  // STR_UNK_NONE_SUB
  { "+%d weitere",
    "+%d more",
    "+%d další" },  // STR_UNK_MORE
  { "Alle zeigen",
    "Show all",
    "Zobrazit vše" },  // STR_UNK_BTN_ALL
  { "Andere Wege",
    "Other ways",
    "Jiné možnosti" },  // STR_UNK_BTN_OTHER
  { "Nur wiegen",
    "Just weigh",
    "Jen zvážit" },  // STR_UNK_BTN_WEIGH
  { "Kopie",
    "Copy",
    "Kopírovat" },  // STR_UNK_TILE_COPY
  { "%.0f g netto",
    "%.0f g net",
    "%.0f g netto" },  // STR_UNK_NET
  { "%.0f g auf der Waage",
    "%.0f g on the scale",
    "%.0f g na váze" },  // STR_UNK_GROSS
  { "UID %s",
    "UID %s",
    "UID %s" },  // STR_UNK_UID
  { "?",
    "?",
    "?" },  // STR_UNK_NO_COLOR
  // ── What a spool created off the pad starts with ──
  { "%.0f von %d g",
    "%.0f of %d g",
    "%.0f z %d g" },  // STR_TAGNEW_W_OF
  { "voll: %.0f g",
    "full: %.0f g",
    "plná: %.0f g" },  // STR_TAGNEW_W_FULL
  { "nicht gewogen, voll: %d g",
    "not weighed, full: %d g",
    "nezváženo, plná: %d g" },  // STR_TAGNEW_W_NOT
  { "Leerspule unbekannt, voll: %d g",
    "empty spool unknown, full: %d g",
    "prázdná cívka neznámá, plná: %d g" },  // STR_TAGNEW_W_NO_TARE
  { "zu schwer: %.0f g, voll: %d g",
    "too heavy: %.0f g, full: %d g",
    "příliš těžká: %.0f g, plná: %d g" },  // STR_TAGNEW_W_OVER
  { "zu schwer: %.0f g, Leerspule %d g prüfen",
    "too heavy: %.0f g, check empty spool %d g",
    "příliš těžká: %.0f g, zkontrolujte prázdnou cívku %d g" },  // STR_TAGNEW_W_OVER_TARE
  { "%s | leer %.0f g",
    "%s | empty %.0f g",
    "%s | prázdná %.0f g" },  // STR_COPY_CARD_TARE
  { "Spule per ID",
    "Spool by ID",
    "Cívka podle ID" },  // STR_BTN_SPOOL_BY_ID
  { "Die ID steht in der App bei der Spule. Ohne Tag wird das Gewicht nur gespeichert, wenn du \"Gewicht updaten\" tippst.",
    "The ID is shown with the spool in the app. Without a tag the weight is saved only when you tap \"Update Weight\".",
    "ID najdete u cívky v aplikaci. Bez tagu se hmotnost uloží jen po klepnutí na „Uložit hmotnost“." },  // STR_IDPAD_INFO
  { "Suchen",
    "Search",
    "Hledat" },  // STR_IDPAD_SEARCH
  { "Suche ...",
    "Searching ...",
    "Hledám ..." },  // STR_IDPAD_SEARCHING
  { "Diese Spule",
    "This spool",
    "Tato cívka" },  // STR_IDPAD_THIS_SPOOL
  { "Keine Spule mit ID %d",
    "No spool with ID %d",
    "Žádná cívka s ID %d" },  // STR_IDPAD_NOT_FOUND
  { "Ziffern prüfen und erneut suchen.",
    "Check the digits and search again.",
    "Zkontrolujte číslice a hledejte znovu." },  // STR_IDPAD_NOT_FOUND_HINT
  { "Per ID geladen - kein Tag",
    "Loaded by ID - no tag",
    "Načteno podle ID - bez tagu" },  // STR_ID_SPOOL_STATUS
  { "Kein leerer Tag. Er wurde nicht verändert.",
    "Not a blank tag. It was left as it is.",
    "Tag není prázdný. Zůstal beze změny." },  // STR_TW_ERR_NOT_BLANK
  { "Der Tag antwortet nicht. Spule kurz anheben und wieder genauso hinstellen.",
    "The tag does not answer. Lift the spool briefly and put it back the same way.",
    "Tag neodpovídá. Krátce zvedněte cívku a položte ji zpět stejně." },  // STR_TW_CFS_REPLACE
  // The colour tile a tap on a swatch opens: what kind of colour it shows,
  // beside its codes. A Bambu tag does not say gradient or dual colour.
  { "Zwei Farben",
    "Two colours",
    "Dvě barvy" },  // STR_COLOR_TILE_TWO
  { "Transluzent",
    "Translucent",
    "Průsvitná" },  // STR_COLOR_TILE_CLEAR
  // The GitHub update screen's headline before anything was searched for.
  { "Noch nicht gesucht",
    "Not checked yet",
    "Zatím nezkontrolováno" },  // STR_GH_OTA_NOT_CHECKED
  // The product name beside the version chip on Info & Support.
  { "Anycubic NFC Waage",
    "Anycubic NFC Scale",
    "Anycubic NFC Váha" },  // STR_INFO_PRODUCT
  // Info & Support: the line under each tile's name.
  { "Projekt unterstützen",
    "Support the project",
    "Podpořte projekt" },  // STR_INFO_SUB_KOFI
  { "Code und Fehler melden",
    "Code and bug reports",
    "Kód a hlášení chyb" },  // STR_INFO_SUB_GITHUB
  { "Fragen und Austausch",
    "Questions and chat",
    "Dotazy a chat" },  // STR_INFO_SUB_DISCORD
  { "Gehäuse zum Drucken",
    "Case to print",
    "Krabička k tisku" },  // STR_INFO_SUB_MAKER
  // Under a QR code.
  { "Mit der Handykamera scannen",
    "Scan with your phone camera",
    "Naskenujte fotoaparátem telefonu" },  // STR_QR_SCAN_HINT
  // The weight button on the main screen, after the automatic weighing has
  // looked at a spool that lay still. 202 px at f16, behind an icon.
  { "%.0f g gesendet",
    "%.0f g sent",
    "%.0f g odesláno" },  // STR_WB_SENT
  { "%.0f g, unverändert",
    "%.0f g, unchanged",
    "%.0f g, beze změny" },  // STR_WB_UNCHANGED
  // Heavier than the backend by this much: nothing sent, a tap asks.
  { "%+.0f g, prüfen",
    "%+.0f g, check",
    "%+.0f g, zkontrolujte" },  // STR_WB_RISE
  // The weight popup (weight_popup.cpp). Its first line when the spool
  // reads heavier than stored; %s is the backend's name. 436 px at f14.
  { "Schwerer als in %s: Beutel drauf? Andere Spule?",
    "Heavier than in %s: bag on it? Another spool?",
    "Těžší než v %s: je na ní sáček? Jiná cívka?" },  // STR_WP_RISE_LINE
  // The large button, f24, 436 px with a tick before it.
  { "%.0f g senden",
    "Send %.0f g",
    "Odeslat %.0f g" },  // STR_WP_SEND
  { "%.0f g trotzdem senden",
    "Send %.0f g anyway",
    "Přesto odeslat %.0f g" },  // STR_WP_SEND_ANYWAY
  // Under it while the bag switch is on: the reading, and what came off it.
  { "%.0f g abzüglich %.0f g Beutel",
    "%.0f g less %.0f g for the bag",
    "%.0f g minus %.0f g za sáček" },  // STR_WP_BAG_MINUS
  { "Reaktivieren",
    "Reactivate",
    "Znovu aktivovat" },  // STR_WP_REACTIVATE
  { "Rest wird %.0f g",
    "Remaining becomes %.0f g",
    "Zbývá bude %.0f g" },  // STR_WP_REACT_SUB
  // The two switch rows under it: title f16, subtitle f12.
  { "Im Beutel gewogen",
    "Weighed in the bag",
    "Váženo v sáčku" },  // STR_WP_BAG_ROW
  { "zieht %.0f g ab",
    "takes off %.0f g",
    "odečte %.0f g" },  // STR_WP_BAG_SUB
  { "mit Beutel wären es %.0f g",
    "with the bag it would be %.0f g",
    "se sáčkem by to bylo %.0f g" },  // STR_WP_BAG_HINT
  { "Automatisch senden",
    "Send automatically",
    "Odesílat automaticky" },  // STR_WP_AUTO_ROW
  { "nach 4 s Ruhe, ohne Beutel",
    "after 4 s at rest, without bag",
    "po 4 s v klidu, bez sáčku" },  // STR_WP_AUTO_SUB
  // The bottom row: 120 px for Archive, 150 px each for the other two, f14.
  { "Archivieren",
    "Archive",
    "Archivovat" },  // STR_WP_ARCHIVE
  { "Optionen",
    "Options",
    "Možnosti" },  // STR_WP_OPTIONS
  // The popup's Options, f16 titles and f12 subtitles.
  { "Als volle Spule übernehmen",
    "Take as a full spool",
    "Brát jako plnou cívku" },  // STR_WP_FULL
  { "Startgewicht wird %.0f g, Rest voll",
    "Initial weight becomes %.0f g, full",
    "Počáteční hmotnost bude %.0f g, plná" },  // STR_WP_FULL_SUB
  { "Leere Spule wiegen",
    "Weigh the empty spool",
    "Zvážit prázdnou cívku" },  // STR_WP_WEIGH_EMPTY
  { "jetzt auf der Waage: %.0f g",
    "on the scale now: %.0f g",
    "teď na váze: %.0f g" },  // STR_WP_WEIGH_EMPTY_SUB
  { "Leergewicht eingeben",
    "Enter the empty weight",
    "Zadat prázdnou hmotnost" },  // STR_WP_TYPE_EMPTY
  { "bekannt oder vom Hersteller",
    "known, or from the maker",
    "známou, nebo od výrobce" },  // STR_WP_TYPE_EMPTY_SUB
  // Where an empty spool weight goes. Title f16 on 436 px.
  { "%.0f g als Leergewicht speichern für",
    "Store %.0f g as the empty weight of",
    "Uložit %.0f g jako prázdnou hmotnost pro" },  // STR_SW_SCOPE_TITLE
  { "Nur diese Spule",
    "This spool only",
    "Jen tuto cívku" },  // STR_SW_ONLY_SPOOL
  { "Alle Spulen dieses Filaments",
    "Every spool of this filament",
    "Všechny cívky tohoto filamentu" },  // STR_SW_ALL_FILAMENT
  { "Alle Spulen des Herstellers",
    "Every spool of this brand",
    "Všechny cívky této značky" },  // STR_SW_ALL_VENDOR
  // On the row whose value applies now, f14 right of the title.
  { "gilt: %.0f g",
    "now: %.0f g",
    "teď: %.0f g" },  // STR_SW_CURRENT
  // The first setup frame: n of N right in the header, f14.
  { "%d von %d",
    "%d of %d",
    "%d z %d" },  // STR_SETUP_STEP_OF
  // Under the logo on the language screen, before any language is chosen,
  // so it reads the same in every column. f16 on 456 px.
  { "Welcome / Willkommen / Vítejte",
    "Welcome / Willkommen / Vítejte",
    "Welcome / Willkommen / Vítejte" },  // STR_WELCOME_TRILINGUAL
  // Above the four step tiles of the welcome screen, f14.
  { "Diese Schritte folgen:",
    "The steps ahead:",
    "Čekají vás tyto kroky:" },  // STR_WELCOME_STEPS_AHEAD
  // The step tiles, f14 under a number disc, 100 px.
  { "WLAN",
    "WiFi",
    "Wi-Fi" },  // STR_SETUP_TILE_WIFI
  { "App",
    "App",
    "Aplikace" },  // STR_SETUP_TILE_BACKEND
  { "Waage",
    "Scale",
    "Váha" },  // STR_SETUP_TILE_SCALE
  // The welcome screen's two answers, f16: quiet 150 px, main 306 px.
  { "Überspringen",
    "Skip",
    "Přeskočit" },  // STR_SETUP_SKIP
  { "Los geht's",
    "Let's go",
    "Začít" },  // STR_SETUP_START
  // WiFi step. The rescan button, quiet, f16 in 150 px.
  { LV_SYMBOL_REFRESH "  Neu suchen",
    LV_SYMBOL_REFRESH "  Rescan",
    LV_SYMBOL_REFRESH "  Hledat znovu" },  // STR_WIFI_RESCAN
  // The connect card: its title f16 and the line under it f12, 420 px each.
  { "Verbunden mit %s",
    "Connected to %s",
    "Připojeno k %s" },  // STR_WIFI_CONNECTED_TO
  { "IP %s  |  Signal: %s",
    "IP %s  |  Signal: %s",
    "IP %s  |  Signál: %s" },  // STR_WIFI_CONN_DETAIL
  { "Keine Verbindung zu %s",
    "Could not connect to %s",
    "Nelze se připojit k %s" },  // STR_WIFI_NO_LINK
  { "Passwort falsch oder Router zu weit weg.",
    "Wrong password, or the router is too far away.",
    "Špatné heslo, nebo je router příliš daleko." },  // STR_WIFI_FAIL_HINT
  // After a failed connect, the main button, f16.
  { "Passwort ändern",
    "Change password",
    "Změnit heslo" },  // STR_WIFI_PASS_AGAIN
  // WiFi list, above the networks, f12: the ESP32-S3 has no 5 GHz radio.
  { "Nur 2,4-GHz-WLAN",
    "2.4 GHz WiFi only",
    "Jen Wi-Fi 2,4 GHz" },  // STR_WIFI_24_ONLY
  // The quiet answer of a step that can wait, f16 in 150 px.
  { "Später",
    "Later",
    "Později" },  // STR_SETUP_LATER
  // Guided calibration. The three step chips, f14.
  { "Leeren",
    "Empty",
    "Prázdná" },  // STR_CAL_STEP_EMPTY
  { "Auflegen",
    "Place",
    "Položit" },  // STR_CAL_STEP_PLACE
  { "Prüfen",
    "Check",
    "Ověřit" },  // STR_CAL_STEP_CHECK
  // Step 1: the instruction f16 in 270 px, the caption over the live weight f12.
  { "Bitte Auflagefläche leeren.",
    "Please clear the scale.",
    "Vyprázdněte prosím váhu." },  // STR_CAL_EMPTY_PAN
  { "Waage jetzt",
    "Scale now",
    "Váha teď" },  // STR_CAL_SCALE_NOW
  // Step 1, the line over the bar, f12 in 456 px: in the setup where to find
  // the calibration later (settings, scale menu, row), in the settings the
  // factor that stands.
  { "Kein Gewicht zur Hand? Später unter %s > %s > %s.",
    "No weight at hand? Later under %s > %s > %s.",
    "Nemáte závaží po ruce? Později v %s > %s > %s." },  // STR_CAL_LATER_WHERE
  { "Aktueller Faktor: %.2f",
    "Current factor: %.2f",
    "Aktuální faktor: %.2f" },  // STR_CAL_CUR_FACTOR
  { "Nullen",
    "Zero",
    "Nula" },  // STR_CAL_ZERO_BTN
  // Step 2: f16 in 200 px, wraps to two lines; the hint under it f14.
  { "Bekanntes Gewicht auflegen.",
    "Place a known weight.",
    "Položte známé závaží." },  // STR_CAL_PLACE_KNOWN
  { "Optimal ca. 1 kg.",
    "Ideally about 1 kg.",
    "Ideálně asi 1 kg." },  // STR_CAL_ABOUT_1KG
  // Step 3: the caption over the live weight f12, the entered weight f14,
  // the new factor f12.
  { "Die Waage zeigt jetzt",
    "The scale now reads",
    "Váha teď ukazuje" },  // STR_CAL_SHOWS_NOW
  { "Eingegeben: %s g",
    "Entered: %s g",
    "Zadáno: %s g" },  // STR_CAL_ENTERED
  { "Neuer Faktor: %.2f",
    "New factor: %.2f",
    "Nový faktor: %.2f" },  // STR_CAL_NEW_FACTOR
  // Step 3's answers, f16: quiet 150 px, main 290 px.
  { "Nochmal",
    "Again",
    "Znovu" },  // STR_CAL_AGAIN
  { "Passt",
    "Looks right",
    "Vypadá správně" },  // STR_CAL_LOOKS_RIGHT
  // Scale menu rows, the line under the title f12.
  { "552 g statt 551,8 g",
    "552 g instead of 551.8 g",
    "552 g místo 551,8 g" },  // STR_WHOLE_GRAM_SUB
  { "Kalibrierung zurücksetzen",
    "Reset calibration",
    "Resetovat kalibraci" },  // STR_CAL_RESET_ROW
  { "Faktor und Tara auf Anfang, mit Rückfrage",
    "Factor and tare back to the start, asks first",
    "Faktor a tára na výchozí, nejprve se zeptá" },  // STR_CAL_RESET_ROW_SUB
  // The setup's closing screen. Title f18 in 300 px.
  { "Fertig eingerichtet",
    "All set",
    "Hotovo" },  // STR_SETUP_DONE_TITLE
  // Where something left open is found: settings > menu > row, f12.
  { "%s > %s > %s",
    "%s > %s > %s",
    "%s > %s > %s" },  // STR_SETUP_DONE_PATH
  { "Waage nicht kalibriert",
    "Scale not calibrated",
    "Váha není kalibrována" },  // STR_SETUP_DONE_UNCAL
  // Over the bar, f14 in 456 px.
  { "Spule auflegen und NFC-Tag zum Leser ausrichten.",
    "Place a spool and turn its NFC tag to the reader.",
    "Položte cívku a natočte její NFC tag ke čtečce." },  // STR_SETUP_DONE_HINT
  { "Los",
    "Start",
    "Start" },  // STR_SETUP_GO
  { "Waage jetzt: %s",
    "Scale now: %s",
    "Váha teď: %s" },  // STR_CAL_LIVE_G
  { "Messwert: %.0f",
    "Reading: %.0f",
    "Hodnota: %.0f" },  // STR_CAL_LIVE_RAW
  { "Spule per ID verknüpfen",
    "Link spool by ID",
    "Propojit cívku podle ID" },  // STR_ID_PAD_LINK_TITLE
  { "Spule per ID kopieren",
    "Copy spool by ID",
    "Kopírovat cívku podle ID" },  // STR_ID_PAD_COPY_TITLE
  { "Die ID steht in der App bei der Spule.",
    "The ID is shown with the spool in the app.",
    "ID najdete u cívky v aplikaci." },  // STR_ID_PAD_WHERE
  { "Dichte unbekannt, bitte eingeben",
    "Density unknown, please enter it",
    "Hustota neznámá, zadejte ji" },  // STR_TAGNEW_NEEDS_DENSITY
  { "Eingeben",
    "Enter",
    "Zadat" },  // STR_TAGNEW_DENSITY_BTN
  { "Dichte des Filaments",
    "Filament density",
    "Hustota filamentu" },  // STR_DENSITY_PAD_TITLE
  { "In g/cm3, 0.50 bis 4.00. PLA etwa 1.24, PETG 1.27.",
    "In g/cm3, 0.50 to 4.00. PLA about 1.24, PETG 1.27.",
    "V g/cm3, 0,50 až 4,00. PLA asi 1,24, PETG 1,27." },  // STR_DENSITY_PAD_HINT
  { "Hinterlegte Dichte für %s: %.2f",
    "Typical density for %s: %.2f",
    "Typická hustota pro %s: %.2f" },  // STR_TAGNEW_DENSITY_TYPICAL
  { "Typisch für %s: %.2f g/cm3. OK übernimmt den Wert, oder einen eigenen eintippen.",
    "Typical for %s: %.2f g/cm3. OK takes it, or type your own.",
    "Typicky pro %s: %.2f g/cm3. OK ji převezme, nebo zadejte vlastní." },  // STR_DENSITY_PAD_TYPICAL
  { "Übernehmen",
    "Use",
    "Použít" },  // STR_DENSITY_TAKE
  { "Ändern",
    "Change",
    "Změnit" },  // STR_DENSITY_CHANGE
  { "Leergewicht fehlt",
    "Empty weight missing",
    "Chybí prázdná hmotnost" },  // STR_TARE_MISSING
  { "Das Gewicht wird erst gespeichert, wenn das Leergewicht dieser Spule bekannt ist.",
    "The weight is stored once this spool's empty weight is known.",
    "Hmotnost se uloží, až bude známa prázdná hmotnost této cívky." },  // STR_TARE_MISSING_TEXT
  { "Eintragen",
    "Enter it",
    "Zadat" },  // STR_TARE_MISSING_ENTER
  { "Gewicht nicht gespeichert",
    "Weight not saved",
    "Hmotnost neuložena" },  // STR_WEIGHT_NOT_SAVED
  { "Die Waage konnte das Gewicht nicht speichern. Bitte noch einmal senden.",
    "The scale could not store the weight. Please send it again.",
    "Váha nemohla hmotnost uložit. Odešlete ji prosím znovu." },  // STR_WEIGHT_NOT_SAVED_TEXT
  { "Neue Spule",
    "New spool",
    "Nová cívka" },  // STR_IDPAD_NEW
  { "Ohne Tag: Vorlage wählen oder neu anlegen",
    "No tag: pick a template or create a new one",
    "Bez tagu: vyberte vzor nebo vytvořte novou" },  // STR_COPY_CTX_TAGLESS
  { "Ohne Tag",
    "No tag",
    "Bez tagu" },  // STR_CTX_NO_TAG
  { "Spule angelegt",
    "Spool created",
    "Cívka vytvořena" },  // STR_NEWSPOOL_DONE
  { "Ohne Tag findest du sie nur über diese Nummer. Schreib sie auf die Spule.",
    "Without a tag, this number is the only way back to it. Write it on the spool.",
    "Bez tagu je toto číslo jediná cesta zpět k ní. Napište si ho na cívku." },  // STR_NEWSPOOL_HINT_WRITE
  { "Ohne Tag findest du sie nur über diese Nummer, mit \"Spule per ID\".",
    "Without a tag, this number is the only way back to it, with \"Spool by ID\".",
    "Bez tagu je toto číslo jediná cesta zpět k ní, přes „Cívka podle ID“." },  // STR_NEWSPOOL_HINT_NOT_SHOWN
  // Weight button (weight_button.cpp): a tag is read but the pad weighs too
  // little for its spool, so nothing is written.
  { "Spule fehlt",
    "No spool",
    "Žádná cívka" },  // STR_WB_NO_SPOOL
  // Busy card while a MIFARE (CFS) tag is written (tag_busy_popup.cpp): a tag
  // that leaves the field before the last block keeps a half written record.
  { "Spule nicht berühren",
    "Do not touch the spool",
    "Nedotýkejte se cívky" },  // STR_TW_HANDS_OFF
  { "Der Tag wird geschrieben und danach geprüft. Fertig ist er erst, wenn die Bestätigung kommt.",
    "The tag is being written and then checked. It is only done once the confirmation appears.",
    "Tag se zapisuje a poté ověřuje. Hotovo je teprve po zobrazení potvrzení." },  // STR_TW_HANDS_OFF_HINT
  // Tag write popup (tag_write_popup.cpp): a tag put down whose write was cut
  // short and never read back (services/tag_pending.h). %s is the format.
  { "Tag fertig schreiben?",
    "Finish writing the tag?",
    "Dokončit zápis tagu?" },  // STR_TW_UNF_TITLE
  { "Das Schreiben als %s wurde unterbrochen. Bis es fertig ist, kann der Tag falsch gelesen werden.",
    "Writing it as %s was cut short. Until it is finished, the tag may read wrong.",
    "Zápis jako %s byl přerušen. Dokud se nedokončí, může se tag číst chybně." },  // STR_TW_UNF_HINT
  { "So lassen",
    "Leave it",
    "Nechat být" },  // STR_TW_BTN_LEAVE
  { "Anderer Tag auf dem Leser - nicht geschrieben",
    "A different tag is on the reader - not written",
    "Na čtečce je jiný tag - nezapsáno" },  // STR_TW_ERR_OTHER_TAG_W
  { "Tag nicht sicher gelesen. Spule kurz anheben und genauso wieder hinstellen.",
    "Tag not read reliably. Lift the spool briefly and put it back the same way.",
    "Tag nebyl spolehlivě přečten. Krátce zvedněte cívku a položte ji zpět stejně." },  // STR_TAG2_UNCLEAR
  { "Tag wird noch gelesen. Spule bitte liegen lassen.",
    "Tag is still being read. Please leave the spool in place.",
    "Tag se ještě čte. Nechte cívku na místě." },  // STR_TAG2_READING
  // Remembered WiFi networks: the WiFi list, the saved networks screen and its popup
  { "gespeichert",
    "saved",
    "uloženo" },  // STR_WIFI_KNOWN_WORD
  { "Gespeicherte Netze",
    "Saved networks",
    "Uložené sítě" },  // STR_WIFI_SAVED_TITLE
  { "%d gespeichert",
    "%d saved",
    "%d uloženo" },  // STR_WIFI_SAVED_COUNT
  { "Verbunden, bevorzugt",
    "Connected, preferred",
    "Připojeno, preferovaná" },  // STR_WIFI_ST_CONN_PREF
  { "Bevorzugt",
    "Preferred",
    "Preferovaná" },  // STR_WIFI_ST_PREFERRED
  { "Gespeichert",
    "Saved",
    "Uložená" },  // STR_WIFI_ST_SAVED
  { "Jetzt verbinden",
    "Connect now",
    "Připojit" },  // STR_WIFI_CONNECT_NOW
  { "Vergessen",
    "Forget",
    "Zapomenout" },  // STR_WIFI_FORGET
  { "Zum Vergessen erst ein anderes Netz wählen.",
    "To forget it, choose another network first.",
    "Chcete-li ji zapomenout, nejprve zvolte jinou síť." },  // STR_WIFI_PREF_KEEP
  { "Noch kein Netz gespeichert.",
    "No network saved yet.",
    "Zatím není uložena žádná síť." },  // STR_WIFI_SAVED_NONE
  { "keiner",
    "none",
    "žádná" },  // STR_OPT_PRICE_NONE
  { "Leerspule",
    "Empty spool",
    "Prázdná cívka" },  // STR_OPT_SPOOL
  { "gilt nur für diese Spule",
    "for this spool only",
    "jen pro tuto cívku" },  // STR_OPT_SPOOL_SUB
  { "Dichte",
    "Density",
    "Hustota" },  // STR_OPT_DENSITY
  { "Fertig",
    "Done",
    "Hotovo" },  // STR_OPT_DONE
  { "Welche Leerspule?",
    "Which empty spool?",
    "Která prázdná cívka?" },  // STR_SPICK_TITLE
  { "Automatisch",
    "Automatic",
    "Automaticky" },  // STR_SPICK_AUTO
  { "vom Tag",
    "from the tag",
    "z tagu" },  // STR_SPICK_FROM_TAG
  { "aus der Datenbank",
    "from the database",
    "z databáze" },  // STR_SPICK_FROM_DB
  { "vom Filament",
    "from the filament",
    "z filamentu" },  // STR_SPICK_FROM_FILAMENT
  { "von der Marke",
    "from the brand",
    "ze značky" },  // STR_SPICK_FROM_VENDOR
  { "von der Vorlage",
    "from the template",
    "ze vzoru" },  // STR_SPICK_FROM_TEMPLATE
  { "nicht bekannt",
    "not known",
    "neznámá" },  // STR_SPICK_UNKNOWN
  { "zuletzt",
    "recent",
    "nedávné" },  // STR_SPICK_RECENT
  { "Eingegeben",
    "Typed in",
    "Zadáno" },  // STR_SPICK_TYPED_NAME
  { "Hersteller",
    "Makers",
    "Výrobci" },  // STR_SPICK_MAKERS
  { "Eingeben",
    "Type in",
    "Zadat" },  // STR_SPICK_TYPE_BTN
  { "Eine Spule: Tippen übernimmt sie.",
    "One spool: a tap takes it.",
    "Jedna cívka: klepnutí ji převezme." },  // STR_SPICK_MAKERS_HINT
  { "Die häufigste zuerst.",
    "The most common first.",
    "Nejčastější první." },  // STR_SPICK_MAKER_HINT
  { "%d Spulen",
    "%d spools",
    "%d cívek" },  // STR_SPICK_SPOOLS
  { "Spule",
    "Spool",
    "Cívka" },  // STR_SPOOL_KIND_ANY
  { "Kunststoff",
    "Plastic",
    "Plast" },  // STR_SPOOL_KIND_PLASTIC
  { "Karton",
    "Cardboard",
    "Karton" },  // STR_SPOOL_KIND_CARDBOARD
  { "Metall",
    "Metal",
    "Kov" },  // STR_SPOOL_KIND_METAL
  { "Meine Spulen",
    "My spools",
    "Moje cívky" },  // STR_SPICK_MINE
  { "Aus der App",
    "From the app",
    "Z aplikace" },  // STR_SPICK_SERVER
  { "Leerspule wählen",
    "Pick the empty spool",
    "Vybrat prázdnou cívku" },  // STR_WP_PICK_EMPTY
  { "Aus der Liste, nur für diese Spule",
    "From the list, for this spool only",
    "Ze seznamu, jen pro tuto cívku" },  // STR_WP_PICK_EMPTY_SUB
  { "von dieser Spule",
    "from this spool",
    "z této cívky" },  // STR_SPICK_FROM_SPOOL
  { "Kein Abzug",
    "No offset",
    "Bez odchylky" },  // STR_SPICK_NO_OFFSET

  // Sound
  { "Ton",
    "Sound",
    "Zvuk" },  // STR_SOUND_TITLE
  { "Lautsprecher am SPK-Anschluss",
    "Speaker on the SPK connector",
    "Reproduktor na konektoru SPK" },  // STR_SOUND_SUB
  { "Piepen beim Tag-Lesen",
    "Beep when a tag is read",
    "Pípnout při čtení tagu" },  // STR_SND_NFC
  { "Piepen nach Tag-Schreiben",
    "Beep when a tag is written",
    "Pípnout při zápisu tagu" },  // STR_SND_WRITE
  { "Piepen bei Auto-Gewicht",
    "Beep on auto weight",
    "Pípnout při automatickém vážení" },  // STR_SND_WEIGHT
  { "Lautstärke",
    "Volume",
    "Hlasitost" },  // STR_SND_VOLUME_LABEL
  { "Klang",
    "Tone set",
    "Sada tónů" },  // STR_SND_SET
  { "Piepser (kurz und hell)",
    "Beeps (short and bright)",
    "Pípnutí (krátká a jasná)" },  // STR_SND_SET_BEEP
  { "Glocke (weich, klingt aus)",
    "Chimes (soft, ringing out)",
    "Zvonky (měkké, doznívající)" },  // STR_SND_SET_CHIME
  { "Piepen bei Schreibauftrag",
    "Beep on a write request",
    "Pípnout při dotazu na zápis" },  // STR_SND_ASK
  { "Piepen nach Etikettendruck",
    "Beep after a label print",
    "Pípnout po tisku štítku" },  // STR_SND_PRINT
  { "Piepen nach Firmware-Update",
    "Beep after a firmware update",
    "Pípnout po aktualizaci firmwaru" },  // STR_SND_UPDATE
  { "Piepen bei Verbindungsabbruch",
    "Beep when the connection drops",
    "Pípnout při ztrátě spojení" },  // STR_SND_LINK
  { "Dieser Bambu-Tag gehört zu einer anderen Spule und wird nicht verknüpft.",
    "This Bambu tag belongs to another spool and is not linked.",
    "Tento tag Bambu patří k jiné cívce a nebyl propojen." },  // STR_TAG2_OTHER_SPOOL

  // Remembered WiFi networks: the connected one becomes the preferred one
  { "Bevorzugen",
    "Make preferred",
    "Nastavit jako preferovanou" },  // STR_WIFI_PREFER
  { "Farbcode",
    "Colour code",
    "Kód barvy" },  // STR_W_TAG_COLOR_HEX
  { "Verbraucht",
    "Used",
    "Spotřebováno" },  // STR_TV_CONSUMED
  { "Rest",
    "Left",
    "Zbývá" },  // STR_TV_LEFT
  { "Vorheizen",
    "Preheat",
    "Předehřev" },  // STR_TV_PREHEAT
  { "Seriennr.",
    "Serial no.",
    "Sériové č." },  // STR_TV_SERIAL
  { "Charge",
    "Batch",
    "Šarže" },  // STR_TV_BATCH
  { "Gruppe",
    "Workgroup",
    "Pracovní skupina" },  // STR_TV_WORKGROUP
  { "Eigenschaften",
    "Properties",
    "Vlastnosti" },  // STR_TV_PROPS
  { "Code",
    "Code",
    "Kód" },  // STR_TV_CODE
  // ── The full weight of a spool created off the pad ──
  { "(angenommen)",
    "(assumed)",
    "(předpoklad)" },  // STR_TAGNEW_W_ASSUMED
  { "Füllmenge",
    "Full weight",
    "Plná hmotnost" },  // STR_OPT_FULL
  { "%d g angenommen",
    "%d g assumed",
    "předpoklad %d g" },  // STR_OPT_FULL_ASSUMED
  { "Filament auf der vollen Spule, %d bis %d g",
    "Filament on the spool when full, %d to %d g",
    "Filament na plné cívce, %d až %d g" },  // STR_OPT_FULL_RANGE
  // ── Diagnosis: a stored zero that holds a load (Issue #102) ──
  { "Nullpunkt passt nicht",
    "Zero point is off",
    "Nulový bod nesedí" },  // STR_DIAG_ZERO_BANNER
  { "Nullpunkt passt nicht",
    "Zero point is off",
    "Nulový bod nesedí" },  // STR_DIAG_ZERO_TITLE
  { "Beim Start zeigte die Waage deutlich unter 0 g. Meist lag beim "
    "gespeicherten Nullpunkt etwas auf, zum Beispiel eine Spule.\n\n"
    "Nimm alles von der Waage und drücke TARE.\n\n"
    "Sinkt die Zahl danach beim Auflegen, statt zu steigen, sind an der "
    "NAU7802 A+ und A- vertauscht.",
    "At start the scale read well below 0 g. Usually something lay on the "
    "pad as the stored zero was set, a spool for example.\n\n"
    "Take everything off the pad and press TARE.\n\n"
    "If the number then goes down instead of up when you load the pad, A+ and "
    "A- are swapped on the NAU7802.",
    "Při startu váha ukazovala hluboko pod 0 g. Obvykle při nastavení uložené nuly něco leželo na ploše, třeba cívka.\n\nSundejte vše z plochy a stiskněte TARE.\n\nPokud pak číslo při zatížení klesá místo stoupá, jsou na NAU7802 prohozené A+ a A-." },  // STR_DIAG_ZERO_TEXT
  { "Dritte Farbe",
    "Third colour",
    "Třetí barva" },  // STR_W_TAG_COLOR3
  { "Beim Verknüpfen schreiben",
    "Write when linking",
    "Zapisovat při propojení" },  // STR_TW_ROW_AFTER_LINK
  { "Nur verknüpfen, der Tag bleibt, wie er ist",
    "Link only, the tag stays as it is",
    "Jen propojit, tag zůstane, jak je" },  // STR_TWM_OFF_SUB
  { "Vor jedem Schreiben nachfragen",
    "Ask before every write",
    "Před každým zápisem se zeptat" },  // STR_TWM_ASK_SUB
  { "Sofort schreiben, ohne Rückfrage",
    "Write straight away, without asking",
    "Zapsat hned, bez dotazu" },  // STR_TWM_ALWAYS_SUB
  { "Nur für einen PN532. Dieser Leser ist ein PN7160, den Pin 7 ein- und ausschaltet.",
    "Only for a PN532. This reader is a PN7160, which pin 7 switches on and off.",
    "Jen pro PN532. Tato čtečka je PN7160, kterou zapíná a vypíná pin 7." },  // STR_W_NFCRST_PN7160
  { "Leser antwortet nicht",
    "Reader not answering",
    "Čtečka neodpovídá" },  // STR_NFCRST_NOREADER_TITLE
  { "Der Leser hat nach dem Test nicht geantwortet. Das sagt nichts über den Reset-Draht: Prüfe Kabel und Stecker und versuche es noch einmal. Der bisherige Befund bleibt.",
    "The reader did not answer after the check. That says nothing about the reset wire: check the cable and the connector and try again. The earlier verdict stays.",
    "Čtečka po kontrole neodpověděla. O resetovacím vodiči to nic neříká: zkontrolujte kabel a konektor a zkuste to znovu. Dřívější výsledek platí dál." },  // STR_NFCRST_NOREADER_TEXT
  { "Mit der App verbinden",
    "Connect the app",
    "Připojit aplikaci" },  // STR_APP_LINK_TITLE
  { "App-Verbindung",
    "App connection",
    "Připojení aplikace" },  // STR_APP_LINK_TILE
  { "In der App unter Einstellungen > Filamentwaage diese Adresse eintragen:",
    "In the app, enter this address under Settings > Filament scale:",
    "V aplikaci zadejte tuto adresu v Nastavení > Váha filamentu:" },  // STR_APP_LINK_HOWTO
  { "Warte auf den ersten Abgleich aus der App ...",
    "Waiting for the first sync from the app ...",
    "Čekám na první synchronizaci z aplikace ..." },  // STR_APP_LINK_WAIT
  { "Abgeglichen %s  •  %d Spulen",
    "Synced %s  •  %d spools",
    "Synchronizováno %s  •  %d cívek" },  // STR_APP_LINK_SYNCED
  { "%d Spulen gespeichert  •  seit dem Start kein Abgleich",
    "%d spools stored  •  no sync since start",
    "Uloženo %d cívek  •  od startu bez synchronizace" },  // STR_APP_LINK_STORED
  { "gerade eben",
    "just now",
    "právě teď" },  // STR_APP_LINK_NOW
  { "vor %d min",
    "%d min ago",
    "před %d min" },  // STR_APP_LINK_MIN
  { "vor %d h",
    "%d h ago",
    "před %d h" },  // STR_APP_LINK_HOURS
  { "%d Änderungen warten auf die App",
    "%d changes waiting for the app",
    "%d změn čeká na aplikaci" },  // STR_APP_LINK_PENDING
  { "Gesetzt - in der App eintragen",
    "Set - enter it in the app",
    "Nastaveno - zadejte ho v aplikaci" },  // STR_APP_LINK_PASS_SUB_SET
  { "Kein Passwort - jedes Gerät im WLAN darf abgleichen",
    "No password - any device on the WiFi may sync",
    "Bez hesla - synchronizovat smí každé zařízení ve Wi-Fi" },  // STR_APP_LINK_PASS_SUB_UNSET
  { "4 bis 8 Ziffern. Leer speichern entfernt das Passwort.",
    "4 to 8 digits. Saving it empty removes the password.",
    "4 až 8 číslic. Uložení prázdného hesla ho odstraní." },  // STR_APP_LINK_PASS_HINT
  { "Schützt den Abgleich mit der App. Ohne Passwort kann jedes Gerät im selben WLAN das Inventar der Waage lesen und ersetzen.\n\n4 bis 8 Ziffern. In der App unter Einstellungen > Filamentwaage beim Passwort eintragen.",
    "Protects the sync with the app. Without a password any device on the same WiFi can read and replace the scale's inventory.\n\n4 to 8 digits. Enter it in the app under Settings > Filament scale.",
    "Chrání synchronizaci s aplikací. Bez hesla může každé zařízení ve stejné Wi-Fi číst a nahradit inventář váhy.\n\n4 až 8 číslic. V aplikaci ho zadejte v Nastavení > Váha filamentu." },  // STR_APP_LINK_PASS_INFO
  { "Kein WLAN - zuerst das WLAN verbinden",
    "No WiFi - connect the WiFi first",
    "Žádná Wi-Fi - nejprve připojte Wi-Fi" },  // STR_APP_LINK_NO_IP
  { "Spulen",
    "spools",
    "cívek" },  // STR_SPOOLS_WORD
  { "Noch nicht abgeglichen - Einstellungen > Verbindung > App-Verbindung",
    "Not synced yet - Settings > Connection > App connection",
    "Zatím nesynchronizováno - Nastavení > Připojení > Připojení aplikace" },  // STR_SETUP_DONE_APP_LATER
  { "Basiert auf SpoolmanScale von Niko11111 - GPLv3",
    "Based on SpoolmanScale by Niko11111 - GPLv3",
    "Založeno na SpoolmanScale od Niko11111 - GPLv3" },  // STR_INFO_CREDIT
  { "Farbschema",
    "Colour scheme",
    "Barevné schéma" },  // STR_THEME_ROW
  { "Dunkel - tippen für Hell",
    "Dark - tap for light",
    "Tmavé - klepnutím světlé" },  // STR_THEME_ROW_DARK
  { "Hell - tippen für Dunkel",
    "Light - tap for dark",
    "Světlé - klepnutím tmavé" },  // STR_THEME_ROW_LIGHT
};

StringID tagWriteResultString(uint8_t code) {
  switch (code) {
    case TW_OK:            return STR_TW_OK;
    case TW_ERR_NO_TAG:    return STR_TW_ERR_NO_TAG;
    case TW_ERR_NOT_NTAG:  return STR_TW_ERR_NOT_NTAG;
    case TW_ERR_BACKEND:   return STR_TW_ERR_BACKEND;
    case TW_ERR_SPACE:     return STR_TW_ERR_SPACE;
    case TW_ERR_OTHER_TAG: return STR_TW_ERR_OTHER_TAG;
    case TW_ERR_OTHER_TAG_WRITE: return STR_TW_ERR_OTHER_TAG_W;
    case TW_ERR_NOT_BLANK: return STR_TW_ERR_NOT_BLANK;
    default:               return STR_TW_ERR_WRITE;
  }
}

// Without this, a missing entry is not a compile error: every string from the
// gap onwards reads as the wrong one, in every language, and the only symptom
// is a UI that looks scrambled. That is what a merge produces when two
// branches both append here, and nothing else would catch it.
static_assert(sizeof(STRINGS) / sizeof(STRINGS[0]) == STR_COUNT,
              "STRINGS and the StringID enum are out of step");
