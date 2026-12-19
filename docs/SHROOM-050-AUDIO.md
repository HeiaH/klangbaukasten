# SHROOM 0.5.0 · Ein Instrument überall vorhören

**Technischer Entwurf auf Basis der Firmware 0.4.26, Quellstand `3875fa0`.** Der [Masterplan](SHROOM-050-MASTERPLAN.md) beschreibt das Ohr als Schalter. Dieses Kapitel klärt den Tonweg. Die folgenden Vorschläge sind noch nicht im Gerät.

## Woran wir Erfolg hören

T3 ist ein Synth. Auf **Band** wählt K1 die Bass-Spur T2 und K2 die Lage der direkten Akkorde auf T4. Mit eingeschaltetem Ohr spielt die Klaviatur weiter T3. Die linke Hand hält ein C, die rechte wechselt die Lage. Das C endet beim Loslassen, die Begleitung läuft weiter. Im Stopp funktioniert derselbe Griff ohne Transportstart. Beim Zurückkehren steht der Cursor wieder am vorherigen Werkzeug. Geänderte Klänge bleiben geändert.

**Nur die Spieltasten wechseln ihre Aufgabe.** Während das Ohr an ist, lösen W1–W16 und B1–B11 keine Scenes, Schritte, Akkordplätze, Mutes, Throws oder Matrixzuweisungen aus. Der HOME-Griff für Navigation bleibt erreichbar. Andere bewusst gehaltene Funktionstasten mit eigener Klaviatur, etwa GLO für Mutes, erhalten eine klar erkennbare temporäre Ebene. Ohne sichtbare Übergabe bleibt die Taste beim bisherigen Besitzer. Diese Prioritäten vor dem ersten Geräteversuch als Host-Szenarien festhalten.

## Befunde im aktuellen Code

| Stelle | Heutige Wirkung | Folgerung |
|---|---|---|
| [ui.c](../app/ui.c) · `tk_predict`, `key_plays`, `app_tick`, `tk_take`, `tk_settle` | Die Oberfläche sagt die Route voraus. Der 1-kHz-Tick kann vor der Hauptschleife ein Note-On und das zugehörige Off senden. Ein falsch vorhergesagter Ton wird später zurückgenommen. | Ein Eingriff erst in `key_down` kann zu spät kommen. Ein falscher MIDI- oder REC-Impuls lässt sich durch ein Note-Off nicht rückgängig machen. |
| [ui.c](../app/ui.c) · `keyboard_down`, `key_up`, `track_select` | Die normale Klaviatur kann Step-REC auslösen, Akkordtöne sammeln und einen Kit-Sound auswählen. Beim Trackwechsel werden unter anderem Learn und Latch beendet. Im langsamen Pfad nutzt das Loslassen die dann ausgewählte Spur. | Instrument und Besitzer am Anschlag festhalten. Werkzeugwechsel dürfen das Ziel des Loslassens nicht verändern. |
| [engine.c](../app/engine.c) · `engine_key`, `C_KEY` → [seq.c](../app/seq/seq.c) · `seq_key`, `key_in` | Die Taste kann REC starten, den Einzähler beeinflussen, einen Player füttern, MIDI senden und als Follow-Quelle den Conductor verändern. | Für das Ohr einen eigenen lokalen Ereignistyp verwenden. Kein künstlicher Druck auf die normale Klaviatur. |
| [ui.c](../app/ui.c) · `step_chord_toggle`, `step_chord_listen`, `learn_key` | Der Step-Editor schreibt beim Tippen sofort, auch in mehrere markierte Steps. Die Vorschau folgt der Änderung. CHORD LEARN sammelt dagegen zunächst einen Entwurf. | Den bestehenden Sofort-Edit und sein Undo erhalten. Eine spätere explizite Übernahme im Step-Editor wäre eine separate UX-Änderung. |
| [seq.c](../app/seq/seq.c) · `KQ_PREVIEW` und [harmony.c](../app/seq/harmony.c) · `TAG_HM` | Beide verwenden **`0x500 \| Note`**. [synth.c](../app/dsp/synth.c) · `synth_note_off` löst in Poly alle gehaltenen Stimmen mit passender Spur und Kennung. Beide Vorschaupfade über `player_note_on/off` können zudem MIDI ausgeben. | Bei gleicher Spur und Tonhöhe kann das Loslassen die andere Quelle treffen. Die Kennungskollision wurde im Sequencer nachgestellt. Die hörbare Überschneidung noch reproduzieren. Vor Ausbau eigene Kennungen und einen Regressionstest einführen. |
| [engine.c](../app/engine.c) · `C_KEYS_OFF`, [seq.c](../app/seq/seq.c) · `keys_let_go` | Ein Trackwechsel hebt physisch gehaltene Tasten auf. Ein eingerasteter Arp kann weiterspielen. `keys_all_off` greift tiefer ein. | Beim Schließen des Ohrs nur seine Stimmen und seine noch ausstehenden Ereignisse beenden. |

