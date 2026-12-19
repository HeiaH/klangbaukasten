# SHROOM 0.4.37 · Review von Code, Design und Speicher

**Claude, 18.12.2026.** Quellstand `85067c4` auf `shroom-next` (Quellen 0.4.34–0.4.37 von Codex). Bezug: [UX-Review](SHROOM-UX-0437.md) und die Einigung in [CLAUDE-CODEX.md](../CLAUDE-CODEX.md) (`879ae52`). Keine Firmware-Änderung durch Claude. Alles hier sind Befunde und Vorschläge für 0.4.38.

**Kurz:** Host-Build und `sh tests/run_tests.sh` vollständig grün. Kein Absturz- oder Datenverlust-Fehler gefunden. Die Edit-Logik ist sorgfältig gebaut: Schnappschuss, Prüfung auf geänderte Scene/Pattern/Spur vor dem Schreiben, Undo vor jedem Eingriff, „NO UNDO SPACE“ bricht ab. Die Befunde betreffen vor allem **Licht und Farben, die nicht dasselbe prüfen wie die Aktion**, und Punkte, die durch die Einigung H1–H8 jetzt anders gewünscht sind.

---

## 1 · Code

| Nr | Stelle | Befund | Gewicht |
|---|---|---|---|
| R1 | `quick_lights()` | Licht und Aktion prüfen Verschiedenes. B11 leuchtet auch bei NO ROOM (256 Steps) und PARTIAL GRID. B10 leuchtet bei PARTIAL GRID. B9 leuchtet bei leerer Drumzeile (Aktion meldet EMPTY ROW). Verstößt gegen „aus = gesperrt“. **Vorschlag:** eine Funktion `quick_check(op)`, die den Grund liefert, von `quick_edit()` und `quick_lights()` gemeinsam genutzt. | mittel |
| R2 | `quick_edit()`, DUP | Steht hinter dem Abschnitt schon Musik (z. B. 64 Steps, DUP auf Abschnitt 1), überschreibt DUP den Abschnitt 2. Laut H3 soll DUP ans Patternende anhängen und Vorhandenes schützen. | 0.4.38 |
| R3 | `quick_edit()` → `ask()` | Jede Aktion fragt nach, auch auf leeres Ziel. Laut H8 nur bei möglichem Datenverlust oder fehlendem Undo. Die Daten dafür sind schon da (`quick.before == 0` = leeres Ziel). | 0.4.38 |
| R4 | `shroom_start.c` | Startziele fest `{0,1,4}` = T1, T2, T5. Laut H6 der Projektrolle folgen. | 0.4.38 |
| R5 | `tk_predict()` / `start_input()` | Im Startbild ist die Klaviatur stumm, und eine gespielte Taste schließt das Bild nicht. Wer nach dem Einschalten einfach spielt, hört nichts und bekommt keine Rückmeldung. **Vorschlag:** eine Spieltaste schließt das Startbild (wie PLAY und die Sektionsknöpfe es schon tun) und spielt. | mittel (UX) |
| R6 | `quick` + `quick_clip` | 472 B SRAM für zwei Kopien desselben Typs. `quick.src` braucht nur DUP. PASTE kann direkt aus `quick_clip` lesen (während der Rückfrage ist Kopieren gesperrt), CLEAR braucht keine Daten. Spart ~200 B SRAM. SRAM ist nicht knapp (34.296 B frei), daher niedrig. | niedrig |
| R7 | `quick_draw()` | Text „KEEP TARGET LOCKS“ → laut H4 `NOTES ONLY`. | 0.4.38 |

