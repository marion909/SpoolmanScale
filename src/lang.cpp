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
  { "Abbrechen",       "Cancel",       "Annuler" },  // STR_CANCEL
  { "Zurück",          "Back",         "Retour" },  // STR_BACK
  { "ID neu eingeben", "Enter new ID", "Ressaisir l'ID" },  // STR_ENTER_NEW_ID

  // Mainscreen Labels
  { "App",
    "App",
    "App" },  // STR_LBL_SPOOLMAN
  { "Letzte Benutzung", "Last used",   "Dernier usage" },  // STR_LBL_LAST_USED
  { "Letzte Trocknung", "Last dried",  "Dernier séchage" },  // STR_LBL_LAST_DRIED
  { "Temperatur",       "Temperature", "Température" },  // STR_LBL_TEMP
  { "Hersteller",       "Vendor",      "Fabricant" },  // STR_LBL_VENDOR

  // Mainscreen Status
  { "Spule an Reader halten...",    "Hold spool near reader...",    "Présentez la bobine..." },  // STR_WAIT_SCAN
  { "NFC Tag erkannt",              "NFC tag detected",             "Tag NFC détecté" },  // STR_TAG_FOUND
  { "Kein WLAN",                    "No WiFi",                      "Pas de WiFi" },  // STR_NO_WIFI
  { "Warte...",                     "Please wait...",               "Patientez..." },  // STR_WAIT
  { "Warte auf Scan...",            "Waiting for scan...",          "Attente du scan..." },  // STR_WAIT_SCAN_SM
  { "unbekannt",                    "unknown",                      "inconnu" },  // STR_UNKNOWN
  { "nicht lesbar",                 "not readable",                 "illisible" },  // STR_NOT_READABLE
  { "heute",                        "today",                        "aujourd'hui" },  // STR_TODAY
  { "gestern",                      "yesterday",                    "hier" },  // STR_YESTERDAY
  { "vor %d Tagen",                 "%d days ago",                  "il y a %d jours" },  // STR_DAYS_AGO
  { "Fehler beim Speichern",        "Error saving",                 "Échec de sauvegarde" },  // STR_ERR_SAVE
  { "Nicht in der App",
    "Not in the app",
    "Not in the app" },  // STR_NOT_IN_SPOOLMAN
  { "Archiviert",                   "Archived",                     "Archivée" },  // STR_ARCHIVED
  { "Lese Tag...",                  "Reading tag...",               "Lecture du tag..." },  // STR_READING_TAG
  { "Durchsuche Inventar...", "Searching inventory...",
    "Parcours de l'inventaire..." },  // STR_SEARCHING_INVENTORY
  { "Durchsuche Inventar... %u KB", "Searching inventory... %u KB",
    "Parcours de l'inventaire... %u ko" },  // STR_SEARCHING_INVENTORY_KB

  // Mainscreen Buttons
  { "Gewicht updaten",  "Update Weight", "Envoyer le poids" },  // STR_BTN_WEIGHT
  { "Heute getrocknet", "Dried today",   "Noter le séchage" },  // STR_BTN_DRIED
  { "Spule verknüpfen", "Link Spool",    "Lier la bobine" },  // STR_BTN_LINK

  // Welcome Screen

  // WiFi Setup
  { "WLAN einrichten",          "WiFi setup",           "Réglage du WiFi" },  // STR_WIFI_TITLE
  { "Netzwerke suchen...",      "Scanning networks...", "Recherche des réseaux..." },  // STR_WIFI_SCAN
  { "Keine Netzwerke gefunden", "No networks found",    "Aucun réseau trouvé" },  // STR_WIFI_NO_NET
  { "Passwort für: %s",         "Password for: %s",     "Pour le réseau %s" },  // STR_WIFI_PASS_HINT
  { "Passwort...",              "Password...",          "Mot de passe..." },  // STR_WIFI_PASS_PLACEHOLDER
  { "Verbinde mit %s...",       "Connecting to %s...",  "Connexion à %s..." },  // STR_WIFI_CONNECTING

  // Settings
  { "Einstellungen",                  "Settings",                       "Réglages" },  // STR_SETTINGS_TITLE
  { "Verbindung",                     "Connection",                     "Connexion" },  // STR_TILE_CONNECTION
  { "WLAN | App-Verbindung",
    "WiFi | App connection",
    "WiFi | App connection" },  // STR_TILE_CONN_SUB
  { "Spulen & Waage",                 "Spools & scale",                 "Bobines et balance" },  // STR_TILE_SCALE
  { "Tags | Wiegen | Kalibrieren",
    "Tags | Weighing | Calibration",
    "Tags | Weighing | Calibration" },  // STR_TILE_SCALE_SUB
  { "Display/Ton",                    "Display/Sound",                  "Affichage/Son" },  // STR_TILE_DISPLAY
  { "Helligkeit | Schlaf | Ton", "Brightness | Sleep | Sound",
    "Luminosité | Veille | Son" },  // STR_TILE_DISPLAY_SUB
  { "System",                         "System",                         "Système" },  // STR_TILE_SYSTEM
  { "Update | Sprache | Info",
    "Update | Language | Info",
    "Update | Language | Info" },  // STR_TILE_SYSTEM_SUB

  // Connection
  { "WLAN-Einstellungen", "WiFi settings",     "Réglages WiFi" },  // STR_BTN_WIFI_SETTINGS
  { "Nicht konfiguriert", "Not configured",    "Non configuré" },  // STR_BTN_WIFI_NONE
  { "WLAN-Status",        "WiFi status",       "État du WiFi" },  // STR_BTN_WIFI_STATUS
  { "Nicht verbunden",    "Not connected",     "Sans connexion" },  // STR_BTN_WIFI_STATUS_SUB

  // Scale
  { "Spulen & Waage", "Spools & scale", "Bobines et balance" },  // STR_SCALE_TITLE
  { "Kalibrierung",   "Calibration",    "Étalonnage" },  // STR_BTN_CALIBRATE
  { "Beutelgewicht",  "Bag weight",     "Poids du sachet" },  // STR_BTN_BAGWEIGHT

  // Calibration
  { "Kalibrierung",             "Calibration",              "Étalonnage" },  // STR_CAL_TITLE
  { "Fehler: Gewicht = 0",      "Error: weight = 0",        "Erreur : poids = 0" },  // STR_CAL_ZERO_ERR
  { LV_SYMBOL_OK "  Berechnen", LV_SYMBOL_OK "  Calculate", LV_SYMBOL_OK "  Calculer" },  // STR_BTN_CALCULATE

  // Bag weight
  { "Vakuumbeutel inkl. Silikagelpack in Gramm, 0 = kein Beutel",
    "Vacuum bag incl. silica gel pack in grams, 0 = no bag",
    "Sachet sous vide, gel de silice en g, 0 = sans sachet" },  // STR_BAG_DESC
  { "Ungültiger Wert",   "Invalid value", "Valeur invalide" },  // STR_BAG_INVALID

  // Display
  { "Display", "Display", "Affichage" },  // STR_DISPLAY_TITLE
  { LV_SYMBOL_IMAGE "  Helligkeit",
    LV_SYMBOL_IMAGE "  Brightness",
    LV_SYMBOL_IMAGE "  Luminosité" },  // STR_BRIGHT_LABEL
  { LV_SYMBOL_EYE_OPEN "  Dimmen nach (Min.)",
    LV_SYMBOL_EYE_OPEN "  Dim after (min.)",
    LV_SYMBOL_EYE_OPEN "  Atténuer après (min)" },  // STR_DIM_LABEL
  { LV_SYMBOL_POWER "  Tiefschlaf nach (Min.)",
    LV_SYMBOL_POWER "  Deep sleep after (min.)",
    LV_SYMBOL_POWER "  Veille profonde après (min)" },  // STR_SLEEP_LABEL

  // System
  { "System", "System",
    "Système" },  // STR_SYSTEM_TITLE
  { "Sprache, Datum, Zeitzone", "Language, date, time zone",
    "Langue, date, fuseau horaire" },  // STR_BTN_LANG_SUB
  { "Firmware Update", "Firmware Update",
    "Mise à jour firmware" },  // STR_BTN_FW_UPDATE
  { "Neue Version direkt von GitHub",
    "New version straight from GitHub",
    "New version straight from GitHub" },  // STR_BTN_FW_SUB
  { "Info & Unterstützung", "Info & Support",
    "Info et soutien" },  // STR_BTN_INFO
  { "Anleitung - Ko-fi - GitHub - Discord - MakerWorld", "Manual - Ko-fi - GitHub - Discord - MakerWorld",
    "Manuel - Ko-fi - GitHub - Discord - MakerWorld" },  // STR_BTN_INFO_SUB

  // Language screen
  { "Sprache / Language", "Sprache / Language", "Langue / Language" },  // STR_LANG_TITLE
  { "Sprache und Datumsformat starten das Gerät neu.",
    "Language and date format restart the device.",
    "Choisir une langue ou un format de date redémarre l'appareil." },  // STR_LANG_HINT
  { "Datum / Date format:", "Datum / Date format:", "Format de date :" },  // STR_DATE_FMT_LABEL

  // QR Popups
  { "Projekt gefällt dir? Kauf mir einen Kaffee!",
    "Support this project!",
    "Le projet vous plaît ? Offrez-moi un café !" },  // STR_QR_KOFI_DESC
  { "Quellcode, Releases & Dokumentation",
    "Source code, releases & docs",
    "Code source, versions et documentation" },  // STR_QR_GITHUB_DESC
  { "Community, Fragen & Support",
    "Community, questions & support",
    "Communauté, questions et entraide" },  // STR_QR_DISCORD_DESC
  { "3D-Modelle & Designs auf MakerWorld",
    "3D models & designs on MakerWorld",
    "Modèles 3D et créations sur MakerWorld" },  // STR_QR_MAKER_DESC
  { "Ja, bestätigen",               "Yes, confirm",       "Oui, confirmer" },  // STR_BTN_CONFIRMED


  // Link Flow
  { "Bambu-Spule verknüpfen", "Link Bambu spool",  "Lier une bobine Bambu" },  // STR_LINK_BAMBU_TITLE
  { "Unbekannte Spule",       "Unknown spool",     "Bobine inconnue" },  // STR_LINK_NTAG_TITLE
  { "Spool-ID eingeben",      "Enter Spool-ID",    "Saisir l'ID de bobine" },  // STR_BTN_ENTER_ID
  { "Aus Liste wählen",       "Choose from list",  "Choisir dans la liste" },  // STR_BTN_FROM_LIST
  { "Prüfe...",               "Checking...",       "Vérification..." },  // STR_LINK_CHECKING
  { "ID nicht gefunden",      "ID not found",      "ID introuvable" },  // STR_LINK_ID_NOT_FOUND
  { "HTTP Fehler %d",         "HTTP Error %d",     "Erreur HTTP %d" },  // STR_LINK_HTTP_ERR
  { "JSON Fehler",            "JSON error",        "Erreur JSON" },  // STR_LINK_JSON_ERR
  { "Kein WLAN",              "No WiFi",           "Pas de WiFi" },  // STR_LINK_NO_WIFI
  { LV_SYMBOL_WARNING "  Spule bereits verknüpft",
    LV_SYMBOL_WARNING "  Tag already assigned!",
    LV_SYMBOL_WARNING "  Bobine déjà liée" },  // STR_WARN_A_TITLE
  { LV_SYMBOL_WARNING "  Trotzdem verknüpfen",
    LV_SYMBOL_WARNING "  Link anyway",
    LV_SYMBOL_WARNING "  Lier quand même" },  // STR_BTN_OVERWRITE
  { "Hersteller wählen  (%d Spulen)", "Choose vendor  (%d spools)",
    "Choisir le fabricant  (%d bobines)" },  // STR_VENDOR_TITLE
  { "Material wählen",                "Choose material",            "Choisir le matériau" },  // STR_MAT_TITLE
  { "Keine Spulen ohne Tag\nin der App gefunden.",
    "No unlinked spools\nfound in the app.",
    "No unlinked spools\nfound in the app." },  // STR_NO_VENDORS
  { "Keine Materialien gefunden.", "No materials found.",
    "Aucun matériau trouvé." },  // STR_NO_MATERIALS
  { "Keine passenden Spulen.\nBitte per ID verknüpfen.", "No matching spools.\nPlease link via ID.",
    "Aucune bobine correspondante.\nLiez la bobine par son ID." },  // STR_NO_SPOOLS
  { "Verknüpfen?", "Link this spool?",
    "Lier cette bobine ?" },  // STR_CONFIRM_LINK
  { LV_SYMBOL_OK "  Verknüpfen", LV_SYMBOL_OK "  Link",
    LV_SYMBOL_OK "  Lier" },  // STR_LINK_OK

  // Tare
  { LV_SYMBOL_WARNING "  Waage nicht bereit",
    LV_SYMBOL_WARNING "  Scale not ready",
    LV_SYMBOL_WARNING "  Balance non prête" },  // STR_TARE_NOT_READY
  { "API Fehler", "API Error", "Erreur d'API" },  // STR_API_ERROR

  // Reboot popup
  { "Neustart erforderlich", "Restart required", "Redémarrage nécessaire" },  // STR_REBOOT_TITLE
  { "Einstellung wird nach\ndem Neustart aktiv.",
    "Setting takes effect\nafter restart.",
    "Le réglage s'applique après\nle redémarrage." },  // STR_REBOOT_MSG
  { LV_SYMBOL_REFRESH "  Jetzt neu starten",
    LV_SYMBOL_REFRESH "  Restart now",
    LV_SYMBOL_REFRESH "  Redémarrer" },  // STR_REBOOT_BTN

  // WiFi quality
  { "Ausgezeichnet", "Excellent",    "Excellent" },  // STR_WIFI_QUAL_EXCELLENT
  { "Gut",           "Good",         "Bon" },  // STR_WIFI_QUAL_GOOD
  { "Mittel",        "Medium",       "Moyen" },  // STR_WIFI_QUAL_MEDIUM
  { "Schwach",       "Weak",         "Faible" },  // STR_WIFI_QUAL_WEAK
  { "Verbunden",     "Connected",    "Connecté" },  // STR_WIFI_STATUS_CONNECTED
  { "Getrennt",      "Disconnected", "Déconnecté" },  // STR_WIFI_STATUS_DISCONNECTED

  // Numpad buttons
  { LV_SYMBOL_OK "  Speichern", LV_SYMBOL_OK "  Save", LV_SYMBOL_OK "  Enregistrer" },  // STR_BTN_SAVE

  // Spool list title
  { "Alle", "All", "Toutes" },  // STR_SPOOLS_ALL

  // Settings calibration sub
  { "Faktor: %.2f", "Factor: %.2f", "Facteur : %.2f" },  // STR_CAL_FACTOR_SHORT

  // Archive confirm
  { "Spule wirklich\narchivieren?", "Really archive\nthis spool?",
    "Voulez-vous vraiment\narchiver cette bobine ?" },  // STR_ARCHIVE_CONFIRM


  // Bag weight current label
  { "Aktuell: %.0f g", "Current: %.0f g", "Actuel : %.0f g" },  // STR_BAG_CURRENT

  // Warn popup A fields
  { "Spule #%d  |  %s %s\nAkt. Tag: %s",
    "Spool #%d  |  %s %s\nCur. tag: %s",
    "Bobine #%d  |  %s %s\nTag : %s" },  // STR_WARN_A_SPOOL_INFO
  { "Spule #%d\nAkt. Tag: %s",
    "Spool #%d\nCur. tag: %s",
    "Bobine #%d\nTag : %s" },  // STR_WARN_A_SPOOL_SHORT

  // Link entry context
  { "%s | nicht in der App",
    "%s | not in the app",
    "%s | not in the app" },  // STR_LINK_CTX_NOT_IN_SM


  // First boot welcome screen
  { "Willkommen!",
    "Welcome!",
    "Bienvenue !" },  // STR_FIRSTBOOT_TITLE

  // Calibration reminder screen
  { "Waage kalibrieren",
    "Calibrate scale",
    "Étalonner la balance" },  // STR_CAL_REMINDER_TITLE
  { LV_SYMBOL_EDIT "  Jetzt kalibrieren",
    LV_SYMBOL_EDIT "  Calibrate now",
    LV_SYMBOL_EDIT "  Étalonner" },  // STR_CAL_REMINDER_NOW

  // More info filament screen
  { "Mehr Info",
    "More info",
    "Plus d'infos" },  // STR_BTN_MORE_INFO

  // GitHub OTA check screen
  { "GitHub Update",
    "GitHub Update",
    "Mise à jour GitHub" },  // STR_GH_OTA_TITLE
  { "Auf Updates prüfen",
    "Check for Updates",
    "Rechercher des mises à jour" },  // STR_GH_OTA_CHECK_BTN
  { "Prüfen...",
    "Checking...",
    "Recherche..." },  // STR_GH_OTA_CHECKING
  { "Kein WLAN - bitte zuerst verbinden",
    "No WiFi - please connect first",
    "Pas de WiFi - connectez-vous d'abord" },  // STR_GH_OTA_NO_WIFI
  { "Bereits aktuell",
    "Already up to date",
    "Déjà à jour" },  // STR_GH_OTA_UP_TO_DATE
  { "Update verfügbar: %s",
    "Update available: %s",
    "Mise à jour disponible : %s" },  // STR_GH_OTA_UPDATE_AVAIL
  { "Jetzt installieren",
    "Install Now",
    "Installer maintenant" },  // STR_GH_OTA_UPDATE_BTN
  { "Installiere... bitte warten",
    "Installing... please wait",
    "Installation... veuillez patienter" },  // STR_GH_OTA_FLASHING
  { "Update erfolgreich - startet neu...",
    "Update successful - restarting...",
    "Mise à jour réussie - redémarrage..." },  // STR_GH_OTA_FLASH_OK
  { "Update fehlgeschlagen",
    "Update failed",
    "Échec de la mise à jour" },  // STR_GH_OTA_FLASH_FAIL
  { "Installiert: %s",
    "Installed: %s",
    "Installée : %s" },  // STR_GH_OTA_INSTALLED
  { "Vorabversionen",
    "Pre-release",
    "Pré-versions" },  // STR_GH_OTA_PRERELEASE
  { "Automatisch suchen",
    "Auto check",
    "Recherche auto" },  // STR_GH_OTA_AUTOCHECK
  { "Ältere Version verfügbar: %s",
    "Older release available: %s",
    "Version plus ancienne disponible : %s" },  // STR_GH_OTA_OLDER
  { "Zurückstufen",
    "Downgrade",
    "Rétrograder" },  // STR_GH_OTA_DOWNGRADE_BTN
  { "Auf %s zurückstufen?\nDiese Version ist älter als die installierte.",
    "Downgrade to %s?\nThis release is older than the installed one.",
    "Revenir à %s ?\nCette version est plus ancienne que celle installée." },  // STR_GH_OTA_DOWNGRADE_ASK

  { "Last Used Modus",
    "Last Used Mode",
    "Mode Last Used" },  // STR_BTN_LASTUSED_MODE
  { "Zuletzt benutzt oder zuletzt gewogen",
    "Last used or last weighed",
    "Last used or last weighed" },  // STR_BTN_LASTUSED_MODE_SUB
  { "Last Used Modus",
    "Last Used Mode",
    "Mode Last Used" },  // STR_LASTUSED_TITLE
  { "OpenSpoolMan",
    "OpenSpoolMan",
    "OpenSpoolMan" },  // STR_LASTUSED_OPT_OSM
  { "Zuletzt gewogen",
    "Last Weighed",
    "Dernière pesée" },  // STR_LASTUSED_OPT_WEIGHED
  { "Wird die Nutzung deines Filaments in der App erfasst, zeigt der Hauptscreen das Datum der letzten Benutzung aus der App.",
    "If your filament usage is tracked in the app, the main screen shows the date of the last use from the app.",
    "If your filament usage is tracked in the app, the main screen shows the date of the last use from the app." },  // STR_LASTUSED_DESC_OSM
  { "Die Waage speichert beim Wiegen das Datum im Feld 'Zuletzt benutzt' der Spule. Der Hauptscreen zeigt dann 'Zuletzt gewogen' statt 'Zuletzt benutzt'.",
    "When weighing, the scale stores the date in the spool's 'Last used' field. The main screen then shows 'Last weighed' instead of 'Last used'.",
    "When weighing, the scale stores the date in the spool's 'Last used' field. The main screen then shows 'Last weighed' instead of 'Last used'." },  // STR_LASTUSED_DESC_WEIGHED
  // BamBuddy's own inventory stores consumption and derives the rest, so it
  // cannot hold more filament than the label promises. Asked before writing
  // rather than letting the value snap back on the next scan.
  { "Mehr als das Etikett",
    "More than the label",
    "Dépasse l'étiquette" },  // STR_BB_CAP_TITLE
  { "Gemessen: %.0f g. Das Etikett sagt %.0f g. Mehr, als das Etikett hergibt, lässt sich nicht speichern - der Rest stünde danach wieder auf voll.",
    "Measured: %.0f g. The label says %.0f g. No more than the label allows can be stored, so the remainder would read as full again.",
    "Mesuré : %.0f g. L'étiquette indique %.0f g. Impossible d'enregistrer plus que l'étiquette : le poids restant serait ramené à celui d'une bobine pleine." },  // STR_BB_CAP_BODY
  { "Etikett auf %.0f g anheben",
    "Raise label to %.0f g",
    "Porter l'étiquette à %.0f g" },  // STR_BB_CAP_RAISE
  { "Etikett behalten",
    "Keep the label",
    "Garder l'étiquette" },  // STR_BB_CAP_KEEP
  { "AMS ansehen",
    "Show the AMS",
    "Voir l'AMS" },  // STR_AMSV_BTN
  { "Werkseinstellungen",         "Factory Reset",      "Réinitialisation" },  // STR_BTN_FACTORY_RESET
  { "Alle Einstellungen löschen", "Erase all settings", "Effacer tous les réglages" },  // STR_BTN_FACTORY_RESET_SUB
  { "Werkseinstellungen?",        "Factory Reset?",     "Réinitialiser ?" },  // STR_FACTORY_RESET_TITLE
  { "Alle Einstellungen werden gelöscht:\nWLAN, Kalibrierung, Sprache\nund alle anderen Daten.\nDanach startet das Gerät neu.",
    "All settings will be erased:\nWiFi, calibration, language\nand all other data.\nThe device will restart afterwards.",
    "All settings will be erased:\nWiFi, calibration, language\nand all other data.\nThe device will restart afterwards." },  // STR_FACTORY_RESET_MSG
  { "Ja, alles löschen",     "Yes, erase everything", "Oui, tout effacer" },  // STR_FACTORY_RESET_CONFIRM
  { "Neu / Kopie",           "New / Copy",            "Nouveau / Copie" },  // STR_BTN_COPY_SPOOL
  { "Spule kopieren",        "Copy spool",            "Copier la bobine" },  // STR_COPY_TITLE
  { "Spulen-ID eingeben",
    "Enter spool ID",
    "Enter spool ID" },  // STR_COPY_ID_BTN
  { "Aktive Spulen",         "Active spools",         "Bobines actives" },  // STR_COPY_ACTIVE_BTN
  { "Archivierte Spulen",    "Archived spools",       "Bobines archivées" },  // STR_COPY_ARCHIVED_BTN
  { "Neue Spule anlegen?",   "Create new spool?",     "Créer une bobine ?" },  // STR_COPY_CONFIRM_TITLE
  { "Spule erstellt!",       "Spool created!",        "Bobine créée !" },  // STR_COPY_OK
  { "Fehler beim Erstellen", "Error creating spool",  "Échec de la création" },  // STR_COPY_FAIL
  { "Keine Spulen gefunden", "No spools found",       "Aucune bobine trouvée" },  // STR_COPY_NO_SPOOLS
  { "Unlink",                "Unlink",                "Dissocier" },  // STR_UNLINK_BTN
  { "Spule unlinken?",       "Unlink spool?",         "Dissocier la bobine ?" },  // STR_UNLINK_TITLE
  { "Trennt den Tag von der Spule.\nDie Spule bleibt erhalten.",
    "Detaches the tag from the spool.\nThe spool itself is kept.",
    "Detaches the tag from the spool.\nThe spool itself is kept." },  // STR_UNLINK_MSG
  { "Ja, unlinken", "Yes, unlink",
    "Oui, dissocier" },  // STR_UNLINK_CONFIRM
  { "Verbinde mit WLAN...", "Connecting to WiFi...",
    "Connexion au WiFi..." },  // STR_WIFI_CONNECTING_BOOT
  { "Gerät wird gestartet...", "Starting up, please wait...",
    "Démarrage de l'appareil..." },  // STR_BOOTING
  { "Neu starten", "Restart",
    "Redémarrer" },  // STR_BTN_REBOOT
  { "Gerät neu starten", "Restart device",
    "Redémarrer l'appareil" },  // STR_BTN_REBOOT_SUB
  { "Ganze Gramm", "Whole grams",
    "Grammes entiers" },  // STR_WHOLE_GRAM
  { "Mehr Spulen gefunden - nicht gelistet? Per Spool-ID verknüpfen", "More spools found - not listed? Use Spool-ID",
    "Liste incomplète - bobine absente ? Liez-la par son ID" },  // STR_LIST_MORE_SPOOLS
  { "Mehr Hersteller gefunden - nicht gelistet? Per Spool-ID verknüpfen", "More vendors found - not listed? Use Spool-ID",
    "Liste incomplète - fabricant absent ? Liez par l'ID de bobine" },  // STR_LIST_MORE_VENDORS
  { "Mehr Materialien gefunden - nicht gelistet? Per Spool-ID verknüpfen", "More materials found - not listed? Use Spool-ID",
    "Liste incomplète - matériau absent ? Liez par l'ID de bobine" },  // STR_LIST_MORE_MATS

  // Auto-Weight: the help text behind the switch in the scale menu
  { "Liegt eine erkannte Spule 4 Sekunden still, wird ihr Gewicht ohne Beutel gesendet. Unter 1 g Änderung wird nichts gesendet. Ist sie mehr als 5 g schwerer als gespeichert, sendet die Waage nicht und fragt nach.",
    "When a recognised spool lies still for 4 seconds, its weight is sent, without the bag. Under 1 g of change nothing is sent. If it is more than 5 g heavier than stored, the scale sends nothing and asks.",
    "Quand une bobine reconnue reste immobile 4 secondes, son poids est envoyé, sans le sachet. En dessous de 1 g de différence, rien n'est envoyé. Si elle pèse plus de 5 g de plus que la valeur enregistrée, la balance n'envoie rien et demande." },  // STR_AUTO_WEIGHT_INFO
  { "Lagerort",
    "Location",
    "Emplacement" },  // STR_BTN_LOCATION
  { "Lagerort wählen",
    "Select location",
    "Choisir l'emplacement" },  // STR_LOCATION_TITLE
  { LV_SYMBOL_CLOSE " Kein Lagerort",
    LV_SYMBOL_CLOSE " No location",
    LV_SYMBOL_CLOSE " Aucun emplacement" },  // STR_LOCATION_NONE
  { "Lade...",
    "Loading...",
    "Chargement..." },  // STR_LOCATION_LOADING
  { "Kein WLAN",
    "No WiFi",
    "Pas de WiFi" },  // STR_LOCATION_NO_WIFI
  { "Keine Lagerorte gefunden",
    "No locations found",
    "No locations found" },  // STR_LOCATION_NO_LOCATIONS
  { "Leere Lagerorte werden nicht angezeigt",
    "Empty locations are not shown",
    "Les emplacements vides ne sont pas affichés" },  // STR_LOCATION_HINT_EMPTY
  { "Zu viele Lagerorte - nicht alle angezeigt",
    "Too many locations - not all shown",
    "Trop d'emplacements - tous ne sont pas affichés" },  // STR_LOCATION_LIMIT_HIT
  { "Ortsabfrage bei Entnahme", "Location on removal",
    "Demander l'emplacement au retrait" },  // STR_BTN_AUTO_LOC_POPUP
  { "Weiter",                "Next",              "Suivant" },  // STR_BTN_NEXT
  // Shown instead of a spool count when the server answered but the number
  // could not be asked for yet, which is the normal FilaMan setup case.
  { "AN",                "ON",              "ON" },  // STR_ON
  { "AUS",               "OFF",             "OFF" },  // STR_OFF
  // Names every product in both languages and in every backend mode. Not
  // passed through backendText(), see the comment at the call site.
  { "Kein offizielles Produkt von Anycubic",
    "Not an official Anycubic product",
    "Not an official Anycubic product" },  // STR_NOT_AFFILIATED
  { "Kein Tag erkannt, bitte neu auflegen",
    "No tag detected, place it again",
    "Aucun tag détecté, reposez-le" },  // STR_LINK_NO_TAG

  // Main screen weight box and More-info detail grid
  { "Waage - Spule",     "Scale - Spool",        "Balance - Bobine" },  // STR_LBL_SCALE_SPOOL_CAP
  { "Gesamt",            "Total",                "Total" },  // STR_LBL_TOTAL_CAP
  { "o. Beutel",         "w/o bag",              "s. sachet" },  // STR_LBL_WO_BAG_CAP
  { "Farbe",             "Hex Color",            "Couleur" },  // STR_LBL_HEX_COLOR
  { "Produktionsdatum",  "Production date",      "Date de production" },  // STR_LBL_PRODUCTION_DATE
  { "Artikelnr.",        "Article no.",          "Réf. article" },  // STR_LBL_ARTICLE_NO_SHORT
  { "Leergewicht Spule", "Spool weight (empty)", "Poids bobine vide" },  // STR_LBL_SPOOL_WEIGHT_EMPTY

  // Status bar address selector
  { "Im Statusbalken zeigen", "Show in status bar", "Afficher dans la barre d'état" },  // STR_BTN_IP_STATUSBAR
  { "Gerät",                  "Device",             "Appareil" },  // STR_IP_BAR_DEVICE
  { "Verknüpfen",             "Link",                   "Lier" },  // STR_REMOTE_LINK_CONFIRM

  // Tag versus spool comparison
  { "Tag",      "Tag",      "Tag" },  // STR_REMOTE_LINK_COL_TAG
  { "Spule",    "Spool",    "Bobine" },  // STR_REMOTE_LINK_COL_SPOOL
  { "Material", "Material", "Matériau" },  // STR_REMOTE_LINK_ROW_MATERIAL
  { "Farbe",    "Colour",   "Couleur" },  // STR_REMOTE_LINK_ROW_COLOR
  { "UID nicht hinzugefügt",        "UID not added",            "UID non ajouté" },  // STR_CU_NOT_WRITTEN
  { "Tag hängt schon an Spule #%d", "Tag already on spool #%d",
    "Ce tag est déjà sur la bobine #%d" },  // STR_TAG_ON_OTHER_SPOOL
  { LV_SYMBOL_WARNING "  Spule hat schon UIDs",
    LV_SYMBOL_WARNING "  Spool already has UIDs",
    LV_SYMBOL_WARNING "  La bobine a déjà des UID" },  // STR_WARN_A_ADD_TITLE
  { "Spule #%d  |  %s %s\nHat bereits %d UID(s)",
    "Spool #%d  |  %s %s\nAlready has %d UID(s)",
    "Bobine #%d  |  %s %s\nPorte déjà %d UID" },  // STR_WARN_A_ADD_INFO
  { "Spule #%d\nHat bereits %d UID(s)",
    "Spool #%d\nAlready has %d UID(s)",
    "Bobine #%d\nPorte déjà %d UID" },  // STR_WARN_A_ADD_SHORT
  { "UID hinzufügen", "Add UID", "Ajouter l'UID" },  // STR_BTN_ADD_UID
  { "Diese Spule ist mehrfach gebunden.\nNur den Tag auf der Waage lösen\noder die ganze Bindung?",
    "This spool is bound more than once.\nRemove only the tag on the scale\nor the whole binding?",
    "Cette bobine est liée plusieurs fois.\nDissocier le tag sur la balance\nou toute la liaison ?" },  // STR_UNLINK_MULTI_MSG
  { "Nur diesen Tag",                "Only this tag",                "Ce tag seulement" },  // STR_BTN_UNLINK_ONE
  { "Alle lösen",                    "Unlink all",                   "Tout dissocier" },  // STR_BTN_UNLINK_ALL
  { " (Filament)",                   " (filament)",                  " (filament)" },  // STR_TARE_FROM_FILAMENT
  { " (Hersteller)",                 " (brand)",                     " (fabricant)" },  // STR_TARE_FROM_BRAND
  { "Ohne Beutel wiegen - sonst %.0f g zu viel",
    "Weigh without the bag - %.0f g too much otherwise",
    "Pesez sans le sachet - sinon %.0f g de trop" },  // STR_SPOOL_WEIGHT_BAG_HINT
  { LV_SYMBOL_EYE_CLOSE "  Bildschirm aus nach (Min.)",
    LV_SYMBOL_EYE_CLOSE "  Screen off after (min.)",
    LV_SYMBOL_EYE_CLOSE "  Écran éteint après (min)" },  // STR_SCREENOFF_LABEL
  { "Nie", "Never", "Jamais" },  // STR_SCREENOFF_NEVER
  { "Neu aus Tag anlegen", "Create from tag",
    "Créer depuis le tag" },  // STR_NEWTAG_BTN
  { "Spule aus Tag anlegen?", "Create spool from tag?",
    "Créer la bobine depuis le tag ?" },  // STR_NEWTAG_TITLE
  { "Nenngewicht", "Label weight",
    "Poids nominal" },  // STR_NEWTAG_LABEL_W
  { "Spule angelegt!", "Spool created!",
    "Bobine créée !" },  // STR_NEWTAG_OK

  { "Spoolman NFC (nativ)",   "Spoolman NFC (native)",    "Spoolman NFC (natif)" },  // STR_TF_NATIVE
  { "Vom Server unterstützt", "Supported by the server",  "Pris en charge par le serveur" },  // STR_TF_NATIVE_SUB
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
    "Depuis la version 0.27, Spoolman gère les tags lui-même, au lieu d'un UID dans un champ supplémentaire. Cette ligne est sélectionnable dès que le serveur le permet.\n\nAvantages : une bobine peut porter plusieurs tags, sans liste tassée dans un champ texte. Lire un tag ne demande qu'une requête, qui renvoie directement la bobine, au lieu d'une recherche puis d'une vérification. Et un tag déjà lié à une autre bobine est signalé, au lieu d'être écrasé sans prévenir.\n\nLes champs supplémentaires restent malgré tout sélectionnables : SpoolLink, SpoolSense et FilaMan continuent d'écrire dans les leurs, et si vous utilisez l'un d'eux en parallèle, il vous faut son champ." },  // STR_TF_NATIVE_INFO
  { "extra.tag",                 "extra.tag",                "extra.tag" },  // STR_TF_TAG
  { "Diese Waage, OpenSpoolman", "This scale, OpenSpoolman", "Cette balance, OpenSpoolman" },  // STR_TF_TAG_SUB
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
    "Le champ que cette balance utilise depuis toujours, et où écrivent aussi OpenSpoolman et spoolnymous.\n\nUne seule valeur par bobine, pas de liste. La balance y écrit l'UID en hexadécimal majuscule sans séparateur (la tray_uuid pour un tag Bambu). OpenSpoolman y range son propre identifiant (UUID) : même champ, mais pas forcément même contenu.\n\nLe bon choix, sauf raison contraire." },  // STR_TF_TAG_INFO

  { "extra.nfc_id",                     "extra.nfc_id",                     "extra.nfc_id" },  // STR_TF_NFCID
  { "FilaMan, nfc2klipper, SpoolSense", "FilaMan, nfc2klipper, SpoolSense",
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
    "Le champ sur lequel FilaMan, nfc2klipper et SpoolSense se sont accordés.\n\nUne seule valeur par bobine, pas de liste. Ces logiciels attendent de l'hexadécimal majuscule sans séparateur : la balance écrit donc 04A1B2C3D4E5F6 et non 04:A1:B2:C3:D4:E5:F6, sinon ils ne trouveraient pas l'UID.\n\nUtile si l'un d'eux accède en parallèle à la même base Spoolman." },  // STR_TF_NFCID_INFO

  { "extra.card_uids",         "extra.card_uids",         "extra.card_uids" },  // STR_TF_CARDUIDS
  { "SpoolLink, Snapmaker U1", "SpoolLink, Snapmaker U1", "SpoolLink, Snapmaker U1" },  // STR_TF_CARDUIDS_SUB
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
    "Le champ qu'utilisent SpoolLink (firmware Snapmaker) et Spool Studio.\n\nLe seul champ supplémentaire qui accepte une liste : plusieurs UID séparés par des virgules, en hexadécimal majuscule. C'est la règle sur le Snapmaker U1 : une bobine porte un tag par flasque, pour se monter d'un côté comme de l'autre de l'imprimante.\n\nParmi les champs supplémentaires, seul celui-ci permet l'option « Lier plusieurs tags ». Spoolman NFC le permet aussi, sans cette option, car plusieurs tags y sont la norme et non un format tassé dans un champ texte. Si vous avez le choix, prenez Spoolman NFC ; ce champ convient si SpoolLink doit tourner en parallèle." },  // STR_TF_CARDUIDS_INFO
  { "Lade Spulen ...", "Loading spools ...",
    "Chargement des bobines ..." },  // STR_LOADING_SPOOLS
  { "%d Spulen, sortiere ...", "%d spools, sorting ...",
    "%d bobines, tri en cours ..." },  // STR_LOADING_FILTER
  { "Dieser Bereich ist am Gerät abgeschaltet und wird deshalb nicht ausgeliefert.",
    "This section is disabled on the device, so it is not being served.",
    "Cette section est désactivée sur l'appareil, elle n'est donc pas servie." },  // STR_W_OFF_BODY
  { "Daten, die diese Firmware nicht lesen kann",
    "Data this firmware cannot read",
    "Données que ce firmware ne sait pas lire" },  // STR_W_TAG_UNKNOWN
  { "SKU",
    "SKU",
    "Référence" },  // STR_W_TAG_SKU
  { "Düse",
    "Nozzle",
    "Buse" },  // STR_W_TAG_NOZZLE
  { "Bett",
    "Bed",
    "Plateau" },  // STR_W_TAG_BED
  { "Gewicht",
    "Weight",
    "Poids" },  // STR_W_TAG_WEIGHT
  { "Durchmesser",
    "Diameter",
    "Diamètre" },  // STR_W_TAG_DIA
  { "Länge",
    "Length",
    "Longueur" },  // STR_W_TAG_LENGTH
  { "Strom nicht trennen",
    "Do not cut the power",
    "Ne coupez pas l'alimentation" },  // STR_OTA_KEEP_POWER
  { "Zeitzone",
    "Time zone",
    "Fuseau horaire" },  // STR_TZ_TITLE
  { "Gilt für jeden Zeitstempel des Geräts und für die Zählung der Trocknungstage. Kein Neustart nötig.",
    "Applies to every timestamp the device writes and to the drying day count. No restart needed.",
    "S'applique aux dates et heures notées par l'appareil et au décompte des jours depuis le dernier séchage. Sans redémarrage." },  // STR_TZ_HINT

  { "Tag gefunden - mehrere Spulen",
    "Tag found - several spools",
    "Tag trouvé - plusieurs bobines" },  // STR_TAG_FOUND_DUP
  // ---- device name --------------------------------------------------
  { "Unbekannt",     "Unknown",       "Inconnu" },  // STR_STATUS_UNKNOWN
  { "Tag beschreiben?", "Write tag?", "Écrire le tag ?" },  // STR_TW_ASK_TITLE
  { "Der Tag wird im Format %s beschrieben. Was jetzt darauf steht, geht verloren.",
    "The tag is written as %s. Whatever is on it now is lost.",
    "Le tag sera écrit au format %s. Son contenu actuel sera perdu." },  // STR_TW_ASK_HINT
  { "Beschreiben",               "Write",                      "Écrire" },  // STR_TW_BTN_WRITE
  { "Nicht jetzt",               "Not now",                    "Pas maintenant" },  // STR_TW_BTN_SKIP
  { "Tag beschrieben",           "Tag written",                "Tag écrit" },  // STR_TW_OK
  { "Kein Tag auf dem Leser",    "No tag on the reader",       "Aucun tag sur le lecteur" },  // STR_TW_ERR_NO_TAG
  { "Dieser Tag ist nur lesbar", "This tag can only be read",
    "Ce tag est en lecture seule" },  // STR_TW_ERR_NOT_NTAG
  { "Spule nicht abrufbar", "Spool could not be fetched",
    "Impossible de lire la bobine sur le serveur" },  // STR_TW_ERR_BACKEND
  { "Der Tag ist zu klein für dieses Format. OpenSpool braucht einen NTAG215 mit 496 Byte, TigerTag mindestens einen NTAG213 mit 144 Byte. Die Spule ist trotzdem mit dem Tag verknüpft - sie wird also erkannt, der Tag trägt nur keine Daten.",
    "This tag is too small for the format. OpenSpool wants an NTAG215 with 496 bytes, TigerTag at least an NTAG213 with 144. The spool is linked to the tag all the same, so it is still recognised - the tag just carries no data.",
    "Ce tag est trop petit pour ce format. OpenSpool demande un NTAG215 de 496 octets, TigerTag au moins un NTAG213 de 144 octets. La bobine est tout de même liée au tag et sera donc reconnue, mais le tag ne contient aucune donnée." },  // STR_TW_ERR_SPACE
  { "Fehlgeschlagen - Tag still halten", "Failed - keep the tag still",
    "Échec - gardez le tag immobile" },  // STR_TW_ERR_WRITE

  // Results of a write or an erase
  { "Tag nicht beschrieben", "Tag not written", "Tag non écrit" },  // STR_TW_FAILED
  { "Die Spulendaten stehen jetzt im Format %s auf dem Tag.",
    "The spool data is now on the tag, as %s.",
    "Les données de la bobine sont maintenant sur le tag, au format %s." },  // STR_TW_OK_INFO
  { "Tag auch löschen?", "Erase the tag too?", "Effacer aussi le tag ?" },  // STR_TW_ERASE_ASK_TITLE
  { "Die Verknüpfung ist gelöst. Der Tag trägt die Spulendaten aber weiter.",
    "The link is gone. The tag still carries the spool data though.",
    "La liaison est supprimée, mais le tag contient encore les données de la bobine." },  // STR_TW_ERASE_ASK_HINT
  { "Löschen",      "Erase",      "Effacer" },  // STR_TW_BTN_ERASE
  { "Behalten",     "Keep",       "Conserver" },  // STR_TW_BTN_KEEP
  { "Tag gelöscht", "Tag erased", "Tag effacé" },  // STR_TW_ERASED
  { "Der Tag ist leer und kann neu beschrieben werden.",
    "The tag is empty and ready to be written again.",
    "Le tag est vide et prêt à être réécrit." },  // STR_TW_ERASED_INFO
  { "Tag nicht gelöscht", "Tag not erased", "Tag non effacé" },  // STR_TW_ERASE_FAILED
  { "OK",                 "OK",             "OK" },  // STR_BTN_OK

  // Resetting the calibration, and the two refusals that keep a bad one from
  // being stored in the first place.
  { "Kalibrierung und Tara zurücksetzen?",
    "Reset calibration and tare?",
    "Réinitialiser l'étalonnage et la tare ?" },  // STR_CAL_RESET_CONFIRM
  { "Referenz: 10 - 20000 g", "Reference: 10 - 20000 g", "Référence : 10 - 20000 g" },  // STR_CAL_RANGE_ERR
  { LV_SYMBOL_WARNING "  Messwert unplausibel, nicht gespeichert",
    LV_SYMBOL_WARNING "  Reading implausible, not saved",
    LV_SYMBOL_WARNING "  Mesure invraisemblable, non enregistrée" },  // STR_CAL_IMPLAUSIBLE

  // ---- Writing a tag after a link ----
  { "Tags schreiben",
    "Write tags",
    "Écrire les tags" },  // STR_TW_OPT_ASK
  { "Was nach dem Verknüpfen einer Spule mit dem Tag geschieht. Beim Schreiben wird der ganze Tag ersetzt, sein bisheriger Inhalt geht verloren.\n\nAus: Nur die UID wird mit der Spule verknüpft, der Tag bleibt, wie er ist. Schreiben geht weiter über die Tag-Ansicht.\n\nFragen: Die Waage fragt jedes Mal.\n\nImmer: ohne Rückfrage, gemeldet wird nur das Ergebnis. Bei einem Tag mit Daten eines Herstellers fragt sie trotzdem, einen TigerTag ab Werk beschreibt sie gar nicht.\n\nWelcher Tag für welches Format reicht, steht unter Format. Bambu-Tags lassen sich nicht beschreiben.",
    "What happens to the tag once a spool is linked. Writing replaces the whole tag; whatever is on it now is lost.\n\nOff: only the UID is bound to the spool, the tag stays as it is. Writing is still available in the tag view.\n\nAsk: the scale asks every time.\n\nAlways: no question, only the result is reported. A tag holding a maker's data is still asked about, and a factory TigerTag is never written.\n\nWhich tag suits which format is under Format. Bambu tags cannot be written at all.",
    "What happens to the tag once a spool is linked. Writing replaces the whole tag; whatever is on it now is lost.\n\nOff: only the UID is bound to the spool, the tag stays as it is. Writing is still available in the tag view.\n\nAsk: the scale asks every time.\n\nAlways: no question, only the result is reported. A tag holding a maker's data is still asked about, and a factory TigerTag is never written.\n\nWhich tag suits which format is under Format. Bambu tags cannot be written at all." },  // STR_TW_OPT_ASK_INFO
  { "Format", "Format", "Format" },  // STR_TW_OPT_FMT
  { "Kein Material passte - Filter aufgehoben",
    "No material matched - filter dropped",
    "Aucun matériau ne correspondait - filtre levé" },  // STR_LIST_MAT_IGNORED
  { "Bei Abweichung fragen", "Ask on a mismatch", "Demander en cas d'écart" },  // STR_TW_OPT_MISM
  { "Wenn der Tag nicht zur Spule passt",
    "When the tag disagrees with the spool",
    "Si le tag ne correspond pas à la bobine" },  // STR_TW_OPT_MISM_SUB
  { "Trägt der Tag ein anderes Material, eine andere Marke oder eine deutlich "
    "andere Farbe als die verknüpfte Spule, bietet die Waage an, ihn neu zu "
    "beschreiben. Verglichen wird nur der Inhalt, nicht das Format. Aus "
    "bleibt der Tag unangetastet.",
    "If the tag carries a different material, brand or a clearly different "
    "colour than the spool it is bound to, the scale offers to write it again. "
    "Only the contents are compared, not the format. Off leaves the tag "
    "untouched.",
    "Si le tag indique un autre matériau, une autre marque ou une couleur nettement différente de celle de la bobine liée, la balance propose de le réécrire. Seul le contenu est comparé, pas le format. Désactivé : le tag reste intact." },  // STR_TW_OPT_MISM_INFO
  { "Tag weicht ab",                "Tag disagrees",       "Le tag ne correspond pas" },  // STR_TW_MISM_TITLE
  { "%s",                           "%s",                  "%s" },  // STR_TW_MISM_HINT
  { "Neu beschreiben",              "Write again",         "Réécrire" },  // STR_TW_BTN_REWRITE
  { "Tag",                          "Tag",                 "Tag" },  // STR_TW_MISM_TAG
  { "App",
    "App",
    "App" },  // STR_TW_MISM_SERVER
  { ", %u Byte",                  ", %u bytes",                ", %u octets" },  // STR_W_TAG_KIND_BYTES
  { "Gebunden über: %s",          "Bound through: %s",         "Liée via : %s" },  // STR_UNLINK_SOURCES
  { "Aus",                        "Off",                       "Désactivé" },  // STR_TW_MODE_OFF
  { "Fragen",                     "Ask",                       "Demander" },  // STR_TW_MODE_ASK
  { "Immer",                      "Always",                    "Toujours" },  // STR_TW_MODE_ALWAYS

  // ---- Hardware self diagnosis -----------------------------------------
  { "  -  antippen", "  -  tap for help", "  -  touchez ici" },  // STR_DIAG_TAP
  { "Später",        "Later",             "Plus tard" },  // STR_DIAG_BTN_LATER
  { "Erneut prüfen", "Check again",       "Vérifier à nouveau" },  // STR_DIAG_BTN_RECHECK

  { "Kein Modul am I2C-Bus", "Nothing on the I2C bus", "Rien sur le bus I2C" },  // STR_DIAG_BUS_EMPTY_BANNER
  { "Kein Modul am I2C-Bus", "Nothing on the I2C bus", "Rien sur le bus I2C" },  // STR_DIAG_BUS_EMPTY_TITLE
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
    "Ni le lecteur NFC ni le convertisseur de la balance (NAU7802) ne répondent.\n\nDans la prise I/O à 8 broches, le câble à 7 broches doit être aligné sur le côté gauche. Décalé d'une seule broche, il n'alimente plus aucun des deux modules.\n\nVérifiez la broche 1 (5V, rouge), la broche 2 (GND, noir), la broche 3 (SDA, jaune) et la broche 4 (SCL, vert)." },  // STR_DIAG_BUS_EMPTY_TEXT

  { "Waagen-ADC fehlt (NAU7802)", "Scale ADC missing (NAU7802)",
    "Convertisseur absent (NAU7802)" },  // STR_DIAG_NAU_MISSING_BANNER
  { "Waagen-ADC fehlt", "Scale ADC missing",
    "Convertisseur de la balance absent" },  // STR_DIAG_NAU_MISSING_TITLE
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
    "Le NAU7802 ne répond pas à l'adresse 0x2A. Le lecteur NFC, lui, répond : les fils SDA et SCL sont donc bons en principe.\n\nVérifiez les fils VIN, GND, SDA et SCL sur le NAU7802.\n\nSur les câbles STEMMA QT tout faits d'autres fabricants, l'ordre des broches diffère souvent de celui du câble WT32.\n\nSi cet appareil est volontairement monté sans balance, désactivez « Balance présente » dans Réglages > Bobines et balance : ce message disparaîtra." },  // STR_DIAG_NAU_MISSING_TEXT

  { "NFC-Reader fehlt (PN532)", "NFC reader missing (PN532)",
    "Lecteur NFC absent (PN532)" },  // STR_DIAG_PN532_MISSING_BANNER
  { "NFC-Reader fehlt",         "NFC reader missing",         "Lecteur NFC absent" },  // STR_DIAG_PN532_MISSING_TITLE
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
    "Le PN532 ne répond pas à l'adresse 0x24. Le convertisseur de la balance, lui, répond : les fils SDA et SCL sont donc bons en principe.\n\nVérifiez d'abord les deux interrupteurs DIP du module : pour l'I2C, SW1 doit être sur ON et SW2 sur OFF. En position HSU ou SPI, la puce ne répond pas du tout sur le bus I2C - c'est exactement le symptôme observé.\n\nSinon, le PN532 doit recevoir le 5V de la broche 1 du câble I/O. Ne le branchez pas à la suite du NAU7802, par le connecteur STEMMA QT de celui-ci : ce connecteur ne fournit que du 3,3V." },  // STR_DIAG_PN532_MISSING_TEXT

  { "NFC-Reader antwortet nicht", "NFC reader does not answer",
    "Le lecteur NFC ne répond pas" },  // STR_DIAG_PN532_MUTE_BANNER
  { "NFC-Reader meldet sich nicht", "NFC reader stays silent",
    "Le lecteur NFC reste muet" },  // STR_DIAG_PN532_MUTE_TITLE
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
    "Le PN532 se signale à l'adresse 0x24, mais ne répond à aucune commande. Il est donc bien réglé en I2C - sinon il ne se signalerait pas du tout - et les fils SDA et SCL sont bons eux aussi.\n\nVérifiez d'abord les deux interrupteurs DIP : pour l'I2C, SW1 doit être sur ON et SW2 sur OFF. Un interrupteur resté entre deux positions est la cause la plus fréquente.\n\nVérifiez ensuite le 5V sur la broche 1. Avec une tension trop faible, la puce se signale sur le bus sans pouvoir fonctionner.\n\nIci, la balance ne peut pas réinitialiser la puce par un signal : le fil orange RST est relié à une sortie du module, et non à son entrée de réinitialisation. Débrancher puis rebrancher est la seule réinitialisation matérielle possible." },  // STR_DIAG_PN532_MUTE_TEXT

  { "Nicht kalibriert: Gewicht stimmt nicht", "Not calibrated: weight is wrong",
    "Non étalonnée : poids inexact" },  // STR_DIAG_UNCAL_BANNER
  { "Waage nicht kalibriert", "Scale not calibrated",
    "Balance non étalonnée" },  // STR_DIAG_UNCAL_TITLE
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
    "Sans étalonnage, le poids est faux : il peut être beaucoup trop petit ou trop grand, et varier. C'est normal, ce n'est ni une panne ni une erreur de câblage.\n\nPosez un poids connu et étalonnez la balance. D'ici là, n'enregistrez aucun poids dans l'inventaire.\n\nCe n'est que si le poids reste faux ou varie beaucoup après l'étalonnage qu'il faut chercher une panne." },  // STR_DIAG_UNCAL_TEXT

  { "Wägezelle verpolt (A+/A-)", "Load cell reversed (A+/A-)",
    "Capteur de pesée inversé (A+/A-)" },  // STR_DIAG_INVERTED_BANNER
  { "Wägezelle verpolt", "Load cell reversed",
    "Capteur de pesée inversé" },  // STR_DIAG_INVERTED_TITLE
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
    "À vide, la balance affiche une valeur très négative et n'a mesuré aucun poids positif depuis le démarrage. Poser un objet la fait baisser au lieu de l'augmenter.\n\nInversez les deux fils de signal sur le NAU7802 : A+ (blanc) et A- (vert).\n\nRefaites ensuite la tare et l'étalonnage." },  // STR_DIAG_INVERTED_TEXT

  { "Wägezelle unruhig", "Load cell unstable", "Capteur de pesée instable" },  // STR_DIAG_NOISY_BANNER
  { "Wägezelle unruhig", "Load cell unstable", "Capteur de pesée instable" },  // STR_DIAG_NOISY_TITLE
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
    "La mesure varie en permanence de plus de %d g alors que rien ne bouge sur le plateau.\n\nC'est typique d'un fil mal fixé sur le NAU7802. Vérifiez E+ (rouge), E- (noir), A+ (blanc) et A- (vert), à la recherche d'une soudure froide.\n\nVérifiez aussi qu'aucun câble n'appuie contre le plateau de pesée." },  // STR_DIAG_NOISY_TEXT

  { "So kalibrierst du", "How to calibrate", "Comment étalonner" },  // STR_CAL_HELP_TITLE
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
    "1. Videz le plateau et appuyez sur Mettre à zéro. L'affichage doit passer à 0.\n\n2. Posez un poids que vous connaissez exactement. L'idéal est un poids d'environ 1000 g - une bobine pleine, pesée sur une balance de cuisine, suffit amplement.\n\n3. Saisissez ce poids en grammes et appuyez sur Calculer.\n\nPlus le poids de référence est précis, plus les mesures de la balance seront précises ensuite." },  // STR_CAL_HELP_TEXT

  // ---- PN532 reset line, the optional hardware modification ----
  { "Hardware-Umbau möglich", "A hardware change is available",
    "Modification matérielle possible" },  // STR_NFCRST_HINT_TITLE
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
    "Le lecteur NFC de cette balance a déjà dû être redémarré au moins une fois.\n\nUne modification facultative y remédie : déplacer le fil orange RST sur RSTPDN. La balance pourra alors vraiment réinitialiser le lecteur.\n\nLa marche à suivre se trouve dans la documentation, section Wiring (câblage). Contrôlez ensuite le résultat dans Système > Vérifier la réinit. NFC. Si vous ne faites pas cette modification, rien ne sera endommagé." },  // STR_NFCRST_HINT_TEXT
  { "Später",              "Later",             "Plus tard" },  // STR_NFCRST_LATER
  { "Nicht mehr anzeigen", "Do not show again", "Ne plus afficher" },  // STR_NFCRST_NEVER

  { "NFC-Reset prüfen",       "Check NFC reset",       "Vérifier la réinit. NFC" },  // STR_NFCRST_ROW
  { "Nach dem Umlöten",       "After the rewiring",    "Après la modification du câblage" },  // STR_NFCRST_ROW_SUB
  { "Leitung geprüft, aktiv", "Line verified, in use", "Liaison vérifiée, active" },  // STR_NFCRST_ROW_DONE
  { "Reset-Leitung sitzt", "Reset line is there",
    "Liaison de réinitialisation présente" },  // STR_NFCRST_OK_TITLE
  { "Der Leser hat auf die Leitung reagiert. Ab dem nächsten Start benutzt "
    "die Waage den Hardware-Reset.",
    "The reader responded to the line. From the next start the scale uses the "
    "hardware reset.",
    "Le lecteur a réagi à la liaison. Dès le prochain démarrage, la balance utilisera la réinitialisation matérielle." },  // STR_NFCRST_OK_TEXT
  { "Keine Wirkung", "No effect", "Aucun effet" },  // STR_NFCRST_FAIL_TITLE
  { "Der Leser hat nichts gemerkt: Der orange Draht liegt noch auf dem alten "
    "Pad, oder die Lötstelle hat keinen Kontakt. Die Waage arbeitet weiter wie bisher.",
    "The reader did not notice: the orange wire is still on the old pad, or "
    "the joint is not making contact. The scale carries on as before.",
    "Le lecteur n'a pas réagi : le fil orange est encore sur l'ancienne pastille, ou la soudure ne fait pas contact. La balance continue comme avant." },  // STR_NFCRST_FAIL_TEXT

  // ── A link that could not use the selected source ──
  { "Tag-Quelle nicht verfügbar", "Tag source unavailable", "Source de tag indisponible" },  // STR_TF_NOREL_TITLE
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
    "Ce serveur Spoolman ne gère pas encore les tags nativement - cette fonction n'arrive qu'en v0.27. La source choisie est pourtant « Spoolman NFC (natif) ».\n\nLe tag a donc été enregistré dans le champ supplémentaire extra.tag. La bobine est bien retrouvée grâce à lui, mais pas par le chemin le plus rapide.\n\nSolution durable : mettre Spoolman à jour en v0.27 ou plus récent. La balance déplacera alors d'elle-même le tag vers la gestion native, lors de la prochaine liaison." },  // STR_TF_NOREL_TEXT

  // ── The tag on the other flange ──
  { "Zweiten Tag abfragen", "Ask for a second tag", "Demander un second tag" },  // STR_TAG2_ASK
  { "Nach dem Verknüpfen",  "Right after a link",   "Juste après une liaison" },  // STR_TAG2_ASK_SUB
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
    "Activé : après chaque liaison réussie, la balance demande un second tag. Retournez la bobine, posez le tag sur le lecteur, c'est fait - il est lié à la même bobine que le premier.\n\nLa demande d'origine était un second lecteur, un de chaque côté du boîtier. Le matériel ne le permet pas : c'est donc une étape à l'écran qui remplace ce composant.\n\nSur une bobine Bambu, les deux puces portent la même tray_uuid : l'UID de la seconde puce finirait donc par être ajouté de toute façon. La question indique seulement le bon moment pour le faire. Deux NTAG, en revanche, n'ont rien en commun : sans cette question, il faudrait rechercher la bobine à la main une seconde fois.\n\nCette ligne n'apparaît que si la source choisie peut contenir plus d'un tag. L'écriture des données sur le second tag reste décidée par le réglage « Écrire à la liaison »." },  // STR_TAG2_ASK_INFO
  { "Zweiter Tag", "Second tag", "Second tag" },  // STR_TAG2_TITLE
  { "Spule umdrehen und den zweiten Tag auflegen",
    "Turn the spool over and place the second tag",
    "Retournez la bobine et posez le second tag" },  // STR_TAG2_PROMPT
  { "Schließt in %d s",      "Closes in %d s",    "Se ferme dans %d s" },  // STR_TAG2_CLOSES_IN
  { "Fertig",                "Done",              "Terminer" },  // STR_TAG2_BTN_DONE
  { "Zweiter Tag verknüpft", "Second tag linked", "Second tag lié" },  // STR_TAG2_LINKED

  // ── A device built without a load cell ──
  { "Keine Waage angeschlossen", "No scale connected", "Aucune balance connectée" },  // STR_NO_SCALE
  { "Waage vorhanden",           "Scale fitted",       "Balance présente" },  // STR_SCALE_FITTED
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
    "Activé : l'appareil a un capteur de pesée et fonctionne exactement comme avant.\n\nDésactivé : toute la partie pesée disparaît. Le NAU7802 n'est même plus recherché au démarrage, l'écran principal affiche un message à la place des poids et plus rien là où se trouvait TARE, le bouton « Envoyer le poids » devient le bouton « Emplacement », et Étalonnage et Poids du sachet disparaissent de ce menu.\n\nPrévu pour un appareil composé seulement d'un écran et d'un lecteur : poser un tag, voir la bobine, lui attribuer un emplacement et une imprimante. Sans ce réglage, un tel appareil signale en permanence une panne qu'il n'a pas.\n\nLe changement nécessite un redémarrage." },  // STR_SCALE_FITTED_INFO
  { "Tags | Lagerort | Mehr",
    "Tags | Location | More",
    "Tags | Location | More" },  // STR_TILE_SCALE_SUB_OFF

  { "Passwort", "Password", "Mot de passe" },  // STR_WEB_PASS
  { "Passwort nötig: beliebiger Benutzername, das Sync-Passwort der Waage.",
    "Password required: any user name, the scale's sync password.",
    "Password required: any user name, the scale's sync password." },  // STR_W_AUTH_NEEDED
  { "Diese Adresse gehört nicht zur Waage. Bitte über die IP-Adresse oder den "
    "Gerätenamen aufrufen.",
    "This address does not belong to the scale. Open it by IP address or by "
    "its device name.",
    "Cette adresse n'appartient pas à la balance. Ouvrez-la par son adresse IP ou par son nom d'appareil." },  // STR_W_BAD_HOST
  { "Anfrage von einer fremden Seite abgelehnt.",
    "Request from a foreign page refused.",
    "Requête venue d'une page étrangère refusée." },  // STR_W_BAD_ORIGIN
  { "Beide Tags gehören jetzt zu dieser Spule.",
    "Both tags now belong to this spool.",
    "Les deux tags appartiennent maintenant à cette bobine." },  // STR_TAG2_LINKED_INFO
  { "Zweiter Tag nicht verknüpft", "Second tag not linked", "Second tag non lié" },  // STR_TAG2_FAILED
  { "Spule #%d verliert den Tag.",
    "Spool #%d loses the tag.",
    "La bobine #%d perdra ce tag." },  // STR_TAGMOVE_HINT
  { "Umhängen",                "Move",           "Déplacer" },  // STR_TAGMOVE_BTN
  { "Umhängen fehlgeschlagen", "Move failed",    "Échec du déplacement" },  // STR_TAGMOVE_FAILED
  { "Hängt an:",               "On spool:",      "Lié à :" },  // STR_TAGMOVE_FROM
  { "Umhängen zu:",            "Move to:",       "Déplacer vers :" },  // STR_TAGMOVE_TO
  { "%d Min",                  "%d min",         "%d min" },  // STR_MINUTES_FMT
  { "%.0f g neu",              "%.0f g new",     "%.0f g neuve" },  // STR_NEW_SPOOL_WEIGHT_FMT
  { "Diff",                    "Diff",           "Écart" },  // STR_LBL_DIFF_CAP
  { "WLAN ändern",                  "Change WiFi",             "Autre réseau" },  // STR_BTN_WIFI_CHANGE
  { "Per Handy einrichten",         "Set up by phone",         "Configurer par mobile" },  // STR_BTN_WIFI_PORTAL
  { "WLAN per Handy einrichten",    "Set up WiFi by phone",    "Configurer le WiFi par mobile" },  // STR_PORTAL_TITLE
  { "WLAN beitreten",               "Join the WiFi",           "Rejoignez le WiFi" },  // STR_PORTAL_STEP_JOIN
  { "Seite öffnen",                 "Open the page",           "Ouvrez la page" },  // STR_PORTAL_STEP_OPEN
  { "WLAN: %s",                     "WiFi: %s",                "WiFi : %s" },  // STR_PORTAL_NET_FMT
  { "Passwort: %s",                 "Password: %s",            "Mot de passe : %s" },  // STR_PORTAL_PASS_FMT
  { "Öffnet sich meist von selbst", "Usually opens by itself",
    "S'ouvre le plus souvent tout seul" },  // STR_PORTAL_OPENS_ITSELF
  { "Meldet das Handy \"kein Internet\", verbunden bleiben.",
    "If the phone reports \"no internet\", stay connected.",
    "Si le téléphone signale « pas d'Internet », restez quand même connecté." },  // STR_PORTAL_ANDROID_HINT
  { "Warte auf Eingabe am Handy...", "Waiting for the phone...",
    "Attente de la saisie sur le téléphone..." },  // STR_PORTAL_WAITING
  { "Daten empfangen, verbinde gleich...",
    "Received, connecting in a moment...",
    "Données reçues, connexion imminente..." },  // STR_PORTAL_RECEIVED
  { LV_SYMBOL_WARNING "  Das WLAN der Waage konnte nicht starten.",
    LV_SYMBOL_WARNING "  The scale's WiFi could not start.",
    LV_SYMBOL_WARNING "  Le WiFi de la balance n'a pas pu démarrer." },  // STR_PORTAL_START_FAILED
  { "Wähle das WLAN, mit dem sich die Waage verbinden soll.",
    "Choose the WiFi network the scale should join.",
    "Choisissez le réseau WiFi que la balance doit rejoindre." },  // STR_PORTAL_PAGE_INTRO
  { "Netzwerk",     "Network",       "Réseau" },  // STR_PORTAL_PAGE_NETWORK
  { "Bitte wählen", "Please choose", "Veuillez choisir" },  // STR_PORTAL_PAGE_CHOOSE
  { "Oder Namen eingeben (verstecktes Netz)",
    "Or type its name (hidden network)",
    "Ou saisissez son nom (réseau masqué)" },  // STR_PORTAL_PAGE_OTHER
  { "Passwort",  "Password", "Mot de passe" },  // STR_PORTAL_PAGE_PASS
  { "Verbinden", "Connect",  "Se connecter" },  // STR_PORTAL_PAGE_SUBMIT
  { "Die Waage verbindet sich jetzt mit %s. Das Ergebnis erscheint auf ihrem Display, dieses WLAN schaltet sich dabei ab.",
    "The scale is now connecting to %s. The result appears on its display, and this WiFi network switches off.",
    "La balance se connecte à %s. Le résultat apparaît sur son écran, et ce réseau WiFi s'éteint." },  // STR_PORTAL_PAGE_DONE
  { "Bitte ein Netzwerk wählen oder seinen Namen eingeben (höchstens 32 Zeichen).",
    "Please choose a network or type its name (32 characters at most).",
    "Veuillez choisir un réseau ou saisir son nom (32 caractères au plus)." },  // STR_PORTAL_PAGE_ERR_SSID
  { "Das Passwort hat 8 bis 64 Zeichen, bei einem offenen Netz bleibt es leer.",
    "The password has 8 to 64 characters, or stays empty for an open network.",
    "Le mot de passe compte 8 à 64 caractères, ou reste vide pour un réseau ouvert." },  // STR_PORTAL_PAGE_ERR_PASS
  { "Speichern fehlgeschlagen", "Saving failed", "Échec d'enregistrement" },  // STR_AMSD_WRITE_FAIL

  // The caption the main screen and More Info used to spell out as a literal.
  { "Material", "Material", "Matériau" },  // STR_LBL_MATERIAL
  { "Status",             "Status",             "État" },  // STR_WIFI_ROW_STATUS
  { "Gateway",            "Gateway",            "Passerelle" },  // STR_WIFI_ROW_GATEWAY
  { "Name",               "Name",               "Nom" },  // STR_IP_BAR_NAME
  { "%s UUID",            "%s UUID",            "UUID %s" },  // STR_BACKEND_UUID
  { "Language / Sprache", "Language / Sprache", "Langue / Language / Sprache" },  // STR_LANG_SCREEN_TITLE
  { "Einmalig kurz per USB aktualisieren",
    "A quick one-time update over USB",
    "Mise à jour USB rapide, une fois" },  // STR_PART_HINT_TITLE
  { "Für künftige Updates mit neuen Funktionen muss der Speicherbereich für die Firmware vergrößert werden. Das geht nur einmalig per USB-Kabel über den Web-Flasher: etwa 2 Minuten, alle Einstellungen bleiben erhalten. Danach kommen Updates wieder wie gewohnt drahtlos.",
    "For future updates with new features, the storage area for the firmware has to be enlarged. That only works once over a USB cable with the web flasher: about 2 minutes, every setting is kept. After that, updates arrive over the air as usual.",
    "Pour les futures mises à jour, la zone mémoire du firmware doit être agrandie. Cela ne se fait qu'une fois, par câble USB avec le Web Flasher : environ 2 minutes, tous les réglages sont conservés. Ensuite, les mises à jour arrivent sans fil comme avant." },  // STR_PART_HINT_TEXT
  { "Nicht verknüpft: keine Verbindung", "Not linked: no connection",
    "Non lié : pas de connexion" },  // STR_LINK_NO_CONNECTION
  { "Unlink fehlgeschlagen: keine Verbindung", "Not unlinked: no connection",
    "Non dissocié : pas de connexion" },  // STR_UNLINK_NO_CONNECTION
  { "Keine Verbindung", "No connection",
    "Pas de connexion" },  // STR_NO_CONNECTION
  { "Inventar nicht lesbar",
    "Inventory not readable",
    "Inventory not readable" },  // STR_NO_CONNECTION_TO
  { "Inventar nicht bereit",
    "Inventory not ready",
    "Inventory not ready" },  // STR_SERVER_DOWN_TITLE
  { "Der Spulen-Speicher der Waage hat nicht geantwortet. Bitte die Waage neu starten und danach in der App abgleichen.",
    "The scale's spool storage did not answer. Please restart the scale, then sync from the app.",
    "The scale's spool storage did not answer. Please restart the scale, then sync from the app." },  // STR_SERVER_DOWN_TEXT
  { "Spule hat sich geändert, Liste neu geladen",
    "That spool changed, the list was reloaded",
    "La bobine a changé, liste rechargée" },  // STR_LIST_SPOOL_CHANGED
  { "Stand: %02d:%02d (vor %s min)",
    "As of %02d:%02d (%s min ago)",
    "À %02d:%02d (il y a %s min)" },  // STR_LIST_AS_OF
  { "Neu laden",
    "Reload",
    "Recharger" },  // STR_LIST_RELOAD
  { "Tag wird beschrieben",
    "Writing the tag",
    "Écriture du tag" },  // STR_TW_BUSY_WRITE
  { "Tag wird gelöscht",
    "Erasing the tag",
    "Effacement du tag" },  // STR_TW_BUSY_ERASE
  { "Spule bitte liegen lassen, bis die Bestätigung kommt.",
    "Please leave the spool where it is until this is confirmed.",
    "Laissez la bobine en place jusqu'à la confirmation." },  // STR_TW_BUSY_HINT

  // Tag page in the browser: a MIFARE tag, and the spool the scale shows
  { "Nur lesbar, und nichts darauf, was die Waage kennt.",
    "Read-only, and nothing on it this scale knows.",
    "Lecture seule, sans contenu connu de cette balance." },  // STR_W_TAG_NOREC
  { "Tray-UUID",           "Tray UUID",          "Tray UUID" },  // STR_W_TAG_TRAY

  // Tag view on the device, from the NFC chip in the header
  { "NFC-Tag",   "NFC tag", "Tag NFC" },  // STR_TV_TITLE
  { "UID",       "UID",     "UID" },  // STR_TV_UID
  { "Chip",      "Chip",    "Puce" },  // STR_TV_CHIP
  { "leer",      "blank",   "vierge" },  // STR_TV_FMT_BLANK
  { "unbekannt", "unknown", "inconnu" },  // STR_TV_FMT_UNKNOWN
  { "keins",     "none",    "aucun" },  // STR_TV_FMT_NONE
  { "Auf dem Tag steht nichts. Er kann beschrieben werden.",
    "There is nothing on the tag. It can be written.",
    "Le tag est vide. Il peut être écrit." },  // STR_TV_BLANK_NOTE
  { "Kein Tag auf dem Leser. Leg einen auf, er erscheint hier sofort.",
    "No tag on the reader. Put one down and it shows up here right away.",
    "Aucun tag sur le lecteur. Posez-en un, il s'affiche ici aussitôt." },  // STR_TV_PLACE
  { "Der NFC-Leser antwortet gerade nicht. Tags werden erst wieder gelesen, wenn er zurück ist.",
    "The NFC reader is not answering right now. Tags are read again once it is back.",
    "Le lecteur NFC ne répond pas. Les tags seront relus dès son retour." },  // STR_TV_READER_DOWN
  { "Spule #%d schreiben", "Write spool #%d",     "Écrire bobine #%d" },  // STR_TV_WRITE
  { "Keine Spule erkannt", "No spool recognised", "Aucune bobine" },  // STR_TV_NOSPOOL
  { "Tag löschen?",        "Erase the tag?",      "Effacer le tag ?" },  // STR_TV_ERASE_TITLE
  { "Was darauf steht, geht verloren. Eine Verknüpfung mit einer Spule bleibt bestehen.",
    "Whatever is on it is lost. A link to a spool stays as it is.",
    "Son contenu sera perdu. Une liaison avec une bobine reste en place." },  // STR_TV_ERASE_HINT
  { "%s | Vorlage #%d", "%s | template #%d",
    "%s | modèle #%d" },  // STR_COPY_CARD_TEMPLATE
  { "Neue Spule: %.0f g netto | leer %.0f g", "New spool: %.0f g net | empty %.0f g",
    "Bobine neuve : %.0f g net | vide %.0f g" },  // STR_COPY_CARD_WEIGHT
  { "Anlegen", "Create",
    "Créer" },  // STR_COPY_CARD_CREATE
  { "Schließen",             "Close",            "Fermer" },  // STR_BT_CLOSE
  // The captions on a printed label, short: the lines are 16 px on a 40 mm roll
  { "Farbe", "Colour", "Couleur" },  // STR_LBL_L_COLOR
  { "Anleitung",
    "Manual",
    "Manuel" },  // STR_QR_DOCS_TITLE
  { "Einrichtung, Funktionen, häufige Fragen",
    "Setup, features, common questions",
    "Installation, fonctions, FAQ" },  // STR_QR_DOCS_DESC
  { "Spulen-ID",
    "Spool ID",
    "ID bobine" },  // STR_W_TAG_SPOOLID
  { "Fertig",
    "Done",
    "Terminer" },  // STR_W_T2_DONE_BTN
  { "Für das Update %s muss der Speicherbereich für die Firmware vergrößert werden. Das geht nur einmalig per USB-Kabel über den Web-Flasher: etwa 2 Minuten, alle Einstellungen bleiben erhalten. Danach kommen Updates wieder wie gewohnt drahtlos.",
    "For the update %s, the storage area for the firmware has to be enlarged. That only works once over a USB cable with the web flasher: about 2 minutes, every setting is kept. After that, updates arrive over the air as usual.",
    "Pour la mise à jour %s, la zone mémoire du firmware doit être agrandie. Cela ne se fait qu'une fois, par câble USB avec le Web Flasher : environ 2 minutes, tous les réglages sont conservés. Ensuite, les mises à jour arrivent sans fil comme avant." },  // STR_PART_HINT_BLOCKED
  { "Später", "Later",
    "Plus tard" },  // STR_PART_HINT_LATER
  { "Web-Flasher", "Web flasher",
    "Web Flasher" },  // STR_PART_HINT_QR
  { "%s passt nicht mehr: einmal per USB flashen", "%s no longer fits: flash once over USB",
    "%s ne tient plus : flasher une fois par USB" },  // STR_GH_OTA_TOO_BIG
  { "Die Waage hat das Anfangsgewicht nicht gespeichert. Es gilt weiter der alte Wert.",
    "The scale did not store the initial weight. The old value still stands.",
    "The scale did not store the initial weight. The old value still stands." },  // STR_INIT_W_FAIL_TEXT
  // Empty spool weight typed in (issue #40)
  { "Leergewicht eingeben", "Enter empty spool weight",
    "Saisir le poids à vide" },  // STR_TARE_ENTER_TITLE
  { "Waage %.0f g\n- Spule %.0f g\n= Rest %.0f g", "Scale %.0f g\n- spool %.0f g\n= %.0f g left",
    "Balance %.0f g\n- bobine %.0f g\n= reste %.0f g" },  // STR_TARE_ENTER_REST
  { "Leergewicht der Spule ohne Filament, %.0f bis %.0f g", "Weight of the spool without filament, %.0f to %.0f g",
    "Poids de la bobine sans filament, %.0f à %.0f g" },  // STR_TARE_ENTER_RANGE
  { "Mehr als auf der Waage liegt", "More than is on the scale",
    "Dépasse le poids pesé" },  // STR_TARE_ENTER_OVER
  // What else a Bambu tag says, on the tag card and the tags page
  { "Trocknen",     "Drying",        "Séchage" },  // STR_W_TAG_DRY
  { "Bambu-Code",   "Bambu code",    "Code Bambu" },  // STR_W_TAG_CODE
  { "Zweite Farbe", "Second colour", "2e couleur" },  // STR_W_TAG_COLOR2
  // A Bambu tag that does not describe the spool it is linked to
  { "Passt nicht zum Tag",       "Does not match the tag",       "Diffère du tag" },  // STR_LINK_MISMATCH_TITLE
  { "Trotzdem verknüpfen",       "Link anyway",                  "Lier quand même" },  // STR_BTN_LINK_ANYWAY
  { "Tag passt nicht zur Spule", "Tag does not match the spool",
    "Le tag ne correspond pas" },  // STR_TAG_MISMATCH_STATUS
  { "Anzeige: Spule #%d", "Showing spool #%d", "Vue : bobine #%d" },  // STR_TAG_VIEW_SPOOL
  { "Tag gehört zu Filament #%d", "Tag belongs to filament #%d",
    "Tag lié au filament #%d" },  // STR_TAG_ON_FILAMENT
  { "Eigene Farben zurücksetzen", "Reset own colours",
    "Effacer les couleurs perso" },  // STR_THEME_RESET_OWN
  { "Akzent und Grundton zurücksetzen",
    "Reset accent and ground tone",
    "Reset accent and ground tone" },  // STR_THEME_RESET_OWN_SUB
  { "Filament wird gesucht ...",
    "Looking for the filament ...",
    "Recherche du filament ..." },  // STR_TAGNEW_SEARCHING
  { "Filament vorhanden: #%d",
    "Filament exists: #%d",
    "Filament existant : #%d" },  // STR_TAGNEW_FOUND
  { "Neues Filament",
    "New filament",
    "New filament" },  // STR_TAGNEW_FROM_DB
  { "Neues Filament aus dem Tag",
    "New filament from the tag",
    "Nouveau filament du tag" },  // STR_TAGNEW_FROM_TAG
  { "Die Spule wird in der App angelegt",
    "The spool is created in the app",
    "The spool is created in the app" },  // STR_TAGNEW_BAMBUDDY
  { "Bambu-Katalog fehlt (Tags-Seite)",
    "Bambu catalog missing (tags page)",
    "Catalogue Bambu absent (page Tags)" },  // STR_TAGNEW_NEEDS_CATALOG
  { "Suche fehlgeschlagen (HTTP %d)",
    "Lookup failed (HTTP %d)",
    "Recherche échouée (HTTP %d)" },  // STR_TAGNEW_FAILED
  { "Wird angelegt ...",
    "Creating ...",
    "Création ..." },  // STR_TAGNEW_CREATING
  { "Anlegen fehlgeschlagen (HTTP %d)",
    "Could not create (HTTP %d)",
    "Création impossible (HTTP %d)" },  // STR_TAGNEW_CREATE_FAIL
  { "Filament #%d angelegt, Spule nicht (HTTP %d)",
    "Filament #%d created, spool not (HTTP %d)",
    "Filament #%d créé, bobine non (HTTP %d)" },  // STR_TAGNEW_FILAMENT_ONLY
  { "Filament und Spule angelegt!",
    "Filament and spool created!",
    "Filament et bobine créés !" },  // STR_TAGNEW_OK_BOTH
  { "Ohne Antwort - erst Inventar prüfen",
    "No answer - check inventory first",
    "Sans réponse - vérifier l'inventaire" },  // STR_TAGNEW_SPOOL_UNSURE
  { "Preis",
    "Price",
    "Prix" },  // STR_TAGNEW_PRICE_BTN
  { "Preis der Spule",
    "Price of the spool",
    "Prix de la bobine" },  // STR_PRICE_PAD_TITLE
  { "Leer = kein Preis. Währung wie in der App.",
    "Empty = no price. Currency as in the app.",
    "Empty = no price. Currency as in the app." },  // STR_PRICE_PAD_INFO
  { "Spule angelegt, Preis nicht gespeichert",
    "Spool created, price not saved",
    "Bobine créée, prix non enregistré" },  // STR_TAGNEW_PRICE_LOST
  { "Tag und Datenbank weichen ab",
    "Tag and database disagree",
    "Le tag et la base diffèrent" },  // STR_TAGDB_TITLE
  { "Tag",
    "Tag",
    "Tag" },  // STR_TAGDB_TAG
  { "Datenbank",
    "Database",
    "Base" },  // STR_TAGDB_DB
  { "Farbe",
    "Colour",
    "Couleur" },  // STR_TAGDB_COLOR
  { "Düse min.",
    "Nozzle min",
    "Buse min." },  // STR_TAGDB_NOZZLE_MIN
  { "Düse max.",
    "Nozzle max",
    "Buse max." },  // STR_TAGDB_NOZZLE_MAX
  { "Gewicht",
    "Weight",
    "Poids" },  // STR_TAGDB_WEIGHT
  { "Tag behalten",
    "Keep the tag",
    "Garder le tag" },  // STR_TAGDB_KEEP
  { "Datenbank nehmen",
    "Use the database",
    "Prendre la base" },  // STR_TAGDB_TAKE
  { "Aus dem Tag, ergänzt aus der Datenbank",
    "From the tag, completed from the database",
    "Du tag, complété par la base" },  // STR_TAGNEW_TAG_PLUS_DB

  // Auto-tare while the pad is empty
  { "Auto-Tara (leere Waage)", "Auto-tare (empty pad)", "Auto-tare (plateau vide)" },  // STR_BTN_AUTO_TARE
  { "Korrigiert langsames Wegdriften des Nullpunkts, solange die Waage leer ist.\n\nLiegt das Gewicht 3 Sekunden lang ruhig zwischen 0,5 und 5 g (positiv oder negativ), wird dieser Wert als neuer Nullpunkt gespeichert. Sobald ein Tag erkannt wird oder eine Spule aufliegt, passiert nichts. Mehr als 5 g werden nie ausgeglichen, und zwischen zwei Korrekturen vergeht mindestens eine Minute.\n\nDie TARE-Taste funktioniert weiterhin wie gewohnt.",
    "Corrects slow drift of the zero point while the pad is empty.\n\nIf the weight sits steady between 0.5 and 5 g (positive or negative) for 3 seconds, that value is stored as the new zero. Nothing happens while a tag is detected or a spool is on the pad. More than 5 g is never corrected, and at least a minute passes between two corrections.\n\nThe TARE button still works as before.",
    "Corrige la dérive lente du zéro tant que le plateau est vide.\n\nSi le poids reste stable entre 0,5 et 5 g (positif ou négatif) pendant 3 secondes, cette valeur devient le nouveau zéro. Rien ne se passe tant qu'un tag est détecté ou qu'une bobine est posée. Plus de 5 g n'est jamais corrigé, et il s'écoule au moins une minute entre deux corrections.\n\nLe bouton TARE fonctionne toujours comme avant." },  // STR_BTN_AUTO_TARE_INFO
  // The mark on the TARE button while auto-tare is on
  { "A", "A", "A" },  // STR_TARE_AUTO_MARK
  // The bag weight at 0: the menu row says so, and the weight popup leaves
  // out its bag switch
  { "Aus - kein Beutel", "Off - no bag", "Sans sachet" },  // STR_BAG_OFF_SUB
  // The empty spool weight the netto subtracts, shown in the live zone
  // without a bag
  { "Spule", "Spool", "Bobine" },  // STR_LBL_SPOOL_TARE_CAP
  // Behind the help circle on the bag screen: what the value does to the
  // main screen and the weight popup, and that crossing 0 needs a restart
  { "Für Spulen, die im Vakuumbeutel auf der Waage liegen. Der Wert ist das Gewicht des leeren Beutels samt Silikagelpack und wird von jeder Messung abgezogen.\n\nMit Beutel (Wert über 0 g): Der Hauptschirm zeigt vier Zeilen: Waage minus Spule, Diff, Gesamt und das Gewicht ohne Beutel mit eigener Diff. Beim Übertragen fragt die Waage, ob die Spule mit oder ohne Beutel aufliegt.\n\nOhne Beutel (0 g): Der Hauptschirm zeigt Waage minus Spule, Diff, Gesamt und das Spulengewicht, größer und mit mehr Platz. Übertragen geht mit einem Knopf, ohne Rückfrage.\n\nAb Werk steht hier 0 g. Ein neuer Wert wirkt sofort, auch der Wechsel zwischen 0 g und einem Wert: Der Hauptschirm stellt dann seine Zeilen um.",
    "For spools that sit on the scale in a vacuum bag. The value is the weight of the empty bag with its silica gel pack, and it is subtracted from every reading.\n\nWith a bag (value above 0 g): the main screen shows four lines: scale minus spool, diff, total and the weight without the bag with a diff of its own. When sending the weight, the scale asks whether the spool is on the pad with or without its bag.\n\nWithout a bag (0 g): the main screen shows scale minus spool, diff, total and the spool weight, larger and with more room. Sending takes one button, no question asked.\n\nThe factory setting is 0 g. A new value takes effect at once, the change between 0 g and a value too: the main screen then rearranges its lines.",
    "Pour les bobines pesées dans un sachet sous vide. La valeur est le poids du sachet vide avec son gel de silice, soustrait de chaque mesure.\n\nAvec sachet (plus de 0 g) : l'écran principal affiche quatre lignes : balance moins bobine, écart, total et le poids sans sachet avec son propre écart. À l'envoi du poids, la balance demande si la bobine est posée avec ou sans sachet.\n\nSans sachet (0 g) : l'écran principal affiche balance moins bobine, écart, total et le poids de la bobine, en plus grand. L'envoi se fait d'un seul bouton, sans question.\n\nRéglage d'usine : 0 g. Une nouvelle valeur agit aussitôt, le passage entre 0 g et une valeur aussi : l'écran principal réorganise alors ses lignes." },  // STR_BAG_HELP_TEXT
  { "DD.MM.YYYY",
    "DD.MM.YYYY",
    "DD.MM.YYYY" },  // STR_DATE_FMT_DMY
  { "YYYY-MM-DD",
    "YYYY-MM-DD",
    "YYYY-MM-DD" },  // STR_DATE_FMT_ISO
  { "MM/DD/YYYY",
    "MM/DD/YYYY",
    "MM/DD/YYYY" },  // STR_DATE_FMT_US
  // Releasing the tags after a spool is archived
  { "Tag freigeben?\nAlle Tags werden von der Spule getrennt.",
    "Release the tag?\nAll tags of this spool are unlinked.",
    "Libérer le tag ?\nTous les tags sont dissociés." },  // STR_FREE_TAG_ASK
  { "Der aufliegende Tag wird gelöscht.",
    "The tag on the reader is erased.",
    "Le tag posé est effacé." },  // STR_FREE_TAG_ERASE_LINE
  { "Freigeben", "Release", "Libérer" },  // STR_BTN_FREE_TAG
  { "Empfohlene Drucker", "Recommended printers",
    "Imprimantes recommandées" },  // STR_W_P_SHOP_TITLE
  { "Welche Drucker wir selbst testen und welche Etiketten dazu passen.", "The printers we test ourselves and the labels that go with them.",
    "Les imprimantes que nous testons nous-mêmes et les étiquettes qui leur conviennent." },  // STR_W_P_SHOP_HINT
  { "Anderer Tag auf dem Leser - nicht gelöscht", "A different tag is on the reader - not erased",
    "Autre tag sur le lecteur - rien effacé" },  // STR_TW_ERR_OTHER_TAG
  // ── The card for a spool the inventory does not know ──
  { "Bei unbekannter Spule fragen",
    "Ask about unknown spools",
    "Demander si bobine inconnue" },  // STR_UNK_ASK
  { "Beim Auflegen",
    "When one is put down",
    "À la pose" },  // STR_UNK_ASK_SUB
  { "An: Legst du eine Spule auf, die das Inventar noch nicht kennt, schlägt die Waage den nächsten Schritt vor - eine passende Spule ohne Tag verknüpfen oder eine neue aus dem Tag anlegen. \"Nur wiegen\" schließt die Frage, bis die Spule wieder heruntergenommen wird.\n\nAus: Es wechseln nur die beiden Knöpfe auf dem Hauptscreen, wie bisher.",
    "On: when you put down a spool the inventory does not know yet, the scale suggests the next step - link a matching spool without a tag, or create a new one from the tag. \"Just weigh\" closes the question until the spool is taken off again.\n\nOff: only the two buttons on the main screen change, as before.",
    "Activé : quand vous posez une bobine que l'inventaire ne connaît pas encore, la balance propose l'étape suivante - lier une bobine correspondante sans tag, ou en créer une nouvelle depuis le tag. « Juste peser » ferme la question jusqu'à ce que la bobine soit retirée.\n\nDésactivé : seuls les deux boutons de l'écran principal changent." },  // STR_UNK_ASK_INFO
  { "Vorschlag: diese Spule ohne Tag",
    "Suggestion: this spool without a tag",
    "Suggestion : cette bobine sans tag" },  // STR_UNK_SUGGEST_ONE
  { "Vorschlag: %d Spulen ohne Tag passen",
    "Suggestion: %d spools without a tag match",
    "Suggestion : %d bobines sans tag conviennent" },  // STR_UNK_SUGGEST_MANY
  { "Vorschlag: neu aus dem Tag",
    "Suggestion: new from the tag",
    "Suggestion : nouvelle depuis le tag" },  // STR_UNK_SUGGEST_NEW
  { "%s im Bestand, passt zur Waage",
    "%s on file, matches the scale",
    "%s en stock, comme la balance" },  // STR_UNK_STORED_HIT
  { "%s im Bestand",
    "%s on file",
    "%s en stock" },  // STR_UNK_STORED
  { "Noch keine Spule davon im Bestand",
    "No spool of it in the inventory yet",
    "Pas encore dans l'inventaire" },  // STR_UNK_NONE_LINE
  { "Neue Spule aus den Daten des Tags",
    "A new spool from the tag's data",
    "Nouvelle bobine selon le tag" },  // STR_UNK_NONE_SUB
  { "+%d weitere",
    "+%d more",
    "+%d autres" },  // STR_UNK_MORE
  { "Alle zeigen",
    "Show all",
    "Tout voir" },  // STR_UNK_BTN_ALL
  { "Andere Wege",
    "Other ways",
    "Autres choix" },  // STR_UNK_BTN_OTHER
  { "Nur wiegen",
    "Just weigh",
    "Juste peser" },  // STR_UNK_BTN_WEIGH
  { "Kopie",
    "Copy",
    "Copie" },  // STR_UNK_TILE_COPY
  { "%.0f g netto",
    "%.0f g net",
    "%.0f g net" },  // STR_UNK_NET
  { "%.0f g auf der Waage",
    "%.0f g on the scale",
    "%.0f g sur la balance" },  // STR_UNK_GROSS
  { "UID %s",
    "UID %s",
    "UID %s" },  // STR_UNK_UID
  { "?",
    "?",
    "?" },  // STR_UNK_NO_COLOR
  // ── What a spool created off the pad starts with ──
  { "%.0f von %d g",
    "%.0f of %d g",
    "%.0f sur %d g" },  // STR_TAGNEW_W_OF
  { "voll: %.0f g",
    "full: %.0f g",
    "pleine : %.0f g" },  // STR_TAGNEW_W_FULL
  { "nicht gewogen, voll: %d g",
    "not weighed, full: %d g",
    "non pesée, pleine : %d g" },  // STR_TAGNEW_W_NOT
  { "Leerspule unbekannt, voll: %d g",
    "empty spool unknown, full: %d g",
    "bobine vide inconnue, pleine : %d g" },  // STR_TAGNEW_W_NO_TARE
  { "zu schwer: %.0f g, voll: %d g",
    "too heavy: %.0f g, full: %d g",
    "trop lourde : %.0f g, pleine : %d g" },  // STR_TAGNEW_W_OVER
  { "zu schwer: %.0f g, Leerspule %d g prüfen",
    "too heavy: %.0f g, check empty spool %d g",
    "trop lourde : %.0f g, vérifier vide %d g" },  // STR_TAGNEW_W_OVER_TARE
  { "%s | leer %.0f g",
    "%s | empty %.0f g",
    "%s | vide %.0f g" },  // STR_COPY_CARD_TARE
  { "Spule per ID",
    "Spool by ID",
    "Bobine par ID" },  // STR_BTN_SPOOL_BY_ID
  { "Die ID steht in der App bei der Spule. Ohne Tag wird das Gewicht nur gespeichert, wenn du \"Gewicht updaten\" tippst.",
    "The ID is shown with the spool in the app. Without a tag the weight is saved only when you tap \"Update Weight\".",
    "The ID is shown with the spool in the app. Without a tag the weight is saved only when you tap \"Update Weight\"." },  // STR_IDPAD_INFO
  { "Suchen",
    "Search",
    "Chercher" },  // STR_IDPAD_SEARCH
  { "Suche ...",
    "Searching ...",
    "Recherche ..." },  // STR_IDPAD_SEARCHING
  { "Diese Spule",
    "This spool",
    "Cette bobine" },  // STR_IDPAD_THIS_SPOOL
  { "Keine Spule mit ID %d",
    "No spool with ID %d",
    "Aucune bobine ID %d" },  // STR_IDPAD_NOT_FOUND
  { "Ziffern prüfen und erneut suchen.",
    "Check the digits and search again.",
    "Vérifiez les chiffres et recherchez." },  // STR_IDPAD_NOT_FOUND_HINT
  { "Per ID geladen - kein Tag",
    "Loaded by ID - no tag",
    "Chargée par ID - sans tag" },  // STR_ID_SPOOL_STATUS
  { "Kein leerer Tag. Er wurde nicht verändert.",
    "Not a blank tag. It was left as it is.",
    "Tag non vierge. Il est resté tel quel." },  // STR_TW_ERR_NOT_BLANK
  { "Der Tag antwortet nicht. Spule kurz anheben und wieder genauso hinstellen.",
    "The tag does not answer. Lift the spool briefly and put it back the same way.",
    "Le tag ne répond pas. Soulevez un instant la bobine et reposez-la pareil." },  // STR_TW_CFS_REPLACE
  // The colour tile a tap on a swatch opens: what kind of colour it shows,
  // beside its codes. A Bambu tag does not say gradient or dual colour.
  { "Zwei Farben",
    "Two colours",
    "Deux couleurs" },  // STR_COLOR_TILE_TWO
  { "Transluzent",
    "Translucent",
    "Translucide" },  // STR_COLOR_TILE_CLEAR
  // The GitHub update screen's headline before anything was searched for.
  { "Noch nicht gesucht",
    "Not checked yet",
    "Pas encore vérifié" },  // STR_GH_OTA_NOT_CHECKED
  // The product name beside the version chip on Info & Support.
  { "Anycubic NFC Waage",
    "Anycubic NFC Scale",
    "Anycubic NFC Scale" },  // STR_INFO_PRODUCT
  // Info & Support: the line under each tile's name.
  { "Projekt unterstützen",
    "Support the project",
    "Soutenir le projet" },  // STR_INFO_SUB_KOFI
  { "Code und Fehler melden",
    "Code and bug reports",
    "Code et signalements" },  // STR_INFO_SUB_GITHUB
  { "Fragen und Austausch",
    "Questions and chat",
    "Questions et échanges" },  // STR_INFO_SUB_DISCORD
  { "Gehäuse zum Drucken",
    "Case to print",
    "Boîtier à imprimer" },  // STR_INFO_SUB_MAKER
  // Under a QR code.
  { "Mit der Handykamera scannen",
    "Scan with your phone camera",
    "Scannez avec votre téléphone" },  // STR_QR_SCAN_HINT
  // The weight button on the main screen, after the automatic weighing has
  // looked at a spool that lay still. 202 px at f16, behind an icon.
  { "%.0f g gesendet",     "%.0f g sent",       "%.0f g envoyés" },  // STR_WB_SENT
  { "%.0f g, unverändert", "%.0f g, unchanged", "%.0f g, inchangé" },  // STR_WB_UNCHANGED
  // Heavier than the backend by this much: nothing sent, a tap asks.
  { "%+.0f g, prüfen", "%+.0f g, check", "%+.0f g, à vérifier" },  // STR_WB_RISE
  // The weight popup (weight_popup.cpp). Its first line when the spool
  // reads heavier than stored; %s is the backend's name. 436 px at f14.
  { "Schwerer als in %s: Beutel drauf? Andere Spule?",
    "Heavier than in %s: bag on it? Another spool?",
    "Plus lourde que dans %s : sachet ? Autre bobine ?" },  // STR_WP_RISE_LINE
  // The large button, f24, 436 px with a tick before it.
  { "%.0f g senden",          "Send %.0f g",        "Envoyer %.0f g" },  // STR_WP_SEND
  { "%.0f g trotzdem senden", "Send %.0f g anyway", "Envoyer %.0f g quand même" },  // STR_WP_SEND_ANYWAY
  // Under it while the bag switch is on: the reading, and what came off it.
  { "%.0f g abzüglich %.0f g Beutel", "%.0f g less %.0f g for the bag",
    "%.0f g moins %.0f g de sachet" },  // STR_WP_BAG_MINUS
  { "Reaktivieren",                   "Reactivate",                     "Réactiver" },  // STR_WP_REACTIVATE
  { "Rest wird %.0f g", "Remaining becomes %.0f g",
    "Le reste passe à %.0f g" },  // STR_WP_REACT_SUB
  // The two switch rows under it: title f16, subtitle f12.
  { "Im Beutel gewogen",          "Weighed in the bag",              "Pesée dans le sachet" },  // STR_WP_BAG_ROW
  { "zieht %.0f g ab",            "takes off %.0f g",                "retire %.0f g" },  // STR_WP_BAG_SUB
  { "mit Beutel wären es %.0f g", "with the bag it would be %.0f g", "avec le sachet : %.0f g" },  // STR_WP_BAG_HINT
  { "Automatisch senden",         "Send automatically",              "Envoi automatique" },  // STR_WP_AUTO_ROW
  { "nach 4 s Ruhe, ohne Beutel", "after 4 s at rest, without bag",
    "après 4 s immobile, sans sachet" },  // STR_WP_AUTO_SUB
  // The bottom row: 120 px for Archive, 150 px each for the other two, f14.
  { "Archivieren", "Archive", "Archiver" },  // STR_WP_ARCHIVE
  { "Optionen",    "Options", "Options" },  // STR_WP_OPTIONS
  // The popup's Options, f16 titles and f12 subtitles.
  { "Als volle Spule übernehmen", "Take as a full spool",
    "Reprendre comme bobine pleine" },  // STR_WP_FULL
  { "Startgewicht wird %.0f g, Rest voll", "Initial weight becomes %.0f g, full",
    "Poids initial %.0f g, bobine pleine" },  // STR_WP_FULL_SUB
  { "Leere Spule wiegen", "Weigh the empty spool",
    "Peser la bobine vide" },  // STR_WP_WEIGH_EMPTY
  { "jetzt auf der Waage: %.0f g", "on the scale now: %.0f g",
    "sur la balance : %.0f g" },  // STR_WP_WEIGH_EMPTY_SUB
  { "Leergewicht eingeben", "Enter the empty weight",
    "Saisir le poids à vide" },  // STR_WP_TYPE_EMPTY
  { "bekannt oder vom Hersteller", "known, or from the maker",
    "connu ou donné par le fabricant" },  // STR_WP_TYPE_EMPTY_SUB
  // Where an empty spool weight goes. Title f16 on 436 px.
  { "%.0f g als Leergewicht speichern für", "Store %.0f g as the empty weight of",
    "Enregistrer %.0f g comme poids à vide pour" },  // STR_SW_SCOPE_TITLE
  { "Nur diese Spule", "This spool only",
    "Cette bobine seulement" },  // STR_SW_ONLY_SPOOL
  { "Alle Spulen dieses Filaments", "Every spool of this filament",
    "Toutes les bobines de ce filament" },  // STR_SW_ALL_FILAMENT
  { "Alle Spulen des Herstellers", "Every spool of this brand",
    "Toutes les bobines de la marque" },  // STR_SW_ALL_VENDOR
  // On the row whose value applies now, f14 right of the title.
  { "gilt: %.0f g", "now: %.0f g", "actuel : %.0f g" },  // STR_SW_CURRENT
  // The first setup frame: n of N right in the header, f14.
  { "%d von %d", "%d of %d", "%d sur %d" },  // STR_SETUP_STEP_OF
  // Under the logo on the language screen, before any language is chosen,
  // so it reads the same in every column. f16 on 456 px.
  { "Welcome / Willkommen / Bienvenue", "Welcome / Willkommen / Bienvenue",
    "Welcome / Willkommen / Bienvenue" },  // STR_WELCOME_TRILINGUAL
  // Above the four step tiles of the welcome screen, f14.
  { "Diese Schritte folgen:", "The steps ahead:", "Les étapes à venir :" },  // STR_WELCOME_STEPS_AHEAD
  // The step tiles, f14 under a number disc, 100 px.
  { "WLAN",       "WiFi",    "Wi-Fi" },  // STR_SETUP_TILE_WIFI
  { "App",
    "App",
    "App" },  // STR_SETUP_TILE_BACKEND
  { "Waage",      "Scale",   "Balance" },  // STR_SETUP_TILE_SCALE
  // The welcome screen's two answers, f16: quiet 150 px, main 306 px.
  { "Überspringen", "Skip",     "Passer" },  // STR_SETUP_SKIP
  { "Los geht's",   "Let's go", "C'est parti" },  // STR_SETUP_START
  // WiFi step. The rescan button, quiet, f16 in 150 px.
  { LV_SYMBOL_REFRESH "  Neu suchen", LV_SYMBOL_REFRESH "  Rescan",
    LV_SYMBOL_REFRESH "  Actualiser" },  // STR_WIFI_RESCAN
  // The connect card: its title f16 and the line under it f12, 420 px each.
  { "Verbunden mit %s", "Connected to %s",
    "Connecté à %s" },  // STR_WIFI_CONNECTED_TO
  { "IP %s  |  Signal: %s", "IP %s  |  Signal: %s",
    "IP %s  |  Signal : %s" },  // STR_WIFI_CONN_DETAIL
  { "Keine Verbindung zu %s", "Could not connect to %s",
    "Pas de connexion à %s" },  // STR_WIFI_NO_LINK
  { "Passwort falsch oder Router zu weit weg.", "Wrong password, or the router is too far away.",
    "Mot de passe erroné ou routeur trop loin." },  // STR_WIFI_FAIL_HINT
  // After a failed connect, the main button, f16.
  { "Passwort ändern", "Change password", "Modifier le mot de passe" },  // STR_WIFI_PASS_AGAIN
  // WiFi list, above the networks, f12: the ESP32-S3 has no 5 GHz radio.
  { "Nur 2,4-GHz-WLAN", "2.4 GHz WiFi only", "Wi-Fi 2,4 GHz uniquement" },  // STR_WIFI_24_ONLY
  // The quiet answer of a step that can wait, f16 in 150 px.
  { "Später", "Later", "Plus tard" },  // STR_SETUP_LATER
  // Guided calibration. The three step chips, f14.
  { "Leeren",   "Empty", "Vider" },  // STR_CAL_STEP_EMPTY
  { "Auflegen", "Place", "Poser" },  // STR_CAL_STEP_PLACE
  { "Prüfen",   "Check", "Vérifier" },  // STR_CAL_STEP_CHECK
  // Step 1: the instruction f16 in 270 px, the caption over the live weight f12.
  { "Bitte Auflagefläche leeren.", "Please clear the scale.", "Videz le plateau." },  // STR_CAL_EMPTY_PAN
  { "Waage jetzt",                 "Scale now",               "Balance" },  // STR_CAL_SCALE_NOW
  // Step 1, the line over the bar, f12 in 456 px: in the setup where to find
  // the calibration later (settings, scale menu, row), in the settings the
  // factor that stands.
  { "Kein Gewicht zur Hand? Später unter %s > %s > %s.",
    "No weight at hand? Later under %s > %s > %s.",
    "Pas de poids ? Plus tard : %s > %s > %s." },  // STR_CAL_LATER_WHERE
  { "Aktueller Faktor: %.2f", "Current factor: %.2f", "Facteur actuel : %.2f" },  // STR_CAL_CUR_FACTOR
  { "Nullen",                 "Zero",                 "Mettre à zéro" },  // STR_CAL_ZERO_BTN
  // Step 2: f16 in 200 px, wraps to two lines; the hint under it f14.
  { "Bekanntes Gewicht auflegen.", "Place a known weight.", "Posez un poids connu." },  // STR_CAL_PLACE_KNOWN
  { "Optimal ca. 1 kg.",           "Ideally about 1 kg.",   "Idéalement 1 kg." },  // STR_CAL_ABOUT_1KG
  // Step 3: the caption over the live weight f12, the entered weight f14,
  // the new factor f12.
  { "Die Waage zeigt jetzt", "The scale now reads", "La balance affiche" },  // STR_CAL_SHOWS_NOW
  { "Eingegeben: %s g",      "Entered: %s g",       "Saisi : %s g" },  // STR_CAL_ENTERED
  { "Neuer Faktor: %.2f",    "New factor: %.2f",    "Nouveau facteur : %.2f" },  // STR_CAL_NEW_FACTOR
  // Step 3's answers, f16: quiet 150 px, main 290 px.
  { "Nochmal", "Again",       "Refaire" },  // STR_CAL_AGAIN
  { "Passt",   "Looks right", "C'est juste" },  // STR_CAL_LOOKS_RIGHT
  // Scale menu rows, the line under the title f12.
  { "552 g statt 551,8 g", "552 g instead of 551.8 g",
    "552 g au lieu de 551,8 g" },  // STR_WHOLE_GRAM_SUB
  { "Kalibrierung zurücksetzen", "Reset calibration",
    "Réinitialiser l'étalonnage" },  // STR_CAL_RESET_ROW
  { "Faktor und Tara auf Anfang, mit Rückfrage", "Factor and tare back to the start, asks first",
    "Facteur et tare remis à zéro, après confirmation" },  // STR_CAL_RESET_ROW_SUB
  // The setup's closing screen. Title f18 in 300 px.
  { "Fertig eingerichtet", "All set", "Configuration terminée" },  // STR_SETUP_DONE_TITLE
  // Where something left open is found: settings > menu > row, f12.
  { "%s > %s > %s", "%s > %s > %s", "%s > %s > %s" },  // STR_SETUP_DONE_PATH
  { "Waage nicht kalibriert",   "Scale not calibrated",      "Balance non étalonnée" },  // STR_SETUP_DONE_UNCAL
  // Over the bar, f14 in 456 px.
  { "Spule auflegen und NFC-Tag zum Leser ausrichten.", "Place a spool and turn its NFC tag to the reader.",
    "Posez une bobine, tag NFC face au lecteur." },  // STR_SETUP_DONE_HINT
  { "Los", "Start",
    "C'est parti" },  // STR_SETUP_GO
  { "Waage jetzt: %s", "Scale now: %s",
    "Balance : %s" },  // STR_CAL_LIVE_G
  { "Messwert: %.0f", "Reading: %.0f",
    "Mesure : %.0f" },  // STR_CAL_LIVE_RAW
  { "Spule per ID verknüpfen", "Link spool by ID",
    "Lier une bobine par ID" },  // STR_ID_PAD_LINK_TITLE
  { "Spule per ID kopieren", "Copy spool by ID",
    "Copier une bobine par ID" },  // STR_ID_PAD_COPY_TITLE
  { "Die ID steht in der App bei der Spule.",
    "The ID is shown with the spool in the app.",
    "The ID is shown with the spool in the app." },  // STR_ID_PAD_WHERE
  { "Dichte unbekannt, bitte eingeben", "Density unknown, please enter it",
    "Densité inconnue, à saisir" },  // STR_TAGNEW_NEEDS_DENSITY
  { "Eingeben", "Enter",
    "Saisir" },  // STR_TAGNEW_DENSITY_BTN
  { "Dichte des Filaments", "Filament density",
    "Densité du filament" },  // STR_DENSITY_PAD_TITLE
  { "In g/cm3, 0.50 bis 4.00. PLA etwa 1.24, PETG 1.27.", "In g/cm3, 0.50 to 4.00. PLA about 1.24, PETG 1.27.",
    "En g/cm3, 0.50 à 4.00. PLA env. 1.24, PETG 1.27." },  // STR_DENSITY_PAD_HINT
  { "Hinterlegte Dichte für %s: %.2f", "Typical density for %s: %.2f",
    "Densité typique pour %s : %.2f" },  // STR_TAGNEW_DENSITY_TYPICAL
  { "Typisch für %s: %.2f g/cm3. OK übernimmt den Wert, oder einen eigenen eintippen.", "Typical for %s: %.2f g/cm3. OK takes it, or type your own.",
    "Typique pour %s : %.2f g/cm3. OK la reprend, ou saisissez la vôtre." },  // STR_DENSITY_PAD_TYPICAL
  { "Übernehmen", "Use",
    "Utiliser" },  // STR_DENSITY_TAKE
  { "Ändern", "Change",
    "Modifier" },  // STR_DENSITY_CHANGE
  { "Leergewicht fehlt",
    "Empty weight missing",
    "Poids à vide absent" },  // STR_TARE_MISSING
  { "Das Gewicht wird erst gespeichert, wenn das Leergewicht dieser Spule bekannt ist.",
    "The weight is stored once this spool's empty weight is known.",
    "The weight is stored once this spool's empty weight is known." },  // STR_TARE_MISSING_TEXT
  { "Eintragen",
    "Enter it",
    "Saisir" },  // STR_TARE_MISSING_ENTER
  { "Gewicht nicht gespeichert",
    "Weight not saved",
    "Poids non enregistré" },  // STR_WEIGHT_NOT_SAVED
  { "Die Waage konnte das Gewicht nicht speichern. Bitte noch einmal senden.",
    "The scale could not store the weight. Please send it again.",
    "The scale could not store the weight. Please send it again." },  // STR_WEIGHT_NOT_SAVED_TEXT
  { "Neue Spule", "New spool",
    "Nouvelle bobine" },  // STR_IDPAD_NEW
  { "Ohne Tag: Vorlage wählen oder neu anlegen",
    "No tag: pick a template or create a new one",
    "Sans tag : choisissez un modèle ou créez-en une" },  // STR_COPY_CTX_TAGLESS
  { "Ohne Tag",       "No tag",        "Sans tag" },  // STR_CTX_NO_TAG
  { "Spule angelegt", "Spool created", "Bobine créée" },  // STR_NEWSPOOL_DONE
  { "Ohne Tag findest du sie nur über diese Nummer. Schreib sie auf die Spule.",
    "Without a tag, this number is the only way back to it. Write it on the spool.",
    "Sans tag, il faut ce numéro pour la retrouver. Notez-le sur la bobine." },  // STR_NEWSPOOL_HINT_WRITE
  { "Ohne Tag findest du sie nur über diese Nummer, mit \"Spule per ID\".",
    "Without a tag, this number is the only way back to it, with \"Spool by ID\".",
    "Sans tag, il faut ce numéro pour la retrouver, via \"Bobine par ID\"." },  // STR_NEWSPOOL_HINT_NOT_SHOWN
  // Weight button (weight_button.cpp): a tag is read but the pad weighs too
  // little for its spool, so nothing is written.
  { "Spule fehlt", "No spool", "Pas de bobine" },  // STR_WB_NO_SPOOL
  // Busy card while a MIFARE (CFS) tag is written (tag_busy_popup.cpp): a tag
  // that leaves the field before the last block keeps a half written record.
  { "Spule nicht berühren", "Do not touch the spool", "Ne touchez pas la bobine" },  // STR_TW_HANDS_OFF
  { "Der Tag wird geschrieben und danach geprüft. Fertig ist er erst, wenn die Bestätigung kommt.",
    "The tag is being written and then checked. It is only done once the confirmation appears.",
    "Le tag est écrit puis vérifié. Il n'est prêt qu'à la confirmation." },  // STR_TW_HANDS_OFF_HINT
  // Tag write popup (tag_write_popup.cpp): a tag put down whose write was cut
  // short and never read back (services/tag_pending.h). %s is the format.
  { "Tag fertig schreiben?", "Finish writing the tag?", "Terminer le tag ?" },  // STR_TW_UNF_TITLE
  { "Das Schreiben als %s wurde unterbrochen. Bis es fertig ist, kann der Tag falsch gelesen werden.",
    "Writing it as %s was cut short. Until it is finished, the tag may read wrong.",
    "L'écriture en %s a été interrompue. Tant qu'elle n'est pas terminée, le tag peut être mal lu." },  // STR_TW_UNF_HINT
  { "So lassen", "Leave it",
    "Laisser" },  // STR_TW_BTN_LEAVE
  { "Anderer Tag auf dem Leser - nicht geschrieben", "A different tag is on the reader - not written",
    "Autre tag sur le lecteur - rien écrit" },  // STR_TW_ERR_OTHER_TAG_W
  { "Tag nicht sicher gelesen. Spule kurz anheben und genauso wieder hinstellen.",
    "Tag not read reliably. Lift the spool briefly and put it back the same way.",
    "Tag mal lu. Soulevez un instant la bobine et reposez-la pareil." },  // STR_TAG2_UNCLEAR
  { "Tag wird noch gelesen. Spule bitte liegen lassen.",
    "Tag is still being read. Please leave the spool in place.",
    "Lecture du tag en cours. Laissez la bobine en place." },  // STR_TAG2_READING
  // Remembered WiFi networks: the WiFi list, the saved networks screen and its popup
  { "gespeichert", "saved",
    "connu" },  // STR_WIFI_KNOWN_WORD
  { "Gespeicherte Netze", "Saved networks",
    "Réseaux connus" },  // STR_WIFI_SAVED_TITLE
  { "%d gespeichert", "%d saved",
    "%d connu(s)" },  // STR_WIFI_SAVED_COUNT
  { "Verbunden, bevorzugt", "Connected, preferred",
    "Connecté, préféré" },  // STR_WIFI_ST_CONN_PREF
  { "Bevorzugt", "Preferred",
    "Préféré" },  // STR_WIFI_ST_PREFERRED
  { "Gespeichert", "Saved",
    "Connu" },  // STR_WIFI_ST_SAVED
  { "Jetzt verbinden", "Connect now",
    "Se connecter" },  // STR_WIFI_CONNECT_NOW
  { "Vergessen", "Forget",
    "Oublier" },  // STR_WIFI_FORGET
  { "Zum Vergessen erst ein anderes Netz wählen.", "To forget it, choose another network first.",
    "Pour l'oublier, choisissez un autre réseau." },  // STR_WIFI_PREF_KEEP
  { "Noch kein Netz gespeichert.", "No network saved yet.",
    "Aucun réseau connu." },  // STR_WIFI_SAVED_NONE
  { "keiner", "none",
    "aucun" },  // STR_OPT_PRICE_NONE
  { "Leerspule", "Empty spool",
    "Bobine vide" },  // STR_OPT_SPOOL
  { "gilt nur für diese Spule", "for this spool only",
    "pour cette bobine seule" },  // STR_OPT_SPOOL_SUB
  { "Dichte", "Density",
    "Densité" },  // STR_OPT_DENSITY
  { "Fertig", "Done",
    "Terminé" },  // STR_OPT_DONE
  { "Welche Leerspule?", "Which empty spool?",
    "Quelle bobine vide ?" },  // STR_SPICK_TITLE
  { "Automatisch", "Automatic",
    "Automatique" },  // STR_SPICK_AUTO
  { "vom Tag", "from the tag",
    "du tag" },  // STR_SPICK_FROM_TAG
  { "aus der Datenbank", "from the database",
    "de la base" },  // STR_SPICK_FROM_DB
  { "vom Filament", "from the filament",
    "du filament" },  // STR_SPICK_FROM_FILAMENT
  { "von der Marke", "from the brand",
    "de la marque" },  // STR_SPICK_FROM_VENDOR
  { "von der Vorlage", "from the template",
    "du modèle" },  // STR_SPICK_FROM_TEMPLATE
  { "nicht bekannt", "not known",
    "inconnu" },  // STR_SPICK_UNKNOWN
  { "zuletzt", "recent",
    "récent" },  // STR_SPICK_RECENT
  { "Eingegeben", "Typed in",
    "Saisi" },  // STR_SPICK_TYPED_NAME
  { "Hersteller", "Makers",
    "Fabricants" },  // STR_SPICK_MAKERS
  { "Eingeben", "Type in",
    "Saisir" },  // STR_SPICK_TYPE_BTN
  { "Eine Spule: Tippen übernimmt sie.",
    "One spool: a tap takes it.",
    "One spool: a tap takes it." },  // STR_SPICK_MAKERS_HINT
  { "Die häufigste zuerst.",
    "The most common first.",
    "The most common first." },  // STR_SPICK_MAKER_HINT
  { "%d Spulen", "%d spools",
    "%d bobines" },  // STR_SPICK_SPOOLS
  { "Spule", "Spool",
    "Bobine" },  // STR_SPOOL_KIND_ANY
  { "Kunststoff", "Plastic",
    "Plastique" },  // STR_SPOOL_KIND_PLASTIC
  { "Karton", "Cardboard",
    "Carton" },  // STR_SPOOL_KIND_CARDBOARD
  { "Metall", "Metal",
    "Métal" },  // STR_SPOOL_KIND_METAL
  { "Meine Spulen", "My spools",
    "Mes bobines" },  // STR_SPICK_MINE
  { "Aus der App",
    "From the app",
    "From the app" },  // STR_SPICK_SERVER
  { "Leerspule wählen", "Pick the empty spool",
    "Choisir la bobine vide" },  // STR_WP_PICK_EMPTY
  { "Aus der Liste, nur für diese Spule", "From the list, for this spool only",
    "Depuis la liste, pour cette bobine seule" },  // STR_WP_PICK_EMPTY_SUB
  { "von dieser Spule", "from this spool",
    "de cette bobine" },  // STR_SPICK_FROM_SPOOL
  { "Kein Abzug", "No offset",
    "Sans retrait" },  // STR_SPICK_NO_OFFSET

  // Sound
  { "Ton",                           "Sound",                          "Son" },  // STR_SOUND_TITLE
  { "Lautsprecher am SPK-Anschluss", "Speaker on the SPK connector",   "Haut-parleur au port SPK" },  // STR_SOUND_SUB
  { "Piepen beim Tag-Lesen",         "Beep when a tag is read",        "Bip à la lecture d'un tag" },  // STR_SND_NFC
  { "Piepen nach Tag-Schreiben", "Beep when a tag is written",
    "Bip après écriture du tag" },  // STR_SND_WRITE
  { "Piepen bei Auto-Gewicht",       "Beep on auto weight",            "Bip au poids auto" },  // STR_SND_WEIGHT
  { "Lautstärke",                    "Volume",                         "Volume" },  // STR_SND_VOLUME_LABEL
  { "Klang",                         "Tone set",                       "Timbre" },  // STR_SND_SET
  { "Piepser (kurz und hell)", "Beeps (short and bright)",
    "Bips (courts et clairs)" },  // STR_SND_SET_BEEP
  { "Glocke (weich, klingt aus)", "Chimes (soft, ringing out)",
    "Carillon (doux, résonant)" },  // STR_SND_SET_CHIME
  { "Piepen bei Schreibauftrag",     "Beep on a write request",        "Bip si écriture demandée" },  // STR_SND_ASK
  { "Piepen nach Etikettendruck",    "Beep after a label print",       "Bip après impression" },  // STR_SND_PRINT
  { "Piepen nach Firmware-Update",   "Beep after a firmware update",   "Bip après mise à jour" },  // STR_SND_UPDATE
  { "Piepen bei Verbindungsabbruch", "Beep when the connection drops", "Bip si connexion perdue" },  // STR_SND_LINK
  { "Dieser Bambu-Tag gehört zu einer anderen Spule und wird nicht verknüpft.",
    "This Bambu tag belongs to another spool and is not linked.",
    "Ce tag Bambu appartient à une autre bobine, il ne sera pas lié." },  // STR_TAG2_OTHER_SPOOL

  // Remembered WiFi networks: the connected one becomes the preferred one
  { "Bevorzugen", "Make preferred", "Préférer" },  // STR_WIFI_PREFER
  { "Farbcode",                     "Colour code",                      "Code hex" },  // STR_W_TAG_COLOR_HEX
  { "Verbraucht",    "Used",       "Utilisé" },  // STR_TV_CONSUMED
  { "Rest",          "Left",       "Restant" },  // STR_TV_LEFT
  { "Vorheizen",     "Preheat",    "Préchauffe" },  // STR_TV_PREHEAT
  { "Seriennr.",     "Serial no.", "N° de série" },  // STR_TV_SERIAL
  { "Charge",        "Batch",      "Lot" },  // STR_TV_BATCH
  { "Gruppe",        "Workgroup",  "Groupe" },  // STR_TV_WORKGROUP
  { "Eigenschaften", "Properties", "Propriétés" },  // STR_TV_PROPS
  { "Code",          "Code",       "Code" },  // STR_TV_CODE
  // ── The full weight of a spool created off the pad ──
  { "(angenommen)", "(assumed)",
    "(supposé)" },  // STR_TAGNEW_W_ASSUMED
  { "Füllmenge", "Full weight",
    "Poids plein" },  // STR_OPT_FULL
  { "%d g angenommen", "%d g assumed",
    "%d g supposé" },  // STR_OPT_FULL_ASSUMED
  { "Filament auf der vollen Spule, %d bis %d g", "Filament on the spool when full, %d to %d g",
    "Filament de la bobine pleine, %d à %d g" },  // STR_OPT_FULL_RANGE
  // ── Diagnosis: a stored zero that holds a load (Issue #102) ──
  { "Nullpunkt passt nicht", "Zero point is off", "Point zéro décalé" },  // STR_DIAG_ZERO_BANNER
  { "Nullpunkt passt nicht", "Zero point is off", "Point zéro décalé" },  // STR_DIAG_ZERO_TITLE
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
    "Au démarrage, la balance affichait bien moins de 0 g. Souvent, le zéro a été fait avec une bobine sur le plateau.\n\nRetirez tout du plateau et appuyez sur TARE.\n\nSi ensuite le nombre baisse en chargeant le plateau, A+ et A- sont inversés sur le NAU7802." },  // STR_DIAG_ZERO_TEXT
  { "Dritte Farbe",                    "Third colour",                    "3e couleur" },  // STR_W_TAG_COLOR3
  { "Beim Verknüpfen schreiben", "Write when linking",
    "Écrire à la liaison" },  // STR_TW_ROW_AFTER_LINK
  { "Nur verknüpfen, der Tag bleibt, wie er ist", "Link only, the tag stays as it is",
    "Lier seulement, le tag reste tel quel" },  // STR_TWM_OFF_SUB
  { "Vor jedem Schreiben nachfragen", "Ask before every write",
    "Demander avant chaque écriture" },  // STR_TWM_ASK_SUB
  { "Sofort schreiben, ohne Rückfrage", "Write straight away, without asking",
    "Écrire aussitôt, sans question" },  // STR_TWM_ALWAYS_SUB
  { "Nur für einen PN532. Dieser Leser ist ein PN7160, den Pin 7 ein- und ausschaltet.",
    "Only for a PN532. This reader is a PN7160, which pin 7 switches on and off.",
    "Uniquement pour un PN532. Ce lecteur est un PN7160, que la broche 7 allume et éteint." },  // STR_W_NFCRST_PN7160
  { "Leser antwortet nicht", "Reader not answering", "Lecteur sans réponse" },  // STR_NFCRST_NOREADER_TITLE
  { "Der Leser hat nach dem Test nicht geantwortet. Das sagt nichts über den Reset-Draht: Prüfe Kabel und Stecker und versuche es noch einmal. Der bisherige Befund bleibt.",
    "The reader did not answer after the check. That says nothing about the reset wire: check the cable and the connector and try again. The earlier verdict stays.",
    "Le lecteur n'a pas répondu après le test. Cela ne dit rien du fil de réinitialisation : vérifiez le câble et le connecteur, puis réessayez. Le résultat précédent est conservé." },  // STR_NFCRST_NOREADER_TEXT
  { "Mit der App verbinden",
    "Connect the app",
    "Connect the app" },  // STR_APP_LINK_TITLE
  { "App-Verbindung",
    "App connection",
    "App connection" },  // STR_APP_LINK_TILE
  { "In der App unter Einstellungen > Filamentwaage diese Adresse eintragen:",
    "In the app, enter this address under Settings > Filament scale:",
    "In the app, enter this address under Settings > Filament scale:" },  // STR_APP_LINK_HOWTO
  { "Warte auf den ersten Abgleich aus der App ...",
    "Waiting for the first sync from the app ...",
    "Waiting for the first sync from the app ..." },  // STR_APP_LINK_WAIT
  { "Abgeglichen %s  •  %d Spulen",
    "Synced %s  •  %d spools",
    "Synced %s  •  %d spools" },  // STR_APP_LINK_SYNCED
  { "%d Spulen gespeichert  •  seit dem Start kein Abgleich",
    "%d spools stored  •  no sync since start",
    "%d spools stored  •  no sync since start" },  // STR_APP_LINK_STORED
  { "gerade eben",
    "just now",
    "just now" },  // STR_APP_LINK_NOW
  { "vor %d min",
    "%d min ago",
    "%d min ago" },  // STR_APP_LINK_MIN
  { "vor %d h",
    "%d h ago",
    "%d h ago" },  // STR_APP_LINK_HOURS
  { "%d Änderungen warten auf die App",
    "%d changes waiting for the app",
    "%d changes waiting for the app" },  // STR_APP_LINK_PENDING
  { "Gesetzt - in der App eintragen",
    "Set - enter it in the app",
    "Set - enter it in the app" },  // STR_APP_LINK_PASS_SUB_SET
  { "Kein Passwort - jedes Gerät im WLAN darf abgleichen",
    "No password - any device on the WiFi may sync",
    "No password - any device on the WiFi may sync" },  // STR_APP_LINK_PASS_SUB_UNSET
  { "4 bis 8 Ziffern. Leer speichern entfernt das Passwort.",
    "4 to 8 digits. Saving it empty removes the password.",
    "4 to 8 digits. Saving it empty removes the password." },  // STR_APP_LINK_PASS_HINT
  { "Schützt den Abgleich mit der App. Ohne Passwort kann jedes Gerät im selben WLAN das Inventar der Waage lesen und ersetzen.\n\n4 bis 8 Ziffern. In der App unter Einstellungen > Filamentwaage beim Passwort eintragen.",
    "Protects the sync with the app. Without a password any device on the same WiFi can read and replace the scale's inventory.\n\n4 to 8 digits. Enter it in the app under Settings > Filament scale.",
    "Protects the sync with the app. Without a password any device on the same WiFi can read and replace the scale's inventory.\n\n4 to 8 digits. Enter it in the app under Settings > Filament scale." },  // STR_APP_LINK_PASS_INFO
  { "Kein WLAN - zuerst das WLAN verbinden",
    "No WiFi - connect the WiFi first",
    "No WiFi - connect the WiFi first" },  // STR_APP_LINK_NO_IP
  { "Spulen",
    "spools",
    "spools" },  // STR_SPOOLS_WORD
  { "Noch nicht abgeglichen - Einstellungen > Verbindung > App",
    "Not synced yet - Settings > Connection > App",
    "Not synced yet - Settings > Connection > App" },  // STR_SETUP_DONE_APP_LATER
  { "Basiert auf SpoolmanScale von Niko11111 - GPLv3",
    "Based on SpoolmanScale by Niko11111 - GPLv3",
    "Based on SpoolmanScale by Niko11111 - GPLv3" },  // STR_INFO_CREDIT
  { "Farbschema",
    "Colour scheme",
    "Colour scheme" },  // STR_THEME_ROW
  { "Dunkel - tippen für Hell",
    "Dark - tap for light",
    "Dark - tap for light" },  // STR_THEME_ROW_DARK
  { "Hell - tippen für Dunkel",
    "Light - tap for dark",
    "Light - tap for dark" },  // STR_THEME_ROW_LIGHT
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
