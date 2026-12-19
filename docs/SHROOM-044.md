# SHROOM Next 0.4.4 · Throws direkt zuweisen

Vor dem Flashen Projekte sichern. Standard-FM-1 ohne m-card. Studio- und Live-Einstellungen aus 0.4.3 behalten ihre Zielnummern. Ältere Firmware kann neue Matrixzeilen beim Laden überspringen und beim Speichern verlieren.

## C4 öffnet einen Effekt und die Kick läuft durch

1. Auf T2 einen hörbaren Synth wählen, im ersten Insert einen Effekt einsetzen und dessen Mix zunächst niedrig einstellen. Für den Vergleich ein Drum-Pattern mit Kick auf T1 starten.
2. Unter FX → SELECT → Throws die zweithöchste Taste CANCEL (Fis5) halten. Mit PRESETS die freie Zeile 10 wählen. Vorher prüfen, ob sie im Projekt schon belegt ist. CANCEL verwirft auch einen vorgemerkten DROP.
3. Bei gehaltener CANCEL-Taste C4 antippen. Das Display zeigt Key8. Erneut C4 antippen für Only8. Beim Zuweisen wird kein neuer Throw gespielt.
4. K2 auf T2Mx1, K3 auf +75 und K4 auf 0 stellen. CANCEL loslassen. Projekt speichern.
5. C4 halten. Die erste Effektmischung auf T2 steigt um 75 Einheiten bis maximal 127. Der normale Drumgroove läuft weiter. Loslassen nimmt den Eingriff zurück. Für den Vergleich CANCEL halten und C4 in derselben Zeile erneut antippen. Bei Key8 kommt der Snarewirbel dazu.

## Welche Taste macht was?

- K1 wählt off, die vier Makros, Key1–24 oder Only1–24. Bei gehaltener CANCEL-Taste wählt eine Spieltaste direkt ihre Key-Quelle. Erneutes Antippen derselben Taste wechselt zwischen Key und Only.
- Key spielt die normale Geste plus alle zugewiesenen Routen. Sobald eine Zeile Only für diese Taste verwendet, entfällt die normale Geste **für die gesamte Taste**. Das gilt auch bei Tiefe null oder geschlossenem Gate. Weitere Key- und Only-Zeilen für dieselbe Taste bleiben wirksam. Für die Originalgeste alle Only-Zeilen auf Key oder off zurückstellen.
- K3 steuert die Tiefe von −100 bis +100. K4 ist eine zusätzliche Tastenbedingung. Bei 0 wirkt die Route ohne zweite Taste.
- BACK löst Live-Throws, DROP setzt sie beim Szenenwechsel zurück. Bereits programmierte Throws auf der Sequencerspur bleiben unabhängig. Die Live-Matrix wird weiterhin nicht mit REC aufgenommen.

## Was K2 jetzt erreicht

Die ersten 50 Ziele entsprechen 0.4.3. Anschließend folgen pro Spur T1 bis T8 jeweils acht zusätzliche Ziele. T2Mx1 steht für Spur 2, Insert 1, Mix.

| Anzeige | Wirkung |
|---|---|
| Atk, Dec, Sus, Rel | Attack, Decay, Sustain und Release der Lautstärkehüllkurve |
| Env | Filterhüllkurvenstärke, beim Drumline-Bus Drive |
| LFO | Modulationstiefe des gewählten LFO-Typs |
| Mx1, Mx2 | Mischanteil des ersten und zweiten Inserts |
| FX1, FX2 | Bestehende Sends zu den beiden Effektbussen |

Wie hörbar ein Ziel ist, hängt von Engine, Effekt und Ausgangswert ab. Attack mit neu angeschlagenen Noten prüfen. Für LFO einen aktiven Typ und ein hörbares Modulationsziel wählen. Für die WEAVE-Schaltung gilt weiter die Anleitung zu 0.4.3.
