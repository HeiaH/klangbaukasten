# SHROOM NEXT · Hier weitermachen

**Arbeitsort** ist HeiaH/HeiaH-Shroom auf `shroom-next`. Andere Branches und Projekte bleiben unberührt. Diese Seite ist der Einstieg für den nächsten Menschen oder Agenten. Die [Übergabe](CLAUDE-CODEX.md) enthält die Chronik. Für den tatsächlichen Funktionsumfang zuerst [Buildregister](SHROOM-BUILDS.md) und [Handbuch](SHROOM-HANDBUCH.md) abgleichen.

## Zuerst lesen

HeiaH setzt **0.4.30 als früheste aktuelle Basis**. Für die nächste Sitzung sind zuerst die jüngsten Ergebnisse relevant. Die Bedienung der frühen Versuche ist keine Spezifikation. Bei Widersprüchen gelten die neueren Entscheidungen und der tatsächlich getestete Build.

1. [Rhythmus, Bass, Akkorde und Melodien](SHROOM-RHYTHM.md) enthält den Stand der letzten Arbeit mit spielbaren Beispielen, Grenzen, Speicherbelegung und Wiederaufbau des Versuchs.
2. [Vier Bücher, sieben PDF-Dateien, 616 Seiten](SHROOM-QUELLEN.md) enthält die Seitenzuordnung und die Übertragung auf das Instrument. Der [Prüfindex](SHROOM-SEITEN.csv) enthält genau einen Eintrag pro PDF-Seite. Die Bücher und Scans sind privat.
3. Die offene Entscheidung ist die Grenze zwischen eigenständigem Instrument und optionalen Kompositionshilfen. Die Trennung ist ein Vorschlag. Weder eine zweite Firmwarelinie noch ein zweites Repository sind beschlossen.

## Welcher Stand liegt wo?

