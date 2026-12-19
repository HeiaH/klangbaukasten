# Harmony · Sichtprüfung 0.4.39

Beide Aufnahmen stammen aus dem Webemulator für Standard, [Quellstand f593025](https://github.com/HeiaH/HeiaH-Shroom/commit/f593025c00d770ffaf4d83cd07d15979d656ec54). Sie zeigen zwei aufeinanderfolgende Zustände eines Tests.

| K4 drehen, W2 halten | W2 loslassen, HOME + W2 ausführen |
| --- | --- |
| ![Die zweite weiße Taste ist orange](harmony-w2.png) | ![Builder mit Dm7, G7 und Cmaj7 über acht leeren Plätzen](builder.png) |

Das Startbild zeigt die gedrückte Taste. Im Test mit C-Dur klingt Dm. Der Builder zeigt anschließend die bereits ausgewählte Jazz-Kadenz Dm7, G7, Cmaj7. Alle acht Plätze sind leer. Das Vorhören hat keinen Akkord eingetragen. Die Tonausgabe wird separat in [shroom_start.xy](../../../tests/host/shroom_start.xy) geprüft.

## Offene Bedienfrage

Die acht Plätze speichern bisher jeweils einen ganzen Baustein. Eine einzelne Stufe und ein Baustein mit mehreren Akkorden brauchen eine klare visuelle Unterscheidung. Als Probe für PLAY kämen links W1–W8 für Stufen und rechts W9–W16 für Plätze infrage. Stufe halten und den nächsten freien Platz tippen könnte direkt eintragen. Prüfen, ob ein belegter Platz zunächst nur die Ersetzung anzeigt. Die jetzigen Aktionen von W9–W16 sollen im Editor erreichbar bleiben. Diese Probe ist noch nicht implementiert.
