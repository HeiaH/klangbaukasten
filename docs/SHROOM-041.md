# SHROOM Next 0.4.1 · Inventur und Sequencer

## Was auf dem FM-1 zu sehen ist

- Auf einer Drumspur **SEQ → Steps** öffnen. DRUM GRID zeigt alle im Pattern verwendeten Sounds und den ausgewählten Sound. Schwarz wählt den Sound, Weiß setzt den Step. In einem leeren Pattern startet das Raster mit einer Zeile. Auch ein Sound, der erst in Takt vier spielt, behält in Takt eins seine Zeile.
- **SEQ zweimal kurz** schaltet von der Step-Eingabe zu LIVE PADS. Der Titel wechselt zu PAD GRID. Einmal SEQ kehrt zur Step-Eingabe zurück. Beide zeigen das Raster. SELECT wechselt zur Detailansicht Feel mit den bisherigen Step-Kacheln. Bei gemerkter Feel-Seite mit SELECT zurück zu Steps.
- **Melodiespur → Steps → LIVE KEYS** öffnet die Piano-Roll. OCT verschiebt den Tonbereich. Der Akkordeditor und der Random-Player behalten ihre Spezialansichten. Bei normaler Step-Eingabe bleiben die Kacheln.
- Im Live-Modus folgt die Anzeige dem laufenden Takt. In PADS wählt OCT einen festen Takt. Beide OCT-Tasten zusammen lösen die Fixierung. Aufnahme folgt weiterhin automatisch. Ein erneuter Wechsel des Eingabemodus hebt die Fixierung ebenfalls auf.
- Die [Performance-Anleitung](SHROOM-04-LIVE.md) gilt weiterhin für Matrix, BACK, CANCEL und DROP. Das Raster ist in 0.4.1 neu hinzugekommen.

## Wo die Ansichten geblieben waren

Die auf GitHub gefundenen Commits sind über [integration/loom-8-v0.35](https://github.com/HeiaH/HeiaH-Shroom/commit/9328e39) erreichbar. Dieser Zweig und die 0.3-Integration 309506c haben d1e649e als gemeinsame Basis. Die SHROOM-Erweiterungen des Integrationszweigs waren in der Linie von shroom-next bis e951ddc nicht enthalten. Die Anzeige war schon vor dem 0.3-Merge anders. Die im Repository abgelegte shroom-0.0.12.fwsc (604f64b) belegt für sich keine konkrete UI-Version. Ein Abgleich mit einem laufenden Gerät steht aus.

| Frühere Arbeit | Stand 0.4.1 auf shroom-next |
|---|---|
| PAD-Eingabe 531b55b, KEYS a1816c6 | Eigene Umsetzung mit SEQ-Doppeltipp, Live-Overdub und Rückkehr per Einzeltipp. Kein automatisch aktiver PAD-Modus pro Spur. |
| Drum Grid 7214a91, 1fc0ecd, 9328e39 | Originalrenderer von Lucien Kreiser angepasst. Eigene Drum-Längen und Lauflichter, Taktreiter und große Schrift. Auch bei Step-Eingabe sichtbar. |
| Melodische Piano-Roll 401fb92 | Originalrenderer für LIVE KEYS einschließlich Akkorden, Tonbereich und über die Taktgrenze reichenden Noten übernommen. |
| Taktwahl fe03a0e | Fixierung und Rückkehr im Live-Modus übernommen. Taktwahl in PADS mit OCT, in KEYS steuert OCT die Tonlage. |
| Live-Harmonie und Conductor KEYS 56677a8, a7ec66d, 64ad1fb | Bestehender Conductor bleibt. Die zusätzlichen Live-Eingaben, das eigene Harmonie-Display und die Trennung von Eingabe- und Ausgabebeleuchtung fehlen. |
| PAD- und KEYS-Licht 43331cc, dd3e93f, 557a288, 086e38f | 0.4 zeigt gedrückte Tasten. Die frühere Kombination aus Grundlicht, Taktanzeige und sequenzierten Blitzen ist nicht vollständig portiert. |
| SEQ-Hilfe 2f664eb | Die kurzen Fußzeilen bleiben. Das frühere Hilfefenster beim Halten fehlt. |
| GLO und Setup | GLO → SEL → Settings enthält Bluetooth, USB Audio, MIDI, Screen und Playing. Die eigene Setup-Seite entfiel im LOOM-Stand. Advanced ist im Release ausgeblendet. |
| SHROOM 0.3 und 0.4 | Seiten je Spur, GLO-Mutes, Bootanimation, drei Farbpaletten und Performance-Matrix bleiben. Auf Throws ersetzen vier Makros die alte Latch-Bedienung. Matrix nur im RAM. |
| Weitere Roadmap | Note Repeat, zusätzliche Modulationsansichten und neue Engines sind durch die untersuchten Feature-Commits nicht als fertige SHROOM-Erweiterungen belegt. |

Der Vergleich umfasst die SHROOM-spezifischen Änderungen der veröffentlichten Feature-Zweige bis 9328e39 gegenüber der 0.4-Linie. Die generellen LOOM-Funktionen sind im [Handbuch](MANUAL.md) beschrieben. Es gab keinen vollständigen Gerätetest aller Engines, Projekte oder Presets. Die Änderungen an der Darstellung ändern das Projektformat nicht.

## Prüfnachweis

FM-1 Standard, 0.4.1-next, Build 5737DC3C. 594436 von 597948 Byte. Zusätzlich zu 0.4 wird dsp/efx.c mit -Os kompiliert. Echtzeitlast und USB-Update am Gerät bleiben offen. Kein m-card-Build für diese Version.

Die vier Szenarien shroom_drumgrid, shroom_drumgridpoly, shroom_pianoroll und shroom_gridfollow prüfen Eingabe, Taktwechsel und Aufnahme. Die ersten drei basieren auf den Szenarien aus 9328e39. tests/host/shroom_views.py kontrolliert die gerenderten Pixel. Die Prüfung läuft nach den Szenarien in tests/run_tests.sh.

Für diesen Stand wurden gezielt alle acht shroom_*-Szenarien sowie punch, barsteps, drumlen, kitkeys, kitlights, kitedit, kitpages, playfrom, recfollow und res ausgeführt. Dazu kommen die Web-Engine, die Browserseite, die Performance-Audiotests und die Standardvariante der Paket- und Chromium-Prüfungen. Der Emulator liest den Bildschirm als Text, das optionale Sprachmodul war beim Build nicht installiert.
