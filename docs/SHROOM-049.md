# SHROOM 0.4.9 · Speicheranalyse (Flash)

Stand: 2026-12-16, Claude. Grundlage ist `shroom-next` bei `b6b93e4` (0.4.8, Standard-Build als Release wie in der PR-CI).
Gemessen wurde mit einem temporären CI-Messbuild (Branches `claude/size-probe*`, nur zum Messen, nicht zum Mergen).
Die Zahlen stammen aus der Budget-Zeile von `build.sh --release` und aus `tools/shroom_inventory.py`.

## Ausgangslage

| Standard 0.4.8 | Byte |
|---|---:|
| App-Slot | 597.948 |
| App-Image | 595.116 |
| **Flash frei** | **2.832** |
| SRAM frei (davon 1.520 Reserve) | 3.576 |

Ziel für 0.4.9: 15–25 KB freier Flash.

## Wo der Flash steckt

`.text` hat 586.456 B. Davon sind rund 516 KB Code, 49 KB benannte Konstanten (Tabellen, Schriften, Presets)
und rund 21 KB Zeichenketten ohne eigenes Symbol (UI-Texte, Meldungen). `.ram_text` und `.data` sind im Image
bereits LZMA-gepackt.

| Bereich (Funktionen nach Namen gruppiert) | ca. Byte |
|---|---:|
| UI (draw_*, page_*, ui_*, list_*) | 82.700 |
| Bluetooth LE (ble_*, ll_*, fm1_ble_*) + Funkprogramm `ble_rf_prog` | 30.200 |
| Bluetooth classic + SBC (Bluetooth-Audio) | 12.400 |
| OTA, MIDI-SysEx, USB, Crash-Handler | 9.400 |
| Rest (DSP, Engine, Sequencer, Projekt, Plattform) | 386.700 |

Der Build ist bereits stark auf Größe getrimmt: UI mit `-Oz` und `minsize`, Machine Outliner, `--icf=safe`,
String-Merging, LZMA-gepackter Boot-Teil. Große Einzelgewinne durch weitere Compileroptionen sind nicht zu
erwarten, und riskante Optionen sind für 0.4.9 ausgeschlossen.

## Der Flash-Plan des Geräts ist voll

Die App endet bei `0x97000`. Danach folgen der Projekt-Pool (`0x97000–0xAAFFF`), die Ressourcenregion
(`0xAB000–0xC0FFF`, 88.420 von 90.112 B belegt) und die Sample-Bank. Der App-Slot lässt sich also nur vergrößern,
wenn Nutzerdaten verschoben werden. Das bedeutet Migration der Projekte am Gerät. Das ist für 0.4.9 zu riskant.

## Gemessene Möglichkeiten

| Maßnahme | Flash frei danach | Gewinn | SRAM frei danach | Art |
|---|---:|---:|---:|---|
| 0.4.8 Ausgangslage | 2.832 | – | 3.576 | – |
| 909-tanh-Tabelle kürzen (PR #17) | 3.020 | 188 | 3.576 | verlustfrei, bitgleich |
| Crash-Historie aus (`crash_history`) | 5.092 | 2.260 | 3.592 | Diagnose fällt weg |
| Bluetooth-MIDI-Geräte aus (`ble_central`) | 14.732 | 11.900 | 5.416 | **Funktion fällt weg** |
| Bluetooth-Audio aus (`bt_audio`) | 37.076 | 34.244 | 35.856 | **Funktion fällt weg** (gewählt) |

Gemessen wurde jeweils eine Änderung allein gegen 0.4.8, nur im Standard-Build. Kombinationen addieren sich
ungefähr, nicht exakt.

- `ble_central`: Das FM-1 verbindet sich selbst mit Bluetooth-MIDI-Controllern (Keyboards, Pads).
  Bluetooth-MIDI mit Computer und Handy (das FM-1 als Gerät) bleibt erhalten.
- `bt_audio`: Ton über Bluetooth an Kopfhörer oder Lautsprecher.
- USB-Audio mit 2 statt 10 Kanälen: Flash +1.164 B, SRAM +16 KB. MIDI-Zeitstempel aus: Flash +436 B.
  BLE-Pairing aus: kein Gewinn.
- `crash_history`: Absturzberichte im Flash. Sie werden gerade für die Ursache des 0.4.6-Absturzes gebraucht.
  Deshalb keine Empfehlung.

## Einschätzung

1. **Ohne Funktionsverlust sind 15–25 KB nicht erreichbar.** Verlustfreie Kleinarbeit (Tabellen, doppelte
   Hilfsfunktionen, Texte) bringt nach dieser Analyse eher 0,5–2 KB. Jede einzelne Maßnahme muss dabei bitgleiche
   Audioausgabe nachweisen.
2. **Das Ziel ist mit genau einer Produktentscheidung erreichbar.** Ohne Bluetooth-MIDI-Geräte (`ble_central`)
   wären es rund 14,7 KB frei, zusammen mit verlustfreien Kleinigkeiten etwa 15–16 KB. Ohne Bluetooth-Audio
   wären es rund 37 KB frei und zusätzlich 32 KB SRAM.
3. **Entscheidung (HeiaH, 2026-12-16): Bluetooth-Audio fällt weg.** Bluetooth-MIDI (mit Computer und Handy sowie
   externe Controller), USB-Audio und die Crash-Historie bleiben. Umgesetzt von Codex in `abe430c` auf
   `shroom-next`. Nach Codex' Messung hat Standard jetzt 39.112 B freien Flash und 35.976 B freies SRAM, m-card
   40.668 B Flash und 35.688 B SRAM. Damit ist das Ziel von 15–25 KB übertroffen.

## Nächste Schritte

- PR #17 (Tabelle, +188 B) prüfen und mergen.
- Hardwaretest 0.4.9: Bluetooth-MIDI mit Rechner und mit externem Keyboard, Setup ohne Audio-Einträge, ein altes
  Projekt mit eingeschaltetem BT-Audio laden.
- Den gewonnenen Speicher erst nach dem Praxistest für 0.5-Funktionen einplanen. Jede neue Funktion misst ihren
  Bedarf in der PR-CI.
