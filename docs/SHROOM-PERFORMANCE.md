# SHROOM · Übergänge mit vier Reglern und 27 Tasten

Entwurf für einen Bedienversuch auf Basis von 0.3. Kein Bestandteil der Firmware.

## Was die Handbücher hergeben

| Quelle | Beobachtung | Folgerung |
|---|---|---|
| [SHRUB HOME](https://shrub.audio/guide/#macros) | Vier Makros, gemerkte Ansicht, beim Drehen kurz sichtbare Ziele. | Reglerplätze stabil lassen und Wirkungen am Display benennen. HOME in LOOM ist bereits Arrange und Song. |
| [SHRUB Matrix](https://shrub.audio/guide/#lfo) | 16 Slots mit Quelle, Ziel und Stärke, weitere Seiten für bipolar, Kurve und skalierende Hilfsquelle. | Je eine Zeile pro Ziel. Ein Regler darf mehrere Zeilen steuern. Eine Taste kann die Wirkung einer Zeile freigeben. |
| [SHRUB SEQ](https://shrub.audio/guide/#seq) | Makrobewegungen sind aufnehmbar. Ein Lane-Ziel kann bei halbem Reglerweg umschalten. Die stummgeschaltete Lane läuft im Takt weiter. | Für rhythmische Effekte ist das interessant. Kein Szenenwechsel allein durch Überschreiten eines Werts. |
| [LOOM Throws und MOD](MANUAL.md#the-aux-tracks) | Zwölf Gesten je Gruppe, Momentbetrieb oder Latch, Aufnahme auf THROW. Loop-Rückkehr synchron oder an der erreichten Stelle. MOD bietet Zielwahl und Lernfunktion. | Griffe erhalten, MOD-Zielauswahl wiederverwenden. Für den Test synchronen Wiedereinstieg einstellen. |
| [LOOM Arrange](MANUAL.md#arrange-scenes-and-the-song) | Nächster Takt oder T1-Ende, erneutes Drücken der Zielszene schaltet sofort. PRESETS überspringt leere Szenen. | Zielwahl und Auslösen trennen. Ein zweiter Drop-Tipp darf das Timing nicht vorziehen. |
| [LOOM Mix](MANUAL.md#mix-and-master) | Drei DJ-Filter und unabhängige Mixer-Mutes. Die Send-Effekte können ausklingen. | Ausklingen lassen und neue Einspeisung schließen. Mixer-Mutes beim Wechsel respektieren. |

## Belegung für den ersten Test

Nur bei ausdrücklich gewählter Performance-Ansicht. Die normale Throws-Seite behält Latch auf K1 und REC. Der Entwurf verwendet die gleichen zwei Oktaven. Im Quellcode prüft punch_of_key in app/seq/seq.c die Indizes 0–23. PRESETS ist auf P_THROWS in app/ui.c ohne HOME unbelegt.

| Griff | Aktion |
|---|---|
| PRESETS | Vor dem Aufbau durch belegte Szenen blättern. Nur vorwählen. Der erste Vorschlag ist die nächste belegte Szene. |
| K1 BUILD | Beim Rechtsdrehen Drums hochpassfiltern und Bass auf T2 reduzieren. Linksanschlag ist neutral. |
| K2 SPACE | Mehr Delay-Send auf T3 und T4. Feedback bleibt begrenzt. |
| K3 MOVE | Öffnet das Filter der Hook auf T3 und erhöht die Modulation leicht. |
| K4 FILL | Dosiert den zusätzlichen Raum beim Drum-Build, solange die zugehörige Taste klingt. |
| F3–E4 / F4–E5 | Normale Drum- und Melodie-Throws. Die Tasten geben zusätzlich zugewiesene Matrixzeilen frei. |
| F5 BACK | Vorgemerkten Wechsel abbrechen, temporäre Werte in einem Beat neutralisieren, Szene behalten. |
| F♯5 CANCEL | Nur den Wechsel abbrechen, Aufbau weiterfahren. |
| G5 DROP | Ziel und Wechselzeit festsetzen. Weitere Tipps haben keine Wirkung. Bei fehlendem Ziel kein Wechsel. |

Beim Vormerken lässt die rechte Hand den Regler los und drückt G5. Die linke Hand kann einen Throw halten. Bis zur Eins ist die rechte Hand wieder für K1–K4 frei. Der kritischste Griff liegt ganz rechts außen. Die schwarze Taste daneben löst keinen Wechsel aus. PRESETS ist nach dem Vormerken gesperrt. Anzeige vor dem Vormerken „S03 → S07 · bereit“, danach „S03 → S07 · noch 3 Beats“. Die Zielszene darf kein leeres Feld sein. Wenn ein laufender Song die Szene steuert, bleibt der manuelle Wechsel zunächst gesperrt. HOME + PRESETS darf die Sperre während des Vormerkens nicht umgehen.

## Beispielmatrix für einen vorbereiteten Track

Die Werte sind Versuchswerte in Prozentpunkten des jeweiligen normalisierten Stellwegs. Die genannten Spuren und Effektbelegungen gehören zum Beispielprojekt.

| Quelle | Ziel | Beitrag bei Vollaussteuerung | Verlauf |
|---|---|---:|---|
| K1 | Drum-DJ-Filter Richtung Hochpass | +35 | linear |
| K1 | T2 Basspegel | −65 | erst ab 50 % |
| K2 | T3 Send I, Delay | +30 | linear |
| K2 | T4 Send I, Delay | +15 | linear |
| K3 | T3 Cutoff | +25 | flach am Anfang |
| K3 | T3 Modulationstiefe | +10 | linear |
| Drum BUILD gehalten × K4 | T1 Send II, Reverb | +20 | nur während BUILD |
| Melodie ECHO gehalten | T3 Send I, Delay | +10 | kurze Ein- und Ausblendung |

K4 startet für diesen Versuch bei 50 % Wirkung, solange BUILD aktiv ist. Ohne Taste kein Beitrag. K4 ist damit ein vorbereitbarer Intensitätsregler. Der eingebaute Throw bleibt unverändert. Später einen frei belegbaren reinen Matrix-Trigger gegen die Variante mit eingebautem Effekt testen.

Vorbereitung im Editor: Quelle berühren, Ziel über die vorhandene Spur-, Seiten- und Reglerauswahl bestimmen, Stärke mit Vorzeichen einstellen, ausprobieren. Erste Ansicht mit Quelle, Ziel, Stärke und Kurve. Keine Bearbeitung im Auftritt. Nur kontinuierliche, begrenzbare Parameter zunächst erlauben. Keine Engine-Umschaltung, Speicherbefehle, Transportsteuerung oder Rückkopplung zwischen Makros.

## Verhalten auf der Eins

1. Im bestehenden Sequencer den tatsächlich anstehenden Szenenwechsel abwarten. Kein zweiter Zeitgeber. Bei T1-Ende kann die Wartezeit mehrere Takte betragen.
2. Im selben musikalischen Schritt die temporären Beiträge und vom Performer gestarteten Throws lösen. Für Pegel und Filter kurze Glättung verwenden. Keine leeren Effektpuffer erzwingen.
3. Gehaltene Tasten bis zum Loslassen ignorieren. Sequenzierte Throws und Modulation aus der Zielszene bleiben gültig. Encoder zeigen wieder neutral. Kein Schreiben ins Projekt und keine Rücksicherung veralteter Parameterwerte.
4. Bei gleichzeitigen Quellen die relativen Beiträge auf den laufenden automatisierten Wert addieren und einmal begrenzen. Ein expliziter Step-Lock hat im ersten Versuch Vorrang. Beim Loslassen zählt der jetzt gültige Wert. Stop, Panic und Seitenwechsel müssen reservierte Aktionen und temporäre Eingriffe zuverlässig beenden.
5. Mixer-Mutes bleiben wirksam. Vor dem Drop auf stummgeschaltete Zielspuren hinweisen. Tails dürfen ausklingen, soweit die vorhandenen Effekte und das Routing es erlauben.

## Ergonomietest

Mit identischem Projekt zunächst LOOM Throws plus HOME + PRESETS, dann den Entwurf spielen. Acht Takte bei 120 BPM. Ein Durchlauf mit Zielwechsel, einer mit spontanem Abbruch, einer mit gedrücktem Stutter über die Eins. Anschließend T1-Ende, doppelt gedrücktes DROP, aktive Mixer-Mutes und einen automatisierten Send prüfen. Je Variante fünf Durchläufe. Zählen: Seitenwechsel nach Start des Aufbaus, zeitgleich notwendige Griffe, verpasste Einsen, unbeabsichtigte Änderungen und hörbare Sprünge. Ziel sind null Seitenwechsel, maximal zwei gleichzeitige Griffe, keine falschen Szenen und keine zurückbleibenden Eingriffe. K4 und die rechte Tastenreihe am Gerät auf Erreichbarkeit prüfen. Bei Verwechslungen F♯5 zunächst deaktivieren.

Der Standard-Build 0.3 hat nur 356 Byte freien App-Flash. Erst als Host-Versuch mit fester Matrix prüfen, danach Speicherbedarf und Audiozeit messen. Eine gespeicherte Matrix erfordert eine eigene Entscheidung über Projektformat und Migration.
