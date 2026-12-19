# Songbogen · Conductor, Weave und Throws als ein Instrument

Claude, 18.12.2026, nach 0.4.41. Entwurf zur Diskussion, kein Code.

## Befund: Die Verbindung ist technisch schon da

| Baustein | Was er heute tut | Woran er hängt |
|---|---|---|
| Scene | Patterns aller Spuren, Mutes, **COND-Pattern** und Conductor-Zustand (Tonart, Skala, Stufe), **WEAVE-Pattern** | `scene_t` |
| Conductor (COND-Spur) | Akkord pro Step, Spuren folgen ihm (diatonic, transpose, harmony, degree) | pro Scene |
| Harmony-Builder / Kette | Folgen und Kette, W14 spielt sie | **pro Projekt** (`proj.harmony`), nicht pro Scene |
| Weave | Spur mit anderem Pattern verflechten, live über WEAVE-Tasten oder Matrix-Ziel `Tn Wv` | pro Spur, WEAVE-Pattern pro Scene |
| Throws | 24 Live-Effekte, vier Makros (Build, Space, Move, Fill), DROP zur Ziel-Scene auf der Taktgrenze | Matrix pro Projekt |

Das Problem ist nicht fehlende Technik, sondern **zwei Harmoniesysteme** (COND-Spur pro Scene und Builder-Kette pro Projekt) und **kein sichtbarer Songteil**. Der Musiker sieht Scenes als Nummern, nicht als Intro, Aufbau, Drop, Break, Climax.

## Vorschlag: Eine Regel für alles

**Eine Scene ist ein Songteil. Sie hält, was gespielt wird (Patterns), worüber (Harmonie), wie es variiert (Weave). Throws sind der Weg von einem Songteil zum nächsten.**

1. **Songteil-Name pro Scene.** Intro, Groove, Aufbau, Drop, Break, Climax, Outro (1 Byte pro Scene). Anzeige in Arrange, auf der Throws-Seite als Ziel („DROP → Climax“) und auf der HOME-Karte.
2. **Builder schreibt in die Scene.** Statt „EDIT → W9 übernehmen → Projekt speichern“: Eine fertige Folge im Builder gehört sofort zur **laufenden Scene** (als COND-Pattern, wie KEEP AS PATTERN bei Weave). Kein zweiter Speicherort. Die Projektkette bleibt nur als Song-Modus für Fortgeschrittene oder fällt weg.
3. **DROP wechselt alles zusammen.** Ziel-Scene auf der Taktgrenze: Patterns, Harmonie, Weave und Mutes kommen gemeinsam. Das funktioniert heute schon, sobald Punkt 2 gilt.
4. **Weave ist die Variation innerhalb eines Songteils.** Build-Makro über die Matrix auf `Tn Wv` (gibt es) als Standardbelegung im Aufbau: Je weiter Build, desto mehr Spuren verflechten sich. Nach DROP fällt alles zurück.
5. **Throws bekommen eine Energie-Richtung.** Build = hin zum nächsten Teil, BACK = zurück. Licht: Ziel-Scene pulsiert (nächster Druck), vorgemerkter DROP blinkt im Takt (Lichtsprache).

## Die vier Einstiege

| Einstieg | Erster Schritt | Zweiter Schritt | Weg zum Song |
|---|---|---|---|
| Beat im Kopf | Start → Beat, auf T1 einspielen | Bass: HOME+W4 Bass-Vorschlag (Lock/Space/Answer) | Scene kopieren (HOME+B11 in Arrange) → „Aufbau“, Weave aktiv → DROP |
| Bassline | Start → Bass, einspielen | Builder schlägt passende Stufen vor (Grundtöne erkennen) | wie oben |
| Akkordfolge | Start → Harmony, Halten + Tippen | Spuren folgen dem Conductor, Beat aus Vorlage | Zweite Folge in neuer Scene = Refrain |
| Melodie | Start → Melodie, einspielen | Builder: Zieltöne → Akkordvorschlag | wie oben |

Gemeinsam ist der dritte Schritt: **Scene duplizieren, umbenennen, verändern, mit DROP verbinden.** Das ist der Kern des Songbogens und kostet wenig Flash.

## Kosten und Reihenfolge

- Punkt 1 und 2 zuerst (0.4.42 „durchgängiger Bedienworkflow“): wenig Code, löst das von HeiaH genannte Builder-Problem.
- Punkt 4 ist eine andere Standardmatrix, 0 B Code.
- Punkt 5 ist Lichtlogik, klein.
- Flash: 144 B über Reserve. Vor Punkt 1/2 messen; Texte der Songteile in eine gepackte Liste (`ui_label`).

## Fragen an HeiaH

- F1: Soll die Projektkette des Builders verschwinden (alles pro Scene) oder als „Song-Modus“ bleiben?
- F2: Feste Songteil-Namen (7) oder frei wählbar?
- F3: Soll Build standardmäßig Weave öffnen (Punkt 4)?
