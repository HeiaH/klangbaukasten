# SHROOM Next 0.3 · Integration und Bedienkonzept

## Technische Basis

Der Merge übernimmt [LOOM-8 v0.36](https://github.com/charlesvestal/fm1-loom/tree/v0.36) mit dem zugehörigen fm1-base (21a823b) und felucca-bsp (135fe4b). Die getestete Compiler-Version folgt dem Release-Workflow, pi32v2 LLVM 23.1.7-3 mit geprüftem Archiv und Emscripten 6.0.10. Die Standardversion verwendet die bisherige USB-Kennung. m-card hat eine eigene Paketkennung und erfordert den Umbau. Vor einem Update Projekte und Samples sichern. Ältere Firmware verwirft beim Laden die neue Lane für individuelle Drum-Zykluslängen.

Neu aus LOOM sind unter anderem der Gate-Effekt, zeitgestempeltes MIDI, Sample-Vorhören, eigenständige Drum-Zyklen und das Verschieben von Steps mit ihren Locks. Die SHROOM-Erweiterung speichert die zuletzt benutzte Unterseite pro Instrument und Gruppe im RAM. SELECT öffnet jetzt auf Steps die Seite Feel. Bei gehaltenem Step verschiebt OCT den Step, die Feinverschiebung liegt auf dessen zweiter Reglerseite. Ohne gehaltenen Step bleibt OCT in PADS für den Takt und in KEYS für die Oktave zuständig.

Hält man GLO, schalten schwarze Tasten 1–8 die Mixer-Mutes. Die Eingabe muss sowohl im schnellen Audio-Pfad als auch in der UI stumm bleiben. Der Test shroom_glo.xy prüft genau diesen Fall. Eine schnelle Wiederholung desselben Mixer-Mutes kann Solo auslösen. Die Szene bleibt unverändert. Die Hilfetexte werden seit dem Update in tools/gen_cards.py erzeugt.

## SHRUB im Vergleich

Quellen sind der [offizielle Guide](https://shrub.audio/guide/), die [Produktseite](https://shrub.audio/) und die lokale Implementierung in app/ui.c, app/pages.c und app/seq. In den geprüften offiziellen Quellen war kein öffentliches Firmware-Repository verlinkt. Die folgenden Vorschläge leiten sich aus den dokumentierten Funktionen ab. Gegenstand ist das FM-1, keine Belegung des SMK.

| SHRUB | Konflikt oder vorhandene Funktion in SHROOM | Vorschlag für die nächste Iteration |
|---|---|---|
| HOME wechselt zwischen Klangreglern und vier Makros. Die gewählte Ansicht bleibt erhalten. | HOME wechselt Arrange und Song. HOME mit REC oder PLAY steuert Undo und Redo. | Makros als eigene wählbare Performance-Seite. Den Namen und Wert aller vier Ziele anzeigen. HOME unverändert lassen. |
| 16 Matrixplätze mit Quelle, Ziel, Stärke, Kurve und zusätzlicher Quelle | LOOM hat Motion, MOD-Lanes, LFO und Parameter-Locks. | Zunächst eine gemeinsame Zuweisungsliste aus bestehenden Zielen. Für Makros dieselben Parameter-IDs verwenden. Eine zweite Quelle erst nach Messung des Renderaufwands. |
| Acht unabhängig laufende Motion- oder Noten-Lanes. SELECT wählt die Lane, ALGORITHM ändert die Länge. | SELECT wechselt Unterseiten und ALGORITHM die Spur. MOD wählt bereits Lanes. | Die globale Spurauswahl beibehalten. Im Lane-Editor den Fokus und die aktuelle Länge zeigen. |
| POLY speichert Länge und Anschlag pro Note. SEQ + ENV wechselt die Lane. | Der Akkordeditor und ENV-Locks belegen diese Tasten im Step-Kontext. Eine eigene Drum-Zykluslänge bestimmt die Wiederholung, keine Notendauer. | Zunächst einen Akkord mit drei getrennten Note-Offs und überlappender gleicher Tonhöhe als Testprojekt definieren. Erweiterung des Dateiformats erst nach Migrationstest und Größenmessung. |
| SEQ + OCT löscht Punkte oder Lanes. SEQ + Taste wählt Sequenzen und Drum-Patterns. | SEQ + OCT transponiert ein Pattern. Gehaltenes SEQ spielt Noten. | Löschaktionen im bestätigten SEL-Menü lassen. Patternwahl in einer ausdrücklich beschrifteten Ansicht mit Anzeige des vorgemerkten Patterns. |
| SEQ + FX schaltet eine Lane stumm. | GLO + schwarze Taste schaltet Mixer-Mutes. Arrange verändert Szenen-Mutes. | Mixer, Szene und Lane auf dem Display unterscheiden. Keinen weiteren impliziten Mute-Modus einführen. |
| Eigene Bass-Stimme, Wavetables, Hüllkurven und Effektrack | Acid, Jacquard, zwei Inserts, Sends und der neue Gate-Effekt stehen schon zur Verfügung. | Zuerst eigene Presets und Reglerzuordnungen mit diesen Engines vergleichen. Keine Übernahme von SHRUB-Code oder Assets. |

### Nächster prüfbarer Schritt

Eine temporäre Makroseite im Host mit vier relativen Werten und expliziter Zielspur erproben. Beim Eintritt die Ausgangswerte erfassen. Beim Verlassen ausschließlich die zugewiesenen Parameter zurücksetzen. Automationsdaten, Pattern, Mixer-Mutes und Szenen dürfen dabei unverändert bleiben. Einen Wechsel der Zielspur und einen laufenden Transport in die Tests aufnehmen. Diese Erweiterung ist noch nicht Teil der Firmware.

## Build und Messwerte

Die erste Standardversion belegte 598.040 Byte und überschritt den App-Slot um 92 Byte. Der Standard-Build kompiliert jetzt zusätzlich dsp/sample.c mit -Os. Die Seitenhistorie benötigt sechs Einträge je Spur statt sieben. Die generierte SEQ-Hilfe erklärt den Doppeltipp. Zusammen verkleinern die Änderungen das Image um 448 Byte. Bei m-card bleibt die Auswahl der -Os-Dateien aus tools/card_conf.py erhalten.

| Variante | App in Byte | frei im App-Slot | SRAM frei | davon reserviert |
|---|---:|---:|---:|---:|
| Standard | 597592 | 356 | 4080 | 1520 |
| m-card | 682592 | 5468 | 3848 | 600 |

Die App-Slots enden bei 0x97000 und 0xAD000, abzüglich 0x5044 Byte für Header und feste Bereiche. Die Reserven stammen aus LOOM v0.36. Der Ressourcenbereich ist separat. Das Host-Modell für drei gehaltene Stimmen mit dusty_pad meldet über 500 ms 39,8 % mittlere Last und 41,0 % Spitze. Das Modell bildet den Effekt der Compilerflags auf der Zielhardware nicht ab. Vor Freigabe am FM-1 insbesondere Sample-Stimmen unter Last, Bluetooth-Audio, USB und Kartenstreaming testen.

### Lokale Reproduktion

Der Ausgangspunkt ist ein rekursiver Checkout mit den Werkzeugversionen aus .github/workflows/release.yml. Aus dem Projektverzeichnis ausführen. build/site3 ist ein generiertes Verzeichnis und wird ersetzt.

```sh
./build.sh --card --release 0.3-next
./build.sh --release 0.3-next
./build.sh --web --release 0.3-next
python3 tools/make_pages.py app/build/loom-0.3-next.fwsc 0.3-next build/site3 app/build/loom-card-0.3-next.fwsc
python3 tools/shroom_offline.py build/site3 build/next03
python3 tests/host/shroom_bundle.py build/site3 build/next03 0.3-next
```
