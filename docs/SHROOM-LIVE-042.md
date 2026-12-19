---
title: "SHROOM 0.4.2 · Vom Groove zum Drop"
lang: de
---


**WEAVE** bestimmt, welche Schritte und Töne die Spur spielt. **Throws** greifen kurz ins Spiel oder in den Klang ein. **Makros** dosieren mehrere Klangänderungen. **DROP** bringt dich auf der nächsten Eins in eine vorbereitete Szene.

## WEAVE am Bass ausprobieren

Nimm T2 mit einem Basslauf aus drei verschiedenen Tönen und T4 P1 mit einer synkopierten Figur. Wähle **T2 → ARP → SELECT einen Klick**. K1 FROM auf T4, K2 PATTERN auf P1, K3 KEEP auf **pitch**. Mit K4 **always** hörst du sofort den Unterschied. Der Bass behält seine Töne und seinen Sound und spielt im Rhythmus von T4. T4 selbst bleibt unverändert. Es wird kein Audio überblendet.

| KEEP | Ergebnis auf T2 |
|---|---|
| bars | Takt 1 von T2, Takt 2 von T4, dann wieder T2. Auch zwei eintaktige Loops wechseln sich ab. |
| steps | Abwechselnd kommt ein Sechzehntel von T2 und eines von T4. Eine Pause der gewählten Quelle bleibt eine Pause. |
| rhythm | T2 behält sein Timing und holt die Tonfolge von T4. |
| pitch | T2 behält seine Tonfolge und übernimmt das Timing von T4. |

**Merke dir KEEP als „Was behalte ich?“** Hat der Bass Anschläge auf 1, 5, 9 und die andere Figur auf 1, 4, 7, 11, dann hörst du bei pitch die zweite Verteilung. Für rhythm hörst du die erste mit fremden Noten.

![Beispiel mit KEEP rhythm im Simulator](live042/wv_set.png)

Die dritte Zeile **plays** zeigt das Ergebnis. OCT−/+ blättert durch längere Patterns. Statt K1/K2 wählen schwarze Tasten 1–10 die Quelle T1–8, COND oder THROW und weiße 1–8 deren Pattern. Dieselbe schwarze Taste schaltet die Quelle wieder aus. **SEL → KEEP AS PATTERN** schreibt eine editierbare Variante ins erste freie Pattern. Das ist sinnvoll, wenn du den neuen Groove dauerhaft in der Zielszene haben willst.

Auch Drums können den Bass rhythmisieren. Bei Übernahme ihrer Tonhöhen werden etwa Kick, Snare und Hat zu C3, Es3 und F3. Umgekehrt wählen Melodien Kit-Sounds. Bei aktivem Weave gelten die separaten Drum-Lauflängen nicht. COND kann Akkordfolgen verweben. THROW akzeptiert nur THROW als Quelle. So kannst du beispielsweise zwei programmierte Throw-Folgen taktweise abwechseln.

## Die zweite WEAVE-Seite spielt die Schalter

1. Stelle auf T2 unter ARP **PLAYS → on WEAVE**. Bei always wäre der Bass ständig verändert.
2. Wähle mit **ALGORITHM → WEAVE → EDIT** die Steuerspur. Weiße Taste 2 halten aktiviert T2. K1 Latch macht daraus einen Ein/Aus-Schalter. Weiß 1–8 steuert T1–8, 9 COND, 10 THROW.
3. Für einen viertaktigen Aufbau unter **SEQ → WEAVE** mit K1 ein freies WEAVE-Pattern wählen und mit K2 auf 64 Sechzehntel stellen. Die Szene merkt sich die Patternwahl. Prüfe, ob die Zielszene ein anderes, leeres WEAVE-Pattern verwendet.
4. Bei laufender Wiedergabe in EDIT **REC halten und Weiß 2 im vierten Takt halten**. Start und Dauer werden aufgenommen. Alternativ in SEQ den Startstep halten, mit Schwarz 2 T2 wählen und mit K2 die Dauer einstellen. Das wiederholt sich alle vier Takte, solange das Pattern läuft.
5. Hör einen Durchlauf ab. Erst dann zu FX wechseln. So übernimmt die Steuerspur die linke Hand für dich.

## Alle 24 Throws

**FX → SELECT → Throws**. Ab dem tiefsten F alle schwarzen und weißen Tasten mitzählen. Die zweite Oktave wiederholt die Gesten für die Melodiegruppe. Die Gruppenzuordnung entscheidet, welche Spuren reagieren. Die Tabelle beschreibt Kit und Melodiesynth bei normalem Sechzehntelraster.

