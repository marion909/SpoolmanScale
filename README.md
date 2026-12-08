<div align="center">
<picture>
  <source media="(prefers-color-scheme: light)" srcset="images/logo_1.jpeg">
  <source media="(prefers-color-scheme: dark)" srcset="images/logo_2.jpeg">
  <img src="images/logo_2.jpeg" width="300">
</picture>
</div>

# Anycubic NFC Waage – SpoolmanScale App Edition

Firmware for the SpoolmanScale filament scale, made for the [Anycubic NFC](https://anycubic-nfc.neuhauser.cloud/) app. Put a spool on the scale: it reads the tag, shows the spool from your app inventory and sends the weight back. The scale and the app share the inventory over your WiFi. No server, no cloud, no account.

This is a fork of [Niko11111/SpoolmanScale](https://github.com/Niko11111/SpoolmanScale). The hardware is the same; the firmware keeps only what the app uses.

[![Latest Release](https://img.shields.io/github/v/release/marion909/SpoolmanScale?style=for-the-badge&color=1976D2)](https://github.com/marion909/SpoolmanScale/releases/latest)
[![Discord](https://img.shields.io/badge/Discord-Anycubic%20NFC-5865F2?style=for-the-badge&logo=discord&logoColor=white)](https://discord.gg/fV4xYhzwpV)

---

## What it does

- ⚖️ **Weighing** – the scale shows the filament left on the spool and sends the new weight to the app, by tap or automatically once the spool lies still. The empty spool weight comes from the spool, from a built-in catalogue of common spools or from your own presets.
- 🏷️ **Anycubic tags** – reads Anycubic ACE tags and writes them, also onto blank NTAG stickers.
- 🔗 **Any tag as a key** – any NTAG sticker or MIFARE card can be linked to a spool by its UID. A spool can carry several tags, for example one on each side.
- 🧵 **New spools at the scale** – from an Anycubic tag with material and colour filled in, from a blank tag, or as a copy of a spool you already have. The app takes them over at the next sync.
- 📍 **Storage location** – set where a spool lives, and get asked when you take one off the scale.
- 🔄 **Sync with the app** – while the app is open it sends its inventory to the scale; weights, locations, tags and new spools come back. An optional password protects the connection.
- ⚙️ **Setup and updates** – a guided first setup on the touchscreen, WiFi from the web flasher or your phone, and updates over the air straight from this repository.
- 🌍 **German, English and Czech**, like the app. Light and dark theme in the app's blue.
- 🔋 **Extras** – optional speaker, battery gauge, display dimming and sleep. Without a load cell the scale works as a pure tag terminal.

Not in this edition: Spoolman, FilaMan, BamBuddy and Spooly backends, label printers and Bluetooth, drying and room climate, AMS/CFS views, other tag formats (Bambu, Creality, Snapmaker, TigerTag, OpenPrintTag) and the browser interface. For those, use [Niko's original firmware](https://github.com/Niko11111/SpoolmanScale).

---

## Install

**New scale:** flash it in the browser with the [web flasher](https://marion909.github.io/SpoolmanScale/) (Chrome or Edge, USB cable).

**Scale with Niko's firmware or an older App Edition:** flash it once with the web flasher. After that, updates come over the air: **Settings → System → Firmware Update → GitHub Update**.

All versions are on the [releases page](https://github.com/marion909/SpoolmanScale/releases); they are named `vX.Y.Z-app`.

---

## First setup

1. **Language** – German, English or Czech.
2. **WiFi** – type it on the touchscreen, send it from your phone through the scale's own access point, or set it while flashing.
3. **Connect the app** – the scale shows its IP address. In the app open **Settings → Filament scale**, enter the address and tap *Test connection*.
4. The scale waits for the first sync from the app, then asks you to **calibrate** with a known weight. Until then the weight is wrong and may jump; that is normal.

Later, **Settings → Connection → App connection** on the scale shows the address and the sync state, and holds the optional sync password. The app and the scale must be on the same WiFi.

---

## Hardware

The App Edition runs on the same hardware as the original SpoolmanScale:

| Part | Notes |
|---|---|
| WT32-SC01 **Plus** (ESP32-S3, 480×320 touch) | the plain WT32-SC01 does not work |
| NFC reader | PN532 or PN7160 |
| Load cell amplifier | NAU7802 or HX711 |
| Load cell | YZC-133, 2 kg |

Parts list, wiring and build guide are in Niko's [documentation](https://niko11111.github.io/SpoolmanScale-Docs/) and [configurator](https://niko11111.github.io/SpoolmanScale-Docs/build/bom/). The 3D printable enclosure is on [MakerWorld](https://makerworld.com/de/models/2713675-spoolmanscale#profileId-3005075).

<div align="center">
<img src="images/SpoolmanScale_3.jpeg" width="300"> <img src="images/SpoolmanScale_4.jpeg" width="300">
</div>

---

## Help

Questions about the App Edition and the app: [Anycubic NFC Discord](https://discord.gg/fV4xYhzwpV) or a [GitHub issue](https://github.com/marion909/SpoolmanScale/issues) here. Hardware and building the scale: Niko's [troubleshooting](https://niko11111.github.io/SpoolmanScale-Docs/help/troubleshooting/) and [FAQ](https://niko11111.github.io/SpoolmanScale-Docs/help/faq/).

Building the firmware yourself: see [BUILDING.md](BUILDING.md).

---

## Credits

The scale, its hardware and the original firmware are the work of **[Niko11111](https://github.com/Niko11111)**. If the scale is useful to you, support him on [Ko-fi](https://ko-fi.com/formfollowsfunction) and rate the enclosure on [MakerWorld](https://makerworld.com/de/models/2713675-spoolmanscale#profileId-3005075).

The original firmware also has large contributions from **[@Simon-CR](https://github.com/Simon-CR)**, **[@DanielNagy](https://github.com/DanielNagy)**, **[@nanostra](https://github.com/nanostra)**, **[@akira69](https://github.com/akira69)** and many testers; see the [upstream README](https://github.com/Niko11111/SpoolmanScale#credits).

---

## License

[GNU General Public License v3.0 or later](LICENSE), like the original. The enclosure is not part of this repository and stays under its MakerWorld license (SDFL-C).

*Not affiliated with Anycubic. "Anycubic" is used only to name the tags and the app this firmware works with.*
