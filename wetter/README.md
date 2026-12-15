<!-- SPDX-License-Identifier: CC-BY-4.0 -->
<!-- Copyright (C) 2026 FerienBSD aka Marcel Sauder -->

# Wetter Frauenfeld

Version 0.1.1 (Vorschlag, offen: nicht kompiliert, nicht am Gerät getestet).

Zeigt auf dem InfoTerm Display: Temperatur, Wetterlage, gefühlte Temperatur, Höchst und Tief heute, Luftfeuchte, Luftdruck (auf Meereshöhe), Wind, Regen heute und die Prognose für 2 Tage. Daten von open-meteo.com (ohne Schlüssel, Frauenfeld 47.5568 / 8.8986). Abfrage alle 30 Minuten, bei einem Fehler nach 5 Minuten.

## Start

```
cd wetter
cp src/secrets.h.example src/secrets.h
```

WLAN Name und Passwort in `src/secrets.h` eintragen, dann:

```
pio run -t upload -e d1_mini
pio device monitor -b 115200
```

Pins stehen pro Chip in `src/pins_8266.h` (Board Variante B: CS D6, DC D2, RST D1, SCK D5, MOSI D7), ausgewählt über `src/pins.h`. ESP32: offen. Die TFT Pins in `platformio.ini` müssen dazu passen, das prüft der Compiler. JP1 am Board muss für das Hintergrundlicht geschlossen sein.

## Offen

- Kompilieren und Test am Gerät.
- Reicht der Speicher des ESP8266 für HTTPS? Die Zertifikatsprüfung ist aus (`setInsecure`), nur für den Test.
- Open-Meteo Antwort und Anzeige nicht geprüft.