| Tasten | Throw | Drums F3–E4 | Melodie F4–E5 |
|---|---|---|---|
| 1 / 13 · F | Mute | Gruppe stumm, neue Treffer unterdrückt | Entsprechend für Melodien. FX-Fahnen können bleiben. |
| 2 / 14 · Fis | Warble | Kit-Hochpass, bei anderen Percussion-Stimmen Tonhöhenschwankung | Vibrato mit 6 Hz, ±20 Cent |
| 3 / 15 · G | Stutter | Ab aktuellem Step zwei Sechzehntel loopen | Gleiche Schleife für Melodien |
| 4 / 16 · Gis | Pan | Panorama pendelt mit 2 Hz | Ebenso, unabhängig vom Tempo |
| 5 / 17 · A | Repeat | Vier Sechzehntel loopen | Ebenso. Spielt den Abschnitt samt Pausen. |
| 6 / 18 · Ais | Octave | Kit eine Oktave hoch | Eine Oktave runter |
| 7 / 19 · H | Echo | Kurzer Loop, pro Runde etwa 70 % der vorherigen Anschlagstärke | Ebenso, Taste 19 öffnet ab Werk zusätzlich T3 Send I |
| 8 / 20 · C | Build | Snare erst in Achteln, dann in Sechzehnteln | Bis zu 16 verschiedene Pattern-Töne sortiert aufwärts in Sechzehnteln |
| 9 / 21 · Cis | Chop | Bei vielen Kit-Modellen Decay auf höchstens 60 ms begrenzt | Noten auf ein Viertel eines Steps verkürzt |
| 10 / 22 · D | Floor | Viertelkick und Sechzehntel-Hats | Tiefster Ton, höchster, zweittiefster und so weiter nach innen |
| 11 / 23 · Dis | Ring | Viele Kit-Modelle mit vierfachem Decay | Zwei Steps Länge plus Ausklang |
| 12 / 24 · E | Jumble | Pro Sechzehntel ca. 75 % Chance auf zufällige Kick, Snare oder Hat | Zufälliger Pattern-Ton mit gleicher Chance, sonst Pause |

**Build folgt der Taktposition.** Auf Zählzeit 3 eines 4/4-Takts bekommst du sofort die schnelle Hälfte. Nach 16 Sechzehnteln startet die Figur erneut. Die Snare ersetzt den normalen Drum-Ablauf, dabei kann die Kick verschwinden. Für durchgehenden Druck nimm Floor oder bereite eine eigene Drum-Variante vor. Ein isolierter Pad-Wirbel mit frei wählbarer Rate wäre eine andere Funktion.

**Kombinationen.** Mute unterdrückt Fills. Build hat Vorrang vor Floor und Floor vor Jumble. Diese Figuren können das hörbare WEAVE-Ergebnis verdrängen. Melodische Fills beziehen ihren Tonvorrat aus dem ursprünglichen Pattern. Daher funktionieren Bass-WEAVE und Drum-Build gut zusammen. Stutter oder Echo verkürzen Repeat auf die kurze Schleife. Bei abweichendem Raster werden die Looplängen angepasst. Für taktgenaue Rückkehr unter GLO → SEL → Settings → Playing → Loop Throws „back in time“ wählen. „where it left“ setzt an der verlassenen Stelle fort.

## Die vier Regler und drei oberen Tasten

![Throws mit vorgemerkter Szene 2](live042/drop.png)

| Bedienelement | Werkseinstellung |
|---|---|
| K1 Build | Drumfilter +45. Erst oberhalb der Hälfte wird T2 bis zu 85 % leiser. Der Snarewirbel liegt auf C4. |
| K2 Space | T3 Send I +68 und T4 Send I +44 |
| K3 Move | T3 Cutoff +50, Resonanz +26 und T4 Cutoff +32 |
| K4 Fill | T1 Snare Send II +74 nur während Taste 8. Vorab einstellbar. |
| 25 F5 BACK | Bricht den Wechsel ab, löst Live-Throws sofort und fährt Makros in einem Beat zurück. |
| 26 Fis5 CANCEL | Verwirft den Wechsel, lässt Reglerstände und weiterhin gehaltene Throws bestehen. Halten öffnet die Matrix und verwirft ebenfalls den Wechsel. |
| 27 G5 DROP | Nächster Taktanfang zur mit PRESETS gewählten anderen belegten Szene. Erfordert laufenden Transport ohne aktiven Song oder BACK. Setzt Live-Throws und Makros beim Wechsel zurück. |

Dly und Rev sind Send I und II. Welcher Effekt zu hören ist, hängt von der FX-Belegung ab. Prüfe auch, ob dein Bass wirklich auf T2 liegt.

**Achtung beim Seitenwechsel.** Verlassen von Throws löscht Live-Eingriffe und einen vorgemerkten DROP. Programmierte Throws bleiben davon unabhängig. REC kann native Throws auf der THROW-Spur aufzeichnen. Die Matrix reagiert auf die physisch gespielten Throw-Tasten. Eine aufgenommene Taste 19 spielt daher den Echo-Loop ohne den automatisch zugeschalteten Matrix-Send. Das gilt auch für das Gate von K4.

