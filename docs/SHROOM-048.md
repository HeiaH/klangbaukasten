# SHROOM Next 0.4.8 · Stabilisierung

**Stand für den Gerätetest bleibt 0.4.7b, Standard, Build 1EB4B116.** Für 0.4.8 wurden Vorschauen gebaut. Es gab keinen Flashversuch. Gegenüber 0.4.7b ändert sich in der Geräteanwendung nur die Versionsanzeige auf dem Startbild. Der separate Host enthält zusätzliche LED-Testabfragen. Für das Messprotokoll siehe [Hardwarevorlage](HARDWARE-TEST.md).

## Build und Kennungen

Die Vorschau aus `a359489` wurde für beide Varianten in einer zweiten sauberen Arbeitskopie gebaut. Die jeweiligen FWSC-Dateien waren bytegleich mit dem ersten Durchlauf. Das Startbild verwendet jetzt APP_VERSION. Vor der ersten Weitergabe einer Geräteversion bitte die [Registrierung](SHROOM-BUILDS.md) beachten.

| 0.4.8-next | Standard | m-card |
|---|---:|---:|
| Paketkennung | FM-1_10000408 | FM-1_16000408 |
| Build-ID | A8870379 | A8870379 |
| App-Flash belegt / verfügbar, Byte | 595116 / 597948 | 687736 / 692156 |
| App-Flash frei | 2832 | 4420 |
| Freies SRAM insgesamt | 3576 | 3336 |
| Reserviertes SRAM | 1520 | 600 |
| Spielraum über Reserve | 2056 | 2736 |
| Freier Platz in der separaten Cache-RAM-Sektion | 36 | 32 |

Die Standard-App ist 4 Byte größer als die 0.4.7b-Referenz. Standard löst die Flash-Warnung aus. Beim SRAM liegt Standard nur 8 Byte über der Warnschwelle. Die Reserve ist bereits abgezogen. Getrennte Speicherbereiche lassen sich nicht einfach addieren.

**Wichtig bei Crashberichten.** Die Build-ID aus fm1-base berücksichtigt bestimmte Quellen und den Versionsstring. Änderungen an Buildflags und Python-Generatoren können dieselbe Build-ID ergeben. Die vier Versuche unten bestätigen das für A und C. Daher speichern wir auch den Quellcommit im Build-Log und erstellen SHA256SUMS für die Firmware-Artefakte der Release-CI. Bei jeder Diagnose Gerätevariante, Paketkennung, Build-ID und Prüfsumme gemeinsam erfassen.

## Speicherinventur

Das Hilfsprogramm `python3 tools/shroom_inventory.py app/build/loom.elf > build/standard.csv` benötigt GNU readelf. Für m-card entsprechend loom-card.elf verwenden. Die CSV enthält sämtliche Sektionen sowie Funktionen und Objekte mit Größenangabe. SECTION-Zeilen, Aliase und Einzelsymbole nicht aufsummieren. Symboltabellen der ELF-Datei gehören nicht zur App. Der Flashbedarf folgt dem gepackten Build. Inlining und gemeinsam genutzte Routinen verhindern eine exakte Zuordnung pro Instrument.

| Auswahl Standard | Byte | Bedeutung |
|---|---:|---|
| efx_pool | 159744 | 78 gemeinsame Effektblöcke, auch für Synth- und Masterpfade |
| pats | 71940 | Pattern-Daten |
| cv_px | 28800 | 240 × 60 Pixel, zwei Byte je Pixel, auch für Kompression benutzt |
| synth_mem | 16712 | Synthesizer |
| ua_ring / cn_mem | je 15360 | USB-Audio und Instrumentenspeicher |
| draw_main | 30668 | Hauptanzeige einschließlich eingebetteter Zeichenroutinen |
| ui_frame / input / draw_engine | 16266 / 14490 / 13470 | UI, Eingabe, Engine-Seiten |
| voice_chunk / d909_render | 10956 / 8076 | Stimmen und Drum-Synthese |
| voice_samples / cn_run / knit_run / x_render | 6816 / 6388 / 6198 / 6064 | Sample- und Instrumentenpfade |
| ins_one | 6034 | Insert-Verarbeitung |
| LFONT_B_DATA / S / XS | 2585 / 2505 / 1981 | komprimierte Schriftpixel |
| PRESET_DATA / PRESETS | 3164 / 1408 | Presets und Tabellen |
| CARD_TEXT / CARD_PAIR | 1456 / 256 | bereits komprimierte Hilfetexte |

Größe belegt keine geringe Nutzung. Für Aussagen über selten benötigte Funktionen fehlen Nutzungsdaten. Kein Instrument, Preset oder Effekt wurde entfernt. Selbst eine vollständige Streichung der Hilfetextdaten beträfe rechnerisch nur 1712 Byte vor Code- und Linkereffekten. Das wäre für die Einführung am Gerät ein schlechter Tausch. Ein Effektblock weniger ergäbe rechnerisch 2048 Byte SRAM, würde aber die verfügbare Effektkapazität verringern. Die USB-Audiopuffer wurden gegen Aussetzer dimensioniert. Beide bleiben unverändert.

## 0.4.6 · Isolierte Versuche ohne Gerät