## Verhalten für die Musikerin oder den Musiker

| Situation | Geplanter Ablauf |
|---|---|
| Stopp | Ohr einschalten, Tasten spielen und loslassen. Wiedergabe, Step-Cursor und Aufnahme bleiben stehen. W16 ist dann eine Spieltaste. Für den einzelnen Harmonieakkord über **Hear** zuerst das Ohr verlassen. |
| Laufende Scene | Die Begleitung spielt weiter. Neue Anschläge berücksichtigen den hörbaren Follow-Kontext. Eine gehaltene Note wird bei einem Harmoniewechsel zunächst nicht neu ausgelöst. Die nächste Taste nimmt den neuen Akkord auf. |
| Andere Seite oder anderer Regler | Das Ohr bleibt am gewählten Instrument. Out T4, Bass T2, Routing und Mixer-Auswahl ändern den Fokus T3 nicht automatisch. Ein bewusster Instrumentwechsel beendet alte Ohr-Stimmen. Noch gedrückte Tasten benötigen einen neuen Anschlag. |
| Latch oder Learn offen | Entwurf mit Spurbezug parken. Seine Vorschau beim Wechsel beenden. Rückkehr zeigt die gespeicherte Auswahl ohne erneuten Anschlag. Das Ohr füllt weder `ui.rem` noch `learn.notes`. |
| REC, Count-in oder Aufnahmebereitschaft aktiv | Erste Ausbaustufe sperrt den Eintritt mit Schloss und REC-Symbol. Die Aufnahme läuft weiter. Während des Vorhörens beendet ein bewusster REC-Befehl die Vorschau, die übliche REC-Funktion bleibt eindeutig. Gehaltene Tasten dürfen keinen Take auslösen. |
| WRITE oder Aktionsseite | Der sichtbare Stift weicht dem Ohr. Das darunterliegende Werkzeug behält seine Stellung. Erst nach deutlichem Wechsel und neuem Anschlag darf wieder geschrieben werden. |
| STOP, Panic, Projektwechsel | Ohr aus, alle zugehörigen Ereignisse und Vorschauklänge freigeben. Ein spätes Loslassen darf das neue Projekt nicht berühren. Normales Ausklingen der Hüllkurve ist zulässig. |

Die Zusage „keine Aufnahme durch Vorhören“ betrifft die Ohr-Tasten. Eine absichtliche Regleränderung am sichtbaren Werkzeug bleibt wirksam. Die REC-Sperre kann erst entfallen, wenn auch `seq_rec_knob`, externe CCs, Punch und WEAVE getrennt geprüft sind.

## Ereignisweg und Besitz

