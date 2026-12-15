// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 FerienBSD aka Marcel Sauder
// Wetter Frauenfeld, Daten von open-meteo.com (ohne Schluessel), Abfrage alle 30 Minuten
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include <TFT_eSPI.h>
#include "secrets.h"
#include "pins.h"

// TFT_eSPI bekommt die Pins ueber build_flags, hier wird auf Gleichheit mit pins.h geprueft
#if TFT_CS != PIN_TFT_CS || TFT_DC != PIN_TFT_DC || TFT_RST != PIN_TFT_RST
  #error "TFT Pins in platformio.ini stimmen nicht mit pins.h ueberein"
#endif

TFT_eSPI tft;
const char* URL =
  "https://api.open-meteo.com/v1/forecast?latitude=47.5568&longitude=8.8986"
  "&current=temperature_2m,relative_humidity_2m,apparent_temperature,pressure_msl,wind_speed_10m,weather_code"
  "&daily=weather_code,temperature_2m_max,temperature_2m_min,precipitation_sum"
  "&timezone=Europe%2FZurich&forecast_days=3";
const uint32_t OK_MS = 30UL * 60UL * 1000UL, ERR_MS = 5UL * 60UL * 1000UL;
uint32_t lastTry = 0, waitMs = 0;
bool first = true;

const char* wmo(int c) {
  if (c == 0) return "Klar";
  if (c <= 2) return "Heiter";
  if (c == 3) return "Bedeckt";
  if (c == 45 || c == 48) return "Nebel";
  if (c >= 51 && c <= 57) return "Niesel";
  if (c >= 61 && c <= 67) return "Regen";
  if (c >= 71 && c <= 77) return "Schnee";
  if (c >= 80 && c <= 82) return "Schauer";
  if (c == 85 || c == 86) return "Schneeschauer";
  if (c >= 95) return "Gewitter";
  return "?";
}

void txt(int y, const char* s, int font, uint16_t col, int size = 1) {
  tft.setTextSize(size);
  tft.setTextColor(col, TFT_BLACK);
  tft.setTextPadding(240);
  tft.drawString(s, 4, y, font);
  tft.setTextSize(1);
}

void msg(const char* s, uint16_t col) {
  tft.fillScreen(TFT_BLACK);
  txt(140, s, 4, col);
}

bool fetch() {
  WiFiClientSecure c;
  c.setInsecure();  // keine Zertifikatspruefung (Test)
  c.setBufferSizes(1024, 512);
  HTTPClient h;
  h.setTimeout(10000);
  if (!h.begin(c, URL)) { msg("HTTP Fehler", TFT_RED); return false; }
  int code = h.GET();
  if (code != 200) {
    char b[24]; snprintf(b, sizeof b, "Fehler %d", code);
    msg(b, TFT_RED); h.end(); return false;
  }
  String body = h.getString();
  h.end();
  JsonDocument d;
  if (deserializeJson(d, body)) { msg("JSON Fehler", TFT_RED); return false; }

  char b[48];
  tft.fillScreen(TFT_BLACK);
  txt(4, "Frauenfeld", 4, TFT_WHITE);
  const char* t = d["current"]["time"] | "";
  snprintf(b, sizeof b, "%s", strlen(t) >= 16 ? t + 11 : "");
  tft.setTextDatum(TR_DATUM); tft.setTextPadding(0);
  tft.setTextColor(TFT_DARKGREY, TFT_BLACK); tft.drawString(b, 236, 8, 2);
  tft.setTextDatum(TL_DATUM);

  snprintf(b, sizeof b, "%.1f C", d["current"]["temperature_2m"].as<float>());
  txt(34, b, 4, TFT_YELLOW, 2);
  txt(90, wmo(d["current"]["weather_code"] | -1), 4, TFT_CYAN);
  snprintf(b, sizeof b, "Gefuehlt %.1f C", d["current"]["apparent_temperature"].as<float>());
  txt(124, b, 2, TFT_WHITE);
  snprintf(b, sizeof b, "Heute max %.1f  min %.1f C", d["daily"]["temperature_2m_max"][0].as<float>(), d["daily"]["temperature_2m_min"][0].as<float>());
  txt(146, b, 2, TFT_WHITE);
  snprintf(b, sizeof b, "Luftfeuchte %d %%", d["current"]["relative_humidity_2m"].as<int>());
  txt(168, b, 2, TFT_WHITE);
  snprintf(b, sizeof b, "Luftdruck %.0f hPa", d["current"]["pressure_msl"].as<float>());
  txt(190, b, 2, TFT_WHITE);
  snprintf(b, sizeof b, "Wind %.0f km/h", d["current"]["wind_speed_10m"].as<float>());
  txt(212, b, 2, TFT_WHITE);
  snprintf(b, sizeof b, "Regen heute %.1f mm", d["daily"]["precipitation_sum"][0].as<float>());
  txt(234, b, 2, TFT_WHITE);

  tft.drawFastHLine(4, 258, 232, TFT_DARKGREY);
  for (int i = 1; i <= 2; i++) {
    const char* dt = d["daily"]["time"][i] | "0000-00-00";
    snprintf(b, sizeof b, "%.2s.%.2s. %.0f/%.0f %s", dt + 8, dt + 5,
             d["daily"]["temperature_2m_min"][i].as<float>(), d["daily"]["temperature_2m_max"][i].as<float>(),
             wmo(d["daily"]["weather_code"][i] | -1));
    txt(264 + (i - 1) * 28, b, 4, TFT_GREEN);
  }
  return true;
}

void setup() {
  Serial.begin(115200);
  tft.init();
  tft.setRotation(0);
  msg("WLAN ...", TFT_WHITE);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) { delay(200); return; }
  if (first || millis() - lastTry >= waitMs) {
    first = false;
    lastTry = millis();
    bool ok = fetch();
    waitMs = ok ? OK_MS : ERR_MS;
    Serial.printf("fetch %s, frei %u Byte\n", ok ? "ok" : "Fehler", ESP.getFreeHeap());
  }
  delay(500);
}