Ausgangspunkt ist jeweils ein separater Quellabzug von `3c19454` mit dessen Submodulen und Version 0.4.7-b. Jeweils nur den genannten Bestandteil aus `e92c6fb` ersetzen. In B bleibt M wie in 0.4.7b skaliert. Das sind isolierte Messungen ohne Auslieferung.

| Versuch | App-Byte | Änderung Flashbedarf | Änderung freies SRAM | loom_adv |
|---|---:|---:|---:|---|
| 0.4.7b | 595112 | 0 | 0 | 42 B |
| A · Outliner und Tail-Merge in build.sh | 594828 | −284 | 0 | 42 B |
| B · gepackte Zeichenmaße in gen_font.py und gfx_loom.c | 594360 | −752 | 0 | 50 B |
| C · zusätzliche Dateien in size_fns.py | 595092 | −20 | 0 | 42 B |
| D · kompakte Live-Offsets in performance.c | 595340 | +228 | +192 | 42 B |

Nur B reproduziert in dieser Reihe den vollständigen Maschinencode von loom_adv aus dem archivierten 0.4.6-ELF (SHA-256-Präfix f5671723d1). Die anderen Varianten und 0.4.8-next stimmen bei dieser Funktion mit der 0.4.7b-Referenz überein (a0867be06a). Die Funktionen loom_glyph und bot_line sind im Vergleich bytegleich. Die Adresse 02033F94 im Crashbericht ist eine Rücksprungadresse. Der tatsächliche PC lag im Datenbereich. Deshalb bleibt B ein Prüfpunkt. Die Ursache ist offen, einschließlich möglicher Wechselwirkungen. Kein Versuch rechtfertigt aktuell die Wiedereinführung der betreffenden Änderung.

## Pufferexperiment und Prüfstand

Ein separater Test mit 54 statt 60 Zeilen im Zeichenpuffer und angepasster Startbildhöhe spart 2880 Byte SRAM bei gleichem App-Flash. Alle 68 PNGs der SHROOM-Szenarien waren bytegleich, auch die Ansichtsprüfung bestand. Für 120 Zeilen sind dann drei statt zwei Durchgänge nötig. Die Laufzeit am Gerät ist ungeprüft. Der ausgelieferte Quellstand behält 60 Zeilen.

Die Hauptsuite und die m-card-Suite bestanden. Die separat ausgeführten DSP-Vergleiche mit 0.4.7b ergaben 1603 identische Prüfsummen. Auch die fünf Tests der Build-Werkzeuge, das Installer-Paket für beide Varianten und beide Emulatorprüfungen bestanden. Für die optionalen Browserprüfungen wurden in temporären Kopien die Pfade zu Playwright, axe-core und Chromium angepasst. Diese Prüfungen ersetzen keinen Hardwaretest.

## Q10 · Entscheidungen nach dem Build-Review

1. Beide Varianten vor dem ersten Registereintrag bauen. `record` ändert die Nummer bewusst nicht, damit das zweite Log noch zur aktuellen Version passt. Auch ein einzelner Eintrag reserviert die Nummer für beide Varianten. Alle vorgesehenen Einträge und die nächste freie `SHROOM_VERSION` zusammen committen. Vor dem Commit `python3 tools/shroom_version.py check` ausführen.
2. Beide Varianten brauchen denselben Spielraum **oberhalb** ihrer jeweiligen SRAM-Reserve. Bei weniger als 3568 Byte insgesamt frei warnt Standard (1520 + 2048), bei weniger als 2648 Byte m-card (600 + 2048).
3. Die Flash-Warnung bei 2832 Byte ist gewollt. Die Schwellen bleiben bestehen. Für 0.4.9 sind 15–25 KB freier Flash ein Optimierungsziel. Der Gewinn muss sich am gebauten Image messen lassen.
4. Die CI nutzt die Protokolle von `shroom_device.py` unter `build/shroom-standard.log` und `build/shroom-card.log`. Die zweite Kopie per tee entfällt.
5. Die Hardwarevorlage erfasst den Wortlaut des Startbilds einschließlich Suffix getrennt von der Build-ID aus dem Log. Vorschau und Geräteversion können dieselbe Paketkennung tragen. Zur eindeutigen Dateizuordnung den SHA-256-Wert der FWSC mitführen.

## Gerätebuild für den Praxistest

Stand `6923b4a`, Build-ID `AE16F29F`, Startbild `SHROOM 0.4.8`. Beide Varianten sind am Gerät ungeprüft. 0.4.7b bleibt die Standard-Referenz.

| Variante | Freier App-Flash | SHA-256 der FWSC |
|---|---:|---|
| Standard | 2840 B | `f8e513dfeea1c6af7d6c1ac02af2a938b00a36ea20a6dbc67a75ba9fbe72997c` |
| m-card | 4436 B | `0c6faa7d02b1449968db638755f8b4d351cd6d2a75aa46ad8f572999d6ff3af6` |

Separater Flash-Versuch im Standard-Build aus demselben Stand, ohne Auslieferung: In `app/dsp/d909.c` die Tabelle nach Index 400 abschließen, ab dort den vorhandenen Sättigungspfad nutzen. Ab Index 400 stehen durchgehend 65535. Das spart netto 188 Byte (3028 Byte frei), SRAM unverändert. Alle 1603 DSP-Prüfsummen stimmen mit 0.4.7b überein. Die Einsparung allein erreicht die Warnschwelle nicht.
