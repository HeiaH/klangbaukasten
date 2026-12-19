# SHROOM 0.5.0 · Bühne und Übergänge

[Masterplan](SHROOM-050-MASTERPLAN.md) · [Vorhören und Noten](SHROOM-050-AUDIO.md) · [Bedienung der 0.4.26](SHROOM-HANDBUCH.md)

**Entwurf.** Die zentrale Probe für die Bühne ist einfach. Auf S1 einen Aufbau beginnen, S2 vormerken, zu T3 wechseln, einen Ton prüfen, die Hand von den Tasten nehmen. Kommt der Drop einmal auf der angekündigten Eins? Kann ich ihn bis dahin von jeder Seite zurücknehmen?

## Befund am Quellstand 0.4.26

Geprüft an `3875fa0`. Im [Standard-Host](SHROOM-050-MASTERPLAN.md#messung) blieb nach STOP trotz erloschener DROP-Anzeige ein Wechsel von S1 nach S2 übrig. **Vor STOP auf Throws B11 CANCEL oder W15 BACK drücken.** Beide Kontrollläufe blieben auf S1. Der Host bestätigte auch den Verlust von DROP und Build beim Seitenwechsel und einen stehen gebliebenen Build-Wert beim Stoppen ohne DROP. Weitere Befunde stammen aus dem Code. Die beiden musikalischen Proben beschreiben das Ziel für 0.5.0. Der Hardwaretest ist offen.

| Bereich | Aktuelle Regel und Konsequenz |
|---|---|
| Instrument und LIVE | [ui.c](../app/ui.c) · `input_modes()` löscht `seq_live` beim Verlassen der Steps-Seiten. `ui_frame()` ermittelt das Aufnahmeziel pro Bild aus der aktuellen Auswahl. Ein Werkzeugwechsel kann somit die Rückkehransicht oder das Schreibziel verändern. |
| Throws | [performance.c](../app/performance.c) · `live_tick()` hängt an `P_THROWS`. Der erste Frame außerhalb beendet gehaltene Throws, nullt die Makros, löscht Resolve und storniert einen wartenden Drop durch einen Scene-Befehl. Auch ein laufender Rücklauf endet dabei. |
| Regler und Tasten | K1 Build, K2 Space, K3 Move, K4 Fill. PRESETS wählt eine belegte Ziel-Scene. Bei gehaltenem B11 bestimmt PRESETS die Matrixzeile und K1–K4 bearbeiten Quelle, Ziel, Tiefe und Bedingung. `routing()` liest direkt Bit 25 von `ui.keys`. Eine neue Vorhörfunktion muss auch diesen Abfrager berücksichtigen. |
| Matrix | [pages.c](../app/pages.c) · `live_only()` unterdrückt den nativen Throw einer Taste, sobald eine der 16 Zeilen sie als Only führt. Das gilt auch bei inaktiver Bedingung. Die übrigen Routen derselben Taste wirken weiter. `live_tick()` summiert vor dem Begrenzen. Build → T2 Vol wirkt erst oberhalb von 50. |
| WEAVE | [seq.c](../app/seq/seq.c) · `weave_at()` kombiniert vier unabhängige Freigaben per ODER. Matrix, gehaltene oder eingerastete Taste, aufgezeichnete WEAVE-Spur und Always. Das Matrix-Gate öffnet ab 60 und schließt unter 50. Ein fehlendes FROM oder dieselbe Spur mit demselben Pattern liefert weiter den Original-Step. Ein leuchtendes Gate beweist keinen hörbaren Wechsel. |
| Harmony und Band | [harmony.c](../app/seq/harmony.c) · `hm_tick()` wertet Tension beim nächsten Akkord aus. Resolve wird beim Übergang von unter 50 auf mindestens 50 vorgemerkt. Auf der Eins erklingt die lokale Tonika einen Takt lang. Danach geht die Folge weiter. Eine neue Scene oder Anforderung verwirft Resolve. Ein expliziter Move/Chain-Start auf derselben Eins geht aktuell dem Band-Link vor. |
| Zeitraster | `live_command()` setzt DROP fest auf `SCENE_BAR`. In Arrange gibt es zusätzlich Beat, T1 end und zwei oder vier Takte. [throws_view.c](../app/throws_view.c) teilt den Rest durch vier Sechzehntel. Arrange nutzt `meter_beat()`. In 6/8 laufen die beiden Anzeigen daher verschieden. BACK berechnet den Rücklauf aus dem Projekttempo. Er dauert eine Viertelnote, im 6/8-Takt also zwei der dort gezählten Achtel. |
| Song | [ui.c](../app/ui.c) · `play_press()` startet auf Song beim gewählten Slot. [seq.c](../app/seq/seq.c) · `bar_end()` übernimmt die Songfolge. Eine wiederholte Scene behält den Verlauf der Harmonie. DROP ist bei aktivem, belegtem Song gesperrt. |
| Rücknahme | W15 BACK beendet die manuellen Throws und fährt die Makros zurück. B11 CANCEL lässt den Aufbau stehen. Beide löschen auch Resolve. Beim Druck auf B11 wird bereits abgebrochen, bevor die gehaltene Taste für Matrixbedienung genutzt wird. |
| STOP | `stop_now()` und `do_stop()` beenden Harmony und aufgezeichnete Eingriffe. Sie löschen das Scene-Ziel `s->cue` nicht. `bar_end()` kann es beim nächsten Start übernehmen, obwohl `live.armed` bereits aus ist. Auf Throws ohne vorgemerkten Drop können beim Stoppen Makrowerte stehen bleiben. |

**Wichtig für den ersten Schlag.** Der Sequencer beschließt den Scene-Wechsel im Audiopfad. Die Makrorücknahme passiert heute später in `live_tick()` im UI-Frame. Das kann etwa den ersten Basston von S2 noch mit gedämpftem T2-Pegel erreichen. Das ist eine zu messende Timing-Gefahr. Eine korrekte Bildschirmanzeige allein wäre kein Nachweis.

## Vorschlag für die Hände

Die vier Regler behalten ihre Farben und Funktionen. Die Performance-Matrix bleibt die Stelle für individuelle Zuordnungen. Damit der Aufbau beim Wechsel des Werkzeugs erkennbar bleibt, zeigt die Kopfzeile auch in anderen Werkzeugen die laufende Scene, eine vorgemerkte Aktion und ein kleines Symbol für wirksame Makros.

| Ziel | Ohne HOME auf Throws, Ohr aus | Aus anderen Ansichten, HOME zuerst | Wirkung |
|---|---|---|---|
| Zu den Makros | K1–K4 direkt | HOME + FX | Werte sichtbar, Drehen verändert nur den berührten Regler |
| Scene vormerken | PRESETS, dann W16 DROP | Über Throws | Nächste Takteins. Kein versehentliches DROP beim Einschalten des Ohrs |
| Vorgemerkten Übergang abbrechen | B11 CANCEL | HOME + B11 | Eigenen Drop und wartendes Resolve löschen. Makros und klingende Folge bleiben. |
| Aufbau zurückfahren | W15 RESET, bisher BACK | HOME + W15 | Wie CANCEL, zusätzlich manuelle Throws lösen und Makros zurückfahren. Arrangement läuft weiter. |
| Zum letzten Werkzeug | HOME + W1 | HOME + W1 | Nur Navigation. Keine Werte zurücksetzen. |

CANCEL und RESET erscheinen in der HOME-Karte nur bei passendem Zustand hell. Ohne aktiven Eingriff bleibt die Kombination stumm und wird vollständig verbraucht. Im Ohr gehören W15, B11 und W16 ohne HOME zum Instrument. Die HOME-Kombinationen müssen auch durch eine geöffnete Liste hindurch genau einmal funktionieren.

**B11 bleibt ein Sofortabbruch.** Auf Throws bricht schon das Drücken ab. Unmittelbar vor der Eins wäre ein Abbruch erst beim Loslassen gefährlich. Die Matrix bei gehaltenem B11 bleibt zunächst wie heute belegt. Deshalb die Routen vor dem Vormerken einstellen. Als spätere Alternative einen separaten Zugang über die SEL-Liste prüfen. Der globale Abbruch HOME + B11 greift beim Drücken und öffnet keine Matrix.

## Zwei musikalische Proben

**Von der Idee zur Band.** T3 in LIVE KEYS wählen und eine Phrase spielen. In Harmony zwei Slots vorbereiten, Jazz ii–V–I in C und Bridge ii–V–i in A-Moll. In Band K1 auf eine freie aktive T2, K2 auf Drop2, K3 auf S1 und K4 auf Slot1 stellen. Dann K3 auf S2 und K4 auf Slot2. Die direkte Akkordstimme nutzt T4. T3 bleibt das Instrument für die Hände. Bei laufendem S1 gegen die Begleitung spielen. Aus S2 einmal zurück zu T3 springen und die zuletzt gewählte Oktave prüfen. Vorhören darf weder eine Scene erstellen noch die Töne in ein Pattern schreiben.

**Vom Aufbau zum Drop.** Zwei belegte Scenes vorbereiten. In einer freien Matrixzeile Build → Tension +100 setzen, in einer zweiten Only1 → Resolve +100. B11 loslassen. Auf S1 K1 langsam aufdrehen, K2 für Raum, K3 für Bewegung und K4 zusammen mit Key8 für den Snare-Send verwenden. Die letzte Geste setzt die Standardroute voraus.

- **Auflösen auf S1.** W1 tippen, K1 zurückdrehen. Bei der nächsten Eins einen Takt C-Dur hören. Bleibt K1 hoch, kommt die Dominantspannung beim nächsten Akkord zurück.
- **Wechsel auf S2.** PRESETS auf S2, W16 drücken. Vor der Eins zur Klangseite wechseln. Auf der Eins beginnt Slot2 mit Bm7b5 und Bass B2. Die A-Moll-Tonika folgt erst nach E7b9. Für einen direkten Einstieg auf Am9 stattdessen einen einzelnen Bridge-i-Slot verknüpfen.
- **Abbruch.** Vor der Eins HOME + B11. S1 und Aufbau bleiben. HOME + W15 fährt zusätzlich den Aufbau zurück. Ein aufgenommenes WEAVE-Muster und die Songdaten bleiben erhalten.

## Technische Regeln für 0.5.0

1. **Einen Auftrag eindeutig erkennen.** Der Audiopfad führt eine nummerierte Vormerkung mit Ursprung, Scene, Raster und Zustand. Arrange, MIDI und DROP teilen den Scene-Platz. Ein späterer ausdrücklich gewählter Auftrag ersetzt den früheren mit sichtbarer Rückmeldung. CANCEL kann nur den eigenen offenen Auftrag zurücknehmen. Eine alte UI-Antwort darf kein neueres Ziel überschreiben. Ein vom Song vorgegebener Wechsel bleibt geschützt.
2. **Eins eindeutig zuordnen.** STOP, Projektwechsel und Panic beenden ältere Vormerkungen zuerst. Ein danach eingetroffener Start bleibt gültig. Ein fälliger Scene-Wechsel übernimmt Patterns, Mutes und Band-Link und verwirft ein älteres Resolve. Ein eigener Start mit W13/W14 im Stopp bleibt explizit. Bei bereits vorgemerktem DROP verhindert eine sichtbare Sperre einen konkurrierenden Move/Chain-Start für dieselbe Eins. Umgekehrt verwirft ein bestätigter DROP konkurrierende Harmonieaufträge sichtbar. Keep lässt die laufende Folge weiterlaufen. Stop im Band-Link beendet nur Harmony.
3. **Den Aufbau am richtigen Zeitpunkt lösen.** Beim Ausführen des DROP zuerst die zugehörigen temporären Modulationen neutralisieren, dann den ersten klingenden Step und den Bass ausgeben. Die vorhandene Glättung von Pegeln und Effektausklängen bleibt erhalten. Der UI-Frame liest die Bestätigung. Bei zu spätem Abbruch gilt der tatsächlich erreichte Zustand. Keine automatische Rückfahrt in die alte Scene.
4. **Spielen und Navigieren trennen.** Für jede gedrückte Taste den Besitzer bis zum Loslassen merken. Neben `key_down()` und `KM_LIVE` müssen auch `routing()`, Regler, LEDs und Hilfetexte gefilterte Tastenmasken lesen. Nach RESET oder DROP eine noch gehaltene Taste bis zum Loslassen sperren. `seq_live`, Instrument und REC-Ziel getrennt führen. REC-Ziel beim Aufnahmebeginn festlegen und bis zur expliziten Übergabe halten.
5. **Klangänderungen erhalten.** In [engine.c](../app/engine.c) schreibt `engine_set()` in `ppar`. `live.sent` kennt nur den zuletzt gesendeten Versatz. Beim Drehen eines Klangparameters unter aktivem Makro den aktuellen Basiswert mit dem Versatz neu auswerten. Dasselbe gilt für MIDI-CC. Step-Locks und Automation behalten ihren Vorrang. Beim Rücklauf den neuesten Basiswert wieder freigeben. SAVE speichert nur den Basiswert und die Routen.
6. **Zeit und Ausfallsicherheit.** Countdown für Arrange und Throws aus demselben Snapshot von `seq_cue_left()` und der Taktart bilden. Für gültige Restwerte gilt `1 + left / meter_beat(meter)`. RESET im Lauf über genau einen Metronomschlag der aktiven Clock, im Stopp sofort. Bei Clock-Verlust sichtbarer Haltezustand mit erreichbarem Sofort-Reset. [engine.c](../app/engine.c) · `cq_put()` verwirft bei voller Queue Befehle. Übergänge, Freigaben und RESET brauchen eine garantierte Übernahme oder eine quittierbare Ablehnung. Reglerwerte dürfen zusammengefasst werden. Im Audiopfad keine Allokation, kein Displayzugriff, kein Warten.

## Prüfplan vor Freigabe

| Fall | Bestehende Basis in [tests/scenarios](../tests/scenarios) | Zusätzlich nachweisen |
|---|---|---|
| Abbruch und Neustart | `shroom_drop_none.xy` | DROP vormerken, vor der Eins stoppen, in S1 neu starten. Kein altes Ziel, auch bei MIDI-Stop und schnellem Neustart. |
| Gehaltene Taste | `shroom_throws.xy`, `shroom_live.xy` | Key19 halten, Seite wechseln, lösen. Genau ein Ende. B11 im Ohr öffnet keine Matrix. W16 im Ohr erzeugt kein DROP. |
| Rücknahme | `shroom_drop.xy`, `shroom_tension.xy` | CANCEL, RESET und STOP jeweils mit Makros, Resolve und Ziel testen. Auch CANCEL nach einem neueren MIDI-Cue. |
| Erster Ton | `shroom_band.xy`, `shroom_scenegrid2.xy` | T2 mit Build dämpfen, auf S2 ersten Bass und ersten Pattern-Step am selben Tick prüfen. Zusätzlich mit absichtlich verzögertem UI-Frame messen. |
| Taktart | `shroom_scenebeat68.xy`, `meter.xy` | 4/4, 3/4, 6/8, 7/8 und externe Clock. Gleiche Restschläge und unabhängige Wahl von Arrange-Raster und DROP. |
| WEAVE und Matrix | `weavetrack.xy`, `shroom_matrix.xy` | 59→60→50→49, FROM fehlt, Always aktiv, nur Matrix aus, zusätzlich aufgezeichnete WEAVE-Spur. |
| Song und Speicher | `shroom_band.xy`, `scenes.xy` | Wiederholte Scene, Song-Ende, Wechsel mit Keep und Stop. Basisparameter bei Makro ändern, speichern, RESET, neu laden. Keine temporären Werte im Projekt. |

**Reihenfolge.** Erst STOP und Restzeit absichern. Dann Anzeige und globale Rücknahme. Danach die Performance vom Seitenwechsel entkoppeln. Erst nach bestandener Probe für den ersten Schlag die neue Bedienung zum Standard machen.