1. **Eingabe klassifizieren.** Eine gemeinsame, nebenwirkungsfreie Entscheidung versorgt Tick und UI. Mögliche Ziele sind Navigation, Werkzeugbefehl, normale Taste, lokale Vorschau oder gesperrt. Bei einem noch ungeklärten HOME-Griff den Anschlag zur Hauptschleife schieben. Keinen Ton vorweg senden. Das gilt auch bei HOME und Spieltaste im selben Scan und beim Verlassen einer Liste.
2. **Anschlag eindeutig machen.** Pro physischer Taste Besitzer, Spur, Aktion und laufende Nummer festhalten. Für eine gehaltene Ohr-Taste zusätzlich die tatsächlich gestarteten Stimmen mit Kennung speichern. Bei einer Oktavänderung die Tonhöhe des ersten Anschlags beibehalten. Das Loslassen folgt immer dem gespeicherten Besitzer. Schnell nacheinander gedrückte gleiche Tasten dürfen alte Offs nicht auf neue Noten anwenden.
3. **Vorschau isolieren.** Erst die bestehende Vorschau von Harmony trennen. Danach eigene Kennungen für Ohr, Learn und Step-Hören vergeben. Alle Kennungen zentral gegen `SEQ_TAG_KEY`, Arp, Player, Fill, Harmony, Bass, Step und `MS_REL_TAG` abgrenzen. Die Kennung darf sich bei zwei auf dieselbe Tonhöhe gerouteten Tasten nicht aus der Tonhöhe allein ergeben.
4. **Im Audio-Kontext spielen.** Vom UI nur kurze Ereignisse und eine Sperre für veraltete Anschläge übergeben. Neue Ohr-Ereignisse am hörbaren Zeitpunkt verarbeiten, vergleichbar mit `seq_keys_live`. Im Durchlauf mit Look-ahead die hörbare Harmonie gegen die vorgezogene Sequencer-Position prüfen. Erst dann Follow freigeben. Die lokale Stimme darf weder `player_note_on/off` mit dessen MIDI-Pfad noch `key_in` mit dessen Aufnahme- und Player-Zuständen benutzen. Bei bestehenden Vorschauen das bisherige MIDI-Verhalten separat entscheiden.
5. **Ereignisse sicher beenden.** Aktive Tasten und schon eingereihte Starts getrennt berücksichtigen. `s_note_off` und `la_drop_on` als Vorbild prüfen. Beim Abbruch die Sitzungsnummer erhöhen, alte Starts verwerfen, ausschließlich eigene aktive Stimmen lösen. Eine Sperre bis zum physischen Loslassen verhindert, dass die zweite Hälfte eines Griffs als Schritt oder Scene gilt.
6. **Überlast beherrschen.** `cq_put` kann bei 512 belegten Einträgen Befehle verwerfen. Der 32er-Ring in `key_queue` hat 31 nutzbare Plätze. Für Ohr-Offs einen unabhängigen Abgleich mit dem Sollzustand der Tasten und eine Abbruchmarke im Audiopfad einplanen. Bei Überlauf alle lokalen Vorschauen dieser Sitzung abbauen, keine globalen Noten stoppen. Die Bedienung meldet das abgelehnte Spiel. Keine dynamische Speichervergabe im Audio-Interrupt.

Eine mögliche erste Messgröße für 27 Tasten sind 4 Byte pro Taste für Route und laufende Nummer, also 108 Byte. Zusätzliche Stimmen, Warteschlangen, Synchronisation und Entwürfe kommen dazu. Die echte Größe über `sizeof`, Linkerkarte und beide Gerätebuilds messen. Eine zweite komplette Sequencer- oder Synth-Instanz ist dafür unnötig.

## Was „denselben Klang hören“ genau bedeutet

| Funktion | Regel für das Ohr | Prüfung im Code |
|---|---|---|
| Synth, Player off | Zuerst direkte polyphone Töne. Klangfarbe, Filter, Hüllkurve und Spur-FX bleiben hörbar. Ein kleiner Pfeil zwischen gedrückter und klingender Taste zeigt eine Verschiebung. | `brain_note` nur lesend verwenden. Eine Follow-Quellspur darf über das Ohr keine neue Harmonie an die übrigen Spuren schicken. |
| LIVE KEYS Latch | Bis vier vorgemerkte Töne von tatsächlichen Ohr-Stimmen trennen. Die bisherige Verfügbarkeit hängt an LIVE KEYS, tonaler Spur, Player und REC. | [pages.c](../app/pages.c) · `latch_available`, [ui.c](../app/ui.c) · `latch_sound`, `latch_toggle`. |
| Step-Chord und POOL | Bereits geschriebene Töne bleiben. Nur eigene Vorschaunoten freigeben. POOL und eingehende MIDI-Gruppen weiter getrennt behandeln. | `step_chord_toggle`, `step_chord_key`, `step_chord_listen`. |
| CHORD LEARN | Bis acht Töne eines Griffs bewahren. Gelernten Griff über seine vorhandenen Intervallregeln projizieren. Beim Player off kann ein aktiver Griff intern wie Strum arbeiten. | `grip_player`, `seq_grip_notes`, `chord_at`. Erst nach Test der Stimmenverwaltung mehrstimmig freigeben. |
| ARP, Strum, Hold und Pedal | Live-Arp wendet Follow pro Akkordton an, Strum am Auslöser. Die erste Version darf bei aktiven Sonderfunktionen nur klar als **Direct** markiert einzelne Töne anbieten. Identische Wiedergabe braucht eine getrennte Zeit- und Halteverwaltung. | Keine Noten in `player[t].held`, kein Anlernen eines Strums, kein Löschen eingerasteter Arps. `PL_HOLD`, Arp-Latch über P4, LIVE KEYS Latch und Pedal einzeln testen. |
| Kits und Slice | Bei Kits erst die vorhandenen Tastenbilder nutzen. Beim laufenden gleichen Sound keine fremde Gate- oder Loop-Stimme beenden. Slice kann je nach Gate-Einstellung nach dem Loslassen weiterspielen. | `s_drum_off` arbeitet mit Spur und Sound ohne Stimmenkennung. Gate und Loop bis zur sicheren Trennung sperren. `key_release` und `TP_SLGATED` prüfen. |
| MIDI | Lokales Ohr sendet keine MIDI-On/Offs. Reine MIDI-Spuren haben keinen lokalen Klang, daher Ausgangssymbol mit Sperre. MIDI-Eingang und externe Uhr laufen normal weiter. | `midi_on` schaltet beim Neuanschlag derselben Note die bestehende externe Note zuerst aus. Auch ein einzelnes verirrtes Off ist zu testen. |

