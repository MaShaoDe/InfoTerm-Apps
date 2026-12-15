// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 FerienBSD aka Marcel Sauder
// Pinneutrale Auswahl: pro Chip eine eigene Datei mit den Namen PIN_TFT_*
#pragma once
#if defined(ESP8266)
  #include "pins_8266.h"
#elif defined(ESP32)
  #error "ESP32 Belegung offen (ESP32-R1.1), pins_esp32.h fehlt noch"
#else
  #error "Unbekannter Chip, keine pins.h Belegung"
#endif