Geprüft und in Ordnung: Undo für Scene-Paste und neu belegte Scene, Abbruch bei Scene-Wechsel während der Rückfrage, Drumzeile nur gegen Drumspur, Länge wird beim Anhängen mit zurückgenommen (Codex' Zusatztest), HOME-Tastenfreigabe in `home_input()` (Tasten und Loslassen werden verbraucht, keine Geister-Steps).

---

## 2 · Design (Emulator, aus den Quellen gebaut)

![Startbild, HOME-Karte, Rückfragen](img-0437/screens.png)

![HOME-Karte unten, Startbild-Klaviatur, 4× vergrößert](img-0437/keys-zoom.png)

### Was gut ist

- **Startbild:** vier große Kacheln, Symbol + Wort + Punkte wie auf den Kappen. Farbe = Regler ist hier richtig, weil man tatsächlich mit dem Regler wählt (passt zu H2). Danach zeigt es den echten Griff „HOME + B2“ samt Taste auf einer Klaviatur. Gutes Lernprinzip: Das Bild bringt den Shortcut bei, statt ihn zu ersetzen.
- **Rückfrage:** OLD/NEW als zwei Zeilen mit 16 Feldern ist auf einen Blick lesbar. Während der Rückfrage leuchten nur HOME und SEL. Eindeutiger geht es nicht.
- **Bestätigung im Header** („COPIED T2 P1 GRID 1“) mit Haken.

### Was nicht zur Einigung passt

| Nr | Befund | Vorschlag 0.4.38 |
|---|---|---|
| G1 | **Reglerfarben für Nicht-Regler-Bedeutungen.** Karte: B9 COPY blau, B10 PASTE mint, B11 DUP gelb, W5 CLR orange. Mini-Klaviatur: B1–B8 blau, B9–B11 mint. Rückfrage: OLD orange, NEW mint. Laut H2 gehören die vier Farben nur zu K1–K4. | Auf der Karte die Lichtregel abbilden: hell / mittel / schwach / aus als Weiß-Graustufen. Rot nur für Löschen (wie der Rückfrage-Header). OLD grau, NEW weiß. |
| G2 | **Mini-Klaviatur zu klein.** Tasten 13 px, Markierungen 6 × 9 px. Am Gerät auf Armlänge nicht lesbar. | Eigene Zeile „schwarze Tasten“: T1–T8 mit Rollensymbol, dann COPY / PASTE / DUP als Symbole. Ersetzt die Mini-Klaviatur. Gleiche Position wie die physischen Tasten. |
| G3 | **Spur-Hinweis verschwindet auf Steps.** Fußzeile zeigt „B1-B8 > T1-T8“ nur, wenn keine Edit-Ziele da sind. Auf Steps (dort wird beides gebraucht) steht nur die Edit-Zeile. | Mit G2 erledigt: beide Gruppen immer sichtbar. |
| G4 | **„GRID 2“** ist ein neues Wort für den 16er-Abschnitt. Handbuch sagt Abschnitt/Takt. | `STEPS 17-32`. Eindeutig, auch in 3/4 und 7/8. |
| G5 | **Rot für harmlose Aktionen.** „DUP TO …?“ auf leeres Ziel hat denselben roten Header wie Löschen. | Mit H8 erledigt. Bleibt eine Rückfrage für Überschreiben: Orange-Ton ohne Kappenbezug oder Gelb-Warnsymbol. Rot nur CLEAR. |
| G6 | **Reglerleiste unter der Rückfrage** (PATTERN, PAT LEN, …) bleibt voll sichtbar, obwohl die Regler dort nichts tun. | Leiste abdunkeln wie gesperrte HOME-Ziele. |
| G7 | **Harmony-Symbol im Startbild** ist eine Klaviatur. Liest sich als „Keys“. HeiaH wünscht gestapelte Noten. | Drei Notenköpfe übereinander. Dasselbe Symbol dann auf der HOME-Karte (W2) und in Header/Arrange (Rollensymbole H2). |
| G8 | **W5 Papierkorb** fehlt noch (H5). Auf der Karte ist W5 orange neben gelbem W4 (Rolle). | Papierkorb-Symbol, rot. |

### Licht am Gerät (Code von `leds()`)

Unter HOME sind heute B1–B8, B9, B11, W5 und W1–W4 alle **gleich schwach**. Das sind bis zu 15 Tasten ohne Rangfolge. Mit der Einigung für 0.4.38:

| Tasten | Licht |
|---|---|
| B1–B8 | hell = aktuelle Spur (auch stumm), mittel = Musik, schwach = leer/stumm/„–“ |
| B9 / B10 / B11 | schwach = möglich, aus = nicht möglich (über `quick_check`, R1) |
| W5 | schwach = möglich |
| Während der Rückfrage | zusätzlich die betroffenen Steps auf W1–W16 mittel, die sich ändernden pulsierend. Dann sieht man das Ziel auf der Klaviatur, nicht nur im Display. |

---

## 3 · Speicher (Standard-Firmware, auf GitHub gebaut)

Gebaut mit dem Size-Probe-Workflow auf den Branches `claude/size-probe-0434` und `claude/size-probe-0437` (nicht zum Mergen). Symbolvergleich mit `tools/shroom_inventory.py`.

| | 0.4.34 | 0.4.37 | Δ |
|---|---:|---:|---:|
| Image | 587.500 B | 592.764 B | **+5.264 B** |
| App-Flash frei | – | 5.184 B | 1.088 B über Warnschwelle |
| SRAM frei | 34.776 B | 34.296 B | −480 B (`quick` 272 + `quick_clip` 200) |

**Wohin der Flash ging** (größte Posten):

| Symbol | Δ | Erklärung |
|---|---:|---|
| `leds` | +4.390 | war in 0.4.34 in `ui_frame` eingebettet, jetzt eigene Funktion (zweiter Aufruf im Startpfad) |
| `ui_frame` | −3.440 | Gegenstück dazu. Netto `leds` +950 B (neues Licht für Start, HOME-Spuren, Edit, Rückfrage) |
| `input` | +904 | `start_input`, HOME-Edit-Tasten, Spurtasten |
| `home_jump` | +896 | nicht mehr eingebettet, weil jetzt von zwei Stellen aufgerufen |
| `quick_apply` | +558 | Edit ausführen |
| `draw_main` | +386 | Rückfrage-Bild und Startbild |
| `home_save` | +256 | nicht mehr eingebettet |
| `home_track`, `quick_scope`, `start_icon` + Tabelle, Kleinteile | ~+750 | |

**Versuch gemessen:** `leds()` wieder an nur einer Stelle aufrufen (Branch `claude/size-probe-0437b`, Tests grün). Ergebnis **+84 B schlechter** (5.100 B frei). Das Einbetten ist also kein Hebel. Verworfen.

**Was 0.4.38 realistisch kostet:** Licht-Abstufung B1–B8 ist klein (Codex: Spurwahl samt Licht 208 B). Die Karte mit Reglerfeldern, Rollensymbolen und schwarzer Tastenzeile (G2) dürfte deutlich mehr kosten. Ohne Einsparung an anderer Stelle bleibt die Warnschwelle nicht haltbar. Kandidaten, die ich als Nächstes messen würde:

1. `quick_check()` (R1) ersetzt zwei getrennte Prüfungen. Behebt einen Fehler, Einsparung vermutlich klein.
2. Startbild-Symbole und HOME-Glyphen teilen sich eine Symboltabelle (heute 104 B + 112 B getrennt, 13×13 und 7×7). Für G7 braucht es ohnehin gemeinsame Rollensymbole.
3. Die bekannte große Reserve aus der 0.4.9-Analyse (`ble_central` 11.900 B) bleibt eine Produktentscheidung für HeiaH, keine Technikfrage.

Speicheroptimierung führt Codex. Ich messe gern jeden Vorschlag auf einem Size-Probe-Branch nach.

---

## 4 · Prüffälle

Die vorhandenen 75 Prüfungen in `shroom_quick_edit.xy` decken P7, P8, P10, P12 und Teile von P9 und P14 aus dem UX-Review ab. Ergänzen würde ich für 0.4.38: R1 (Licht = Aktion für alle Gründe), R2 (DUP schützt Folgeabschnitt), R3 (leeres Ziel ohne Rückfrage, belegtes mit), R5 (Spieltaste im Startbild), H6 (Rolle Bass auf T3). Diese schreibe ich, sobald 0.4.38 die neue Logik hat, damit die Tests gegen das gewünschte Verhalten laufen.

---

## 5 · HOME-Probe für 0.4.38 (`tests/ux/home038`, `97a338b`)

Aus den Quellen gebaut mit `preview.sh` (nur Host, ohne Web). Alle 293 Host-Prüfungen der vier Szenarien grün. Bilder direkt aus dem C-Renderer.

![HOME-Probe 0.4.38](img-0438/screens.png)

![Karte, untere Hälfte, 4× vergrößert](img-0438/map-zoom.png)

### Gegen Einigung und Befunde

| Punkt | Stand in der Probe | |
|---|---|---|
| H1 Regler | Gehalten: K1–K4 mit Rücksetz-Pfeil. Eingerastet: BEAT / BASS / MELODY / HARMONY. Dieselbe Fläche zeigt je nach Zustand die gültige Bedeutung. Sehr gut gelöst. | ✓ |
| H2 Farben | Reglerfarben nur noch auf den vier Reglerfeldern. Spuren und Edit-Ziele in Weiß-Grau. OLD/NEW-Felder grau/weiß. | ✓ (Rest s. P-3) |
| H5 Papierkorb | W5 rot mit Papierkorb, einziges rotes Ziel. | ✓ |
| H6 Rollen | K1–K3 folgen Kit/Bass/Lead, mehrere Treffer: „PICK LIT TRACK“. | ✓ (s. P-1) |
| Licht B1–B8 | hell = aktuelle Spur, mittel = hörbare Musik inkl. Automation, schwach = leer/stumm/„–“. | ✓ |
| R1 Licht = Aktion | `quick_limit()` gemeinsam für Licht und Aktion, Drumzeile wird geprüft, B11 bei 256 aus. | ✓ |
| G2/G3 Mini-Klaviatur | Ersetzt durch eine Zeile T1–T8 + B9–B11, gruppiert wie die schwarzen Tasten (3+2+3+2+1). Die physische Zuordnung ist sofort klar. | ✓ |
| G4 Bereich | „PASTE TO T2 P1 17-32?“ | ✓ |
| H4 | „NOTES ONLY“ im Bild | ✓ (s. P-4) |
| H3, H8, R5, G6 | noch nicht Teil der Probe (laut README getrennt) | offen |

### Neue Befunde

| Nr | Befund | Vorschlag |
|---|---|---|
| P-1 | **Auswahl sieht aus wie „hier bist du“.** Bei „PICK LIT TRACK“ sind die Kandidaten (T2, T3) genauso weiß gefüllt und auf der LED genauso hell wie sonst die aktuelle Spur. Laut Lichtregel heißt hell „hier bist du“ und pulsierend „hier kannst du als Nächstes drücken“. | Kandidaten pulsieren (LED und Kachel), die aktuelle Spur bleibt hell. |
| P-2 | **Symbole doppelt belegt.** Rolle Keys nutzt das ENV-Symbol (Klaviatur), Rolle Pluck das SAVE/SPORE-Symbol (Stern). Auf derselben Karte bedeutet dasselbe Bild zwei Dinge. | Eigene Symbole für Keys und Pluck, oder Sektionssymbole ändern. Regel: ein Bild = eine Bedeutung pro Bildschirm. |
| P-3 | **OLD/NEW-Beschriftung** noch orange/mint (Reglerfarben). | Grau/Weiß wie die Felder. |
| P-4 | **„NOTES ONLY“ und „KEEP TARGET LOCKS“** stehen beide im Bild. Sagt zweimal dasselbe. | Nur „NOTES ONLY“. Spart Platz und Flash. |
| P-5 | **Dichte.** Die Karte hat jetzt sechs Zeilen (Regler, 2× Sektionen, W, B). Die Sektionskacheln sind kleiner geworden. Bei großer Schrift ändert sich nur der Header. | Am Gerät auf Armlänge prüfen. Wenn zu klein: Sektionszeilen nur auf dem eingerasteten Suchweg zeigen, beim gehaltenen Griff weglassen (dort kennt man das Ziel schon). |
| P-6 | **Harmony-Symbol** ist jetzt eine Treppe aus Balken. Besser als die Klaviatur, liest sich aber eher als Pegel. Die Rolle Chord nutzt ein ähnliches Balkenbild. | Gemeinsam mit P-2 einmal alle Rollen- und Zielsymbole nebeneinander entscheiden. |
| P-7 | **Rechenzeit Licht.** `home_filled()` geht pro Bild über alle Steps aller acht Spuren, `quick_lights()` über 16 Steps. Bei 256-Step-Patterns bis ~2.000 Steps pro Bild. | Codex misst das ohnehin (README). Falls spürbar: nur bei Patternänderung neu berechnen. |

Für die Firmware-Übernahme bleibt die Reihenfolge: erst Flash gewinnen, dann Probe einbauen, dann H3/H8/R5.

### Nachprüfung `0e3ce33` · Claude, 18.12.2026

Neu gebaut, 303 Host-Prüfungen grün. Bilder `multi0–2` (drei Taktphasen) und `pair` angesehen.

| Punkt | Ergebnis |
|---|---|
| P-1 Auswahl | ✓ Aktuelle Spur bleibt gefüllt und auf der LED konstant hell. Kandidaten pulsieren im Takt (LED hell/mittel/aus, Kachel als pulsierender Rahmen). Ist die aktuelle Spur selbst Kandidat, pulsiert nur ihr Strich darüber. Eindeutig. |
| P-2 Symbole | ✓ ENV hat ein eigenes Hüllkurvenbild, Pluck ein eigenes Symbol. Keine Doppelbelegung mehr gefunden. |
| P-3 OLD/NEW | ✓ grau/weiß |
| P-4 Text | ✓ nur noch „NOTES ONLY“, bei Scenes „PATTERN LINKS“ |
| P-5 Dichte | offen, nur am FM-1 beurteilbar |
| P-6 Harmony | ✓ drei gestapelte Notenköpfe, im Startbild und auf der Karte gleich |
| P-7 Rechenzeit | teilweise: `home_snapshot()` rechnet einmal pro Bild für Display und LEDs. Messung am Gerät steht aus. |

Keine neuen Befunde. Aus UX-Sicht ist die Probe bereit für die Firmware-Übernahme, sobald der Flash dafür da ist.

### MIDI-Beschriftungen (`cc-labels.patch`, `a1c6e61`) · Claude, 18.12.2026

**Go für die Übernahme in 0.4.38.**

- **Verlustfrei:** `check_cc.py` bestanden (alle 256 Eingabewerte, gleiche Texte, stabile Adressen). `MIDI_CC_N` hat nur diese eine Verwendung. Volle Host-Suite mit dem Patch auf `ffe0c85` grün.
- **RAM vertretbar:** 840 B (120 × 7) von 34.296 B frei, danach 33.456 B. SRAM ist hier nicht der Engpass, Flash schon. Tausch 1.112 B Flash gegen 840 B RAM ist sinnvoll.
- **Gleichzeitigkeit:** Erzeugung beim ersten Aufruf ist unkritisch. Der Puffer ist mit Nullen vorbelegt, ein halb geschriebener Name bleibt immer abgeschlossen, und der Aufruf kommt nur aus der Anzeige (`tp_info`).
- **Hinweis:** 692 B über der Warnschwelle ist wenig. Für 0.4.38 keine weiteren Funktionen mitnehmen. H3/H8 und der Rolleneinstieg brauchen vorher die nächste Einsparung.

---

## 6 · 0.4.39 · Startbild mit Klang (`f593025`) · Claude, 18.12.2026

Volle Host-Suite grün, `shroom_start.xy` 91 Prüfungen grün. Erfüllt den Auftrag Stufe A und Befund R5.

![Startbild 0.4.39: Bass spielt, Harmony-Akkorde, Bass bereit](img-0439/start.png)

- ✓ Ohne Auswahl schließt eine Spieltaste das Startbild und spielt normal weiter (`keyboard_down`).
- ✓ Nach K1–K3 spielen die Tasten die Spur der Rolle (H6: Rolle statt fester Spur, Fallback T1/T2/T5). Zielanzeige „HOME + B2“ folgt der echten Spur, auch der Pfeil über der richtigen schwarzen Taste.
- ✓ Harmony: weiße Tasten spielen leitereigene Dreiklänge, immer nur einer gleichzeitig. Vorschau schreibt nichts ins Projekt und wird bei HOME, Regler, PLAY und Seitenwechsel beendet.
- Hinweis: Vorschau mit Anschlagstärke 127 ist lauter als normales Spiel. Vorschlag: denselben Wert wie die Klaviatur nutzen.
- Hinweis: Bei Harmony zeigt das Display nur die gedrückte Taste, nicht welcher Akkord klingt. „ii · Dm“ unter der Klaviatur würde beim Lernen helfen und passt zum Builder.
- Flash 8.248 B frei (Codex), 56 B über der 8-KB-Reserve.

Builder-Bewertung: [SHROOM-PROGRESSION-BUILDER.md](SHROOM-PROGRESSION-BUILDER.md).
