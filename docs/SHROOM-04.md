# SHROOM Next 0.4 • FM-1 Standard

Testversion für den FM-1 ohne m-card. Projekte und Samples vor dem Update sichern. Den Installer in Desktop-Chrome öffnen und den Anweisungen folgen. Nach dem Neustart wächst ein grüner Pilz über dem Schriftzug SHROOM 0.4. USB und Projektformat bleiben LOOM-kompatibel. Der Start verwendet Spore, danach gilt das Geräte-Theme. GLO → SEL → Settings → Screen → Theme → ALGORITHM wählt Spore, Glut oder Lagune. Die drei Paletten ersetzen die bisherigen Farben auch für ältere Projekte.

## Live spielen

Zwei belegte Szenen vorbereiten. Im Szenenbetrieb PLAY starten, FX drücken und mit SELECT zu Throws drehen. PRESETS wählt nur belegte Szenen. Als Ziel eine andere Szene wählen. Der Songbetrieb hat seine eigene Szenenfolge.

| Regler | Standardwirkung |
|---|---|
| K1 Build | Drum-Filter und ab der Hälfte weniger Pegel auf T2 |
| K2 Space | Delay auf T3 und T4 |
| K3 Move | Cutoff auf T3 und T4, Resonanz auf T3 |
| K4 Fill | Snare-Hall im Kit auf T1, solange Taste 8 (Drum Build) gehalten wird |

Die ersten 24 Tasten spielen momentane Throws für Drums und Melodie. Die letzte weiße Taste G5 löst DROP zur nächsten Taktgrenze aus. Dann werden Makros und Throws im nächsten UI-Zyklus zurückgesetzt. Fis5 bricht den vorgemerkten Wechsel ab und lässt die Makros stehen. F5 fährt die Makros in einem Beat des Projekttempos zurück. Verlassen der Seite setzt die Performance zurück. Die Seite ersetzt die bisherige Latch-Bedienung. Automation kann die hörbaren Werte überlagern.

## Matrix

Fis5 halten (bricht auch einen ausstehenden DROP ab). PRESETS wählt eine von 16 Zeilen. K1 wählt die Quelle (0 aus, 1–4 Makros, 5–28 Throws). K2 wählt das Ziel. K3 regelt die Stärke von −100 bis +100. K4 bestimmt die erforderliche gehaltene Taste (0 immer, 1–24 Throw). Zeile 2 wirkt erst ab 50 %. Mehrere Zeilen addieren sich. Die Matrix bleibt bis zum Neustart im RAM.

## Prüfen

Mit eingerichteter Firmware-Toolchain und Emscripten im Projektverzeichnis ausführen.

```sh
export AC79_SDK="$PWD/base/.toolchain/ac79-sdk"
./build.sh --host --release 0.4-next
mkdir -p build/check04
app/build/host/loom_host tests/scenarios/shroom_drop.xy build/check04
./build.sh --release 0.4-next
./build.sh --web --release 0.4-next
python3 tools/make_pages.py app/build/loom-0.4-next.fwsc 0.4-next build/site04
python3 tools/shroom_offline.py build/site04 build/next04
```

Offen am echten Gerät sind das Update, die Dauer des Bootbilds, USB-MIDI und die Audiolast mit vielen Stimmen. Drumline und Digisophie werden für den Standard-Slot mit -Os kompiliert. Das Browser-Lab ist ein separates Demo-Set. Beim Flashen werden seine Szenen nicht übertragen.
