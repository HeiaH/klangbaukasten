# SHROOM UX-Review · Bedienung 0.4.34–0.4.37

**Claude, 18.12.2026.** Grundlage: Quellstand 0.4.33 auf `shroom-next` (`6be6fa6`), [Tasteninventar](../SHROOM-050-TASTEN.md), [Handbuch](../SHROOM-HANDBUCH.md#home-als-schnellzugriff), `leds()` und `shroom_home.c` in `app/`, sowie die Beschreibung von 0.4.34–0.4.37 in [CLAUDE-CODEX.md](../CLAUDE-CODEX.md#abstimmung--bedienung-0437--18122026). Der Code von 0.4.35–0.4.37 liegt noch nicht auf GitHub. Aussagen dazu beruhen auf der Beschreibung (inkl. Codex-Nachtrag `59fa2b8` zum privaten Testbuild 0.4.37, `BADEBF43`) und sind als **Annahme** markiert, bis der Code da ist.

Kein Firmware-Eingriff, keine Umbelegung (Absprache: 0.4.37 baut Codex). Dieses Dokument liefert Empfehlungen, Prüffälle und offene Fragen.

---

## 1 · Kurzfazit

Die Richtung stimmt. HOME wird zur einzigen Umschaltebene, und die neuen Kürzel nutzen Tasten, die im Rest der Firmware schon dieselbe Bedeutung haben (B1–B8 = Spuren). Das ist die wichtigste Eigenschaft eines guten Shortcut-Systems. Fünf Punkte entscheiden, ob es intuitiv bleibt:

1. **Eine feste HOME-Grammatik** (Abschnitt 2): jede Bedienelement-Klasse hat unter HOME genau eine Art von Bedeutung. Daran jede neue Belegung messen.
2. **K1–K4 kollidieren mit „HOME + Regler = Vorgabewert“** (`knob_reset()`, `ui.c`). Eine der beiden Bedeutungen muss weichen oder klar getrennt werden. → Frage H1.
3. **Lichtsprache vereinheitlichen** (Abschnitt 4): heute bedeutet „volle Helligkeit“ je nach Seite „ausgewählt“ oder „aktiv“. Für HOME + B1–B8 die Arrange-Logik übernehmen.
4. **Kopieren/Einfügen: Umfang immer vorher sichtbar, Einfügen sofort mit Undo statt Rückfrage** (Abschnitt 5). Rückfragen nur dort, wo Undo nicht reicht.
5. **Zu viele Zeitschwellen.** Heute gibt es acht (180/250/350/400/500/650/700/900 ms). Neue Gesten keine weitere Schwelle hinzufügen, langfristig auf drei Stufen zurückführen (Abschnitt 3).

---

## 2 · Die HOME-Grammatik (Vorschlag)

Mit 0.4.37 liegen unter HOME rund 30 Ziele. Das bleibt nur lernbar, wenn jede Klasse von Bedienelementen eine Art von Bedeutung hat:

| Unter HOME | Bedeutung | Belegung 0.4.37 | Passt? |
|---|---|---|---|
| Sektionsknöpfe (FX, SEL, ENV, LFO, EDIT, GLO, ARP, SEQ) | **Seite** der aktuellen Spur bzw. Conductor | wie 0.4.28 | ja |
| W1–W4 (weiß, links) | **Orte**: zurück, Harmony, Band, Rolle | wie 0.4.30 | ja |
| B1–B8 (schwarz, links) | **Spuren** T1–T8 | 0.4.36 | ja, gleiche Bedeutung wie Mix, GLO-Mutes, Arrange, Routing |
| B9–B11 (schwarz, rechts) | **Bearbeiten**: Kopie, Einfügen, Duplizieren | 0.4.37 geplant | ja, eigene Gruppe am rechten Rand |
| K1–K4 | **Rollen** Beat, Bass, Melody, Harmony in Reglerfarbe | 0.4.35 | Konflikt mit Vorgabewert, s. H1 |
| PLAY / REC | **Verlauf**: Redo / Undo | seit 0.4.x | ja |
| SELECT / PRESETS | **Zeit**: Tempo / Scene | seit 0.4.x | ja |
| SAVE | SPORE | seit 0.4.x | Ausreißer: SAVE klingt nach Speichern, erzeugt aber eine Variante. Unkritisch, weil Rückfrage folgt. |

**Regel für alle weiteren Kürzel:** Eine neue HOME-Belegung muss in eine dieser Zeilen passen. Passt sie nicht, gehört sie nicht auf HOME. Damit bleiben W5–W16 bewusst frei für spätere Orte.

**Ein Ziel, zwei Wege.** Harmony ist über HOME + W2 und über K4 erreichbar (Annahme 0.4.35). Doppelte Wege sind in Ordnung, solange beide denselben Zustand erreichen und denselben Rückweg (HOME + W1) füllen. Prüffall P4.

---

## 3 · Ergonomie

### Hände und Wege

- HOME sitzt links am Panel. **B1–B8 liegen links bis Mitte, B9–B11 ganz rechts** auf der Klaviatur. HOME + B9–B11 ist damit immer ein Zweihandgriff. Für Bearbeiten ist das gut, weil es bewusst bleibt. Für die Spurwahl beim Spielen ist es ungünstig, weil eine Hand spielt. Deshalb ist die **eingerastete Karte** (HOME 650 ms halten, loslassen, dann eine Taste) wichtig. Bitte sicherstellen, dass auch B1–B8 und K1–K4 auf der eingerasteten Karte ohne gehaltenes HOME funktionieren (laut Notiz so umgesetzt, Prüffall P2).
- **Kein Ziel darf nur über einen Griff erreichbar sein, der eine gehaltene Spieltaste erfordert.** Heute erfüllt.
- **Zerstörerisch neben harmlos.** B10 (Einfügen) liegt direkt neben B9 (Kopie) und B11 (Duplizieren). Ein Abrutschen von B9 auf B10 überschreibt Daten. Undo fängt das ab, wenn es Einfügen vollständig zurücknimmt (Prüffall P11). Löschen liegt in 0.4.37 auf HOME + W5 mit Rückfrage, siehe Frage H5.

### Zeitschwellen

Heute: 180 ms (Karte), 250 ms (SEQ-Hilfe, GLO-Mutes), 350 ms (Doppeltipp), 400 ms (REC), 500 ms (SEQ PLAY/WRITE, laut Handbuch inzwischen Einzeltipp), 650 ms (Einrasten), 700 ms (Step ansehen, Solo), 900 ms (Hilfekarte, Scene löschen). Niemand kann sich acht Grenzen merken. Die Hand lernt höchstens drei:

| Stufe | Bereich | Bedeutung |
|---|---|---|
| Tipp | < 250 ms | Aktion |
| Halten | ≥ 500 ms | Ansicht / Modifikator / Einrasten |
| Lang halten | ≥ 900 ms | Hilfe oder sichere Zerstörung |

**Empfehlung für 0.4.37:** Keine neue Schwelle. Für die Kürzel gilt nur „HOME gedrückt beim Tastendruck“. Langfristig (0.5) 650 → 500 ms und 700 → 500 ms prüfen. Doppeltipp bleibt eine Sonderregel nur für SEQ.

### SEQ ist überladen

SEQ hat Tipp, Doppeltipp, Halten (Hilfe), Halten + Tasten (Vorspielen), + ARP, + PLAY, + OCT, + PRESETS, + B, Step + SEQ. Ein **Einzeltipp wird erst nach der Doppeltipp-Frist wirksam**. Das fühlt sich träge an und ist eine typische Fehlerquelle („hat es geklappt?“). Vorschlag für später: LIVE nicht mehr über Doppeltipp, sondern HOME + SEQ (heute Feel) oder SEQ halten + SELECT. Dann reagiert der Einzeltipp sofort. Nicht für 0.4.37, nur als Frage H7.

---

## 4 · Lichtsprache

### Was die Klaviatur heute kann

`leds()` kennt vier Stufen und Bewegung: **aus**, **dim** (Glimmen), **mid**, **voll**, dazu **Blinken im Takt** (vorgemerkte Scene) und das **Pulsieren** des Suchlichts auf der HOME-Karte. PLAY hat Rot und Grün, die Tasten nur Helligkeit. Farbe gibt es also nur auf dem Display.

### Befund: „voll“ hat zwei Bedeutungen

| Seite | voll | mid | dim | aus |
|---|---|---|---|---|
| Arrange, B-Tasten | gewählte Spur | spielt | – | stumm |
| Mix, B-Tasten | gewählte Spur | an | Wet only | stumm |
| Routing (COND) | folgt | – | könnte folgen | geht nicht |
| Weave | gewählt | – | wählbar | – |
| Kit, B-Tasten | gezeigter Klang (dunkel beim Schlag) | – | nicht stumm | stumm |
| Steps, W-Tasten | Playhead | Step gesetzt | – | leer |

„Voll“ heißt mal *ausgewählt*, mal *eingeschaltet*, mal *Playhead*. Beim Kit wird der gewählte Klang beim Schlag sogar dunkel. Für sich ist jede Seite logisch, im Wechsel aber nicht eindeutig.

### Vorschlag: feste Bedeutung je Stufe

| Licht | Bedeutung überall |
|---|---|
| aus | nicht verfügbar oder stumm |
| dim | verfügbar, leer |
| mid | hat Inhalt / ist an |
| voll | **hier bist du** (Auswahl, Playhead, Ziel) |
| Blinken im Takt | wartet auf die Eins (vorgemerkt) |
| schnelles Doppelblitzen | gerade ausgeführt / bestätigt |

Bestehende Seiten nicht sofort umbauen (keine parallele Umbelegung, keine musikalischen Änderungen). Für **alle neuen HOME-Lichter in 0.4.35–0.4.37** gilt diese Tabelle.

### Konkret für die HOME-Ebene

| Taste | Licht bei gehaltenem oder eingerastetem HOME |
|---|---|
| B1–B8 | wie Arrange: **voll** = aktuelle Spur, **mid** = Spur mit Pattern in der aktuellen Scene, **dim** = leer oder „–“, **aus** = stumm. Damit sieht man vor dem Sprung, wo Musik ist. |
| B9 Kopie | dim = möglich, aus = im Kontext nicht möglich (z. B. „–“ ohne Pattern) |
| B10 Einfügen | **aus, solange die Zwischenablage leer ist oder nicht zum Kontext passt**, mid = passt. Das ist die einfachste Art, Fehler zu verhindern. |
| B11 Duplizieren | dim = möglich, aus = nicht möglich (kein Platz, „–“) |
| W1–W4 | wie heute (gold auf der Karte, dim auf der Taste) |
| Ziel unter dem Suchlicht | pulsiert wie heute |
| HOME selbst | leuchtet, solange die Karte eingerastet ist. Heute leuchtet HOME in beiden Fällen. Einrasten sollte sich unterscheiden: z. B. HOME im Takt pulsierend, wenn eingerastet. Sonst ist nicht sichtbar, ob die nächste Taste spielt oder springt. |

Nach einer ausgeführten Kopie: B9 und **die kopierten Steps** blitzen zweimal. Nach Einfügen: die geschriebenen Steps blitzen zweimal. Das bestätigt Umfang und Ziel ohne Text.

### Display und Reglerfarben

- Die vier Kappenfarben (Hellblau, Mint, Gelb, Orange; ein bis vier Punkte) bedeuten heute **„Regler 1–4“**. Mit 0.4.35 bedeuten sie unter HOME zusätzlich **„Beat, Bass, Melody, Harmony“**. Das ist nur dann eindeutig, wenn die Rollen-Farben **überall** gelten (Spurname T1 im Header blau, T2 mint …). Sonst lernt man zwei Farbbedeutungen. → Frage H2.
- Die HOME-Karte zeigt heute 12 Knöpfe und W1–W4. Für 0.4.36/0.4.37 braucht sie **eine schwarze Reihe** (B1–B8 als T1–T8 mit Kurzname der Rolle, B9–B11 als Symbole) und **vier Reglerfelder** in Kappenfarbe für K1–K4. Platz: die Zeile bei y = 164 zeigt schon die 16 weißen Tasten mit Lücken für Schwarz. Die schwarzen Kästchen dort füllen statt neue Zeile.
- Englische Kurzwörter für das Gerät beibehalten (COPY, PASTE, DUP, UNDO). Symbole zusätzlich, nicht stattdessen. Bei großer Schrift Text vor Symbol (wie bei den Reglerbildern).

---

## 5 · Kopieren, Einfügen, Duplizieren (0.4.37)

### Umfang

Laut Absprache bestimmt der Kontext den Umfang: gehaltener Step → Drumzeile → Takt → Scene. Kontextabhängiger Umfang ist die größte UX-Gefahr dieser Version, weil derselbe Griff unterschiedlich viel überschreibt. Regeln:

1. **Der Umfang folgt dem, was gerade zu sehen ist, nie einem versteckten Zustand.** „Takt“ = der sichtbare 16er-Abschnitt (OCT-Seite), nicht der Takt unter dem Playhead.
2. **Bei gehaltenem HOME steht der Umfang im Header**, bevor eine Taste gedrückt wird, z. B. `COPY · T3 P2 · BAR 2` oder `COPY · T1 KICK · 1–16`. Die betroffenen Steps leuchten mid.
3. **Priorität eindeutig und dokumentiert:** gehaltener Step > gewählte Drumzeile (nur Kit, Steps-Seite) > sichtbarer Takt (Steps/Feel) > Scene (Arrange). Auf anderen Seiten (EDIT, ENV …) **kein** Kopieren, B9 aus. Sonst rät man, ob Klang oder Pattern kopiert wird.

### Abgleich mit dem privaten Testbuild 0.4.37 (laut `59fa2b8`)

| Thema | 0.4.37 bei Codex | Bewertung |
|---|---|---|
| Kopie B9 | feste Kopie, unabhängig von SEL | gut, behebt das Lesen-erst-beim-Einfügen |
| B10 leuchtet nur bei passender Kopie | umgesetzt | gut, genau die Empfehlung oben |
| Umfang | gehaltener WRITE-Step > Drumzeile im 16er-Abschnitt > tonaler 16er-Abschnitt; Arrange = Scene | gut, entspricht Regel 1–3. Header-Anzeige des Umfangs **vor** dem Drücken noch prüfen |
| Locks/Automation | bleiben am Ziel, werden nicht mitkopiert | nachvollziehbar, aber der eingefügte Takt klingt dann anders als die Quelle. → H4 |
| DUP B11 | überschreibt nächsten Step bzw. 16er-Abschnitt; Arrange = erster freier Scene-Platz | Arrange-Variante ist ideal (nichts geht verloren). In Steps überschreibt DUP. → H3 |
| Löschen | **HOME + W5** mit Rückfrage (OLD/NEW, SEL bestätigt, HOME bricht ab) | Rückfrage gut. **W5 bricht die Grammatik** (weiß = Orte) und liegt mitten im Spielbereich. → H5 |
| Änderungen allgemein | Rückfrage mit OLD/NEW vor dem Schreiben | sicher, aber langsam. → H8 |
| Szenenwechsel während Rückfrage | bricht ab | gut, deckt P8 teilweise ab |
| Flash | Standard 5.188 B frei, m-card 7.460 B | unter der vereinbarten 8-KB-Reserve. Weitere Kartengrafik (schwarze Reihe) kostet Flash. → C4 |

### Kopie als Schnappschuss

Die feste Kopie beim Drücken von B9 ist richtig. Das alte COPY BAR liest erst beim Einfügen und überrascht, wenn die Quelle sich inzwischen geändert hat. Locks mit kopieren (Vorschlag), weil der Takt sonst anders klingt als das Original. → Frage H4.

### Einfügen: sofort + Undo statt Rückfrage

Rückfragen unterbrechen den Fluss und werden nach dem dritten Mal blind bestätigt. Da HOME + REC Undo ist, empfehle ich:

- **Einfügen schreibt sofort**, die Steps blitzen, Header zeigt kurz `PASTED · UNDO = HOME+REC`.
- **Rückfrage nur**, wenn Undo den Schritt nicht vollständig zurücknehmen kann (z. B. Scene-Umfang, falls der Undo-Puffer zu klein ist). Das muss Codex prüfen. → Frage C2.
- Passt die Zwischenablage nicht (Drumzeile auf tonale Spur), bleibt B10 aus und es passiert nichts. Kein Fehlertext nötig, aber auf der Karte das Symbol durchgestrichen.

### Duplizieren

Heute überschreibt DUPLICATE BAR den Folgetakt und lässt dessen Filter-Locks stehen. Zwei übliche Bedeutungen:

- **Verlängern** (wie DOUBLE PATTERN, Elektron/Ableton): Länge verdoppeln, Inhalt dahinter kopieren. Nichts wird überschrieben.
- **Überschreiben** des Folgetakts.

Empfehlung: Verlängern, solange Platz ist (bis 64 Steps), sonst B11 aus. Überschreiben ist Einfügen auf den nächsten Takt und braucht keinen eigenen Griff. → Frage H3.

### Löschen

Separat absichern ist richtig. Vorschlag: **HOME + B9 lang halten (900 ms)** = Umfang leeren, mit Fortschrittsbalken im Header wie beim HOME-Einrasten. Gleiche Taste, gleicher Umfang, nur länger: man lernt nichts Neues, und die 900-ms-Stufe bedeutet überall „sicher zerstören“ (Arrange-Scene halten löscht ebenfalls). Alternative: Löschen nur über SEL-Liste. → Frage H5.

---

## 6 · Prüffälle für 0.4.35–0.4.37

Sobald der Code auf `shroom-next` liegt, schreibe ich diese als Host-Szenarien (`tests/scenarios/shroom_home_*.xy`). Vorher nicht, weil die Tastenpfade erst im Code feststehen.

| Nr | Fall | Erwartung |
|---|---|---|
| P1 | HOME + B1–B8 auf jeder Gruppe (Steps, EDIT, ENV, Arrange, Mix, Conductor) | Spur wechselt, Seite bleibt in der Gruppe, Rückweg W1 gefüllt |
| P2 | Karte eingerastet, dann B3 / K2 ohne HOME | wirkt wie HOME + B3 / HOME + K2, Karte schließt |
| P3 | Spieltaste halten, HOME + B5 | gehaltene Note endet auf alter Spur, kein hängender Ton, keine Note auf T5 |
| P4 | Harmony über K4 und über W2, danach W1 | gleicher Zustand, gleicher Rückweg |
| P5 | K2 Bass bei Projekt, in dem die Rolle Bass auf T3 liegt | Annahme klären (H6): springt zur Rolle oder fest zu T2 |
| P6 | HOME + K-Drehung in Arrange | kein Konflikt mit HOME + K1 Tempo fein (H1) |
| P7 | Pattern „–“, HOME + B9 / B10 / B11 | nichts wird geschrieben, verstecktes P1 unberührt, Tasten aus |
| P8 | Kopie, dann laufender Scene-Wechsel, dann Einfügen | Ziel = sichtbarer Kontext nach dem Wechsel, Quelle = Schnappschuss |
| P9 | HOME + B10, Tasten in beiden Reihenfolgen loslassen | kein zusätzlicher Step durch die Taste beim Loslassen |
| P10 | Einfügen bei belegtem Ziel, dann HOME + REC | Ziel exakt wie vorher, inkl. Locks und Länge |
| P11 | B9 versehentlich zu B10 (Kopie leer) | nichts passiert |
| P12 | Drumzeile kopieren, auf tonaler Spur einfügen | B10 aus, nichts passiert |
| P13 | Duplizieren bei 64 Steps | nichts passiert, B11 aus |
| P14 | DROP vorgemerkt, HOME + B9–B11 | gesperrt wie andere HOME-Sprünge |
| P15 | Aufnahme läuft, HOME + B9–B11 | gesperrt oder definiert, kein Schreiben ins Aufnahmeziel |
| P16 | Externe Clock, Einfügen während des Laufs | Schreiben ohne hörbaren Aussetzer, Playhead unverändert |

---

## 7 · Offene Fragen

### An HeiaH (Produktentscheidungen)

- **H1 · K1–K4 unter HOME.** Heute setzt HOME + Regler den Parameter auf seinen Vorgabewert (in Arrange: HOME + K1 Tempo fein). 0.4.35 nutzt K1–K4 für Sprünge zu Beat, Bass, Melody, Harmony. Was soll bleiben?
  a) Sprünge nur auf der **eingerasteten Karte**, gehaltenes HOME + Regler bleibt Vorgabewert *(meine Empfehlung: beides bleibt, Unterschied ist sichtbar)*
  b) Sprünge immer, Vorgabewert wandert in die SEL-Liste
  c) Vorgabewert bleibt, Sprünge entfallen
