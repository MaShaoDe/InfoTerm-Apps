<!-- SPDX-License-Identifier: CC-BY-4.0 -->
<!-- Copyright (C) 2026 FerienBSD aka Marcel Sauder -->

# InfoTerm Apps

![InfoTerm Apps](docs/teaser.png)

Kleine Anwendungen für die InfoTerm Hardware. Ein Ordner pro App. Die Hardware selbst steht im Repository InfoTerm-v1.

## Hardware (getestet)

- D1 mini (ESP8266) auf Board Variante B
- Display GMT020-02-8P V1.21 (ST7789, 240 x 320), JST XH 8 polig. Das 7P Modul V1.3 ist gleich belegt, ohne Hintergrundlicht
- JP1 (Lötbrücke 3V3 nach BL) muss für das Hintergrundlicht geschlossen sein
- Pins: SCK D5, MOSI D7, CS D6, DC D2, RST D1
- Strom über USB am D1 mini

## Apps

| Ordner | App | Stand |
|---|---|---|
| `wetter/` | Wetter Frauenfeld | Vorschlag, nicht am Gerät getestet |

## Bauen und flashen (PlatformIO)

```
cd <App Ordner>
pio run -t upload -e d1_mini
pio device monitor -b 115200
```

Zugangsdaten (WLAN) gehören in `src/secrets.h` der jeweiligen App. Diese Datei steht in `.gitignore` und kommt nie ins Repository. Als Vorlage dient `src/secrets.h.example`.

## Lizenz

Firmware GPL-3.0-only, Dokumentation CC-BY-4.0, Copyright «FerienBSD aka Marcel Sauder». Lizenztext GPL-3.0 unter `LICENSES/`. Offen: Text CC-BY-4.0.