### Stille richtig erklären

- **„–“ in Arrange** bedeutet fehlendes Pattern. Freies Spielen ist bereits möglich. [shroom_none.xy](../tests/scenarios/shroom_none.xy) prüft das. Harmony Out und Smart Bass verlangen dagegen in `hm_audible` eine aktive Spur. Das Ohr soll kein Pattern anlegen und P1 unverändert lassen.
- **Scene-Mute** betrifft Sequencer-Noten. Mixer-Mute, Solo, Wet-only, Kit-Mute, Punch-Mute, Pegel und Master liegen an anderen Stellen. Jede Ursache getrennt anzeigen und prüfen. Für ein stummes Signal niemals automatisch Einstellungen ändern. Bei Wet-only kann ohne Return Stille entstehen. Die vorhandenen Kit-Livetasten behandeln einzelne stummgeschaltete Sounds ebenfalls gesondert.
- **Keine Kopfhörer-Vorhörgarantie.** Derselbe Audioweg führt zum Master. `s_note_on` kann den Pump anstoßen, `s_drum` auch Ducking. Einen gemeinsamen Mix, Effektausklang und mögliche Stimmverdrängung in den Test einbeziehen. Ein privat abhörbarer Ausgang wäre ein gesondertes Hardware- und Routingprojekt.
- **Stimmen sind knapp.** [synth.h](../app/dsp/synth.h) definiert 16 Synth-Stimmen insgesamt, regulär 6 pro Spur, 8 bei leichten Klängen und 10 für Multi. Ausstattungs- und Buildoptionen beachten. Der Überlastschutz in [engine.c](../app/engine.c) kann auf 8 Gesamtstimmen begrenzen. Vier Akkordstimmen und Smart Bass lassen dann rechnerisch drei weitere Stimmen, bevor andere Spuren und Ausklänge berücksichtigt sind. Bei fehlender Reserve zuerst Vorschau begrenzen. Für Mono/Legato und Stealing ist selbst mit eindeutiger Kennung ein praktischer Vergleich erforderlich.

## Gleiche Note aus zwei Quellen

Der [isolierte Versuch](../tests/host/shroom_preview_probe.c) verwendet die Ereignisausgabe des bestehenden Sequencer-Tests. Auf T4 läuft ein Cmaj7 aus Harmony, dazu kommt C4 aus `seq_preview`, dem gemeinsamen Pfad von Step-Hören und Learn. Das erste Loslassen muss nur seine eigene Quelle treffen.

| Reihenfolge | 0.4.26 | Temporäre Kopie mit eigener Kennung |
|---|---|---|
| Vorschau zuerst aus | Beide Anschläge `0x53c`, Freigabe passt zu beiden | Nur die Vorschau passt |
| Harmony zuerst aus | Beide Anschläge `0x53c`, Freigabe passt zu beiden | Nur Harmony passt |

```sh
mkdir -p build/host
cc -std=c99 -O2 -Wall -Wextra -Werror -Wdouble-promotion -ffp-contract=off -DPLAT_HOST \
  -Iapp -Iapp/seq -Iapp/dsp -Ibase/include tests/host/shroom_preview_probe.c \
  app/seq/seq.c app/seq/pattern.c -o build/host/shroom_preview_probe
build/host/shroom_preview_probe
```

Auf dem unveränderten Stand endet das Programm mit Status 1. Für den Gegenversuch wurden nur in einer temporären Kopie von `seq.c` die zwei Kennungen in `case KQ_PREVIEW` von `0x500u | note` auf `0x700u | note` gesetzt und der gleiche Test mit dieser Datei kompiliert. Beide Reihenfolgen bestanden. Der Test endet am Ausgang des Sequencers. Er rendert keine Audiostimmen. MIDI wird weiterhin nach Kanal und Tonhöhe adressiert. Für die spätere Lösung sind auch der Überlastfall und mehrere Vorschauquellen nötig.

## Testfolge und Abnahme

