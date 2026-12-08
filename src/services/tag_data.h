#pragma once

#include <stdint.h>

#include "services/spool_color.h"

// What the display shows about the tag on the pad. It used to be the Bambu
// tag record; the App Edition reads no MIFARE contents, so only the fields
// the NTAG (Anycubic) path and the lookup fill are left.
struct TagData {
  uint8_t  uid[4];
  char     uid_str[24];        // "XX:XX:XX:XX" or "XX:XX:XX:XX:XX:XX:XX"

  char     tray_uuid[36];
  char     material[17];
  SpoolColor color;
  char     color_hex[8];
  char     vendor[32];
  char     detailed_filament[64];
  int      temp_min;
  int      temp_max;
  float    spool_weight;
  float    diameter_mm;
  uint8_t  color_count;
  SpoolColor color2;

  bool     spoolman_found;
  int      spoolman_id;
  float    spoolman_remaining; // g
  float    spoolman_total;     // g
};
