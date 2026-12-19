# Aus einer Phrase mehrere spielbare Varianten machen

[Arbeitsstand](SHROOM-WISSEN.md) · [Quellen und Seiten](SHROOM-QUELLEN.md)

**Lokaler FM-1-Versuch 0.4.32.** Die Funktionen dieser Seite sind in der öffentlich verfügbaren 0.4.31 noch nicht enthalten. Firmware und Tests befinden sich auf `shroom-next`. Das Installationspaket bleibt privat. Die Bedienung ist ein erster Test.

## Der musikalische Zusammenhang

Eine Basslinie enthält verschiedene Entscheidungen. Welcher Ton gehört zum Akkord? Greift er mit der Kick an, lässt er Raum oder antwortet er ihr? Wie lange klingt er? Dieselben Fragen stellen sich bei einer Melodie oder einem Arpeggio. Deshalb bleiben Tonhöhe, Anschlag, Dauer und Klang getrennt. Der hörbare Vergleich verwendet dieselben Ausgangstöne und dasselbe Tempo. Die Beispiele sind eigene Übungen.

| Ich möchte … | Einstieg | Ergebnis und Grenze |
|---|---|---|
| meinen Klang finden | HOME + W4, K1 bis K4 | Rollen und Vergleich aus 0.4.31. Ein Rollenwechsel ist keine neue Begleitspur. |
| eine zweite Fassung erzeugen | Steps, Tasten loslassen, SEL, mit SELECT zu RHYTHM unter DOUBLE PATTERN, ALGO wählen, SEL | Ein freies Pattern auf derselben Spur. Die Auswahl davor ändert nichts. HOME bricht ab. |
| den Bass an meinen Beat anpassen | T2, RHYTHM, Kick / Space / Answer | Liest das aktuelle T1-Kit einmal. Spätere Drum-Änderungen erfordern eine neue Variante. |
| die Melodie ausarbeiten | T5, RHYTHM, Figure | Ergänzt einige Zwischenräume mit Stufen der aktuellen Conductor-Skala. Die Zieltöne kommen vom Spieler. |
| einen Arpeggio-Rhythmus hören | ARP einschalten, mit SELECT zu Hold, K3 RHYTHM | Laufende Maske pro Spur. Off führt zur normalen Spielweise. |
| eine Kadenz oder Folge anhören | HOME + W2, K1 Forms, K2 Folge, K3 Farbe, K4 Dauer, PRESETS Tonart | W16 hört im Stopp einzeln vor. W9 hängt an, W10 ersetzt, W13 startet eine Folge, W14 die Kette und W15 beendet die Harmonie. |

**Vergleichen.** Bei laufendem Transport den Taktwechsel abwarten. Direkt danach in derselben Szene HOME + REC für die Vorlage, HOME + PLAY für die Variante. Undo wechselt die Auswahl. Beide Pattern bleiben gespeichert, auch nach dem Rücksprung ist der Platz belegt. SAVE sichert das Projekt. Es gibt acht Patterns pro Spur. Bei weiterem Probieren kann der Vorrat schnell erschöpft sein.

## Drei Basslinien zu einem Beat

4/4, 16 Steps, REC aus. Kick auf 1, 4, 7, 10, 15. Snare auf 5 und 13. Hi-Hat auf 3 und 11. Kurze A2 und E3 auf T2. Jeweils von derselben Vorlage starten.

| Variante | Bassanschläge im ersten Takt | Was man hört |
|---|---|---|
| Kick | 1, 4, 7, 10, 15 | Alle fünf Kick-Anschläge einschließlich der Sechzehntel. A und E wechseln fortlaufend, daher beginnt Takt zwei mit E. |
| Space | 1, 10 | Nur die erste Kick jedes halben Taktes. Die Lücke lässt dem Schlagzeug Platz. Die Noten werden dabei nicht automatisch länger. |
| Answer | 1, 3, 9, 12 | Die Eins bleibt gemeinsam, wenn dort eine Kick liegt. Sonst antwortet der Bass zwei Steps nach einer Kick, wenn weder im Zwischenschritt noch am Ziel eine Kick oder Snare steht. Hi-Hats bleiben frei. |

Das ist ein SHROOM-Entwurf aus dem Zusammenspiel von Bass, Kick, Backbeat und Unterteilung. Diese drei Algorithmen stammen nicht wörtlich aus einem Buch. T1 wird über Kit-Tasten 1 und 2 gelesen, nicht über Audioerkennung. Verschobene Drum-Anschläge, die tatsächliche Hüllkurve des Sounds und eine spätere Stummschaltung sind keine Eingaben. Die Basislängen beider Schleifen müssen ineinander aufgehen. Bei unpassenden Schleifen oder fehlender Kick wird nichts geschrieben. Für einen klaren Vergleich Smart Bass auf der Zielspur ausschalten.

## Figur statt Zufall

In C-Dur in T5 auf Step 1, 5, 9, 13 jeweils kurz C5, E5, E5, G5 schreiben. Figure ergibt auf den Achteln **C5 D5 E5 F5 E5 F5 G5 –**. D verbindet C mit E. Das erste F geht zum E zurück, das zweite führt weiter zum G. Der größere Sprung von G zurück zu C bleibt frei.

