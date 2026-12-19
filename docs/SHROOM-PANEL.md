# SHROOM Next 0.2 · M-VAVE FM-1

Basis sind die Panel-Definitionen in base/include/plat.h, das Routing in app/ui.c und der 240 × 240 Pixel große Emulator. Die physische Prüfung steht aus. Die [vollständige Seitentabelle](MANUAL.md#page-by-page) beschreibt die vier Parameter je Unterseite. Die folgenden Live-Regeln ergänzen diese Tabelle.

## Bedienelemente

| Aufdruck | Normal | Kontext |
|---|---|---|
| HOME | Arrange, erneut Song | Halten als Shift, Frage verneinen, PRESETS wechselt Szene, REC Undo, PLAY Redo |
| SEQ | Steps, doppelt für PADS oder KEYS, einmal zurück | Halten zum Vorspielen, mit PLAY ab sichtbarem Takt, mit OCT Pattern transponieren, mit gehaltenem Melodieschritt Akkord bearbeiten |
| EDIT | Engine und Spielweise | Mit gehaltenem Step Parameter sperren, gehalten mit ALGORITHM Engine wechseln |
| ENV | Hüllkurve und Filter | Mit Step Locks |
| LFO | Modulation | Mit Step Locks |
| ARP | Players und Weave | Mit Step zwei Tricks |
| FX | Inserts, Sends, Throws | Mit Step Locks, auf Throws temporäre Effekte |
| GLO | letzte globale Seite, erneut Mix | Halten und schwarze Taste 1–8 für Mixer-Mute.  SEL öffnet Projekte auf Mix |
| SEL | Kontextliste und Bestätigung | Halten und Regler drehen löscht Automation, mit Step nur dessen Locks |
| PLAY | Start oder Stopp | REC halten und PLAY für sofortige Aufnahme |
| REC | gestoppt Step-Aufnahme, laufend Overdub | Halten für Aufnahme auf Zeit bzw. Aufnahmeoptionen |
| SAVE | Projekt speichern | Mit weißer Taste Projektplatz oder auf Klangseiten User-Preset |
| OCT− / OCT+ | zurück / vor | STEP und PADS Takt, KEYS Oktave, Step gehalten Schritt verschieben, Step-Aufnahme Cursor, Arrange und Song Szenenbank |
| ALGORITHM | Spur | Liste Wert, MOD zunächst Lane |
| SELECT | Unterseite | Liste Zeile, Steps wechselt zwischen beiden Reglerseiten |
| PRESETS | Kontextwahl für Klang, Pattern, Szene oder Effekt | Mit SEQ Klang, mit HOME Szene |
| KNOB 1 | Pattern | Feel Groove, Step Velocity, Arrange Tempo |
| KNOB 2 | Länge | Feel Gate, Step Länge, Arrange Groove |
| KNOB 3 | Skala | Feel Rotate, Step Chance, Arrange Stärke |
| KNOB 4 | Groove | Feel Ramp, Step Tonhöhe, Arrange Pattern |
| MASTER | Lautstärke | Separat von den sieben digitalen Encodern |

## Alle 27 Tasten von links nach rechts

W und B zählen pro Farbe ab 1. KEYS gibt den chromatischen Versatz ab F3 vor Oktavwahl und musikalischer Verarbeitung an. Die Padnummer ist der Soundslot im aktuellen Kit. Eine Live-Taste leuchtet bei aktivierter Beleuchtung während des Spiels. Die Laufposition bleibt auf dem Display.

| Index | Taste | STEP | PADS | KEYS | Arrange |
|---:|---|---|---:|---:|---|
| 0 | W1 | Step 1 | 1 | +0 | Szene 1 / 17 |
| 1 | B1 | Kit-Sound 1 | 1 | +1 | Mute T1 |
| 2 | W2 | Step 2 | 2 | +2 | Szene 2 / 18 |
| 3 | B2 | Kit-Sound 2 | 2 | +3 | Mute T2 |
| 4 | W3 | Step 3 | 3 | +4 | Szene 3 / 19 |
| 5 | B3 | Kit-Sound 3 | 3 | +5 | Mute T3 |
| 6 | W4 | Step 4 | 4 | +6 | Szene 4 / 20 |
| 7 | W5 | Step 5 | 5 | +7 | Szene 5 / 21 |
| 8 | B4 | Kit-Sound 4 | 4 | +8 | Mute T4 |
| 9 | W6 | Step 6 | 6 | +9 | Szene 6 / 22 |
| 10 | B5 | Kit-Sound 5 | 5 | +10 | Mute T5 |
| 11 | W7 | Step 7 | 7 | +11 | Szene 7 / 23 |
| 12 | W8 | Step 8 | 8 | +12 | Szene 8 / 24 |
| 13 | B6 | Kit-Sound 6 | 6 | +13 | Mute T6 |
| 14 | W9 | Step 9 | 9 | +14 | Szene 9 / 25 |
| 15 | B7 | Kit-Sound 7 | 7 | +15 | Mute T7 |
| 16 | W10 | Step 10 | 10 | +16 | Szene 10 / 26 |
| 17 | B8 | Kit-Sound 8 | 8 | +17 | Mute T8 |
| 18 | W11 | Step 11 | 11 | +18 | Szene 11 / 27 |
| 19 | W12 | Step 12 | 1 | +19 | Szene 12 / 28 |
| 20 | B9 | Kit-Sound 9 | 9 | +20 | Conductor |
| 21 | W13 | Step 13 | 2 | +21 | Szene 13 / 29 |
| 22 | B10 | Kit-Sound 10 | 10 | +22 | Throws |
| 23 | W14 | Step 14 | 3 | +23 | Szene 14 / 30 |
| 24 | W15 | Step 15 | 4 | +24 | Szene 15 / 31 |
| 25 | B11 | Kit-Sound 11 | 11 | +25 | MOD |
| 26 | W16 | Step 16 | 5 | +26 | Szene 16 / 32 |

Die schwarzen STEP-Tasten wählen beim Kit einen Sound. Mit gehaltenem Step ergänzen sie dessen Drum-Hits. Im Akkordeditor dienen die Tasten der Noteneingabe. Bei gehaltener Kit-Mute-Taste schalten W1–W11 einzelne Sounds stumm. Arrange-Mutes gehören zur Szene, Mixer-Mutes zur Audioausgabe.

## Navigation und Konflikte

Beim Spurwechsel merkt sich jede Instrumentenspur die letzte Unterseite der Gruppen SEQ, EDIT, ENV, FX, LFO und ARP. Ist die Seite auf dem neuen Klang ungültig, erscheint PAGE 1. Die Wahl liegt nur im RAM. HOME, GLO und Zusatzspuren folgen ihren bisherigen Regeln. Der direkte Druck einer Seitentaste öffnet weiter die Startseite der Gruppe.

Eine andere Taste oder Encoderbewegung unterbricht einen begonnenen Doppeltipp. Bei melodischem Live-Spiel gilt OCT nur für neue Noten. SEQ + OCT transponiert weiterhin das Pattern. Die Kombination ist daher für Performance-Makros belegt. HOME + PRESETS wechselt Szenen, ohne die Roll-Ansicht zu verlassen. Die bestehenden Throws lassen sich temporär spielen. Freie Makros, Snapshots und individuelle Notenlängen pro Akkordton sind noch offen.
