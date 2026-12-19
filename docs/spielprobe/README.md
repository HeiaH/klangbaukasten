# Bass & Beats · Versuch auf 0.4.28

[Öffnen](https://heiah.github.io/HeiaH-Shroom/spielprobe/) · [SEQ ausprobieren](https://heiah.github.io/HeiaH-Shroom/spielprobe/emu.html)

Die Audioaufnahmen und die Bilder mit `old-` stammen aus dem Standard-Host von SHROOM 0.4.28 (143e804). Die Bilder mit `try-` und der separate Webemulator verwenden zusätzlich [seq.patch](seq.patch). Der Patch ist ein Vorschlag. Die Gerätefirmware, ihre Installationsdateien und das Projektformat bleiben unverändert. Die Demo speichert getrennt vom üblichen Emulator.

## Was beim Spielen zählt

- Wählt man erst beim **Hören** einen Sound, sollte T2 sofort Bässe verschiedener Engines anbieten. 31 Werksklänge tragen bereits die Rolle Bass. Ein erster Browser könnte die zuletzt gewählte Kategorie öffnen und alle anderen Klänge erreichbar lassen. Vorhören mit der eigenen Basslinie, Übernahme mit SEL und Rückkehr mit HOME wären das Ziel. Noch offen sind die Rücknahme ungesicherter Klangänderungen, laufende Noten, Locks und Pegelsprünge. Die Hörprobe wechselt vorgerenderte Spuren.
- Beginnt man mit dem **Rhythmus**, sollte ein Takt in 4/4 wahlweise 16 Sechzehntel oder 12 Achteltriolen haben. Zwölf normale Steps bei SCALE 1 enden früher. Für den Sequenzer sind Zeitbasis, Taktwechsel, MIDI-Clock und Slide über die Taktgrenze separat zu prüfen.
- Beim **Spielen** der Testversion bleiben Steps und Feel im gleichen Eingabemodus. Der Doppeltipp darf nie versehentlich einen Step schreiben. Im Zweifel zuerst ohne Aufnahme probieren. Bei einem schnellen Folgeanschlag entscheidet der Versuch vor der Tastenverarbeitung über den Einzeltipp. Prüfpunkte sind das Spielgefühl direkt nach SEQ, Abbruch durch eine weitere Sektionstaste, eine gehaltene Note, der Step-Akkordeditor, Latch und der Wechsel zurück aus der Piano Roll.

## Vergleich wiederholen

In einer getrennten Kopie von 143e804 mit der vorhandenen Toolchain zuerst einen unveränderten Host bauen. Die Dateien in diesem Ordner als Prüfdaten verwenden.

1. Für jede Aufnahme in [bass.xy](bass.xy) den Namen in der Zeile `preset 2 acid_line` durch acid_line, round_sub, dx_bass, reese oder upright ersetzen. Mit `app/build/host/loom_host` und je einem eigenen Ausgabeordner rendern. Je zwei Takte ab Beginn der WAV bei 120 BPM verwenden, gleicher MIDI-Verlauf, mittlere Lautheit auf rund −23 LUFS angeglichen. Der Klang des Sample-Presets hängt von der Werksbank ab.
2. Den Patch mit `git apply` in dieser Kopie einspielen. Mit `sh build.sh --host` und `sh build.sh --web` die Variante bauen. [gestures.xy](gestures.xy), [displays.xy](displays.xy) und [scale.xy](scale.xy) mit dem geänderten Host ausführen. Für die Vergleichsanzeige die Dateien aus den Hostläufen verwenden.
3. Den HTML-Emulator mit dem Emulator-Teil von `tools/shroom_offline.py` einbetten, den Speicherschlüssel vom Präfix `shroom-next-emu-` auf `shroom-seq-study-emu-` umstellen und die Seite als Testversion kennzeichnen. Keinen Installer dafür erzeugen oder ersetzen.

Der Emulator basiert auf [SHROOM Next 143e804](https://github.com/HeiaH/HeiaH-Shroom/tree/143e804), LOOM-8 und fm1-base. Es gelten die [Lizenzangaben](../../LICENSING.md) des Projekts. Der Patch steht wie die geänderten Quelldateien unter MPL-2.0.
