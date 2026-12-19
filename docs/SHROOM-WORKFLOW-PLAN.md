# SHROOM · Bedienkonzept für den FM-1

**Erster Entwurf.** Maßgeblich für die weitere Planung sind der [Masterplan](SHROOM-050-MASTERPLAN.md), die [gemessenen Grenzen](SHROOM-050-MASTERPLAN.md#messung) und die [Bedienprobe](https://heiah.github.io/HeiaH-Shroom/heimweg.html). Insbesondere schreibt Step + SEQ bereits beim Tippen. Siehe auch das [Tasteninventar](SHROOM-050-TASTEN.md).

Entwurf zur Erprobung auf Basis von 0.4.26. Alle neuen Gesten in diesem Dokument sind Vorschläge. Die aktuelle Belegung steht im [Handbuch](SHROOM-HANDBUCH.md).

## Die erste Probe

T3 auswählen, einen Akkord hören und die Hüllkurve einstellen. Mitten im Spiel zu Harmony springen, die Begleitung ändern, den Klang von T3 dagegen spielen und zurück zur Hüllkurve springen. Beim Zurückkehren steht der Cursor wieder auf demselben Parameter. Die geänderte Begleitung bleibt. Ein vorgemerkter Drop kommt auf der angekündigten Eins. Derselbe Weg funktioniert im Stopp ohne Transportstart.

Das ist die erste durchgehende Probe. Die weiteren Proben verwenden dieselben Handgriffe.

## Sechs Einstiege in einen Song

| Ich beginne mit … | Erste hörbare Aktion | Von dort aus | Rückkehr |
|---|---|---|---|
| Rhythmus | T1, Kick-Symbol antippen | Snare ergänzen, Raster öffnen, Feel ändern | Gleicher Kit-Sound und gleicher Takt |
| Klang | T3, Taste spielen und K1 drehen | Hüllkurve, Filter, Hall im direkten Vergleich | Gleiche Spur, Oktave und Klangseite |
| Bass oder Melodie | T2, mit beiden Daumen frei spielen | Aufnahme oder WRITE bewusst wählen, Pattern abhören | Gleicher Bereich der Klaviatur |
| Akkorden | T3, Dreiklang sammeln | Als Step setzen, zum Arp schicken oder eine Kadenz dagegen hören | Gesammelte Töne bleiben als Entwurf sichtbar |
| Harmonie | Harmony, ii–V–I vorhören | Band, Bass zuweisen, T3 dazuspielen, Scene verknüpfen | Markierter Platz und bearbeitete Folge |
| Arrangement oder Bühne | Scene starten | Mutes, Throws, Ziel prüfen, Drop vormerken | Laufende Scene und nächste Eins bleiben sichtbar |

Jeder Einstieg braucht eine sofort hörbare erste Aktion, einen direkten Weg zum Bearbeiten und einen Weg zurück. Der Songkurs und das freie Nachschlagen verwenden dieselben Bildschirmbilder und Tastensymbole.

## Ein Weg mit drei Abzweigungen

```mermaid
flowchart TD
    A["T3 · Klang hören"] --> B["HOME + EDIT · Klang einstellen"]
    B --> C["HOME + W2 · Harmony"]
    C --> D["HOME + W16 · Ohr an"]
    D --> E["T3 spielen, dabei K1–K4 für Harmony drehen"]
    E --> F["HOME + W16 · Ohr aus"]
    F --> G["HOME + W1 · zurück zum T3-Klang"]
    C --> H["HOME + W3 · Band"]
    H --> I["T2 als Bass auswählen, Fokus bleibt T3"]
    I --> J1["HOME + W1 · Harmony"]
    J1 --> D
    C --> J["HOME + FX · Throws"]
    J --> K["Ziel wählen, Drop vormerken"]
    K --> L["Zurück zum Klang, Countdown bleibt sichtbar"]
```

Der direkte Rückweg aus Band führt zuerst zu Harmony. Das Ohr ist ein Schalter und erzeugt keinen weiteren Eintrag im Rückweg. Der Pfeil zum Klang gilt direkt von Harmony aus. Der Weg über Band erfordert daher zweimal Zurück zum Klang. **HOME + EDIT** bleibt als direkter Weg zur Klangseite verfügbar.

### Alternative für kleine Hände

Der Abstand zwischen HOME und einzelnen Spieltasten kann für eine Hand zu groß sein. Im Prototyp vergleichen wir zwei Varianten mit derselben Aufgabe. A ist der direkte Griff mit zwei Händen. Bei B rastet die Karte nach längerem Halten und Loslassen von HOME ein. Erst danach tippt man das leuchtende Ziel an. HOME schließt die Karte ohne Aktion. Ein sichtbarer Füllbalken zeigt vor dem Loslassen, ob die Karte einrasten wird. Diese Variante darf nicht nach einem schon benutzten HOME-Shortcut oder einer Reglerbewegung auslösen.

## Was heute den Weg unterbricht

- `app/shroom_home.c` prüft in `home_ready()` unter anderem Liste, Dialog, gehaltene Tasten, Akkordmodus, Aufnahme und Learn. `app/ui.c` kann die Kombination trotzdem verbrauchen. Das erklärt Tastendrücke ohne Reaktion.
- `ui.last_inst` merkt sich bereits die letzte Instrumentenspur. `track_select()` beendet dagegen Spieltasten und mehrere Editierzustände. Beim Sprung zu einem Werkzeug müssen wir nicht in jedem Fall die Instrumentenspur wechseln.
- `home_jump()` führt von Pitch und Routing beim zweiten Aufruf zu Steps. Bei manchen Sprüngen wird Latch beendet. Ein Rückweg in die exakte Ausgangsansicht fehlt.
- `live_tick()` in `app/performance.c` setzt beim Verlassen von Throws Makros zurück, löst die Tasten und löscht Resolve. Ein vorgemerkter Drop kann entfallen. `hm_tick()` in `app/seq/harmony.c` verwaltet dagegen die klingende Folge unabhängig von der Seite.
- In Arrange, Song, Matrix, Harmony und WRITE haben weiße Tasten bereits Befehle. Eine pauschal aktivierte Klaviatur würde dort Daten ändern oder ungewollte Scenes auslösen.

## Drei getrennte Zustände

1. **Instrument** hält die zuletzt bewusst gewählte Spur T1–T8. Je Spur merken wir uns zunächst letzte Klangseite, Oktave, Step-Seite, Cursor, Kit-Sound und PLAY/WRITE. Beim Wechsel zu globalen Werkzeugen bleibt die Spur erhalten. Band Out und Bass sind eigene Ausgänge. Das Einstellen von Bass T2 darf den Fokus T3 nicht stehlen.
2. **Werkzeug** merkt sich die angezeigte Seite und den Rückweg. Ein kleiner Stapel mit maximal vier Einträgen speichert nur Positionen und IDs. Beim Zurückspringen werden die aktuellen Werte gelesen. Keine Kopien von Klang, Song oder Pattern. Bei gelöschtem Ziel zum nächsten gültigen Platz, beim Projektwechsel alle Rückwege leeren.
3. **Live-Zustand** gehört dem Transport. Vorgemerkte Scenes und Resolve, Makrowerte und deren Rücklauf bleiben über einen kurzen Werkzeugwechsel erhalten. Gehaltene Throws enden beim tatsächlichen Loslassen. STOP beendet live erzeugte Noten und verwirft vorgemerkte Aktionen. Das bestehende BACK fährt Makros zurück. Vor einer dauerhaften Änderung dieser Regel muss der Rückweg zu BACK auf jeder Seite erreichbar und getestet sein.

## Vorschlag für die Hände

| Geste | Aktion | Sichtbare Rückmeldung |
|---|---|---|
| HOME kurz | Wie bisher Arrange/Song | Aktive Scene und Ziel |
| HOME halten | Nach 180 ms dieselbe Karte aus jeder Ansicht, mit den echten zwölf Tastenpositionen | Erreichbare Ziele hell, aktuelles Ziel eingerahmt, nicht verfügbare mit Sperrsymbol |
| HOME + Sektion | Sofort dorthin, auch vor Erscheinen der Karte | Zielsymbol und Instrument |
| Dieselbe Kombination im Ziel | Zur vorigen Ansicht dieser Reise, auch aus Unterseiten | Altes Werkzeug und Cursor, aktuelle Werte |
| HOME + W1 | Einen Schritt zurück, auch bei verschachtelten Sprüngen | Rückwärtspfeil und kleines Zielsymbol |
| HOME + W2 / W3 | Harmony / Band direkt | Akkordstapel / Bass plus Akkord |
| HOME + W16 | Ohr ein oder aus. Beide Hände danach frei | Ohr und Spur bleiben sichtbar, aktive Klaviertasten leuchten |
| SEQ 0,5 s / zweimal | Bestehendes PLAY ↔ WRITE / Piano Roll | Fortschritt im Raster, eindeutige Endstellung |

Bei HOME zuerst zählen die weißen Tasten als Navigation. Bei Step zuerst bleiben die Step-Werkzeuge zuständig. Das neue Ziel wird erst nach Loslassen der Kombination für Spieltasten freigegeben. Kein durchgereichtes W16, kein versehentliches SELECT, keine zweite Aktion bei langem Halten. Die vorgeschlagenen weißen Tasten zuerst gegen alle Sonderfälle prüfen. Die Karte muss auch ohne Kenntnis der Nummern funktionieren.

Die wichtigsten bisherigen Kombinationen bleiben zunächst HOME + FX für Throws, HOME + EDIT für Sound, HOME + ENV für Voice, HOME + ARP für Chord Learn, HOME + SEL für Live Pitch und HOME + GLO für Routing. HOME + SAVE erzeugt derzeit eine Variante. Bei diesem Befehl und bei Undo/Redo darf ein wiederholter Druck nicht als Rücksprung missverstanden werden.

## Hören und Bearbeiten mit beiden Händen

**Ohr** leiht sich nur die Klaviatur. Bildschirm und K1–K4 bearbeiten das sichtbare Werkzeug weiter. Ein kleines Klavierband zeigt, welche Töne gerade von den Händen kommen. Auf T1 erscheinen die Kit-Symbole. Der Klangsynth der gewählten Spur bleibt derselbe. Es gibt keinen zweiten, unabhängigen Synth pro Spur.

- Im Stopp funktioniert freies Spielen ohne Transportstart. Beim laufenden Song ist derselbe Klang über dem Arrangement hörbar. Ein gesonderter Test prüft Arp, Strum, Latch, Mono und Stimmenklau.
- Während Ohr aktiv ist, schreiben die Spieltasten keine Steps, Automation oder Akkorde und lösen keine Scenes, Throws oder Matrixzuweisungen aus. Der laufende Transport bleibt unverändert. REC und ein Wechsel in WRITE brauchen ein sichtbares Ende des Vorhörens. Zunächst kein Vorhören in eine aktive Aufnahme hinein, bis der getrennte Eingabepfad geprüft ist.
- Bei stummer Spur, „–“ oder MIDI-Ausgang zeigt das Ohr den Grund für Stille. Nie ungefragt entstummen, den Master umgehen oder externes MIDI senden. Unabhängiges Abhören einer stummen Spur setzt eine Prüfung des Audiowegs voraus.
- Jede gedrückte Taste erhält beim Anschlag einen Besitzer. Beim Loslassen erhält nur dieser Besitzer das Ende. Wechsel während eines gehaltenen Tons, STOP, Laden und USB-Trennung dürfen keine Stimme hängen lassen.
- In CHORD LEARN sind gedrückte und gesammelte Töne optisch verschieden. Ein Rücksprung bewahrt den Entwurf und beendet temporär klingende Noten. Übernehmen bleibt hier eine eigene, sichtbare Aktion. Step + SEQ ändert dagegen den Step sofort.

## Aus jeder Ansicht erreichbar

| Ausgangspunkt | Reaktion auf HOME-Kombination | Was erhalten bleibt |
|---|---|---|
| Normale Seite, Liste, Hilfe | Direkt springen, Hilfe ausblenden | Unterseite, Zeile und Scrollposition |
| Step gehalten, Latch, Learn | Entwurf sichern, Wechsel an sicheren Tastenübergang koppeln | Step-ID, Töne und ursprüngliche Tastenbesitzer |
| Laufende Aufnahme | Sichere Navigation zulassen, Aufnahme sichtbar weiterführen | Spur, Ziel und REC-Status |
| Throws mit vorgemerktem Drop | Ziel mit Countdown im Kopf anzeigen, kurzer Rückweg | Ziel, Zeitpunkt und Makros |
| Bestätigung zum Löschen oder Laden | Karte anzeigen, ausdrücklichen Abbruch anbieten | Nie automatisch bestätigen |
| Tatsächlicher Schreibvorgang oder Firmware-Update | Schloss und Fortschritt anzeigen, Eingaben nicht nachholen | Konsistenter Speicherstand |

Eine universelle Navigation darf keine unbestätigten Daten schreiben. Jede blockierte Aktion bekommt sofort einen sichtbaren Grund und einen erkennbaren Ausweg. Eine Rückfrage erfordert vor dem Sprung einen ausdrücklichen Abbruch.

## Sehen, ohne zu lesen

Der 240×240-Bildschirm behält das Arbeitsbild. Oben links steht das Instrument als Symbol und Spurzahl. In der Mitte steht das Werkzeug. Oben rechts hat eine anstehende Aktion mit Zeitangabe Vorrang. Unten sitzen die vier Felder in Hardware-Reihenfolge. Jede Zuordnung hat Farbe, Position und ein bis vier Punkte. Die Punkte bleiben in jedem Theme gleich.

| Zeichen | Bedeutung | Rückmeldung |
|---|---|---|
| Ohr | Vorhören | Klaviertaste leuchtet bis zum Loslassen |
| Raster mit Stift | Schreiben | Genau das geänderte Feld füllt sich |
| Drei übereinanderliegende Töne | Akkord | Umriss für Entwurf, Füllung für übernommen |
| Uhr mit Segmenten | Vorgemerkt | Segmente zählen zur Eins herunter |
| Haken | Ausgeführt | Kurzes Aufleuchten am betroffenen Feld |
| Schloss | Derzeit gesperrt | Betroffene Taste und möglicher Ausweg markiert |

PLAY/STOP behält den gemeinsamen rot-grünen Puls mit Grundhelligkeit. SEQ behält den vertrauten Modusrhythmus. Weitere Tasten leuchten ruhig für aktiv, schwach für möglich. Nur eine anstehende Aktion pulsiert zusätzlich. Farben auf dem Display sind frei gestaltbar. Bei den physischen Tasten zuerst Helligkeitsstufen und verfügbare Dioden messen. Keine RGB-Annahme. Jeder Hinweis muss auch ohne Farbe funktionieren.

## Umsetzung und Freigabe

1. **Bestandsaufnahme und Vergleich.** Aus den echten Seitengruppen eine Prüftabelle erzeugen. Für jede Seite die Eingaben HOME zuerst, Taste zuerst, kurzer und langer Druck, Release in beiden Reihenfolgen prüfen. Fehlerfälle als wiederholbare Host-Szenarien festhalten. Die Mindmap zeigt zwei Entwürfe mit identischer Aufgabe, einmal mit direktem Griff und einmal mit eingerasteter Karte.
2. **Navigation.** Zuerst normale Seiten, Listen und Hilfe vereinheitlichen. Rücksprung und eindeutige Rückmeldung testen, während die bisherige Klangerzeugung bleibt. Erst danach Entwürfe, Aufnahme und Bestätigungen anbinden.
3. **Vorhören.** T3 im Stopp, dann laufend, dann Drums, Arp und Latch. Vorher und nachher Pattern, Scene, REC und MIDI-Ereignisse vergleichen. Keine zusätzliche Note nach Loslassen und kein geänderter Speicherinhalt durch reines Vorhören.
4. **Bühne.** Throws von der sichtbaren Seite entkoppeln. Erst die dauerhafte Anzeige und die Rücknahme vorsehen, dann die Makros erhalten. DROP und Resolve zusammen in 4/4, 3/4 und 6/8 testen. Ein Wechsel darf genau einmal passieren.
5. **Erkennbarkeit.** Für jeden Schritt normale und große Schrift, abgedunkeltes Display und einfarbige Anzeige prüfen. Erst danach weitere Themes und harmonische Funktionen.

Nach jedem Schritt Flash und SRAM messen, Host-Szenarien und Sequencer-Tests laufen lassen, separat am FM-1 prüfen. Ausgangspunkt Standard 0.4.26 mit 20 472 B Flash und 34 952 B SRAM frei.

### Der Test ohne Text

Einmal vormachen, dann die Beschriftungen abdecken. Eine Person ohne Vorkenntnisse soll eine Kick spielen, auf T3 einen Ton hören, dessen Klang verändern, zum Akkord wechseln, zurückfinden und einen vorgemerkten Wechsel abbrechen. Pro Aufgabe zählen wir Fehlgriffe, notwendige Hinweise und unbeabsichtigte Änderungen. Das Ziel ist beim zweiten Durchgang jede Aufgabe ohne gesprochenen Hinweis und ohne versehentliche Aufnahme zu schaffen. Ein Scheitern ist ein Hinweis für die Gestaltung.
