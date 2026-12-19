# SHROOM Performance Lab 0.4

Die eigenständige HTML-Datei enthält die WASM-Engine, das FM-1-Panel und ein Demo-Set bei 128 BPM. In Chrome öffnen und Start drücken. Falls lokale Dateien gesperrt sind, im entpackten Ordner `python3 -m http.server 8000 --bind 127.0.0.1` ausführen und http://localhost:8000/ aufrufen.

## Ein Übergang zum Ausprobieren

1. Im Groove als Ziel 03 Peak wählen. Der Groove läuft weiter.
2. Build langsam hochziehen. Der Drum-Filter reagiert sofort, der Bass wird erst später deutlich leiser. Space erhöht die Delay-Anteile, Move öffnet die Filter.
3. Fill auf etwa 70 % stellen. T für Drum Build kurz halten und wieder loslassen. Die zusätzliche Hallzufuhr zur Snare ist nur während dieses Throws aktiv.
4. DROP drücken und vor der Eins mit CANCEL abbrechen. Die Makros bleiben stehen. Mit BACK den Aufbau über einen Beat zurückfahren.
5. Erneut aufbauen und DROP stehen lassen. Die nächste Eins startet Peak. Makros und Throws werden beim erkannten Wechsel zurückgesetzt. Die Steuerung reagiert blockweise.

## Eigene Belegung

Die Matrix erlaubt bis zu 16 Verbindungen. Pro Zeile Quelle, Ziel und positive oder negative Stärke wählen. Optional einen gehaltenen Throw als Bedingung festlegen. Die späte Kurve konzentriert die Wirkung auf das obere Ende des Reglers. Mehrere Zeilen können dieselbe Quelle nutzen. Beispiel für mehr Spannung am Schluss des Aufbaus ist eine weitere Verbindung von Build zu T3 Delay mit später Kurve.

Die Matrix gilt für die Sitzung. Nur das Theme wird lokal gespeichert, sofern der Browser es zulässt. Das Lab arbeitet ausschließlich im Browser mit dem Demo-Set. Es schreibt keine Geräteprojekte und enthält kein Firmware-Update.

## Build und Tests

Im Repository mit aktivierter Emscripten-Toolchain, Node und Playwright mit Chromium ausführen.

```sh
./build.sh --host
./build.sh --web --release 0.4-lab
python3 tools/perform.py
node tests/host/perform.mjs
python3 tests/host/perform_chrome.py
```

Ergebnis ist build/perform/index.html. Hinweise zu LOOM, FM-1 und den Lizenzen stehen in LICENSING.md, LICENSE und COPYING.