## Zwei Zuweisungen für denselben Tastendruck

Vor dem Auftritt Fis5 halten, PRESETS wählt eine der 16 Zeilen. K1 Quelle (0 aus, 1–4 Makros, 5–28 Throw-Nummer plus vier), K2 Ziel, K3 Stärke −100 bis +100, K4 Gate (0 immer, sonst direkte Tastennummer). Neun Zeilen sind vorbelegt. Änderungen gelten für die Sitzung. Die zweite Zeile hat eine fest eingebaute Schwelle bei 50 %.

| Zeile | K1 | K2 | K3 | K4 | Wirkung |
|---|---|---|---|---|---|
| 10 | 12 | T3 Dly | +25 | 0 | C4 startet den Wirbel und schickt T3 in FX I. |
| 11 | 1 | T4 Cut | −35 | 8 | Nur bei gehaltenem C4 schließt K1 zusätzlich den T4-Filter. |

Beiträge werden addiert und an den Parametergrenzen abgeschnitten. K3 Move öffnet T4 möglicherweise gleichzeitig. Erst einzeln testen, dann zusammen. Die acht Ziele stehen fest. Für länger geplante Synth- und FX-Verläufe gibt es außerdem die MOD-Spur mit acht Automationsbahnen.

## Vier Takte mit zwei Händen

- **Vor dem Start** die Zielszene mit vollem Bass und passendem Drum-Pattern vorbereiten. In Throws mit PRESETS wählen und K4 vorwählen.
- **Takt 1–2** K1 langsam bis zur Hälfte öffnen, rechts K2 dosieren. Der Bass bleibt zunächst stehen.
- **Takt 3** K1 über die Hälfte, K3 nach Gehör. Wenn du T2 ganz ausdünnst, ist der folgende WEAVE-Einsatz kaum hörbar.
- **Takt 4** Bass-WEAVE läuft selbständig. Links ab Schlag 3 C4 halten, rechts vor der nächsten Eins G5 antippen. C4 bis zum Wechsel halten. Bei einem zu frühen DROP mit Fis5 abbrechen. Für komplette Rückkehr F5.
- **Neue Eins** Zielszene übernimmt. Die Live-Regler gehen zurück. Prüfe bei unerwarteten Resten zuerst die programmierten THROW-, MOD- und WEAVE-Spuren sowie FX-Ausklänge.

## Was SHRUB anders löst und was ich übernehmen würde

Der [SHRUB Operation Guide 2.34](https://shrub.audio/guide/) beschreibt unter HOME, Modulation Matrix und Sequencer vier per HOME umschaltbare Makros mit Zielanzeige und MIDI CC 16–19. Die 16 Matrixplätze bieten positive und negative Tiefen, Kurven und eine zweite steuernde Quelle AUX. Der Editor erleichtert Zuweisungen. Makros lassen sich in acht Loop-Bahnen aufnehmen. Mit positiver oder negativer Tiefe kann ein Regler oberhalb der Mitte Bahnen ein- oder ausschalten. Damit lassen sich ganze musikalische Schichten tauschen.

SHROOM hat bereits die spontanen Spielfiguren und einen quantisierten Szenenwechsel. Ich würde die Klaviatur beibehalten und in dieser Reihenfolge erweitern:

1. **Zuweisungen lesbar und speicherbar machen.** Im Editor „C4 Drum Build → T3 Send I“ anzeigen, Ziele beim Drehen einblenden, mit dem Projekt speichern. Pro Taste Original, Original plus Zuweisungen oder nur Zuweisungen. Damit könnte C4 nur Sends öffnen und die Kick erhalten.
2. **Spur und Parameter frei wählen.** Zuletzt berührten Synth- oder FX-Parameter übernehmen, Minimum, Maximum und Rücklauf festlegen. Feedback sicher begrenzen. Über eine Maske die Kick vom Fill ausnehmen. Diese Einstellungen gehören in die Vorbereitung.
3. **WEAVE als schaltbares Ziel.** Beispiel K1 über 60 % aktiviert T2-WEAVE zum nächsten Beat, unter 50 % schaltet es wieder ab. Der Abstand verhindert Flattern. Die programmierte WEAVE-Spur bleibt unabhängig. BACK und DROP entfernen nur den Live-Anteil.
4. **Aufnahme eindeutig machen.** Wahlweise nur die Spielfigur oder auch die zugehörigen Makro- und Gate-Bewegungen reproduzieren. Testfall ist Taste 19 mit hörbarem Send nach Aufnahme und erneutem Laden.

Stand 0.4.2. Grundlage sind Handbuch, Sequencer, Drum- und Synth-Engine sowie app/performance.c. Im Host wurden alle 24 Tastenzuordnungen und das Loslassen sowie eine Kombination beider Gruppen geprüft. Die Klangbeschreibung folgt dem Code. Ein Hör- und Ergonomietest auf dem FM-1 steht aus.