Die Anker müssen auf zwei aufeinanderfolgenden Vierteln liegen, einzeln, unverschoben und in der aktuellen Skala. Die drei Schritte dazwischen müssen frei sein. Die linke Note darf höchstens eine Achtel lang sein. Zwei Stufen Abstand ergeben eine Durchgangsnote, Wiederholung einen oberen Nachbarn. Das gilt auch über die Loop-Grenze. Der Zusatz klingt anderthalb Steps und hat rund drei Viertel der Anschlagstärke. Die Spielrichtung abwärts, Akkorde, lange Noten und belegte Zwischenräume werden im Test unterschieden. Es ist keine automatische Harmonisierung und keine Prüfung aller gleichzeitig klingenden Stimmen.

## Rhythmus für alle Instrumente

Die beiden Gruppen zeigen je acht Achtel. `x` ist ein Anschlag, `.` bedeutet kein neuer Anschlag. Eine Note darf weiterklingen. In der Vorschau stehen W1–W8 für Takt eins und W9–W16 für Takt zwei. Die hellsten Tasten markieren die letzten Anschläge vor einer Lücke, einschließlich der Grenze zurück zur Eins. Für die T1-bezogenen Verfahren fasst das Licht zwei Sechzehntel zusammen. Die tatsächlichen Steps können feiner sein.

| Wahl | Takt 1 | Takt 2 | Zweck |
|---|---|---|---|
| Son 23 | `..x.x...` | `x..x..x.` | zwei Anschläge, dann drei |
| Son 32 | `x..x..x.` | `..x.x...` | umgekehrte Richtung |
| Tres | `x..x..x.` | `x..x..x.` | 3+3+2 im binären Raster |
| Bossa | `x..x..x.` | `..x..x..` | veränderte zweite Hälfte |
| Stops | `..x.x..x` | `...x..x.` | ausgewählte Gruppenenden |
| Hook | `.xx.x..x` | `..xx..x.` | Auftakt und Wiedererkennung |
| Reply | `....xx..` | `.x....x.` | späte Antwort |
| Skip | `x.x...x.` | `x..xx.x.` | Lücken und Doppelanschlag |
| Back | `..x...x.` | `..x...x.` | zwei und vier |
| Offbeat | `.x.x.x.x` | `.x.x.x.x` | die Und-Zählzeiten |
| Beat | `x.x.x.x.` | `x.x.x.x.` | vier Viertel |
| Run | `x.xx..xx` | `..xx.xxx` | dichterer Abschluss |

**Pattern.** Nichtleere Quellsteps werden der Reihe nach gelesen. Ein Akkord bleibt zusammen. Bei mehr Anschlägen beginnt die Folge wieder von vorn, bei weniger kommt nur ihr Anfang zum Einsatz. Länge, Velocity und Nudge wandern mit. Ohne Vorlage auf einer tonalen Spur dient die aktuelle W5-Note als Ausgangston. Im Kit ändert sich der gewählte Klang. Bei gemeinsam belegten Steps bleibt die vorhandene gemeinsame Dynamik maßgeblich.

**ARP.** Die zwölf Figuren laufen mit 16 ARP-Impulsen. Bei 1/8 in 4/4 sind es zwei Takte, bei 1/16 einer. Eine Pause verbraucht keinen Akkordton. Die gewählte Rate ist entscheidend. 3+3+2 ist keine Triolenquantisierung. Off und die zwölf Masken belegen die oberen fünf Bits von `trk.rsv[1]`. Die unteren drei bleiben für das WEAVE-Pattern.

**Pull 23 und Pull 32.** Vorhandene Anschläge werden selektiv vorgezogen. Auf der Zweierseite kann die Eins ein Viertel nach vorn rücken, auf der Dreierseite die Eins oder Drei ein Achtel. Seltener besetzte Gruppenenden werden zusätzlich geprüft. Belegte Wege einschließlich dazwischenliegender Sechzehntel blockieren die Bewegung. Die zweite Richtung vertauscht die beiden Hälften. Am Loop-Anfang kann eine Note am Ende landen.

**Schutz und Grenzen.** Ein voller Takt wird auf zwei erweitert. Ansonsten braucht es gerade Taktzahlen bis 16, 4/4, ×1 und den vollen Loop. REC, fehlendes Pattern, gehaltene Steps, ein noch ausstehender Wechsel, Locks, eigene Kit-Längen, Bedingungen oder Step-Tricks können die Bearbeitung blockieren. Szenenreferenzen, WEAVE und reine Automations-Patterns werden bei der Suche nach einem freien Ziel berücksichtigt. Kein automatisches Löschen. Für Shuffle, echte 12/8-Figuren, Arrangement, Modulation oder beliebige Taktarten besteht kein allgemeiner Rhythmusgenerator.

## Acht zusätzliche Folgen

Die bisherigen 27 Harmony-IDs bleiben erhalten. Forms fügt 27–34 in dieser Reihenfolge an. K3 auf Orig. Gleiche Basstöne in Standard und Rag machen die Wirkung der Zwischendominanten hörbar.