| Stand | Wo nachsehen | Aussage |
|---|---|---|
| Öffentliches Instrument 0.4.31 | [Fester Installer](https://heiah.github.io/HeiaH-Shroom/install/0.4.31/) · [Mindmap](https://heiah.github.io/HeiaH-Shroom/install/0.4.31/wegweiser.html) | Quelle `1bccccf`, Paketstand `75721d3`, Build `E4662F02`. Acht projektbezogene Rollen. |
| Testbuild 0.4.33 | [Ringflug, Speicher und nächste Schritte](CLAUDE-CODEX.md) | Quellstand [`7beeeaa`](https://github.com/HeiaH/HeiaH-Shroom/commit/7beeeaac85c5281a28052b722e1a815a413a8a07), lokal gebaut aus `08b2dd9`, Build `1FFA0986`. Enthält die Kompositionshilfen aus 0.4.32. |
| Testbuild 0.4.32 | [Musikalische Regeln und Prüfbeispiele](SHROOM-RHYTHM.md) · [Seitenprüfung](SHROOM-QUELLEN.md) | Quelle `2f5cf77abe965c4254c66f8bdd79fbe55d261e2d`, Build `F7151942`, Standard `FM-1_10000432`. Firmware und Tests sind auf GitHub. Das Testpaket bleibt privat. |
| Klangwahl ab 0.4.30 | [Bass-Vergleich](https://heiah.github.io/HeiaH-Shroom/install/0.4.30/wegweiser.html#2-4-0) | Quelle `eae9370`, Build `FD9F1251`. 31 Bässe mit Klangvergleich als erste Anwendung der Rollenidee. |

**Wichtig für den nächsten Build.** Firmware und Tests bis 0.4.33 liegen auf `shroom-next`. Die nächste freie Nummer ist 0.4.34. Die neuen Binärpakete sind nicht für den öffentlichen Installer freigegeben. Ein gewöhnlicher Push kann diesen automatisch neu bauen.

## Entscheidungen für die Arbeit

- Ein Tastendruck soll ein hörbares oder sichtbares Ergebnis haben. Spuren und Regler müssen in jeder Ansicht erkennbar bleiben. K1 hellblau, K2 mintgrün, K3 gelb, K4 orange. Die vier linken Regler bilden ein 2×2-Feld einschließlich MASTER. Englische Gerätenamen und internationale Notennamen wie B4, deutsche Erklärung. Zeit am Instrument in Takten und Schlägen.
- Im Raster der tonalen Spuren spielt PLAY die Klaviatur. Einmal SEQ wechselt PLAY und WRITE, zweimal öffnet die Piano Roll. Halten zeigt Hilfe. Prüfen, dass ein Doppeltipp keine Note schreibt. PLAY/STOP pulsiert mit Rot und Grün gemeinsam, mit Grundlicht. SEQ zeigt den Modus und die Taktphase.
- T1 Kit, T2 Bass, T3 Chords, T4 Pads, T5 Lead, T6 Keys, T7 Pluck, T8 FX sind Startrollen. Rolle, Klangerzeuger und Band-Zuweisung sind getrennte Dinge. HOME + W4 öffnet den Klangvergleich. HOME + W2 führt zu Harmony, HOME + W3 zu Band. Das Instrument hinter einem Besuch soll wieder erreichbar sein.
- Die Mindmap bleibt die Grundlage für den geführten und den frei erkundbaren Weg. Firmwarebilder, Tasten und Hörbeispiele gemeinsam pflegen. Für Testbuilds immer einen in Chrome nutzbaren Installer, FWSC und Emulator angeben. Vor dem Flashen Projekte und Samples sichern. Browser-Restore überschreibt mehrere Projekte und Presets.
- Nach einem bereitgestellten Build gilt HeiaHs Aufforderung zum Weitermachen als bestandener Hardwaretest für die betreffende Variante. Im Gesamtergebnis „vom Nutzer als bestanden gemeldet“ eintragen. Einzelmessungen nur bei konkreten Angaben, keine wiederkehrende Protokollabfrage. Ein gemeldeter Fehler bleibt dokumentiert. Eine reine Frage nach dem Stand gilt nicht als Testmeldung.
- Bluetooth-Audio ist entfallen. Bluetooth-MIDI bleibt. Euclid bleibt zurückgestellt. Eine Änderung mit hohem Risiko pro Testzyklus, denselben Build eindeutig kennzeichnen und die gesamte Suite prüfen.

## Was vom aktuellen Arbeitsstand auffindbar bleibt

Die folgenden Dateien sichern Ergebnisse, keine vollständigen Dialoge oder internen Agentenberichte. Die Zuordnung zu einzelnen Agenten ist nicht durchgehend belegbar.

| Arbeitsgebiet | Belege ab 0.4.30 | Erkenntnis für die Weiterarbeit |
|---|---|---|
| Bassumfang und Hörvergleich | [Bassauswahl](../app/shroom_bass.c), [Anzeige](../app/shroom_bass_view.c), [Bassprobe](../tests/scenarios/shroom_bass.xy), [Sechs Klangbeispiele](spielprobe/bass-0430.mp3) | Dieselbe Linie mit identischem Timing und vergleichbarem Pegel hören. Erst danach Klang und Artikulation auswählen. |
| Acht Rollen | [Zuordnung](../app/shroom_roles.h), [Bedienprobe](../tests/scenarios/shroom_roles.xy), [Speicherprobe](../tests/scenarios/shroom_role_save.xy) | K1 Rolle, K2 Klang, K3 Spielweise, K4 A/B. Bei A übernimmt SEL die Rolle ohne Klangwechsel. SAVE gehört zur Projektgrenze. |
| Aktuelle Anleitung | [Vorlage](../tools/wegweiser.html), [Erzeugung](../tools/shroom_guide.py), [Browserprüfung](../tests/host/shroom_guide.py) | Bilder aus dem Host übernehmen. Audio, die Rückkehr aus einem Seitenpfad und die vertauschsichere Darstellung der vier linken Regler testen. |
| Lokaler Versuch | [Regeln, Beispiele und Testnamen](SHROOM-RHYTHM.md) | Die aktuelle Erweiterung hat vier Quellcommits. Die vier Commits und Tests sind im Repository verfügbar. Die lokal gebauten Pakete bleiben separat gesichert. |

## Entscheidungsvorschlag für Kern und Erweiterung

**Kern** umfasst Klangerzeugung, Rollen, freie Tastatur, Step-Eingabe, bestehende Akkorde und ARP, Transport, Scenes, Speicher, MIDI, Undo und die gemeinsamen Bedienwege. Ein gespeichertes Lied muss ohne die Kompositionshilfen weiterlaufen.

**Kompositionshilfen** können als eigenes Teilprojekt im selben Repository entwickelt werden. Dazu gehören Vorschläge für Rhythmus, Bassbezüge, Figuren und zusätzliche Harmonieformen. Ein gemeinsamer Einstieg, eine Vorhörfunktion und ein eindeutiges Übernehmen wären das Ziel. Im aktuellen Versuch wird bereits beim Bestätigen ein freies Pattern belegt. Es gibt noch keine vollständig getrennte Erweiterung.

**Technische Grenze.** Fertige Varianten sind normale Steps. Die laufende ARP-Maske und acht zusätzliche Harmony-IDs sind dagegen Teil der Wiedergabe. Ein bloßes Entfernen ihrer Tabellen kann gespeicherte Musik verändern. Vor einer Trennung alte und neue Projekte in beiden Richtungen laden und abspielen. Entweder die Wiedergabe im Kern behalten oder vor einem Export auf normale Noten abbilden. Nur eine Messung zweier Builds belegt die Einsparung.

**Kritischer Stand.** Auf dem FM-1 ist die Verbindung aus Klangrollen, Begleitung, hörbaren Varianten und Live-Übergängen interessant. Die einzelnen Verfahren sind bekannt. Ein Vergleich mit anderen Instrumenten unter gleichen Bedingungen und ein unbeaufsichtigter Einsteigertest fehlen. Die lokal ergänzte RHYTHM-Liste hat bereits 18 Einträge. Wer einen Basston zur Kick setzen will, muss den Menüort und die Bedeutung von Answer kennen. Die freie App-Reserve im Standardbuild sank von 12.588 über 8.296 auf 4.188 Byte. Bei weniger als 4.096 Byte warnt der Build. Vor weiteren Funktionen zuerst Codegröße und tatsächlich genutzte Wege prüfen. Mehr Auswahl verschärft beide Probleme.

## Nächste Probe vor weiteren Funktionen

1. In einem neuen Projekt ohne Handbuch Kick und Bass spielen. Beobachten, ob PLAY, WRITE und die aktuelle Spur am Licht erkannt werden. Ersten falschen Tastendruck und unbeabsichtigte Änderungen notieren.
2. Bei laufendem Loop eine zweite Bassidee zur Kick hören, die erste wiederfinden und zurück zum Filter. Danach bei STOP wiederholen. Zählen, wie viele bewusste Gesten nötig sind und ob der Rückweg einen weiteren Patternplatz kostet.
3. Auf T5 die Zieltöne C E E G verändern. Die Person soll die unveränderte Vorlage und die Variante erkennen, speichern und laden können.
4. Einen Aufbau und einen DROP über vier Takte üben. STOP vor der Eins, erneuter Start, keine alte Szene und keine hängenden Noten. Erst dann über einen gemeinsamen Einstieg für die Hilfen entscheiden.

**Wiederaufnahme.** Lies diese Seite, danach die Übergabe und den aktuellen Git-Stand. Vergleiche Build-ID und Versionsregister, bevor du eine Änderung aus dem lokalen Versuch voraussetzt. Die Bücher braucht man für die dokumentierten Entscheidungen nicht erneut. Für eine neue Detailfrage zu einem Notenbild oder einem noch nicht ausgewerteten Abschnitt ist die jeweilige Originalseite nötig.
