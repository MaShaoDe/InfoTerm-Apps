# Regeln für Claude (InfoTerm Apps)

Status: Nur `STATUS.md` im Hauptordner lesen (höchstens 30 Zeilen), auf Wunsch von Marcel Sauder vor Chat-Ende im selben PR überschreiben.

1. Nie auf `main` pushen, kein Force Push. Branch und Pull Request, 1 Thema pro PR. Vor dem Start `git fetch` und von `origin/main` abzweigen, vor jedem Push `origin/main` mergen, kein Rebase. PRs darf Claude selbst mergen (erlaubt von Marcel am 15.12.2026, dauerhaft).
9. Nur Geprüftes und Festgezurrtes kommt auf `main`. Entwicklung und Zwischenstände liegen im privaten Repo `InfoTerm-Apps-Dev`.
2. Nie löschen oder umbenennen ohne Auftrag. Keine Zugangsdaten, IP Adressen oder Personendaten (das Repository ist öffentlich). WLAN Daten nur in `secrets.h` (in `.gitignore`).
3. Commits und PRs: Autor Marcel Sauder, 208708629+MaShaoDe@users.noreply.github.com, keine Claude-Zeilen.
4. Stil: Deutsch, Umlaute, «ss», keine Gedankenstriche, Ziffern, knapp. Nichts als entschieden eintragen: «offen» oder «Vorschlag». Nie behaupten, etwas geprüft zu haben, wenn es nicht stimmt.
5. Lizenzen mit SPDX Hinweis: Firmware GPL-3.0-only, Doku CC-BY-4.0. Copyright «FerienBSD aka Marcel Sauder».
6. Kosten: vor grossen Lesezugriffen, Subagenten, Websuchen oder Modellwechsel fragen. Rückfragen nummerieren.
7. Dateien nie als Zip im Chat liefern, immer per GitHub (PR). Pro App ein Ordner mit eigener `platformio.ini`.
8. Datenquellen höchstens alle 30 Minuten abfragen.