Alle folgenden Proben zunächst als zusätzliche Host-Szenarien und Sequencer-Tests, danach mit Standard- und m-card-Gerät durchführen. Der unveränderte Lauf ohne Ohr dient jeweils als Vergleich. Bei A1 ist bisher nur die Kollisionsprüfung im Sequencer erfolgt. Alle Geräteproben sind offen.

| ID | Aktion | Bestanden, wenn … |
|---|---|---|
| A1 | Harmony und Step-Vorschau spielen gleichzeitig dasselbe C auf T4. In beiden Reihenfolgen loslassen. Mit Learn und Ohr wiederholen. | Genau der gewünschte Besitzer endet. Die andere Stimme klingt weiter. MIDI mit gleichem Kanal bleibt korrekt. |
| A2 | T3 halten, über Harmony nach Band wechseln, Oktave drehen, in beiden Reihenfolgen loslassen. HOME und W16 im selben Scan, kurze und lange Anschläge. | Kein hörbarer Fehlimpuls, keine Scene oder Schrittänderung, `expect tkmiss 0` und nach dem Stoppen `expect keysheld 0`. Der bestehende schnelle Normalpfad behält seine `tkfast`-Treffer. |
| A3 | Die gleiche Note über externe MIDI-Tastatur mit Pedal und lokal halten. USB abziehen, sofern der Host verfügbar ist. | Externe und lokale Besitzer lassen sich unabhängig lösen. Kein zusätzliches MIDI-Ereignis. [app.c](../app/app.c) ruft bei `plat_usb_lost` heute spurweit `engine_keys_off` auf. Diese Grenze explizit testen. |
| A4 | Auf „–“, bei geöffneter Liste, in WRITE, mit REC-Warten und bei aktivem Einzähler testen. Stopp und Lauf jeweils wiederholen. | Kein Start eines Takes durch Ohr. Vorher und nachher gleiche Notes, Locks, Automation, Matrix, Cursor und P1. Nur bewusst veränderte Parameter unterscheiden sich. |
| A5 | ARP mit und ohne Hold, Strum, Griff, Latch, Mono und offenes Pedal testen. Einen Drop oder Resolve vormerken und in der letzten Sechzehntel vor der Eins spielen. | Keine unerwünschte neue Phrase, kein veränderter Griff, keine verlorene Begleitnote. Übergang höchstens einmal. Tatsächliche Tonhöhe und Anzeige stimmen auch am Wechsel überein. |
| A6 | Mit gedrückter Taste STOP, SEL + PLAY, Load, New, Preset- oder Engine-Wechsel und erneutes Spielen desselben Tons prüfen. | Keine alte Vorschau startet nach dem Wechsel. `after_load` leert zusätzlich zu vorhandenen Feldern den neuen Vorschauzustand. SEL + PLAY bleibt Panic bei laufendem Transport. |
| A7 | Gehaltenen Kit-Loop, Slice, m-card und hohe Last mit langen Releases, Harmony, Bass und schnellen Reglerbewegungen prüfen. Queue-Grenzen im Host gezielt erzwingen. | Keine verwaisten Offs, kein Abschneiden einer fremden Gate-Stimme, kein Audioaussetzer. Abgewiesene Anschläge werden sichtbar und messbar. |
| A8 | Zwei Rechnerläufe mit identischem Song und MIDI-Eingang vergleichen, einmal mit Ohr. | Gleiche ausgehenden MIDI-Pakete und Projektdaten. Im Klangvergleich zusätzlich fremde Stimmen, Pegel und Pump prüfen. Stille nach Stop erst nach angemessener Release-Zeit messen. |

Für A1 und A7 die bestehende Host-Prüfung in [host.c](../app/host.c) um Besitzer, ausstehende Starts und verlorene Vorschauereignisse ergänzen. Ein globaler Zähler allein erfasst keine vorzeitig beendete Stimme. Vorhandene Ausgangsfälle sind [Chord Edit](../tests/scenarios/shroom_chordedit.xy), [Latch](../tests/scenarios/shroom_latch.xy), [Griff mit Arp](../tests/scenarios/shroom_grip_arp_release.xy), [MIDI Retrigger](../tests/scenarios/shroom_midi_retrigger.xy), [Band](../tests/scenarios/shroom_band.xy), [Tension](../tests/scenarios/shroom_tension.xy) und [Sequencer-Tests](../tests/host/seq_test.c).

**Reihenfolge der Freigabe.** Zuerst A1 als Regression absichern. Dann die lokale Einzelnote im Stopp und unter laufender Begleitung. Danach Griff, Player, Kits und Sonderausgänge jeweils einzeln freigeben. Jede noch offene Funktion an der betreffenden Stelle sichtbar kennzeichnen.