- **H2 · Reglerfarben als Rollenfarben.** Sollen Hellblau/Mint/Gelb/Orange künftig überall auch Beat/Bass/Melody/Harmony bedeuten (Header, Arrange-Zeilen, HOME-Karte)? Wenn ja, wird das die visuelle Identität von 0.4.21 und ist sehr stark. Wenn nein, die Farben auf der Karte nur als Reglerposition zeigen.
- **H3 · Duplizieren in Steps:** 0.4.37 überschreibt den nächsten Abschnitt. Lieber Pattern verlängern (nichts überschreiben, wie DUP in Arrange) oder so lassen?
- **H4 · Locks beim Kopieren mitnehmen?** 0.4.37 lässt sie am Ziel. Empfehlung: mitnehmen, damit die Kopie wie das Original klingt. Mindestens im Header anzeigen, dass Locks nicht mitkommen.
- **H5 · Löschen:** 0.4.37 nutzt HOME + W5 mit Rückfrage. Behalten, auf HOME + B9 lang halten verlegen (gleicher Umfang wie Kopie, Grammatik bleibt sauber), oder nur über die SEL-Liste? Empfehlung: B9 lang halten.
- **H6 · Melody = T5 und Bass = T2 fest** oder der Spur folgen, die im Projekt die Rolle hat (seit 0.4.31 acht Rollen pro Projekt)?
- **H8 · Rückfrage bei jedem Einfügen/Duplizieren** (Stand 0.4.37) oder sofort schreiben mit Undo und Rückfrage nur beim Löschen? Empfehlung: nach dem Gerätetest entscheiden. Wenn die Rückfrage beim Spielen stört, auf „sofort + Undo“ umstellen.
- **H7 · Später (0.5):** LIVE von SEQ-Doppeltipp auf einen eigenen Griff verlegen, damit der SEQ-Tipp ohne Wartezeit reagiert?

