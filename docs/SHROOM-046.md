# SHROOM Next 0.4.6 · Erste Nacht

Die Datei **erste-nacht.html** enthält den Einsteigerkurs mit Klangbeispielen. Die beiden Installer enthalten jeweils die passende Firmware. Vor dem Flashen Projekte extern sichern. Standard ist für den normalen FM-1 vorgesehen. Nur mit passender Speichererweiterung die m-card-Variante verwenden.

## So spielen sich die neuen Funktionen

| Haltung | Ablauf | Grenze |
|---|---|---|
| Gerät rechts halten | SEQ zweimal kurz antippen, links Pads oder Töne spielen. Auf melodischen Tracks K4 einmal auf Latch stellen, dann den Akkord Ton für Ton bilden. | Für den ersten Wechsel zu K4 ist gegebenenfalls Umgreifen nötig. |
| Gerät links halten | Rechts K1–K4 für Throws nutzen. Ziel vorher mit KPRE wählen. Build aufdrehen und mit W16 auslösen. | Bei gleichzeitigem Wirbel auf W5 und DROP auf W16 ist die Spannweite groß. |
| Tisch | Akkorde vorhören und platzieren, Step halten und Ende antippen, FX und Throws kombinieren. | Länge, direkte Step-Edits und manche Aufnahmefunktionen brauchen weiter eine Kombination. |

Die Ergonomie ist anhand der Tastenwege beurteilt. Ein Praxistest am Gerät steht aus.

## Eingabe und Wiedergabe

- Der bestehende SEQ-Doppeltipp bleibt aktiv, bis SEQ wieder angetippt wird. LIVE PADS und LIVE KEYS lassen den Sequencer sichtbar. Ohne Aufnahme schreiben die Spieltasten dabei keine Steps.
- Neu in LIVE KEYS auf Steps ist K4 Latch. Rechts aktiviert die Vorschau, links beendet und leert sie. Erst alle Tasten loslassen. Bis zu vier Noten passen in das vorhandene Step-Format. Eine fünfte wird ignoriert. Dieselbe Note erneut antippen entfernt sie. Die Namen stehen über der Piano Roll. LEDs gelten für den sichtbaren Bereich.
- SEQ beendet die Vorschau und merkt den Akkord für mehrere freie Steps vor. Zum Korrigieren wieder in LIVE KEYS gehen und K4 rechts drehen. Der gemeinsame Puffer ist flüchtig. Normales Spielen kann ihn ersetzen. Erst gesetzte Steps gehören zum Projekt. Der bisherige Step-Akkordeditor bleibt verfügbar.
- ARP öffnet Players. K1 Mode wählt die Spielweise. Bei arp und strum mit ausgeschaltetem Hold lässt sich dieselbe Auswahl verwenden. Eine Änderung startet die Vorschau neu. Strum kann bei einem Einzelton auf ein gelerntes Griffbild zurückgreifen. Bei Hold, Random und Aufnahme bleibt die normale Belegung erhalten. Groove bleibt in der Step-Eingabe erreichbar.
- Drum Grid zeigt beim passenden Sechzehntelraster 1 e & a. Bei abweichender Skalierung oder Ausschnitt bleiben numerische Positionen verfügbar. Das Setzen eines Drum-Steps löst keine zusätzliche Vorschau aus.

## Orientierung

Auf GLO Mix wählt KALG den Kanal. KPRE wechselt durch Mix, Master EQ, Master filter und Master out. KSEL erreicht weiterhin alle Seiten. Auf FX-Seiten bleibt die Preset-Auswahl erhalten. Seitentitel und Rahmen zeigen Gruppe und Auswahl.

HOME Arrange trennt T1–T8 von P1 usw. Punkte markieren die Abspielposition auf den Längenbalken. Die große Zahl rechts ist die aktive Scene, darunter erscheinen Vorwahl und Restbeats. Die 240 × 240 Pixel reichen für diese Angaben und Mutes. Ausführliche Instrumentnamen stehen auf den Trackseiten.

Bei laufendem Transport gilt unter SEL → SWITCH SCENES AT entweder next bar oder T1 end. Letzteres kann bei langem T1 mehrere Takte dauern. Es gibt hier keine freie Quantisierung auf beliebige Beats oder N Takte. Das vorgemerkte Ziel erneut antippen wechselt sofort. Die aktive Scene erneut wählen verwirft die Vorwahl. Im Stillstand erfolgt der Wechsel direkt. Der Conductor steuert harmonische Beziehungen, seine Akkordschritte und Follow bestimmen keine zusätzliche Umschaltfrist für Arrange.

SEQ leuchtet auf der Eins eine halbe, danach je 0,3 Viertelnoten lang. In Pause pulsiert SEQ gleichmäßig weiter. Die Funktionstasten werden über eine Bitmaske geschaltet. Ein Lauflicht über HOME, SAVE, ARP und SEQ würde die Funktionszustände verdecken. Klaviaturpulse würden mit Eingabe und Mutes konkurrieren. Im Stillstand REC halten und K1 drehen zeigt CLICK mit off, rec only oder on. Eine dauerhafte CLICK-Anzeige fehlt.

SAVE speichert direkt. Bei Rückfragen zeigt der zentrale Dialog die Entscheidung mit SEL und HOME. Spezielle Kartendialoge bleiben separat. Die Amp-Envelope verteilt die Breite relativ auf Attack, Decay und Release mit Mindestbreiten. Die Kurve ist schematisch. Für Zeitwerte gelten die Zahlen.

## Build und Prüfung

| Variante | App in Byte | Flash frei im App-Bereich | SRAM frei | davon Reserve |
|---|---:|---:|---:|---:|
| Standard | 597612 | 336 | 3768 | 1520 |
| m-card | 690200 | 1956 | 3496 | 600 |

m-card nutzt das vorhandene Entwicklungslayout mit App-Ende 0xAE000. Der zweite Cachebereich für Sample-Anfänge hat fünf statt sechs Sektoren. Die Projektgrenzen und das Patternformat bleiben gleich. Verhalten bei hoher Kartenlast muss am Gerät geprüft werden.

Der Host benötigte im Workshop 1,3–1,5 % der simulierten Zeit für das Rendering. Das ist keine Messung der FM-1-CPU. Die Webtests erreichten bei 48 kHz 998 ms simulierte Zeit pro Sekunde. Die Hardwareprüfung von Flashvorgang, Audio unter Volllast und realen LEDs steht aus.

57 Host-Szenarien einschließlich Aufnahme, Overdub, Migration, Scenes und Akkordbearbeitung sowie die Ansichtsprüfung und beide Webtests bestanden. Die Szenarien shroom_latch, shroom_navigation, shroom_adsr und shroom_workshop ergänzen die Regressionstests. Zum Nachbauen nach dem Host-Build die drei Szenarien shroom_navigation, shroom_adsr und shroom_workshop jeweils mit app/build/host/loom_host tests/scenarios/NAME.xy build/check46/NAME in vorbereitete Ausgabeordner ausführen. Optional den eingeschalteten Webemulator als Screenshot des Elements #device bei 1280 × 720 unter build/check46/em.png ablegen. Dann mit FFmpeg im Suchpfad python3 tools/shroom_workshop.py build/check46 build/next046 ausführen.