| Auswahl | Beispiel mit Grundton C |
|---|---|
| Vamp | C – Am |
| Doo Wop | C – Am – F – G |
| Standard | Cmaj7 – Am7 – Dm7 – G7 |
| Rag | C – A7 – D7 – G7 |
| Lydian | C – D – F – C |
| Ballad | C – Em – F – G |
| Blues 8 | C7 C7 F7 F7 · C7 G7 C7 G7 |
| Minor 12 | Cm7 ×4 · Fm7 ×2 Cm7 ×2 · Gm7 Fm7 Cm7 Cm7 |

Die Längen 8 und 12 gelten bei K4 Bar. Die Folge Lydian bezeichnet die Farbe der großen II. Der F-Dur-Akkord verlässt reines C-Lydisch. Das Modell kennt weder alle Stilmerkmale noch freie Akkorddauern pro Eintrag. Eine einzelne Zwischendominante ändert nicht automatisch die Projekttonart.

## Quellcode und wiederholbare Tests

| Quellcommit | Inhalt | Wiederholbare Probe |
|---|---|---|
| `2cb081e` | `app/shroom_rhythm.c`, `app/seq/shroom_rhythm.h`, Einbindung in UI und Sequencer, eigener Undo-Typ | `tests/scenarios/shroom_rhythm.xy`, `tests/host/shroom_rhythm_probe.c`, Lane-Prüfung einschließlich Slice-Daten |
| `96a6b7e` | `app/seq/harmony.c`, Harmony-Auswahl und Grenzen | `shroom_forms.xy`, `shroom_rhythm_song.xy`, 10 Takte bei 120 BPM |
| `d5c127d` | T1-Kit als Quelle für drei Bassvarianten | `shroom_pair.xy`, 6 Takte |
| `2f5cf77` | Figure mit unveränderten Zielnoten, Tests für Rücksprung und Sperren | `shroom_figure.xy`, 4 Takte |

Die letzten drei Zeilen verwenden ebenfalls `tests/scenarios/`. Die privaten Hörbeispiele stammen vom Host und liegen in der lokalen Sicherung unter `docs/spielprobe/` als rhythm-0432.mp3, pair-0432.mp3 und figure-0432.mp3. Im privaten Wegweiser führen die Pfade `#2-6-0`, `#2-7-0`, `#2-8-0` und `#3-9-0` zu Band, Kick, Melodie und Forms. Im öffentlichen Wegweiser der 0.4.31 fehlen diese Kapitel.

| Build F7151942 | Freier Flash | Freies SRAM | SHA-256 der FWSC |
|---|---:|---:|---|
| Standard 10000432 | 8296 B | 34776 B | `58c3c0ad31ccf45a36ced4821b0bf264ab39d5fd5dd4107054ff69a46a88b0de` |
| m-card 16000432 | 10304 B | 34496 B | `f4b9f0592bacfc476b41e3ad2bc764a0ea249a5cc1063698d0e3f416c061018f` |

Bei der m-card-Probe muss die Slice-Spur auf ein Kartensample zeigen. Die Standard-Testbank allein führte zu falschen Fehlern. Mit einer simulierten Karte und pad.wav blieben neun Slice-Punkte einschließlich Position 41343 erhalten. Ein Test am physischen FM-1 ist davon unabhängig.

**Offene Arbeit.** Weniger Menüsuche, Vorschau ohne Patternverbrauch, nachvollziehbarer Rückweg, klare Kennzeichnung von Kopie und laufender Verknüpfung. Vor neuen Stilpaketen die drei Bassantworten bei laufendem und pausiertem Transport vergleichen. Die Hilfen müssen den Klang des geladenen Projekts bewahren, wenn sie später optional werden.

## Was tatsächlich geprüft ist

Die lokale Gesamtsuite für die Firmwarequelle `2f5cf77` meldete 272 bestandene Prüfungen einschließlich der fünf neuen Szenarien. Zwei optionale Vergleiche entfielen. Für die barrierefreie Slices-Seite fehlte die separate axe-core-Umgebung, für den DSP-Hash eine vorher gesicherte Referenz. Der erste Durchlauf während der Entwicklung hatte zwei neu eingeführte Schleifen über die Automationsspuren beanstandet. Nach Prüfung des reservierten Slice-Typs und einem Fall mit gemischten Kit- und Schnittdaten liefen alle 70 geprüften Stellen durch.

Das Paket wurde mit dem vorhandenen Werkzeug für Standard und m-card erstellt. Die eingebetteten Pakete wurden gegen die FWSC-Dateien verglichen. Chromium startete beide Installerseiten und den Webemulator. Die private Mindmap umfasst 45 Wege mit 218 Schritten und 95 Displaybildern. Beim Ergänzen von Forms hatte sich der erste Abzweig zur Mollkadenz verschoben. Die Reihenfolge ist wiederhergestellt und die Navigation bei 390 und 1360 Pixeln geprüft. Das belegt die Erreichbarkeit der Wege, nicht ihre Verständlichkeit für neue Spieler.
