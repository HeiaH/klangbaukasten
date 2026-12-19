# SHROOM 0.5.0 · Gesamtreview und Entscheidungsvorlage

**Empfehlung für die nächste große Version** · Eine musikalische Idee in jeder Ansicht ausprobieren, sie gezielt im Song festhalten und auf der Bühne sicher wiederfinden. Den größten Gewinn bringen verständliche Wege zwischen den vorhandenen Funktionen. Die erste Geste muss auch ohne Lesen zu entdecken sein. Wer sie kennt, soll ohne Wartezeit direkt ans Ziel kommen.

[Symbole am FM-1-Modell ausprobieren](https://heiah.github.io/HeiaH-Shroom/heimweg.html#finden) · [20 Takte vom Intro bis zum Climax](SHROOM-050-SONG.md) · [Technischer Masterplan](SHROOM-050-MASTERPLAN.md) · [Bedienung heute](SHROOM-050-TASTEN.md) · [Gemessene HOME-Wege](SHROOM-050-HOME.csv) · [Audio](SHROOM-050-AUDIO.md) · [Bühne](SHROOM-050-LIVE.md)

Die Bewertung bezieht sich auf den [Firmwarestand 0.4.26](https://github.com/HeiaH/HeiaH-Shroom/tree/3875fa007548a1bd4a720a173c1a608bb152c9d4). **0.5.0 ist ein Plan.** Die Bedienprobe simuliert den FM-1 im Browser. Dort lassen sich Klang, Begleitung, zwölf Suchziele und zwei Handgriffe erproben. Weder das Projektformat noch die Firmware wurden dafür geändert. Alle hier vorgeschlagenen Tastenentscheidungen müssen sich am Gerät beweisen.

## Was beim Spielen gerade fehlt

Es gibt drei verschiedene Situationen. **Ich weiß, wo ich hinwill.** Dann drücke ich sofort die Kombination. **Ich weiß, was ich hören will.** Dann suche ich ein Bild, probiere aus und bleibe bei meinem Instrument. **Ich weiß nicht mehr, was ich geändert habe.** Dann brauche ich den Rückweg und eine verlässliche Anzeige, ob etwas nur klingt, schon geschrieben ist oder erst auf der nächsten Eins passieren wird.

Heute muss man häufig vorher wissen, welche Taste sich in welcher Ansicht verwandelt. Eine weiße Taste kann einen Ton spielen, einen Step löschen, einen Song-Slot einfügen oder einen DROP auslösen. Dazu kommen vier Arten, einen Akkord länger zu behalten. Eine bessere 0.5 muss diese Folgen **vor dem Drücken** unterscheiden.

## 1 · Finden, ohne das Kürzel zu wissen

[![FM-1-Karte mit den beiden Tastenreihen, der Klaviatur und dem leuchtenden Weg zum Akkord](heimweg-karte.png)](https://heiah.github.io/HeiaH-Shroom/heimweg.html#finden)

*Oben stehen die Ziele der Browserübung. Nur die untere Hälfte ist das Gerät. Auf dem FM-1 selbst übernimmt SELECT die Suche. Das Symbol am Display sitzt an der gleichen Stelle wie die Taste, hier ARP unten an dritter Stelle.*

**Einmal zeigen.** HOME drücken, bis der Balken aus der Mitte beide Ränder erreicht. Loslassen. Jetzt ist die Karte offen und beide Hände sind frei. Mit SELECT ein Bild weiterschalten. Bei einem Akkord wachsen drei Töne übereinander. Bei Harmony wandert die Gruppe weiter. Bei Band kommt unten eine eigene Basslinie hinzu. Nur die zugehörige Taste pulsiert. Antippen öffnet die Seite. Bild und kurzer englischer Name wandern in die Kopfzeile. Ein Haken bestätigt die Aktion.

**Am Rechner ausprobieren.** [Symbole entdecken](https://heiah.github.io/HeiaH-Shroom/heimweg.html#finden) und B wählen. HOME halten, bis der Balken voll ist, dann loslassen. Ohne ein Ziel oben auszuwählen mit dem Mausrad über SELECT, per Klick oder mit den Pfeiltasten durch die Bilder gehen. Dann die leuchtende Taste drücken. Für einen direkten Vergleich „Ohne Texthilfe“ wählen. Beim nächsten Mal reicht HOME plus Ziel. Die Wege bleiben gleich.

**Eine wichtige Trennung.** Solange der Finger HOME noch hält, bleibt HOME + SELECT das Tempo. Erst **nach dem Einrasten und Loslassen** sucht SELECT. Dabei werden weder Tempo noch Klang verändert. Die Suche spielt keine Beispiele über die PA. HOME schließt sie ohne Übernahme. PLAY/STOP bleibt nach dem Einrasten erreichbar. Beim direkten Griff bleiben HOME + PLAY und HOME + REC die heutigen Redo- und Undo-Befehle. Mit eingerasteter Karte werden diese beiden Befehle und SPORE nicht scharfgeschaltet.

### Zwölf Absichten auf einem festen Panel

| Ich möchte … | Woran ich es erkenne | Direkter Weg im Entwurf | Wirkung |
|---|---|---|---|
| den Sound wechseln | Lautsprecher mit Schallwellen | HOME + EDIT | Sound. Preset oder Engine erst ausdrücklich ändern. |
| die Stimmen einstellen | kleine Klaviertasten | HOME + ENV | Voice. ENV allein bleibt bei Hüllkurve und Filter. |
| Bewegung in den Klang bringen | laufende Welle | HOME + LFO | Modulation der gewählten Spur |
| den Groove verändern | pendelnde Schläge | HOME + SEQ | Feel. Das Raster behält PLAY oder WRITE. |
| einen Griff mit einer Taste spielen | drei Töne übereinander | HOME + ARP | Chord Learn. Der erste Ton ist der Bezugspunkt. |
| die Tonart bewegen | eine Note mit Doppelpfeil | HOME + SEL | Live Pitch im Conductor |
| festlegen, wer mitgeht | eine Linie teilt sich | HOME + GLO | Routing. Drums folgen der Tonart nie. |
| Akkorde aneinanderreihen | drei wandernde Tongruppen | HOME + W2 | Harmony |
| den Bass dazunehmen | Tongruppen und tiefe Linie | HOME + W3 | Band. Das direkte Instrument bleibt z. B. T3. |
| mein Instrument hier hören | Ohr mit Wellen | HOME + W16 | Ohr an oder aus. Die vier Regler bleiben beim Bild. |
| einen Drop vorbereiten | Treppe mit Fallkante | HOME + FX | Throws. Kein Wechsel bis zum ausdrücklichen DROP. |
| an der alten Stelle weitermachen | gebogener Pfeil und kleines Zielbild | HOME + W1 | Eine Stufe zurück, ohne den Klang zurückzudrehen. |

Die drei Akkordsymbole unterscheiden sich über **Anzahl, Richtung und Basslinie**. In der kleinen Ansicht bleibt die Silhouette auch bei angehaltener Bewegung erkennbar. Die Wörter Chord, Harmony und Band können beim Lernen mitgelesen werden. Die Auswahl ist überall gleich sortiert. Der Browser zeigt für die zusätzlichen acht Sektionsziele den Weg und die Zielansicht schematisch. Nur Filter, Harmony und Band simulieren Regler und Beispielklang.

### Welche Gesten bleiben, welche ändern sich?

| Entscheidung | Begründung und Bedingung |
|---|---|
| **Behalten** · T2–T8 auf tonalen Steps direkt spielbar, SEQ bis zum vollen Balken für PLAY/WRITE, SEQ doppelt für Piano Roll oder Drum Grid, Step zuerst + SEQ für einen Step-Akkord | Das Raster bleibt während des Wechsels stehen. Ein sichtbarer Füllbalken und der Wechsel zwischen Tastatur und Stift reichen. Bei Kit- oder MIDI-Wechsel nach tatsächlichem Spurtyp entscheiden. |
| **Behalten** · GLO halten für Mixer, HOME + FX für Throws, HOME + ARP für Chord Learn, SEL lokal für „Was geht hier?“ | Der Direktgriff bleibt trainierbar. In Listen und Hilfe muss HOME trotzdem vor der lokalen Auswahl erkannt werden. |
| **Erproben** · HOME als einzige Karte, über die linke Kante zurück, W2/W3 für verwandte Werkzeuge, rechte Kante zum Hören | Die Außenkanten findet man im Dunkeln. W2 und W3 sind ohne Hinweis schwer zu erraten. Deshalb Bild plus echte Tastenbeleuchtung testen. Bei Verwechslung zuerst das Bild ändern. |
| **Erproben** · Einrasten und SELECT, mit und ohne Hinweistext | Für kleine Hände darf keine Spannweite erforderlich sein. Dieselben Ziele müssen auch über den sofortigen Griff funktionieren. Keine Bestätigung über einen vermeintlichen Druck auf einen Drehregler. |
| **Zurückstellen** · Dritte SEQ-Halteebene, GLO als SPORE, SEL + weiße Taste als globales Menü | Kollidiert mit PLAY/WRITE, Mixer, Step-Liste und Haltezeiten. Der Nutzer müsste die Reihenfolge weiterer Gesten auswendig lernen. |
| **Vorläufig getrennt** · Latch, Step-Akkord, Chord Learn, Strum, Harmony | Ein Vorrat, eine geschriebene Note, eine transponierbare Spielregel, ein zeitlicher Ablauf und eine Akkordfolge haben verschiedene Folgen fürs Speichern. |

**Rückweg, Rücknahme und Abbruch sind drei verschiedene Handlungen.** Pfeil nach links bringt mich zurück zur Seite. Ein umgebogener Zeitpfeil nimmt eine unterstützte Bearbeitung zurück. Eine durchgestrichene Uhr stoppt einen noch offenen Wechsel. Für die Bühne erst nach separatem Test HOME + B11 CANCEL und HOME + W15 für den Makrorücklauf ergänzen. Diese beiden Griffe sind in der Symbolprobe noch nicht aktiv.

## 2 · Was ein Blick auf das Gerät verraten muss

| Zeitpunkt | Bild und Licht | Fallback ohne Farbe oder Bewegung |
|---|---|---|
| Bereitschaft | Aktive Sektion ruhig hell, auswählbare Ziele schwach. Auf der Klaviatur Skalenhinweis oder Kit-Bilder. | Spurzahl, Instrumentbild und Tastaturform bleiben stehen. |
| Suche | Die HOME-Karte öffnet sich von der Mitte zu beiden Rändern. Beim Durchdrehen genau eine zusätzliche Taste sanft von schwach nach hell und zurück. | Starker Rahmen auf der Karte, dieselbe Position auf dem Panel. |
| Berührung | Dieselbe Taste leuchtet in der kleinen Bildschirmklaviatur. Ein gedrehter Regler bewegt nur sein eigenes Bild. | Ein bis vier Punkte und Position entsprechen den Kappen. |
| Auswahl | Hohle Ringe um gemerkte Noten, volle Punkte im gesetzten Step, bewegter Abspielstrich für den Sequencer. | Anzahl und Lage der Punkte bleiben unterscheidbar. |
| Erfolg oder Sperre | Kurzer Haken am Ergebnis. Bei Sperre bleibt das alte Bild mit Schloss an der Ursache und einem möglichen Ausweg. | Ein unzulässiges Ziel wird nicht als Erfolg bestätigt. |
| Wechsel wartet | Zielnummer und Segmentuhr zählen zur Eins. Der Abbruch ist erreichbar. | Der Countdown hat Vorrang vor den gewöhnlichen Hinweisen. |

**Konkrete Korrekturen am Bestand.** [Latch](../app/shroom_knobs.c) hat derzeit ein Schloss. Dieses Zeichen braucht die Sperre. Latch bekommt den Haltering. [HOME](../app/shroom_home.c) wechselt bei großer Schrift von zwei Reihen mit je sechs Symbolen auf vier Reihen mit drei Texten. Beide Größen sollen dieselben zwölf Positionen haben. [Die LEDs](../app/ui.c) hellen derzeit auch gesperrte Bereiche auf. Für LEDs, Hilfetext und die tatsächliche Aktion dieselbe Verfügbarkeitsprüfung verwenden.

PLAY/STOP behält den rot-grünen gemeinsamen Puls mit Grundlicht. SEQ behält den vom Spieler bestätigten Taktverlauf im PLAY-Raster. Vier Regler bleiben hellblau, mint, gelb und orange. Ein zusätzlicher Suchpuls endet mit Auswahl oder Abbruch. Bei wartendem DROP gewinnt die Warnung, das Suchziel erhält nur einen ruhigen Rahmen. Mit Lights off bleibt der Bildschirm vollständig nutzbar. USB-Sprachausgabe meldet auf Wunsch einmal „Band, bass T2, keys T3“ statt jedes Blinken oder jeden Schlag vorzutragen.

**Das Lernziel prüfen.** Einmal vormachen, dann ohne Sprechen nachmachen lassen. Zeige nacheinander einen einzelnen Ton, drei Töne, eine Folge und die Folge mit Bass. Danach in anderer Reihenfolge. Eine Person ohne Lesekenntnisse soll die vier Wege finden, T3 spielen, auf die alte Seite zurückkehren und einen Fehler selbst abbrechen können. Messen, wie oft sie zurückweicht, einen Hinweis braucht, eine falsche Seite oder eine schreibende Aktion auslöst. Keine Aussage über die Bedienbarkeit für Kinder, solange diese Probe mit Menschen fehlt.

### Takte zeigen, die Eins hörbar machen

**Ein Takt bleibt ein Takt, egal welches Tempo ich wähle.** Auf dem Gerät sollen Aufbau, Übergang, Schleife und Rücklauf in Takten und Zählzeiten erscheinen. Eine Haltegeste folgt der Hand und wird durch den Füllbalken erklärt. Ein Wechsel folgt der Musik und wird durch die Taktposition erklärt. Die Tastenerkennung bleibt auch im Stopp und bei einem Tempowechsel gleich.

| Moment im [Hörbeispiel](https://heiah.github.io/HeiaH-Shroom/20-takte/) | Vorgeschlagene Anzeige am FM-1 | Was das Spiel sichtbar macht |
|---|---|---|
| Takt 8, Zählzeit 3, DROP vorgemerkt | `S2   BAR 8   · · ● ·   → S3` | Die dritte Position leuchtet. Das hohle Ziel wartet. |
| Takt 8, Zählzeit 4 | `S2   BAR 8   · · · ●   → S3` | Letzte Zählzeit. Der Abbruch bleibt erreichbar. |
| Takt 9, Zählzeit 1 | `S3   BAR 9   ● · · ·` | S3 wird ausgefüllt, der Pfeil verschwindet. Die Kick ist da. |
| Takt 9, erstes „und“ | Der erste Punkt bleibt aktiv, der T3-Ton leuchtet dazu. | Der Ton fällt zwischen zwei Zählzeiten. Die Taktanzeige springt nicht vor. |

Die Zahl ist die durchlaufende Songposition. In einer freien Scene ohne Song nur ab dem tatsächlichen Start zählen. Bei anderem Metrum dasselbe Raster wie im Sequencer verwenden. Im Stopp steht die Positionsanzeige. Der gemeinsame Grundpuls von PLAY/STOP darf weiterlaufen. Bei 92, 120 und 148 BPM prüfen, ob der Einsatz auf derselben musikalischen Position bleibt, auch bei einer Tempoänderung im letzten Takt. Den externen Taktgeber separat testen.

## 3 · Wie daraus ein Lied wird

**Die größte musikalische Lücke liegt zwischen einer guten Schleife und dem nächsten Teil.** Drums, Synths, Step-Eingabe, Latch, Arp, Strum, Harmony, Smart Bass, Scene-Links, Mix, 24 Throws, Matrix und WEAVE sind vorhanden. Einen zweiten Song-Editor, eine neue Akkord-Engine oder Euclid braucht dieser Schritt nicht. [Der Praxistest](SHROOM-050-SONG.md) baut mit dem Bestand Intro, Build, Drop, Interlude und Climax in 20 Takten.

| Arbeitsschritt | Befund | Entscheidung für 0.5 |
|---|---|---|
| Einen Groove variieren | [Neue Scene](../app/ui.c) übernimmt Pattern-Verweise. Das Ändern der Kick kann das Intro mitändern. Neue Scene setzt MOD aus, Paste hat andere Regeln. | Zwei verbundene Felder mit der Zahl der mitbenutzenden Scenes vor dem Bearbeiten. Ein bestehender Weg zur eigenen Variante, kein stilles Kopieren aller Spuren. |
| Einen freien Platz finden | [pat_first_empty](../app/pages.c) prüft leere Steps. Ein absichtlich stilles Pattern kann referenziert sein oder Automation haben. COPY TO EMPTY ersetzt Lanes. Bei knappen Lanes können Locks fehlen. | Vor einer Schnellkopie Verweise, Lanes und benötigten Platz prüfen. Im Zweifel abbrechen. S3 mit bewusst leerem P2 und Automation muss unverändert bleiben. |
| Eine Phrase passend machen | Bei Time = Bar hat eine ii–V–I drei Takte. Im vierten beginnt wieder ii. | Kettenlänge und Scene-Dauer nebeneinander zeigen. Bridge I anhängen für Dm7, G7, Cmaj7, Cmaj7. Ungerade Schleifen erlauben. |
| Einen Akkordplatz bearbeiten | [W1–W8](../app/shroom_harmony_ui.c) laden einen Platz in den Entwurf und starten ihn im Lauf. W10 ersetzt den Platz. Eine spielende Kopie bleibt separat. | Im SEL-Menü „Edit slot“ für das stille Öffnen im Lauf erproben. Stift für den Entwurf, Fach für gespeichert, Dreieck für laufend. W1–W8 als Live-Start erhalten. Vor W11 alle betroffenen Scene-Links anzeigen. |
| Song und Live zusammenspielen | Song steuert die Abfolge. DROP ist dort bei aktiver Songfolge gesperrt. Arrange-Mutes wirken anders als die Audio-Mutes im Mixer. WEAVE kann von mehreren Stellen eingeschaltet bleiben. | Ursache am Symbol anzeigen. In einem Song zuerst die vorhandene Übergangsprobe SEQ + PLAY sichtbar machen. Bei WEAVE die aktive Quelle und das tatsächlich abweichende Pattern zeigen. |
| Den Aufbau auflösen | Momentane Eingriffe, dauerhafte Synth-Werte und aufgenommene Reglerbewegungen treffen aufeinander. Bei einem Wechsel auf eine andere Seite gehen heute Aufbau und DROP verloren. | Zuerst eine sichtbare und sofort erreichbare Rücknahme. Dann die Bühne von der angezeigten Seite trennen. Die ersten hörbaren Samples des neuen Basses prüfen. |
| Nach Speichern wiedererkennen | Ein gelernter Griff wird als Spielregel verwendet. Die einzelne Auslösenote im Pattern enthält die übrigen Töne nicht. | Vor dem Speichern Sitzungszeichen zeigen. Für dauerhafte Akkorde explizite Mehrton-Steps oder die Harmony-Kette verwenden. Griffe mit mehr als vier Tönen niemals still kürzen. |

### Drei Wege für dieselbe Idee

**Ich spiele zuerst.** T3 im Raster PLAY, zwei Daumen frei. Das Ohr erlaubt denselben Klang auf einer anderen Seite. Zum Aufnehmen bewusst aus dem Ohr zurück. Sichtbar werden Spur, Pattern und Aufnahmemodus. Erst jetzt REC. Im Stopp bleiben Step Record, im Lauf Overdub und Replace klar unterscheidbar. Bei Replace kann schon das Durchlaufen eines Steps alte Noten entfernen.

**Ich zeichne zuerst.** In WRITE einen Step setzen oder halten. Vor der ersten Tonänderung am Akkordstapel erkennen, ob Step + SEQ einen vorhandenen Step sofort bearbeitet. Ein gehaltenes Werkzeug verlassen zu können darf den Step beim nachträglichen Loslassen nicht löschen. Latch erhält unabhängig davon seine gemerkten Töne.

**Ich arrangiere zuerst.** Auf Harmony ein Ziel und eine Folge wählen. Auf Band T4 die Akkorde und T2 den Bass geben. T3 bleibt in den Händen. Bei Szenenwechseln muss eindeutig sichtbar sein, welcher Slot erklingen wird. Erst anschließend die freie T3-Spur aufnehmen. Während einer laufenden Aufnahme keine verdeckte Neuzuweisung von Reglern, CCs oder Noten.

## 4 · Befunde, die vor einer Erweiterung gelöst werden müssen

**Im Host oder Sequencer nachgestellt.** Keiner dieser Befunde ersetzt einen Praxistest. Die neuen Proben laufen einzeln und sind noch keine Pflichtläufe der Release-CI.

| Risiko | Ergebnis auf 0.4.26 | Was vor Freigabe bestehen muss |
|---|---|---|
| Aufgenommene Note reicht über eine Scene | T3, C4 auf Step 16 für zwei Steps halten. Beim Wechsel P1 → P2 mit C4 im Ziel bleibt die Quelllänge 0, die Ziellänge wird von 3 auf 8 überschrieben. Bei D4 bleibt das Ziel intakt, die Quelle bei 0. P2 → „–“ ändert ein gleiches C4 im verborgenen P1. P1 → P1 ergibt korrekt 8. Längen in Viertelsteps. | Das Note-Off kennt Pattern und Step des Anschlags. Es beendet nur die zugehörige Note. Unterschiedliche Teilung, verkürztes Pattern, geloopte Note, Drums, Pedal, Count-in und Replace mitprüfen. Bis dahin Tasten vor dem Scene-Wechsel lösen und den Take beenden. Der frühere CC-Fix #24 betraf einen anderen Schreibpfad. |
| DROP bleibt nach STOP heimlich aktiv | Im Neustart S2 trotz erloschener Anzeige. Mit B11 CANCEL oder W15 BACK vor STOP bleibt S1. | Alte Vormerkung entfernen, neue nach STOP erhalten. Arrange, MIDI und Song getrennt prüfen. |
| Eine Taste wird im nächsten Projekt zum Akkord | Nach erlerntem Griff in Slot 2 über GLO Slot 1 laden. Tempo wechselt wie erwartet von 122 auf 111, T3 spielt drei Stimmen statt einer. Ein Neustart entfernt den Griff. | Beim Laden alle acht Griffzustände einschließlich deaktivierter, aber wieder einschaltbarer Griffe bereinigen. Ein Seitenwechsel innerhalb eines Projekts behält sie. |
| Zwei Töne mit derselben Kennung | Harmony und Vorschau auf T4 C4 benutzen `0x53c`. In beiden Richtungen passt das erste Note-Off auf beide Quellen. | Eigene Kennungen und Besitz bis zum Loslassen. Danach MIDI, Mono, Pedal und echte Audiostimmen prüfen. |
| Falscher Rückweg | Über Pitch zurück aus Filter oder LIVE KEYS führt heute zu Steps. Bei Liste, gehaltener Note und gehaltenem Step bleibt der getestete Sprung aus. | Zurück zur tatsächlichen Herkunft. Keine zusätzliche Spielnote, kein Löschen, kein geändertes Aufnahmeziel. |

**Aus dem Code abgeleitet, noch zu reproduzieren.** Diese Punkte sind Prüfhypothesen, keine Meldungen über verlorene Benutzerprojekte.

- **SAVE TO bei Schreibfehler.** [project_save](../app/project.c) setzt den Slot vor dem Erfolg der Speicherung. [Autosave](../app/ui.c) kann später erneut schreiben. Fehlenden Platz und Schreibabbruch bei A → B im Simulator erzwingen. Aktives Ziel und Inhalte beider Slots nach dem Fehler, nach der Ruhezeit und nach Neustart kontrollieren. Weder ein neuer Speichergriff noch ein Seitenwechsel darf das Ziel still übernehmen.
- **Pattern und Scene an derselben Eins.** [bar_end](../app/seq/seq.c) verarbeitet vorgemerkte Pattern nach der Scene. S1 mit Bass P2 vormerken, danach S2 mit Bass P3. Beide Reihenfolgen prüfen. Eine Änderung, die ausdrücklich für S1 gedacht ist, darf S2 nicht verändern. Auch T1-Ende, DROP und Song testen.
- **Rücknahme.** Das Arrangement-Undo deckt nicht automatisch jede verknüpfte Struktur ab. Beim Entfernen eines Harmony-Platzes werden Band-Links neu zugeordnet. Vor dem Bestätigen Auswirkungen zeigen und die Rücknahme für jeden Aktionstyp einzeln prüfen.

### Reproduzierbare Basis

Die [Tabelle](SHROOM-050-HOME.csv) enthält 45 Instrument- und Seitenkontexte mit neun bisherigen HOME-Zielen. Jede Zelle wurde im Stopp und Lauf mit beiden Loslassreihenfolgen gemessen und anschließend gegen das Ergebnis geprüft. **1 620 von 1 620** stimmen mit der Tabelle überein. Das bestätigt auch absichtliche Ablehnungen wie ARP auf Kit. Es bedeutet weder 1 620 verschiedene Seiten noch, dass die Belegung optimal ist. Die [191 Zielproben](SHROOM-050-MASTERPLAN.md#messung) prüfen separat die Probleme beim Wechsel. Beide Zahlen überschneiden sich.

```sh
# Standard-Host bauen. Einzelbefehle anschließend separat ausführen.
./build.sh --host
python3 tests/host/shroom_ux_probe.py --baseline
python3 tests/host/shroom_ux_probe.py --strict
python3 tests/host/shroom_heimweg.py
python3 tests/host/shroom_stop_probe.py
mkdir -p build/host/grip-probe
app/build/host/loom_host tests/host/shroom_grip_load.xy build/host/grip-probe
cc -std=c99 -O2 -Wall -Wextra -Werror -Wdouble-promotion -ffp-contract=off -DPLAT_HOST \
  -Iapp -Iapp/seq -Iapp/dsp -Ibase/include tests/host/shroom_record_probe.c \
  app/seq/seq.c app/seq/pattern.c -o build/host/shroom_record_probe
build/host/shroom_record_probe
```

Die Vergleichstabelle und der optionale Chromium-Test sind grün. `--strict`, STOP, Griffwechsel, Aufnahmelänge und [Vorschau](SHROOM-050-AUDIO.md#gleiche-note-aus-zwei-quellen) sind auf dem alten Stand absichtlich rote Sollprüfungen. Nach jeder Korrektur die betroffene Prüfung in die reguläre Suite übernehmen. Der allgemeine CI-Status allein kann diese Fälle derzeit nicht bestätigen.

## 5 · Technik, Speicher und verlässlicher Einstieg

**Wo sich die Arbeit lohnt.** Mit `tools/shroom_inventory.py` nennt die lokale Standard-ELF unter anderem `draw_main` mit 33 992 B, `ui_frame` mit 18 550 B und `input` mit 16 998 B. Das sind Symbolgrößen, teils mit eingebundenen Funktionen. Sie lassen sich nicht als freier Flash addieren. Die Arbeitsfläche `cv_px` belegt bereits 28 800 B, also einen 240 × 60 großen RGB565-Streifen. Ein zusätzlicher Vollbildpuffer passt nicht in den freien Speicher. Kleine Pixelzeichen, Linien und wenige Zustandsbilder lassen sich im vorhandenen Bereich zeichnen. Die Vektoren der Browserprobe sind Gestaltungsvorlagen.

| Prüffeld | Was vor 0.5 geklärt sein muss |
|---|---|
| Bediencode | Eine Zuordnungstabelle pro Ziel mit Taste, Icon, kurzer Bezeichnung, Bedingung, gesperrtem Grund, Rückweg und Hilfe. Anzeige, LED, Host und Wegweiser lesen dieselbe Information. Eingabe und Audio teilen nur die kurze Entscheidung und Bestätigung. Neue SHROOM-Logik klein und in eigenen Dateien halten. |
| Flash und Zeit | 20 472 B Standard bzw. 22 796 B m-card frei. Alle Teile einzeln gegen [die Grenzen](../tools/shroom_budget.json) bauen und vergleichen. Keine weiteren Funktionen streichen, keine Rückkehr zu riskanten Compiler- und Schriftänderungen. Bei schnellen Griffen Tick-Treffer, ausgefallene Töne, Audiolast, Displayrate und beide Schriftgrößen prüfen. |
| Projekt | [Format 39](../app/app.h) mit [MX01, HC01 und HB01](../app/project.c) erhalten. Navigation bleibt flüchtig. Projekte ohne Anhänge, mit Matrix, mit Harmony, mit Band und mit Tension/Resolve nach Laden, Speichern, Neustart und Migration vergleichen. Ein Formatwechsel braucht einen angepassten Leser. Auch Laden kann über `project_touch` schreiben. Mit Sicherungskopien arbeiten. |
| Speicherplatz | Projekt-Prozentanzeige und freier App-Flash beschreiben verschiedene Grenzen. Zusätzlich zu den Pattern-Daten müssen Einstellungen und gemeinsamer Speicherpool passen. Standard hat 20 Sektoren im Pool, m-card 10. Alle drei Projekte, Presets, volle Matrix, acht Harmonieplätze und 32 Links zusammen prüfen. |
| Sicherung | Vor dem Flashen extern sichern. [Offline-Installer](../tools/shroom_offline.py) schalten das automatische Backup ab. [m-card-Backup](../app/web/backup/card_extras.js) enthält die Sample-Dateien der Karte nicht. Karte separat sichern. D2 nur am Testgerät oder im Simulator. Ein Browser-Restore überschreibt alle Projektplätze und Presets sowie gegebenenfalls die Samples. |
| Auslieferung | [Build-Register](SHROOM-BUILDS.md) und nächste freie Nummer gemeinsam pflegen. Für die Vorschau ist 0.4.27 reserviert. Diese Nummer ist noch kein freigegebener Gerätebuild. [Feste URLs](../tools/make_pages.py) für neue Versionen ausdrücklich ergänzen. FWSC, eingebettetes Paket, Ressourcen, Build-ID, Commit und Prüfsumme abgleichen. Nach dem Neustart auf vollständige Ressourcenübertragung achten. |
| Hardware | Zuletzt ist Standard 0.4.23 im Register als getestet markiert. 0.4.24–26 sind dort offen. Die letzte Version auf Standard und m-card separat prüfen, Kaltstart mit und ohne USB, Crashlog, acht aktive Spuren, echte Karte, MIDI-Clock, Display und Tastenlicht. Nur tatsächlich ausgeführte Proben als bestanden eintragen. |

### Das erste Erlebnis beginnt vor dem Einschalten

1. **Einstieg.** Der [README-Stand zur Analyse](https://github.com/HeiaH/HeiaH-Shroom/blob/15305baa14bd5b0cc531508abeed2a410d3489a3/README.md) verlinkt auf den ursprünglichen LOOM-Installer. Auf `shroom-next` zuerst SHROOM mit eindeutiger Variante und fester Version zeigen. Herkunft und Lizenzen erhalten. Den unveränderten Hauptbranch separat behandeln.
2. **Handbuch.** Installation, Hardwarestatus, Skalenlicht, Scene-Raster, Positionsangabe der Regler und Rückweg bei fehlendem Latch abgleichen. „Erste Nacht“ durch die beiden Einstiege Songkurs und freies Erkunden im Wegweiser ersetzen. Das Handbuch beschreibt die jeweils ausgelieferte Firmware.
3. **Mindmap.** [Kurssource](../tools/wegweiser.html) unterscheidet B4 gerade über Textvergleich. Die Note B4 und die vierte schwarze Taste für Out T4 brauchen getrennte Datentypen. Die tiefe Note B2 ist ebenfalls ein Ton. Den internationalen Notennamen beibehalten, die physische Taste als kleine schwarze Kappe darstellen. Pro Bild einen Handgriff zeigen. Halten, zweite Taste, Lösen und Regler drehen nacheinander darstellen.
4. **Identität.** Pilz, bestehende Themen und Reglerfarben wiederverwenden. Der erste Sprung aus dem Startbild soll die gleichen Formen auf dem Gerät, in der Karte und im Kurs zeigen. Die [vorhandenen Bilder](../app/shroom_drums.c) für Kick, Snare, Clap, Tom und Hi-Hat in allen Übungen am gleichen Platz wiederverwenden. Die Anzeige am Gerät entscheidet über die Erkennbarkeit. Weitere Animationen erst einführen, wenn die Bedeutung der vorhandenen klar ist.

## 6 · In welcher Reihenfolge bauen?

| Reihenfolge | Ergebnis | Was den nächsten Schritt freigibt |
|---|---|---|
| A · Bestand absichern | Einzelne Korrekturen für REC über Scene, STOP und Projektgriff. SAVE-Fehler gezielt testen. Kennungen von Vorschau und Harmony trennen. | Je Korrektur vorher reproduzierbarer Fehler, danach reguläre Regression. Keine Veränderung an unbeteiligten Patterns, alten Projekten oder MIDI-Empfängern. |
| B · Orientierung | Dieselben Symbole und Positionen bei normaler und großer Schrift. Sperre, Latch, Folgen und Eingabemodus auseinanderhalten. | Schritte ohne Text auf beiden Größen erkennbar. Keine abweichende LED bei gesperrten Zielen. |
| C · Kleine Hände | Direkte HOME-Griffe, Einrastvergleich, SELECT-Suche und verlässliche Rückkehr aus Liste, Filter und LIVE KEYS. | Die vorhandenen 405 Kombinationen gegen die bewusst geänderten Sollwerte prüfen. Beide Loslassreihenfolgen, gleichzeitiger Scan, Abbruch, Überlauf des Rückwegs und laufender Song. |
| D · Instrument behalten | Erst T3 lokal vorhören und zurück, danach Kits und Player einzeln absichern. REC und tatsächliches Schreiben bleiben bis zur jeweiligen Freigabe sichtbar geschützt. | Keine Aufnahme, keine externe Note, kein fremdes Note-Off. Alle unterstützten Ziele im Stopp und Lauf prüfen. |
| E · Vom Loop zur Bühne | Geteilte Patterns, Slot-Bearbeitung, Phrasenlänge, Countdown, Rücknahme und erst danach seitenunabhängige Makros. | 20-Takte-Stück zweimal spielen. Einmal frei verzweigen, einmal als Song. STOP, Abbruch und Neustart kontrollieren. |
| F · Veröffentlichung | Geführte und freie Anleitung, aktuelle URLs, beide Pakete, Emulator und Hardwareprotokolle. | Unbeteiligte Person findet den richtigen Einstieg, spielt, speichert und hört das gleiche Stück nach erneutem Laden. |

**Was ich für die erste 0.5 priorisieren würde.** A bis D plus sichere Hinweise auf gemeinsame Patterns und eine aktuelle Anleitung. Der sichere Wechsel vom Klang über die Folge und den Bass zurück ist die musikalische Mindestprobe. Der bleibende Bühnenaufbau aus E ist sinnvoll, sobald die globale Rücknahme und der erste Schlag bewiesen sind. Bis dahin das bisherige Verhalten deutlich kennzeichnen. Keinen weiteren Stil, neuen Klangerzeuger oder zusätzlichen Shift-Modus dazwischenziehen.

**Drei offene Entscheidungen für den Praxistest.** Lässt sich HOME bewusst einrasten, ohne dass es beim schnellen Griff aus Versehen passiert? Sind „Akkord greifen“, „Akkorde verbinden“ und „Band“ ohne Erklärung unterscheidbar? Ist bei laufender Musik klar, wann die Tasten das Instrument spielen und wann sie das sichtbare Werkzeug bedienen? Für jede Frage denselben Ablauf wiederholen und nur eine Sache am Gerät ändern. Erst danach die Belegung festschreiben.