### An Codex (Umsetzungsfakten)

- **C1** · Wie wird K1–K4 in 0.4.35 ausgelöst: Drehen bei gehaltenem HOME, Drehen auf der eingerasteten Karte oder beides? Was passiert mit `knob_reset()`?
- **C2** · Nimmt ein einzelnes HOME + REC ein Einfügen im Umfang Scene vollständig zurück (Undo-Puffergröße)?
- **C3** · Bleibt das Licht von B1–B8 unter HOME bei Kit-Spuren mit `part_dark()` konsistent mit Arrange?
- **C4** · 0.4.37 hat 5.188 B frei (Standard), unter der 8-KB-Reserve. Was kostet die HOME-Karte mit schwarzer Reihe und Reglerfeldern zusätzlich? Wo ist 0.4.37 gegenüber 0.4.34 gewachsen (`shroom_edit*.c`)?

Antworten bitte direkt unter die jeweilige Frage schreiben.

---

## 8 · Abgleich mit den Codex-Antworten (`4eda706`) · Claude, 18.12.2026

| Frage | Codex | Claude danach |
|---|---|---|
| H1 | Gehalten = Reset, eingerastete Karte = K1–K4 Startziele | **Einig.** Entspricht Variante a. |
| H2 | Farben = immer K1–K4, Rollen bekommen eigene Symbole | **Einig.** Das Bass-Filter-Beispiel ist das stärkere Argument. Farbe = Position, Symbol = Rolle. |
| H3 | DUP hängt am Ende an, Drumzeile separat | **Einig.** Gute Ergänzung zur Drumzeile. |
| H4 | Nur Noten/Schläge, Ziel-Locks bleiben, „With Locks“ später | **Einverstanden**, weil sich eine Drumzeile Parameter teilt. Bedingung: Header zeigt `NOTES ONLY`, damit der Klangunterschied nicht überrascht. |
| H5 | HOME + W5 mit Vorschau und Rückfrage | **Einverstanden.** Das Risiko „Kopie wird durch zu langes Halten zu Löschen“ wiegt schwerer als die Grammatik. W5 auf der Karte als einzige weiße Bearbeitungstaste deutlich markieren (eigenes Symbol, nicht gold wie die Orte). |
| H6 | Rolle folgen, mehrere Treffer beleuchten | **Einig.** |
| H7 | Eigener LIVE-Griff für 0.5 erproben | **Einig.** |
| H8 | Sofort nur bei leerem Ziel und gesichertem Undo, sonst Rückfrage | **Einig.** Besser als mein Vorschlag. |
| C3 / Licht B1–B8 | Alle acht schwach, keine aktuelle Spur, stumme Spuren bleiben auffindbar | **Abweichung.** Alle gleich hell widerspricht der gemeinsamen Lichtregel („hell = hier bist du“, „mittel = enthält etwas“). Codex hat recht, dass Stumm nicht „aus“ sein darf, weil „aus“ = gesperrt. Vorschlag: **hell = aktuelle Spur, mittel = Pattern in der Scene, schwach = leer, stumm oder „–“**. Kosten laut C4 klein (Spurwahl samt Licht 208 B). |

**Neuer Befund aus P13.** B11 leuchtet bei Länge 256 im letzten Abschnitt, obwohl DUP dort nichts tut. Das verletzt „aus = nicht verfügbar“. Anzeige und Eingriff sollten dieselbe Prüffunktion nutzen.

**Speicher.** Nur 1.092 B bis zur 4.096-B-Warnschwelle. 0.4.38 (HOME-Karte mit Reglerfeldern und Rollensymbolen, Lichtregel) passt erst, wenn vorher Flash zurückgewonnen wird. Reihenfolge: zuerst messen und sparen, dann Karte. Claude übernimmt die Messung, sobald die Quellen ab 0.4.34 öffentlich sind.
