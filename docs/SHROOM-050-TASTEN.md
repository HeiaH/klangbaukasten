# FM-1 · Belegung und Konflikte vor 0.5.0

**Ist-Zustand von SHROOM 0.4.26** · [Quellstand 3875fa0](https://github.com/HeiaH/HeiaH-Shroom/tree/3875fa007548a1bd4a720a173c1a608bb152c9d4) · [Handbuch](SHROOM-HANDBUCH.md) · [Masterplan 0.5.0](SHROOM-050-MASTERPLAN.md) · [Workflow-Entwurf](SHROOM-WORKFLOW-PLAN.md)

Aus dem Quellcode abgeleitet. Die Tabellen erfassen Tasten, Kombinationen, Haltezeiten und Regler mit wechselnder Aufgabe im laufenden Gerät. Bootloader, MIDI-Befehle, PC-Tastatur und die einzelnen Synth-Parameter gehören nicht zu diesem Inventar. Am Gerät zu prüfen sind insbesondere die zeitlichen Grenzfälle und das Verhalten bei gleichzeitigem Drücken.

**Lesart** · W1–W16 sind die weißen, B1–B11 die schwarzen Tasten von links. Key1–27 zählt beide Farben in physischer Reihenfolge. `+` bedeutet erst die linke Taste halten, dann rechts drücken oder drehen. SELECT ist der Regler, SEL der Knopf. PLAY/STOP ist der Transport, PLAY im Raster der Spielmodus.

| Weiß | W1 | W2 | W3 | W4 | W5 | W6 | W7 | W8 | W9 | W10 | W11 | W12 | W13 | W14 | W15 | W16 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Key | 1 | 3 | 5 | 7 | 8 | 10 | 12 | 13 | 15 | 17 | 19 | 20 | 22 | 24 | 25 | 27 |

| Schwarz | B1 | B2 | B3 | B4 | B5 | B6 | B7 | B8 | B9 | B10 | B11 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Key | 2 | 4 | 6 | 9 | 11 | 14 | 16 | 18 | 21 | 23 | 26 |

Quelle für die Nummern ist [pages.c](../app/pages.c), `WHITE_K` und `BLACK_K`. Die internen Indizes und die Hostbefehle `tapkey w0`, `tapkey b0` und `tapkey 0` beginnen bei null.

## 1 · Wann entscheidet sich eine Geste?

| Zeit | Kontext und Wirkung |
|---|---|
| Sofort beim Drücken | PLAY/STOP, REC im Lauf, HOME-Kombinationen mit Sektion, Step + Editor, Spieltasten je nach Seite. |
| Beim Loslassen | Unverbrauchte Sektionskürzel, SEL, HOME, SAVE, OCT und REC im Stopp. SAVE + W speichert beim **Loslassen der weißen Taste**. |
| Ab 180 ms | HOME allein zeigt die Übersicht, falls verfügbar. Loslassen öffnet dann keine Seite. Eine frühere Kombination funktioniert ohne Warten. |
| Ab 250 ms | SEQ-Hilfe in freiem Steps-/Feel-Kontext außerhalb des tonalen PLAY/WRITE-Rasters. GLO zeigt außerhalb Mix die Mixer-Mutes per LED. Die Mixer-Tasten funktionieren schon vorher. |
| Unter 250 ms je Tipp und weniger als 350 ms zwischen beiden Loslassereignissen | SEQ doppelt wechselt aus dem Sequencer zu LIVE KEYS/PADS. Ein kurzer Tipp zurück. Während LIVE kann eine Note gehalten bleiben. |
| Unter 350 ms | Mix-Solo per Doppeltipp misst vom Ende des ersten bis zum Anfang des zweiten Tipps auf derselben Spur. |
| Unter 400 ms | REC-Tipp. Im Lauf bleibt die Aufnahme an, beim längeren Halten endet sie mit Loslassen. Im Stopp schaltet der kurze unbenutzte Tipp Step Record. PLAY misst separat 400 ms für die Übernahme des Song-Zustands beim schnellen Neustart. |
| Ab 500 ms | SEQ allein wechselt PLAY/WRITE einmal je Halten auf tonalen Steps. Auch beim Loslassen wird die Schwelle geprüft, falls der Haltepfad sie noch nicht verarbeitet hat. |
| Unter 700 ms | Unbenutzter einzelner Step-Tipp schaltet beim Loslassen. Ab 700 ms nur ansehen. Auf Mix beginnt ab 700 ms das momentane Solo. |
| Ab 900 ms | Eine allein gehaltene, unbenutzte Funktionstaste löst beim Loslassen keinen Tipp aus. PLAY schaltet schon beim Drücken. Die HOME-Karte, die SEQ-Hilfe und GLO als Mixer bleiben erhalten. Eine gehaltene weiße Scene-Taste in Arrange löst die Löschlogik aus. |

Die Grenzen gelten für die von der Firmware beobachteten Flanken. In [ui.c](../app/ui.c) verarbeitet `input()` zuerst die Knöpfe, dann `holds()`, dann die Klaviatur und zuletzt Regler. An derselben Zeitgrenze kann die zweite Sektionstaste also vor der Halteprüfung ankommen, die zweite Spieltaste erst danach. Eine bereits ausgeführte Umschaltung wird durch eine spätere Kombination nicht zurückgenommen.

## 2 · HOME und die linke Reglergruppe

Die normale Seite öffnet beim kurzen Tipp auf ihre Sektion. SELECT blättert innerhalb der Gruppe, abhängig von Spur, Engine und Player. HOME öffnet Arrange, dort Song. GLO merkt sich die letzte globale Seite, auf einer globalen Seite führt GLO zu Mix. Die Sonderseiten der MOD-Spur und Hilfsspuren folgen `page_button()`, `group_n()` und `grp_page()`.

| HOME zuerst | Direktziel oder Wirkung |
|---|---|
| FX | Throws auf der Instrumentenspur. |
| SEL | Conductor Live Pitch. Noch einmal dort zurück zur letzten Instrumentenspur auf Steps. |
| ENV | EDIT-Seite Notes bzw. die entsprechende Kit-Seite. |
| LFO / EDIT | Erste LFO- bzw. EDIT-Seite. |
| GLO | Conductor Routing. Noch einmal genau dort zurück wie bei Live Pitch. |
| SAVE | SPORE fragt nach einer neuen Klangvariante. SEL bestätigt, HOME verwirft. |
| ARP | CHORD LEARN bei tonaler Spur und Player Off, Arp oder Strum. |
| SEQ | Feel. |
| REC / PLAY | Undo / Redo. Eigener Eingabepfad vor dem Transport. |
| SELECT / PRESETS | Tempo / nächste oder vorige belegte Scene. Auch in einer normalen SEL-Liste. Bei offenem Lock-Editor hat dessen SELECT Vorrang. |
| K1–K4 | Parameter auf Vorgabe zurücksetzen, sofern `knob_reset()` den Kontext unterstützt. Sonst kann der normale Regler greifen. In Arrange ist HOME + K1 die Feineinstellung des Tempos. |
| Weiße oder schwarze Spieltaste | In der normalen Ansicht ohne Funktion. Bei offener Liste kann sie spielen. W1, W2, W3 und W16 sind **keine aktiven HOME-Ziele**. |

**Voraussetzungen für HOME + Sektion** · Genau zwei Knöpfe, HOME bereits im vorherigen Scan gedrückt, noch keine verbrauchte HOME-Geste, keine Rückfrage, Liste, Karte, gehaltenen Steps, Spieltasten, CHORD, Aufnahme oder Learn. REC zählt auch in Bereitschaft. `home_ready()` kann die Kombination ohne Meldung verbrauchen. HOME selbst kann beim Drücken bereits eine Rückfrage abbrechen oder Learn schließen. MIDI sperrt HOME + SAVE, LFO und ENV. Die Karte kennzeichnet einige unzulässige Ziele schwächer.

**Instrumentenwechsel** · ALGORITHM läuft normalerweise über T1–T8, Conductor, Throw, Weave und MOD. Arrange überspringt Weave, Mix hat T1–T8 und FX I/II. Auf MOD kommen zunächst die Lanes. EDIT auf einer eigenen EDIT-Seite halten und ALGORITHM drehen öffnet die Engine-Auswahl. MASTER ist die Lautstärke. Die bestehenden `track_pages` merken Instrumentenseiten je Gruppe. Ein tatsächlicher Spurwechsel beendet jedoch u. a. Learn und Latch, gibt die bisherigen Tasten frei und setzt WRITE zurück.

Quellen · [shroom_home.c](../app/shroom_home.c) · [ui.c](../app/ui.c) mit `home_jump`, `track_select`, `track_step`, `input`, `knob_do` · [pages.c](../app/pages.c) mit `PAGE_BTN`.

## 3 · Listen, Speichern und Transport

| Geste | Aktion und wichtige Ausnahme |
|---|---|
| SEL | Kontextliste, in der Liste Untermenü oder Aktion, bei einer Rückfrage Ja. Bei bereits einstellbaren Werten meist zurück. Auf MOD mit gehaltenen Steps löscht SEL deren Werte. |
| SELECT / ALGORITHM / PRESETS in der Liste | Zeile wählen / Wert ändern / **Zeile wie SEL ausführen**. K1–K4 bleiben bei offener Liste normalerweise ohne Wirkung. Im m-card-Dateibrowser blättert ALGORITHM seitenweise, SEL öffnet, HOME geht zurück. |
| HOME in der Liste | Eine Ebene zurück oder Liste schließen. Dieselbe Sektion außer HOME schließt ihre Liste, eine andere kann direkt die Seite wechseln. `lst_mem` merkt sich geeignete Einträge, gehaltene Steps verwenden ein eigenes Aktionsgedächtnis. |
| SEL + K1–K4 außerhalb der Liste | Bei geeigneten Parametern Automation löschen, mit Step und Lock nur auf den gehaltenen Steps. Ausnahmen u. a. MOD, Learn und Rückfragen. |
| SAVE | Aktuelles Projekt speichern, ohne bisherigen Speicherplatz den gewählten Slot nehmen. Sonderfall BT-Gerätezeile. |
| SAVE + W | Auf Instrumenten-Klangseiten im Bereich Engine bis Players3 außer Throws als U1–U16 speichern. Andernorts W1–W3 als Projektplätze. Schwarze Tasten ergeben keinen Speicherplatz. |
| PLAY/STOP | Im Lauf stoppen. Im Stopp vom Anfang, auf Song vom gewählten Slot. REC + PLAY hat eine Aufnahmefunktion. |
| SEL + PLAY | ALL NOTES OFF. Der Transport kann weiterlaufen. HOME + PLAY wird vorher geprüft. |
| REC + PLAY | Im Stopp Live-Aufnahme ab Anfang mit gewähltem Einzählen oder Start durch erste Note. Im Lauf Aufnahme einrasten. |
| REC + K1–K4 | Metronom, Einzählen, Quantisierung und Aufnahmemodus. Im Stopp oder im Lauf auf Steps/Feel, ohne HOME. REC im Lauf startet dabei schon bei Druck die Aufnahme. |
| REC kurz im Stopp | Step Record außer MOD. Notengruppe loslassen rückt den Cursor weiter. OCT± bewegt ohne Löschen. REC + OCT+ löscht und rückt vor, REC + OCT− geht zurück und löscht dort. |
| SEQ + PLAY im Stopp | Auf Steps/Feel ab angezeigtem Abschnitt jenseits der ersten 16 Steps starten, sofern keine laufende oder wartende Aufnahme. Auf Song den Wechsel zum gewählten Slot proben. |

Quellen in [ui.c](../app/ui.c) sind `list_open`, `list_sel`, `list_back`, `save_key`, `knob_clear`, `play_press`, `rec_down`, `rec_up`, `rec_tap`, `rec_knob`, `step_rec_key_up`.

## 4 · SEQ, Steps und Feel

**Ist 0.4.26.** Der Spurtyp und die Anzeige entscheiden, was eine weiße Taste macht. Die Reihenfolge für die Regler ist immer 🔵 K1, 🟢 K2, 🟡 K3, 🟠 K4.

| Ansicht oder Geste | Klaviatur und Anzeige | Regler |
|---|---|---|
| Steps, tonales Instrument, PLAY | Beide Farben spielen. Gleichzeitige Töne werden für spätere Steps vorgemerkt. SEQ wird über vier Schläge dunkler. | Pattern, Länge, Zeitteilung, Groove. PRESETS wechselt Patterns. |
| SEQ allein 500 ms, dann loslassen | PLAY ↔ WRITE im selben Raster. Nur bei freien Tasten ohne Liste, Rückfrage, CHORD oder REC. WRITE zeigt konstantes SEQ-Licht. | SEQ + PRESETS wechselt auf Instrumenten ohne Kit den Klang. |
| WRITE oder Feel ohne LIVE | W1–W16 setzen oder entfernen Steps. SEQ zuerst halten und sofort Tasten spielen gibt eine temporäre Klaviatur. REC hat eine eigene Eingabe. | SELECT wechselt Steps ↔ Feel. Auf Feel gelten Groove, Gate, Rotate, Ramp. Rotate betrifft beim Kit den gewählten Klang. |
| SEQ doppelt | LIVE KEYS mit Piano Roll bzw. LIVE PADS mit Drum Grid. SEQ kurz zurück. Auch auf COND möglich. | In LIVE KEYS auf Steps ersetzt Latch den Groove auf K4, falls verfügbar. |
| OCT− / OCT+ | PLAY, LIVE KEYS und CHORD ändern die Oktave. WRITE und Drum Grid einschließlich LIVE PADS wechseln den 16er-Ausschnitt. Beide OCT zusammen auf Steps/Feel lösen die Fixierung. | SEQ + OCT auf Steps/Feel ruft die Pattern-Transposition auf. Gehaltener Step und Step Record haben Vorrang. |
| Pattern „–“ | PLAY und LIVE KEYS erlauben Spiel. Beim Versuch zu schreiben erscheint NO PATTERN. | Auf Steps K1 zu einem Pattern drehen. In Arrange ist es K4. |

### Step zuerst halten

| Danach | Wirkung |
|---|---|
| K1–K4 | Velocity, Länge, Chance, Pitch. SELECT wechselt zur zweiten Seite mit Nudge auf K1. |
| Spätere weiße Taste | Ohne weitere Bearbeitung bestimmt das Loslassen der zweiten Taste die Länge. Für Mehrfachbearbeitung mehrere Steps halten und vor dem Loslassen bearbeiten. |
| OCT− / OCT+ | Step samt Einstellungen verschieben. Beim Kit bewegt sich der angezeigte Klang. |
| SEL | Notenliste, einzelne Note entfernen, Step leeren oder kopieren, nach Kopie auch Step bzw. nur Locks einfügen. |
| ARP | Zwei Tricks. Je ein Reglerpaar wählt Typ und Wert. |
| EDIT / ENV / FX / LFO | Lock-Editor einer Instrumentenspur. SELECT wechselt Unterseite, K1–K4 setzen Werte, SEL + Regler löscht den Lock. FX startet beim Kit auf Sends. |
| SEQ auf Steps ohne Kit | CHORD bleibt nach Loslassen offen. Einzelne Töne antippen schaltet sie sofort im Step um, maximal vier. Bei mehreren Steps dient der erste als Vorlage. SEQ verlässt den Editor. Random verwendet hier POOL. |

### Drei verschiedene Arten, einen Akkord zu behalten

- **Step + SEQ** ändert das Pattern unmittelbar. Ein abschließender SEQ-Tipp beendet die Eingabe.
- **LIVE KEYS + K4** nach links leert die Auswahl, nach rechts aktiviert Latch. Erst die Spieltasten loslassen. Bis zu vier Töne einzeln schalten, SEQ zurück, bei Bedarf auf WRITE wechseln und Ziel-Steps tippen. Normales Spiel kann die Vormerkung ersetzen. Hold, Random und REC verhindern diesen Latch.
- **SEQ + ARP** auf tonalen Steps einschließlich LIVE KEYS oder **HOME + ARP** öffnet CHORD LEARN. Bei SEQ die zweite Taste vor 500 ms drücken. Erster Ton ist Bezugston, insgesamt zwei bis acht Töne. SELECT wählt Vorlagen. K1 übernimmt, K2 Diat/Chrom, K3 links/rechts deaktiviert/aktiviert einen vorhandenen Griff, K4 verwirft. Der Griff wirkt pro Spur für die Sitzung. Ein Einzelton im Pattern bleibt ein Einzelton.

### Kit und Drum Grid

| Geste | Wirkung |
|---|---|
| B1–B11 allein | Klang auswählen und hören, auch im Lauf. SEQ + B wählt ohne Anschlag, sofern kein Step und keine Aufnahme aktiv sind. PRESETS blättert durch Klänge. |
| W1–W16 auf Steps | Schlag des gewählten Klangs umschalten. Ein gesetzter Schlag spielt keine Vorschau. In LIVE PADS spielen die weißen Tasten die Klänge, ab W12 erneut von vorn. |
| Step + B1–B11 | Klang hinzufügen oder entfernen. Der Zustand am ersten Step entscheidet für alle gehaltenen Steps. Step + PRESETS wechselt durch die vorhandenen Klänge dieses Steps. |
| Kit auf EDIT | W1–W16 bearbeiten auch hier die Steps. W halten und Regler drehen setzt Locks der Seite. EDIT halten und W spielen oder aufnehmen führt zur Klaviatur. |

Quellen in [pages.c](../app/pages.c) und [ui.c](../app/ui.c) sind `tonal_grid`, `plays_notes`, `latch_available`, `kit_edit_steps`, `input`, `key_down`, `key_up`, `button_up`, `steps_knob`, `bar_knob` und `presets`.

## 5 · Klangseiten, Mix und globale Seiten

| Seite | K1–K4 und Sonderbelegung |
|---|---|
| EDIT | Engine-Parameter, über SELECT u. a. Notes mit Mode, Porta, Bend, Octave. Auf Custom Slices gelten Slice, Start, Fine, Zoom. PRESETS wählt den Slice. Spieltaste halten + OCT+ fügt einen Schnitt hinzu, OCT− entfernt ihn. |
| ENV | Amp oder Filter-Hüllkurve mit ADSR je nach Engine. Filter mit Cutoff, Resonanz, Env, Keytrack bzw. Drive. PRESETS wechselt Filtertyp oder schaltet Kit Filter. |
| LFO / ARP | K1 wählt Typ bzw. Player. Weitere Parameter hängen davon ab. SELECT führt zu Folgeseiten, bei ARP auch zu Weave. |
| FX | Inserts mit drei Parametern und Mix. PRESETS wählt den Effekt. Sends mit FX I, FX II, Pan, Level. Beim Kit beziehen sich die Sends auf den gewählten Klang. |
| GLO → Mix | FX I, FX II, Pan, Level. B1–B8 wählen eine Spur und steuern deren Audio. B9/B10 wählen die Returns. W spielt, außer bei gehaltenem Kit. |
| GLO halten außerhalb Mix | B1–B8 bedienen dieselben Audio-Mutes ohne Spurwechsel. Ein Tipp schaltet Mute, Halten Solo, Doppeltipp rastet Solo ein. Ein Tipp beendet es. SEL zusätzlich halten und B tippen schaltet Wet Only. Kit-B halten + W1–W11 schaltet einzelne Klänge. |
| FX I / FX II / Master FX | Drei Effektparameter und Return bzw. Mix. PRESETS wechselt Effekt. |
| Master EQ / Filter / Out | Low, Mid, High, Drive bzw. Drums, Melodie, Gesamtfilter, Resonanz bzw. Drums, Melodie, Comp, Pump. PRESETS durchläuft diese drei Seiten und Mix. |
| Global LFO | Shape, Rate, Amount, Target. Bei Pump ab K2 Quelle, Stärke, Erholung. B1–B8 schalten Zielspuren, W1–W11 wählen einen Kit-Klang, W12 alle. |
| Settings | Über GLO → SEL. Die Setup-Regler im Code sind Lights, Clock, Notes Out, Theme. Voices hat keine Parameter, Debug verwendet bei aktivierter Debug-Seite K1 für die Kerne. |

PRESETS wechselt auf den übrigen Instrumenten-Klangseiten meist das Preset. Auf Kit-Engine, Sound, den beiden Sends-Seiten und Amp Env wählt PRESETS den einzelnen Klang. Auf Weave bleibt der Regler ohne Funktion.

Die unbelegten Spieltasten erreichen auf vielen Klangseiten das aktuelle Instrument. Bei FX-Spuren greift `keyboard_down()` auf das letzte Instrument zurück. Details der Instrumente stehen in der [Parameterübersicht](MANUAL.md#page-by-page). Bei abweichenden Gesten gilt der hier beschriebene SHROOM-Stand.

## 6 · AUX, Harmony und Band

| Spur und Seite | Regler und Klaviatur |
|---|---|
| COND · Live Pitch | Key, Scale, Keys To, Snap. Die Klaviatur steuert den Conductor. Keys To bestimmt das mitspielende Instrument. |
| COND · Routing / Follow | Auf Routing schalten B1–B8 die Empfänger zwischen aus und diatonisch. SEL bietet die weiteren Follow-Arten. Drums folgen nie. Auf Follow wählt K1 oder B1–B8 die Quellspur für Akkorde. Dieselbe Taste erneut schaltet sie ab. |
| COND · Harmony | Von Live Pitch SELECT einen Klick links. Style, Move, Color, Time. PRESETS stellt den Grundton ein. B9–B11 wählen Dominante, ii–V oder Tritonussubstitution, erneutes Tippen wechselt Dur/Moll. W9 hängt an, W10 ersetzt, W11 zweimal binnen 1,8 s löscht, W12 übernimmt die Tonart sofort. |
| COND · Band | Von Live Pitch SELECT zwei Klicks links. Bass, Voice, Scene, Link. PRESETS wählt ebenfalls die Scene. Sie wird beim Drehen noch nicht gestartet. W9–W12 und B9–B11 verweisen auf Harmony. |
| Harmony und Band gemeinsam | Ohne gehaltene Funktionstaste und ohne REC. B1–B8 wählen die direkte Akkordspur oder schalten sie wieder ab. W1–W8 holen einen Platz und starten ihn im Lauf auf der nächsten Eins. W13 startet Move, W14 Chain, W15 beendet Harmony, W16 hört ausschließlich im Stopp den nächsten Akkord vor. |
| THROW · EDIT / Steps | K1 auf EDIT schaltet Latch. Die ersten zwölf Spieltasten steuern Drum-Throws, die nächsten zwölf Melodie-Throws. Auf Steps schreibt W den zuletzt gespielten Throw. |
| Instrument · ARP → Weave | From, Pattern, Keep, Plays. B1–B10 wählen die Quelle oder schalten sie aus. W1–W8 wählen ihr Pattern, ohne Quelle das der eigenen Spur. OCT wechselt bei aktiver Quelle den Ausschnitt. SEL bietet KEEP AS PATTERN. |
| WEAVE · EDIT / Steps | K1 auf EDIT schaltet Latch. W1–W10 steuern T1–T8, COND und THROW. Auf Steps wählt K1 das Pattern, K2 die Länge. W schaltet die letzte Kombination, W halten + B1–B10 bearbeitet ihre Spuren, eine spätere W setzt das Ende. K2 ändert bei gehaltenem belegtem Step dessen Länge. |
| MOD · SEQ oder EDIT | Pattern, Länge, Zeitteilung, Wert. ALGORITHM wählt die Lane, PRESETS deren Kurvenform. W tippen setzt oder löscht Werte, W halten + K4 ändert sie, W halten + SEL löscht sie. OCT blättert. SEL ohne Step öffnet die Lanes und LEARN. Im Lauf kann REC + K4 die Bewegung aufzeichnen. |

Quellen sind [shroom_harmony_ui.c](../app/shroom_harmony_ui.c), [pages.c](../app/pages.c) und [ui.c](../app/ui.c) mit `keyboard_down`, `key_down`, `aux_knob`, `mod_knob`, `steps_knob` und `knob_do`.

## 7 · Arrange, Song und Performance

| Kontext | Wirkung |
|---|---|
| Arrange | K1 Tempo, K2 Groove-Typ, K3 Anteil, K4 Pattern der gewählten Spur. Bei MOD bleibt K3 frei. PRESETS wechselt zwischen belegten Scenes. SEL bietet u. a. Wechselzeitpunkt, Taktart und Scene-Werkzeuge. |
| Arrange + W1–W16 | Scene anwählen, auf einem freien Platz eine Kopie anlegen. Im Lauf gilt das Wechselraster. Die wartende Scene erneut antippen zieht den Wechsel vor. Halten kann eine Löschrückfrage auslösen. |
| Arrange und Song | OCT− wählt die Bank 1–16, OCT+ 17–32. B1–B10 schalten die Noten der Spuren T1–T8, COND und THROW stumm. Beim Kit entscheidet das Loslassen. Nur in Arrange friert B11 MOD ein und Kit-B + W1–W11 schaltet einzelne Kit-Klänge. |
| Song | K1 oder PRESETS wählt den Slot. K2 Scene, K3 Takte, K4 Verhalten am Ende. W fügt **sofort** hinter dem Cursor oder am Ende einen Slot ein, selbst bei gehaltener Kit-Taste. Er übernimmt die Länge des Vorgängers, beim ersten vier Takte. Maximal 64 Slots. SEL bietet Einfügen, Duplizieren, Löschen, Rise, Tail und Start ab Slot 1. |
| FX → Throws | Build, Space, Move, Fill. PRESETS wählt eine belegte Ziel-Scene, solange kein DROP wartet. Key1–24 halten für die [einzelnen Throws](SHROOM-HANDBUCH.md#die-24-throws). |
| W15 BACK / B11 CANCEL / W16 DROP | BACK löst die manuellen Throws und fährt die Makros zurück. CANCEL behält den Aufbau. Beide verwerfen DROP und Resolve. DROP braucht laufenden Transport, eine andere Scene und inaktiven Song. Er wechselt auf der nächsten Takteins. Verlassen der Seite beendet aktuell die Performance-Eingriffe und verwirft den wartenden Drop. |
| B11 halten auf Throws | Bereits der Druck löst CANCEL aus. PRESETS wählt Matrixzeile 1–16. K1 Quelle, K2 Ziel, K3 Tiefe, K4 Bedingung. Key1–24 antippen lernt die Taste, erneut tippen wechselt Key/Only. Schon eine Only-Zeile unterdrückt den normalen Throw der Taste. |

Quellen sind [performance.c](../app/performance.c) und [ui.c](../app/ui.c) mit `scene_key`, `scene_hold`, `arrange_knob`, `song_knob`, `mix_key` und `key_down`.

## 8 · Konflikte für 0.5.0

**Plan und Prüffälle** · Die neuen HOME-Ziele im [Masterplan](SHROOM-050-MASTERPLAN.md) sind Entwürfe. Die Spalte links beschreibt die Belegung in 0.4.26.

| Heute | Beim Umbau prüfen |
|---|---|
| Learn, Rückfrage, SAVE, GLO und offene Liste werden vor der HOME-Sperre für Spieltasten behandelt. | HOME + Spieltaste darf beim Öffnen, Halten und Loslassen weder Ton noch Speichern oder Bestätigen auslösen. Modale Zustände ausdrücklich behandeln. |
| Step + SEQ, Step + SEL und Step + ARP öffnen verschiedene Editoren. SEQ zuerst kann nach 500 ms den Modus wechseln. | Beide Reihenfolgen und die Grenze vor, auf und nach 500 ms testen. Eine Geste löst genau eine Aktion aus. |
| W16 kann Step 16, Scene, Song-Einfügung, Hear oder DROP sein. B11 kann einen Kit-Klang, MOD, Bridge oder die Matrix bedienen. | HOME + W16 für das [Ohr](SHROOM-050-AUDIO.md) und die [Live-Kürzel](SHROOM-050-LIVE.md) auch mit B11 halten, beiden Loslassreihenfolgen und bei laufendem Song prüfen. |
| Spurwechsel räumt Spielzustände auf. Vorhersage im Audiotick, Tastenereignis, LEDs und Matrix lesen teils getrennte Zustände. | Dieselbe Taste durch Seitenwechsel halten, danach loslassen. Kein hängender Ton, doppelter Anschlag, Geisterlicht, ungewollter Lock oder Wechsel des Aufnahmeziels. |
| GLO steuert Audio, Arrange steuert Noten, „–“ pausiert ein Pattern. | Alle drei Fälle im Stopp und im Lauf mit derselben Instrumentenspur prüfen. Vorhören darf weder Mutes noch Scene-Zuordnung umschreiben. |
