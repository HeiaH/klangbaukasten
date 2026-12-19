# Flash sparen ab 0.4.38 · gemessene Kandidaten

**Claude, 18.12.2026.** Gemessen auf der finalen 0.4.38 (`45fa8d0`, Standard-Release-Build über den Size-Probe-Workflow, Branch `claude/size-probe-0438f`, nicht zum Mergen): **4.784 B App-Flash frei**, 692 B über der Warnschwelle von 4.096 B. Ressourcenregion 88.420 von 90.112 B belegt (**1.692 B frei**). Werkzeuge: `tools/shroom_inventory.py` und ein ELF-Scan nach Zeigertabellen, doppelten Objekten und doppelten Texten (`tools/probe/flash_scan.py` auf dem Probe-Branch).

Bereits ausgereizt: Die UI läuft mit `-Oz` und Machine Outliner, doppelte Texte fasst der Linker schon zusammen (0 B doppelt). Bluetooth-Audio und USB-Host sind schon draußen.

## A · Verlustfrei (keine Funktion fällt weg)

| Nr | Maßnahme | Ersparnis | Risiko | Nachweis |
|---|---|---:|---|---|
| A1 | **Entschieden (HeiaH, 18.12.): Hilfekarten ganz streichen** statt verschieben. Erwartet ca. 1.800 B (Text 1.456 B, Paartabelle 256 B, Code). Ursprünglicher Vorschlag: **Hilfekarten-Text `CARD_TEXT` in die Ressourcenregion** (wie die großen Buchstaben und die 909-Becken). Passt: 1.456 B in 1.692 B frei. | **~1.400 B** | niedrig–mittel. Bis der Installer die Region geschrieben hat, fehlen die Hilfekarten (wie heute die Becken). Danach ist die Region fast voll. | Kartentests, Screenshots der Hilfekarten bytegleich |
| A2 | **Große Namenstabellen als gepackte Texte** statt Zeigerlisten. 132 Tabellen mit zusammen 6.180 B reinen Zeigern (4 B pro Eintrag). Die größten: `ACTION_NAME` 121 Einträge (484 B), `DM_KNOB` 120 (480 B), `EG_KNOB` 60 (240 B), `WORD` und `PAGE_NAME` je 38 (152 B), `DM_NAME`, `pic_drumline.PAD/PAD4` je 30 (120 B). Nur die Top 10 umbauen, mit einer kleinen Hilfsfunktion „n-ter Text“. | **~1.500–2.000 B** (Top 10 = 2.068 B Zeiger, minus Hilfscode) | mittel. Mechanisch, aber viele Aufrufstellen. Nur UI-Tabellen, nichts im Audiopfad. | alle Screenshots und Host-Tests bytegleich |
| A3 | Doppelte CRC-Tabelle (`bu_crc.T` und `smp_crc32_more.T`, je 64 B) | 64 B | niedrig, liegt teils in fm1-base | Backup- und Sampletests |
| A4 | `quick.src`-Kopie bei PASTE/CLEAR sparen (Review R6) | 0 B Flash, ~200 B SRAM | niedrig | `shroom_quick_edit.xy` |

**A1 + A2 zusammen: ca. 3–3,4 KB.** Damit wären es rund 8 KB frei, also genug für Stufe A (Startbild mit Klang) und die Groove-Library mit 8–32 Grooves samt Bediencode.

Nicht empfohlen: `d9_tanh_tab` (802 B) berechnen statt nachschlagen. Das liegt im Audiopfad und muss bitgleich bleiben. Einen DSP-Baustein von `-O2` auf `-Os` setzen spart Flash, kostet aber Rechenzeit am Gerät.

## B · Entscheidung von HeiaH nötig (Funktion fällt weg)

Werte aus der Messung zu 0.4.9 (`docs/SHROOM-049.md`), seither nicht neu gemessen. Ich messe nach, falls einer davon in Frage kommt.

| Nr | Was wegfällt | Ersparnis | Folgen |
|---|---|---:|---|
| B1 | **MIDI-Zeitstempel** (`midi_stamp`) | ~440 B | MIDI-Eingang über USB und Buchse ist um bis zu einen Audioblock ungenauer im Timing. Merkt man beim Einspielen von außen. |
| B2 | **Absturzberichte** (`crash_history`) | ~2.260 B | Bei einem Absturz am Gerät fehlt die Diagnose. Jetzt, wo viele neue Funktionen kommen, würde ich die behalten. |
| B3 | **Bluetooth-MIDI-Geräte verbinden** (`ble_central`) | ~11.900 B | Das FM-1 kann sich nicht mehr selbst mit Bluetooth-Keyboards oder Pads verbinden. Bluetooth-MIDI mit Computer und Handy bleibt. |
| B4 | Selten genutzte SHROOM-Ansichten, z. B. alter Bedienweg über SEL, wenn HOME ihn ersetzt | offen | erst nach dem Gerätetest der HOME-Karte sinnvoll |

## Empfehlung

1. **A1 und A2 zuerst** (Codex baut, Claude prüft bytegleiche Bilder und misst nach). Das reicht für Stufe A und die Groove-Library, ohne eine Funktion zu streichen.
2. **B nur, wenn A nicht reicht.** Wenn überhaupt, dann B1 (klein und spürbar nur bei externem MIDI-Einspielen) vor B3. B2 behalten.

## Review 0.4.38 (Code)

- Host-Build und volle Testsuite auf `45fa8d0` grün, im vollständigen Lauf (nicht nur einzeln).
- Der nur im Einzellauf grüne Test war `lane_loops_test.py`. Das ist **kein wackliger Test**, sondern eine statische Prüfung: Sie verlangt, dass jede neue Stelle mit `NLANE` als geprüft eingetragen wird. `home_filled()` überspringt Spuren ohne Instrument (`l->trk >= NTRK`, also auch Schnittmarken) und ist korrekt eingetragen.
- Kleiner Befund: `home_filled()` wertet nur die Arrange-Stummschaltung (`seq.mute`) aus. Eine am Mixer (GLO) stumme Spur leuchtet unter HOME weiter mittel, obwohl sie nicht zu hören ist. Laut Einigung gehört „stumm“ zu „schwach“. Die Mixer-Stummschaltung (`eng_amix[t] == MIX_MUTE`) zusätzlich prüfen.
