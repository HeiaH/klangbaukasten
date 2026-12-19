# SHROOM Next 0.4.5 · Speicher und Stabilität

Standard-FM-1 ohne m-card. Vor dem Flashen Projekte sichern. Die Bedienung aus 0.4.4 bleibt erhalten. Zum Ausprobieren der Performance-Matrix siehe die Abschnitte zu 0.4.4 und 0.4.3.

## Was sich ändert

Die Matrix fasst die Beiträge der 16 Zeilen pro aktivem Ziel zusammen. Sie rundet erst nach der Addition und setzt zuvor aktive Ziele beim Loslassen, Umlegen einer Route oder Verlassen der Seite zurück. Die temporären Felder im Matrix-Update benötigen jetzt 114 statt 456 Byte. Das ist die Summe der lokalen Arbeitsfelder, keine Messung des gesamten Stackverbrauchs.

Der Schriftgenerator ermittelt die nötigen Bitbreiten aus den tatsächlichen Zeichenmaßen. Die fünf Maße jedes Barlow-Zeichens belegen auf dem Gerät zusammen drei statt fünf Byte. Die Pixel der Zeichen und die Schriftgrößen bleiben erhalten. Die Firmware-Toolchain fasst außerdem wiederkehrende Befehlsfolgen in weiteren Durchläufen zusammen.

| Standard-Build | 0.4.4 | 0.4.5 |
|---|---:|---:|
| Firmware-Image | 597.836 B | 596.832 B |
| Freier Platz im App-Bereich | 112 B | 1.116 B |
| Freies SRAM inklusive Reserve | 3.568 B | 3.760 B |
| Vorgesehene SRAM-Reserve | 1.520 B | 1.520 B |

Der App-Bereich bleibt bei 0x97000 als Endadresse. Das Paket enthält weiterhin den Loader und die Ressourcen. Sein Umfang bleibt durch das feste Layout gleich. Die Einstellungen, Projektgrenzen und Sample-Bereiche wurden nicht verschoben.

## Kurzer Test am Gerät

1. Ein gespeichertes Projekt mit Matrix laden und einen laufenden Beat starten.
2. Unter FX → Throws eine zugewiesene Only-Taste halten und loslassen. Die Zielparameter sollten zurückkehren und der Beat weiterlaufen.
3. Mit mehreren Makros dasselbe Ziel bewegen und BACK drücken. Danach die Zielszene wählen und DROP testen.
4. Kleine und große Schrift im Menü vergleichen und die Drum-Piano-Roll öffnen. Die SEQ-Taste sollte auch nach dem Stoppen im Tempo blinken.

Die Tests am echten FM-1 stehen aus.
