# 0.4.7b · Standard · Testbuild 1EB4B116

Die am Gerät funktionierende Referenz ist 0.4.4 (1bab71a). Die Rücksprungadresse im Bericht zu 0.4.6 lokalisiert eine Stelle in der Textausgabe, beweist aber keine Ursache. Ab 0.4.5 änderten sich auch die Compileroptionen. Der erste 0.4.7-Versuch enthielt diese Optionen noch.

Für diesen Vergleich sind build.sh, tools/size_fns.py, app/gfx_loom.c und app/performance.c wieder identisch mit 1bab71a. Die Bedienänderungen bleiben erhalten. Um den Flashbereich einzuhalten, nutzt Schriftgröße M die bestehende Skalierung aus L bzw. ohne Ressourcen B. Damit können sich Zeichenbreiten ändern. Die Ressourcendatei ist bytegleich mit 0.4.4. Die MIDI-Kennung FM-1_10000407 ist dieselbe wie bei 0.4.7. Zur Unterscheidung dienen das Startbild und die Build-ID.

595112 Byte App, 2836 Byte frei. 3576 Byte SRAM frei inklusive 1520 Byte Reserve. 58 Host-Szenarien, Ansichtsprüfung, Schriftprüfung und Webtests bestanden. Nach einem Host-Release-Build den wiederholbaren Starttest mit sh tests/host/shroom_boot_check.sh ausführen. Er simuliert den Start nach Ressourcenverlust und nach Wiederherstellung sowie Eingabe, Wiedergabe und Seitenwechsel.

## Vor einer Freigabe am FM-1

Projektbackup sichern und Rückweg zu 0.4.4 bereithalten. Ressourcenübertragung bis resources done prüfen. Mehrere Kaltstarts mit und ohne USB durchführen. Nach jedem Start mindestens eine Minute warten. Bestehendes Projekt laden, Steps, Live Keys, Latch, Aufnahme, Szenen und Throws bei laufender Wiedergabe testen. Nach Speichern und Neustart Projekt prüfen. Bei einem Fehler den Bericht samt Build-ID sichern. Den Test auf folgenden Builds wiederholen. Die Hardwareprüfung steht aus.
