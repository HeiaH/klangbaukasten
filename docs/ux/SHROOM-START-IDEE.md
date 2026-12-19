# Startbild mit Klang und Start-Rezepten · Vorschlag

**Claude, 18.12.2026.** Idee von HeiaH: Wenn man im Startbild Beat, Bass, Melody oder Harmony wählt, sollen die Tasten sofort klingen. Mit einem Regler durch vorbereitete Starts blättern (Drumgroove, Akkordfolge, Instrumente) und sie vorhören. Status: **Vorschlag, keine Entscheidung, kein Code.** Gehört nicht in 0.4.38 (dort nur 692 B Flash über der Warnschwelle).

> **Stand 18.12.2026 (HeiaH):** Stufe A kommt als Auftrag an Codex nach 0.4.38. Stufe B heißt künftig **Templates** und ist geparkt, bis der Flash es erlaubt. Andere geplante Features haben Vorrang.

## UX-Bewertung

Die Idee ist richtig. Ein Startbild, das stumm bleibt, widerspricht dem Instrument. Das erste, was man am FM-1 tun will, ist spielen. Heute schluckt das Startbild alle Spieltasten (Befund R5 im [Review](SHROOM-REVIEW-0437.md)). Ich teile die Idee in zwei Stufen, weil sie sehr unterschiedlich viel kosten.

### Stufe A · Tasten klingen im Startbild (klein, zuerst)

| Gewählt | Tasten ohne HOME | Mit HOME |
|---|---|---|
| nichts | Taste schließt das Startbild und spielt die aktuelle Spur (R5) | – |
| Beat | alle Tasten spielen das Kit wie LIVE PADS | HOME + B1 springt wie heute |
| Bass | Tasten spielen die Bass-Spur in der Skala, Key-Glow zeigt Grundtöne | HOME + Spurtaste |
| Melody | Tasten spielen die Lead-Spur | HOME + Spurtaste |
| Harmony | W1–W8 spielen die Plätze der Akkordfolge, wie auf der Harmony-Seite | HOME + W2 |

Damit lernt man den Griff und hört gleichzeitig, wohin er führt. Technisch nur eine andere Zielspur in `tk_predict()` / `key_plays()`, solange das Startbild offen ist. Kein neues Datenformat. **Schätzung 150–400 B Flash, kein RAM.**

### Stufe B · Start-Rezepte mit Vorhören (größer, später)

**Keine gespeicherten Projekte, sondern Rezepte aus Bausteinen, die es schon gibt:**

| Baustein | Vorhanden in | Neu nötig |
|---|---|---|
| Instrumente nach Rolle | `project_random_sounds()` mit Startwert, Werkspresets mit Rollen | nur der Startwert pro Rezept |
| Bass zum Beat | `shroom_rhythm.c` (Kick, Space, Answer, Figure) | nur die Auswahl |
| Akkordfolge | Harmony-Formen und Stile (`hm_shape`, `hm_moves`) | nur die IDs |
| Tempo, Groove, Tonart | Projektfelder | Werte pro Rezept |
| **Drumgroove** | **kein Generator vorhanden** | 16er-Bitmasken für 4–5 Kit-Klänge, ca. 10 B pro Groove |

Ein Rezept wären etwa 16 B (Name, Tempo, Swing, Tonart, Groove, Bassart, Harmony-Form, Klang-Startwert). Acht Rezepte ca. 130 B Daten plus Namen. Den größeren Teil macht der Code zum Anwenden. **Schätzung 0,8–1,5 KB Flash.** Die acht Host-Demos in `tools/demos/` (house, techno, hiphop, ambient, garage, jungle, pop, hyperpop) liefern die musikalischen Werte.

**Die eigentliche UX-Frage ist das Vorhören.** Ein Rezept anzuwenden überschreibt das geladene Projekt. Ein echtes Vorhören ohne Überschreiben bräuchte ein zweites Projekt im RAM, das ist zu teuer. Daher mein Vorschlag:

1. Rezepte gibt es nur bei **leerem oder neuem Projekt** (Startbild nach SEL → NEW, oder wenn das geladene Projekt leer ist). Dann geht nichts verloren.
2. ALGO oder PRESETS blättert, das Rezept spielt sofort im Loop (Transport startet).
3. SEL behält es, HOME verwirft und lädt wieder das leere Projekt.
4. Mit einem nicht leeren Projekt zeigt das Startbild wie heute nur die vier Bereiche (mit Stufe A).

### Flash

Stufe A passt nach 0.4.38 knapp, Stufe B nicht ohne weitere Einsparung. Kandidaten nach dem Muster der CC-Beschriftungen (Inventar 0.4.37, `.text`-Objekte): `DM_KNOB` und `DM_KNOB2` (je 480 B), `ACTION_NAME` (484 B), `CARD_TEXT` (1.456 B). Ob die sich erzeugen lassen, müsste Codex prüfen.

## Fragen an HeiaH

1. **Stufe A zuerst** als eigene kleine Version nach 0.4.38?
2. **Startbild bei jedem Einschalten** oder nur bei leerem Projekt? Empfehlung: immer, aber mit Klang (Stufe A). Rezepte nur bei leerem Projekt.
3. **Rezepte nur für neue Projekte** (keine Gefahr für bestehende Musik)? Empfehlung: ja.
4. **Welche und wie viele Stile?** Vorschlag: acht, angelehnt an die vorhandenen Demos.
5. **Was soll ein Rezept festlegen:** nur Klang und Groove, oder auch Akkordfolge und Bass? Mehr heißt schnell Musik, aber weniger eigene Entscheidung.
