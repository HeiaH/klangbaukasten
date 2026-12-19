# SHROOM · Changelog

Fortlaufende Liste aller Änderungen an SHROOM Next (Branch `shroom-next`), neueste oben. Ausführliche Notizen pro
Version stehen weiterhin in `docs/SHROOM-0xx.md` und bleiben unverändert. Aufbau und Regeln:
[docs/DOCS-STRUCTURE.md](docs/DOCS-STRUCTURE.md).

Jeder Eintrag nennt, soweit bekannt: Commit, Build-ID, Paketkennung, Hardwarestatus pro Variante und den Speicher
(App-Flash frei / SRAM frei) vor und nach der Änderung. „–“ heißt: nicht belegt.

## 0.4.48 · Stabilität beim Projektwechsel und beim Live-Spiel · 8A06850F

[Quellstand b976d3d](https://github.com/HeiaH/HeiaH-Shroom/commit/b976d3d82c618cb326445d8f1a7011f6845c3643) · Standard `FM-1_10000448` · m-card `FM-1_16000448`. Privater Testbuild. Von 0.4.46 direkt auf 0.4.48 wechseln. **0.4.47 ist zurückgezogen.**

- Die Send- und Master-Delays fordern beim Projektwechsel nur die benötigte Speichermenge an. Bei gleicher Belegung dürfen die Effekte weiter ausklingen. So bekommt auch der m-card-Hall nach einem langen Delay wieder Platz.
- Enthält die synchrone Rückkehr von Stutter, Repeat und Echo mit externer MIDI-Clock, den korrigierten Delay-Hinweis und die neuen Tests aus 0.4.47. Bedienung, Projektformat und Ressourcen bleiben wie in 0.4.46.
- App-Flash frei gegenüber 0.4.46 bei Standard 8.980 → 8.900 B und bei m-card 11.872 → 11.788 B. Über der 8-KiB-Reserve bleiben 708 bzw. 3.596 B. SRAM unverändert bei 33.040 bzw. 32.792 B.

Alle 291 lokalen Standard-Testgruppen und die m-card-Suite bestanden. Der FM-1-Test von 0.4.48 steht aus.

## 0.4.47 · Zurückgezogen · ACE0EB26

[Quellstand 15468e6](https://github.com/HeiaH/HeiaH-Shroom/commit/15468e61708334165eca7d305b8d2a966abaac0d) · Standard `FM-1_10000447` · m-card `FM-1_16000447`. 0.4.46 Standard ist von HeiaH freigegeben. 0.4.47 verfehlt in einer von 291 Standard-Testgruppen die PCM-Referenz für eine Akkordkette. Der Fehler ist in 0.4.48 korrigiert.

- Beim Projektwechsel geben die beiden Send-Effekte und der Master die alte Delay-Belegung frei. So kann der Hall auf der m-card beim erneuten Laden wieder seinen Speicher bekommen.
- Wenn ein langsames Tempo die Delay-Zeit begrenzt, empfiehlt das Display jetzt **RAISE TEMPO**. Bei belegtem Effektspeicher erscheint **REMOVE AN FX**.
- Bei externer MIDI-Clock kehren **Stutter, Repeat und Echo** im synchronen Modus zur richtigen Position und zum richtigen Pattern-Durchlauf zurück. DRIFT behält die gewollte Verschiebung. Bedienung, Projektformat und Klangalgorithmen bleiben gleich.

| Variante | Flash frei 0.4.46 → 0.4.47 | Über 8.192 B | SRAM frei, beide |
|---|---:|---:|---:|
| Standard | 8.980 → 8.908 B | 716 B | 33.040 B |
| m-card | 11.872 → 11.800 B | 3.608 B | 32.792 B |

## 0.4.46 · UPKR · Privater Testbuild · 710548AF

[Quellstand f250462](https://github.com/HeiaH/HeiaH-Shroom/commit/f2504625c83c0101fb0217642404707ced161e7c) · Standard `FM-1_10000446` · m-card `FM-1_16000446`. Der FM-1 entpackt beim Einschalten den RAM-Code und die initialisierten Daten mit UPKR und prüft beide per CRC16. Musikcode, Bedienung, Projektformat, Ressourcen und Compiler bleiben unverändert.

| Frei in Byte | LZMA | UPKR | Gewinn | Über 8.192 B | SRAM frei, beide |
|---|---:|---:|---:|---:|---:|
| Standard | 8.272 | 8.980 | **+708** | 788 | 33.040 |
| m-card | 11.132 | 11.872 | **+740** | 3.680 | 32.792 |

Boot- und Pakettests, alle 290 Gruppen der Standard-Suite und die m-card-Tests sind bestanden. HeiaH hat Standard per „weiter“ freigegeben. Für die m-card liegt keine separate Rückmeldung vor. Details und Reihenfolge stehen in [CLAUDE-CODEX.md](docs/CLAUDE-CODEX.md).

## 0.4.45 · Live Harmony · Privater Testbuild · 4079E5D8

[Quellstand 3f3ea66](https://github.com/HeiaH/HeiaH-Shroom/commit/3f3ea66ea31c216063844d6684df0d3181deae6a) · Standard `FM-1_10000445` · m-card `FM-1_16000445`. Messung und Simulation, Gerätetest offen.

- ARP halten und eine der ersten acht weißen Tasten antippen. Im Stand erklingt der Akkord sofort. Während PLAY gewinnt die letzte Wahl vor der nächsten Eins. Der gewählte Dreiklang bleibt auch über STOP, PLAY und Scene-Wechsel erhalten.
- Zum Lösen ARP halten und die helle Taste erneut antippen. Die Folge läuft im Hintergrund weiter. Der Wiedereinstieg erfolgt an der nächsten Taktgrenze an der aktuellen Songposition.
- ARP kurz öffnet Players. Step zuerst und dann ARP behält die Step-Tricks. SEQ + ARP öffnet weiterhin CHORD LEARN.
- LIVE HOLD ist flüchtig. Projektwechsel oder Neustart verwerfen die Auswahl. REC zeichnet diese Wechsel in dieser Version nicht auf. Projektformat und Ressourcen bleiben wie in 0.4.44.

| Frei in Byte | Flash vorher | Flash jetzt | SRAM vorher | SRAM jetzt |
|---|---:|---:|---:|---:|
| Standard | 9.852 | 8.272 | 33.072 | 33.040 |
| m-card | 12.600 | 11.132 | 32.792 | 32.792 |

## 0.4.44 · Akkordquellen und gespeicherte Griffe · Privater Testbuild · B17E185A

[Quellstand 21d5bbb](https://github.com/HeiaH/HeiaH-Shroom/commit/21d5bbb859532179d2282ac4b9c628aa59d5dbbd) · Standard `FM-1_10000444` · m-card `FM-1_16000444`. Hardwaretest am FM-1 steht aus.

- SAVE behält pro Spur die Quelle und bis zu acht gelernte Töne samt diatonischer oder chromatischer Verschiebung. Auch deaktivierte Griffe lassen sich nach dem Neustart mit K3 zurückholen.
- K4 SOURCE bietet AUTO, SCALE, FIXED und LEARN. Bei tonalen Spuren mit neu eingeschaltetem STRUM und ARP mit KEYS chords folgt AUTO dem Conductor. Die gespielte Taste bestimmt die Lage. Vorhandene Projekte behalten ihre Einstellung.
- HOME + W2, Stufe antippen, andere Spur wählen. Im Stand endet der Ton beim Loslassen und die Harmonie bleibt zum Ausprobieren verfügbar. PLAY verwirft diese Referenz. Sie wird nie gespeichert.
- Ohne neue Daten bleibt das Speicherformat von 0.4.43 erhalten. Mit neuen Daten kommt ein einziger optionaler HG01-Anhang hinzu (96 B).
- **Vor dem Rückwechsel Backup exportieren.** 0.4.43 entfernt HG01 beim Speichern. Bei Builder-Folgen über Scene 20 kann 0.4.43 mit HG01 alle lokalen Folgen übergehen. Für den Rückweg die Sicherung aus 0.4.43 aufbewahren. Alte, nie gespeicherte Griffe sind nicht wiederherstellbar.

| Frei in Byte | Flash vorher | Flash jetzt | SRAM vorher | SRAM jetzt |
|---|---:|---:|---:|---:|
| Standard | 11.896 | 9.852 | 33.136 | 33.072 |
| m-card | 14.688 | 12.600 | 32.888 | 32.792 |

## In Entwicklung · Bedienung

**Nach 0.4.38, noch kein Release.** Die 29 allgemeinen Hilfekarten entfallen. Auf Steps weist `HOME map` auf die Übersicht hin. SEQ-Hilfe und Mixer-Griffe bleiben. Eine unbenutzte Funktionstaste löst nach langem Halten beim Loslassen keinen Tipp aus. PLAY startet und stoppt weiter direkt beim Drücken. Unter HOME leuchten im Mixer stummgeschaltete Spuren schwach, auch wenn sie nur Automation enthalten. Die aktive Spur bleibt hell.

Kompakte Bezeichnungen für Drum-Regler und die entfernte Hilfe erhöhen im Standard-Messbuild den freien App-Flash von 4.784 auf 9.136 B. m-card hat 11.316 B frei. [Messung und Prüfungen](docs/CLAUDE-CODEX.md).

[Gesamtreview 0.5.0](docs/SHROOM-050-REVIEW.md) mit [Symbolsuche](https://heiah.github.io/HeiaH-Shroom/heimweg.html#finden), [20-Takte-Probe](docs/SHROOM-050-SONG.md), Messungen zur Aufnahme über Scene-Grenzen und zum Projektwechsel. [Bedienplan](docs/SHROOM-050-MASTERPLAN.md) mit Tasteninventar, Tonweg, Übergängen und [interaktiver FM-1-Probe](https://heiah.github.io/HeiaH-Shroom/heimweg.html). Neue Host-Diagnosen für Navigation und eine nach STOP erhaltene Scene-Vormerkung. Die ursprüngliche Untersuchung bezieht sich auf 0.4.26.

## 0.4.33 · Ringflug · Privater Testbuild · 1FFA0986

Quellstand [`7beeeaa`](https://github.com/HeiaH/HeiaH-Shroom/commit/7beeeaac85c5281a28052b722e1a815a413a8a07) auf `shroom-next`. Der private Build stammt aus dem lokalen Commit `08b2dd9` mit identischen Firmware- und Testdateien. [Ringflug](app/shroom_splash.c) ersetzt die bisherige Startanimation. Die Kamera steigt unter dem vorderen Hut auf und schwenkt in die Draufsicht. Im Ring stehen 39 Pilze. Die vier Lichtpunkte unter dem Logo entsprechen K1 bis K4. Oben in der Mitte erscheint die Version. [Bedienung und musikalischer Funktionsumfang](docs/SHROOM-RHYTHM.md) bleiben auf dem Stand von 0.4.32. Kein öffentlicher Release.

| Variante | Paket | App-Flash frei in B, 0.4.32 → 0.4.33 | SRAM frei in B |
|---|---|---|---|
| Standard | FM-1_10000433 | 8296 → 4188 | 34048 |
| m-card | FM-1_16000433 | 10304 → 6196 | 33728 |

Die C-Zeichnung rendert 37 Einzelbilder in vier Streifen von 240 × 60 Pixeln. Die erste Projektion jedes Hutpunkts kann für die benachbarten Flächen wiederverwendet werden. Die Mindestdauer beträgt rund 1,88 Sekunden inklusive Schlussbild. [Host-Szenario](tests/scenarios/shroom_garden.xy) und [Bildprüfungen](tests/host/shroom_views.py) vergleichen den letzten Frame mit dem Boot-Ausgang und prüfen Wachstum, Ring und Schriftzug. Die tatsächliche Bildrate, der Kaltstart und die USB-Übertragung sind am Gerät noch unbestätigt.

## 0.4.32 · Lokaler Versuch · F7151942

Quelle `2f5cf77`. [Ergebnisse und Bedienung](docs/SHROOM-RHYTHM.md). Öffentlicher Installer bleibt auf seinem bisherigen Stand. Die Kompositionshilfen sind noch fest in diesem Testbuild enthalten.

| Variante | Paket | Flash frei in B, 0.4.31 → 0.4.32 | SRAM frei in B |
|---|---|---|---|
| Standard | FM-1_10000432 | 12588 → 8296 | 34808 → 34776 |
| m-card | FM-1_16000432 | 14624 → 10304 | 34528 → 34496 |

## 0.4.31 · Rollen pro Projekt · E4662F02

Quelle `1bccccf`. Beide Gerätetests offen.

| Variante | Paket | Flash frei in B, 0.4.30 → 0.4.31 | SRAM frei in B |
|---|---|---|---|
| [Standard](docs/hardware-tests/0.4.31-standard.md) | FM-1_10000431 | 14428 → 12588 | 34816 → 34808 |
| [m-card](docs/hardware-tests/0.4.31-mcard.md) | FM-1_16000431 | 16392 → 14624 | 34528 → 34528 |

- HOME + W4 öffnet den A/B-Vergleich mit elf Drumkits oder sieben frei wählbaren Synth-Rollen. K1 wechselt die Rolle, SELECT die Bassgruppe.
- PRESETS auf der Synth-Engine-Seite sucht über Engines hinweg. EDIT + PRESETS bleibt in der Engine. In Steps öffnet SEQ + PRESETS die Vorschau.
- SEL auf A übernimmt nur eine geänderte Rolle. SEL auf B übernimmt auch den Sound. SAVE sichert die Rollen mit dem Song. Bestehende Projekte behalten ihre Klänge und bekommen die Spurvorgaben beim Öffnen der Auswahl.
- [Übung mit Displaybildern](docs/wegweiser.html#2-5-0) und [Handbuch](docs/SHROOM-HANDBUCH.md#rollen-pro-projekt).

## 0.4.30 · Bass · FD9F1251

Quelle `eae9370`. Beide Gerätetests offen.

| Variante | Paket | Flash frei in B, 0.4.29 → 0.4.30 | SRAM frei in B |
|---|---|---|---|
| [Standard](docs/hardware-tests/0.4.30-standard.md) | FM-1_10000430 | 17096 → 14428 | 34832 → 34816 |
| [m-card](docs/hardware-tests/0.4.30-mcard.md) | FM-1_16000430 | 19156 → 16392 | 34544 → 34528 |

- HOME + W4 öffnet 31 Werksbässe in sechs Klanggruppen. K3 wählt die Spielweise. K4 vergleicht die eigene Spur mit der Vorschau. SEL übernimmt, HOME kehrt zurück. Die Aufnahme ist während des Vergleichs gesperrt.
- Die Mindmap enthält eine Übung mit sechs Hörbeispielen. Projektformat, Zeitraster und Syntheseverfahren bleiben gleich.

## 0.4.29 · SEQ und Drum Grid · 6CAC4E7B

Quelle `7f97477`. Die Gerätetests sind für beide Varianten offen.

| Variante | Paket | Flash frei in B, 0.4.28 → 0.4.29 | SRAM frei in B |
|---|---|---|---|
| [Standard](docs/hardware-tests/0.4.29-standard.md) | FM-1_10000429 | 17100 → 17096 | 34832 |
| [m-card](docs/hardware-tests/0.4.29-mcard.md) | FM-1_16000429 | 19264 → 19156 | 34544 |

- SEQ einmal wechselt in tonalen Steps und Feel zwischen PLAY und WRITE. SELECT blättert zwischen beiden Seiten und behält den Modus bei. Der Doppeltipp öffnet die Live-Ansicht. Halten zeigt die Hilfe.
- Eine blaue Klaviatur mit Tonart und ein oranger Stift unterscheiden PLAY und WRITE. Die Miniatur entfällt im Drum-Step-Raster. In LIVE PADS bleibt sie bei genügend Platz sichtbar.
- Die Hörprobe bleibt im Browser. Die Klangerzeugung und das Projektformat sind unverändert.

## 0.4.28 · HOME am Gerät · CFEC1E78

Quelle `143e804`. Gerätetests für beide Varianten offen.

| Variante | Paket | Build | Flash frei in B, 0.4.27 → 0.4.28 | SRAM frei in B, 0.4.27 → 0.4.28 |
|---|---|---|---|---|
| [Standard](docs/hardware-tests/0.4.28-standard.md) | FM-1_10000428 | CFEC1E78 | 20168 → 17100 | 34952 → 34832 |
| [m-card](docs/hardware-tests/0.4.28-mcard.md) | FM-1_16000428 | CFEC1E78 | 22492 → 19264 | 34664 → 34544 |

- [HOME](docs/SHROOM-HANDBUCH.md#home-als-schnellzugriff) kann einrasten. Nach dem Loslassen sucht SELECT nach Bildern. Die passende Taste pulsiert im Takt. Während HOME gehalten wird, bleibt SELECT beim Tempo.
- W2 mit HOME öffnet Harmony, W3 mit HOME öffnet Band. HOME + W1 geht einen Sprung zurück. Die letzten vier Positionen einschließlich Ausgangsseite bleiben abrufbar. Ein gehaltener Instrumententon bleibt bis zum Loslassen bei seiner Spur.
- HOME unterbricht einen noch offenen SAVE-Griff. Auf der eingerasteten Karte lösen SAVE und REC keine Aktionen aus. Latch erhält ein Ringsymbol. Der [Wegweiser](docs/wegweiser.html#0-4-0) zeigt den Weg mit echten Displaybildern.

## 0.4.27 · Aufnahme, Transport und Akkorde · B6198016

Quelle `7803be8`. [Standard](docs/hardware-tests/0.4.27-standard.md) FM-1_10000427 mit 20 168 B Flash und 34 952 B SRAM frei. [m-card](docs/hardware-tests/0.4.27-mcard.md) FM-1_16000427 mit 22 492 B Flash und 34 664 B SRAM frei. Gegenüber 0.4.26 belegen beide Varianten 304 B mehr Flash. Der freie SRAM bleibt gleich. Gerätetests offen.

- REC schließt eine über den Wechsel gehaltene Note im ursprünglichen Pattern ab. „–“ schützt das verborgene P1 auch beim Aufnahmestart.
- STOP verwirft vorher vorgemerkte Scene-Wechsel einschließlich DROP. Eine neue Auswahl nach STOP bleibt gültig. Das gilt auch bei MIDI Stop und sofortigem Start oder Continue.
- Beim Laden oder Anlegen eines Projekts werden gelernte Griffe und Latch zurückgesetzt. Speichern und Wechseln der Spur behalten den Griff.
- Harmony und Vorhören können denselben Ton auf derselben Synth-Spur getrennt loslassen. Die Anzeige und die Belegung der Tasten bleiben wie bisher.

## 0.4.26 · Tension und Resolve · 945148CD

Quelle `3875fa0`. [Standard](docs/hardware-tests/0.4.26-standard.md) FM-1_10000426 mit 20 472 B Flash und 34 952 B SRAM frei. [m-card](docs/hardware-tests/0.4.26-mcard.md) FM-1_16000426 mit 22 796 B Flash und 34 664 B SRAM frei. Gerätetests offen.

Zwei optionale Matrixziele 114 und 115. Bestehende Belegungen bleiben erhalten. K2 links ab DrFilt für Resolve, zweimal links für Tension. [Mindmap](docs/wegweiser.html#5-5-0) und B3y zeigen den Versuch. Tension wirkt beim Akkordwechsel. Resolve ab 50 löst auf der nächsten Eins einen Takt zur lokalen Tonika auf. Scene-Wechsel haben Vorrang. Bitte bei DROP und manueller Auflösung auf Timing und sauberes Ende der Noten achten.

## 0.4.25 · Gerätetest offen · Build C1BEDF62

- Quelle `fa09e42`. [Standard](docs/hardware-tests/0.4.25-standard.md) FM-1_10000425 mit 20 872 B Flash und 34 952 B SRAM frei. [m-card](docs/hardware-tests/0.4.25-mcard.md) FM-1_16000425 mit 23 188 B Flash und 34 664 B SRAM frei.
- [Band](docs/SHROOM-HANDBUCH.md#band) im Conductor. Smart Bass, sechs Lagen, vier Oktaven im Display und pro Scene Keep, Slot, Chain oder Stop. Einstellungen über den optionalen HB01-Zusatz. Bestehende Projekte starten mit Bass off, Auto und Keep.
- #25 korrigiert die Scene-Quantisierung für Achteltakte. Auch die Beat-Anzeige in Arrange berücksichtigt die Taktart.
- [Interaktive Anleitung](docs/wegweiser.html#3-7-0) mit Hörbeispiel, [Installer](https://heiah.github.io/HeiaH-Shroom/install/0.4.25/) und [Offline-Paket](docs/downloads/SHROOM-0.4.25-standard.zip).

## 0.4.24 · Gerätetest offen · Build B1716086

- Quelle `05f3dc6`. [Standard](docs/hardware-tests/0.4.24-standard.md) FM-1_10000424 mit 23 380 B Flash und 35 080 B SRAM frei. [m-card](docs/hardware-tests/0.4.24-mcard.md) FM-1_16000424 mit 25 752 B Flash und 34 760 B SRAM frei.
- [Harmony](docs/SHROOM-HANDBUCH.md#harmony-conductor) im Conductor verbindet bis zu acht Folgen. 19 Stilfolgen, acht Übergänge, hörbare Akkorde auf einer Synth-Spur, Follow und ein eigener Befehl für den Tonartwechsel. Das Projekt speichert belegte Ketten in HC01.
- [Wegweiser](docs/wegweiser.html#3-4-0) mit FM-1-Ansichten und Hörbeispiel. [Offline-Paket](docs/downloads/SHROOM-0.4.24-standard.zip).

## 0.4.23 · Hardwaretest Standard erfolgt, m-card offen · Build DAA28426

- Quelle `840ab33`. [Standard](docs/hardware-tests/0.4.23-standard.md) FM-1_10000423 mit 29 528 B Flash und 35 208 B SRAM frei. [m-card](docs/hardware-tests/0.4.23-mcard.md) FM-1_16000423 mit 31 904 B Flash und 34 888 B SRAM frei.
- #24 schützt P1 bei deaktivierter Scene-Spur. Arrange bietet zusätzlich Beat und Raster von zwei oder vier Takten. KEY GLOW steuert das Grundlicht. HOME dimmt nicht verfügbare Aktionen.
- PRESETS warnt nach Parameteränderungen beim Durchblättern. Nach kurzer Pause erneut drehen bestätigt den Wechsel. [Offline-Paket](docs/downloads/SHROOM-0.4.23-standard.zip).

## 0.4.22 · Hardwaretest offen · Build 45920724

- Quelle `0d5861e`. [Standard](docs/hardware-tests/0.4.22-standard.md) FM-1_10000422, freier Flash / SRAM in Byte 32188 / 35208 → 30292 / 35208. [m-card](docs/hardware-tests/0.4.22-mcard.md) FM-1_16000422, 33988 / 34952 → 32672 / 34952.
- [HOME halten](docs/SHROOM-HANDBUCH.md#home-als-schnellzugriff) zeigt die beleuchteten Schnellzugriffe. Separate Ansicht für große Schrift. Drehzeiger bei kurzen Parameterwerten in normaler Schrift.
- Conductor-Skalenlicht in PLAY und LIVE KEYS. SPORE mit Bestätigung und Undo für eine zufällige Klangvariante.

## 0.4.21 · Hardwaretest offen · Build 799EC5A1

- Quelle `9447920`, base `72e48cb`. [Standard](docs/hardware-tests/0.4.21-standard.md) FM-1_10000421, freier Flash / SRAM in Byte 28528 / 35848 → 32188 / 35208. [m-card](docs/hardware-tests/0.4.21-mcard.md) FM-1_16000421, 30192 / 35560 → 33988 / 34952.
- 17 editierbare Akkordvorlagen über SELECT, No Pattern mit Live-Eingabe, CLEAR pro Drum-Sound, korrigierte Break-Auswahl und Shared Pump.
- Plate-Ausklang, Phaser jet/deep mit Sync, USB/TRS Song Position Pointer und Warnungen beim Installationswechsel. Ältere Firmware kann „–“ als P1 abspielen.
- DSP-Code zusammengeführt. Die Compileroptionen bleiben unverändert. [Übergabe und Hinweise](docs/CLAUDE-CODEX.md).

## 0.4.20 · Hardwaretest offen · Build E9C67961

- Gerätebuild aus `dcee5cc`, Paket `FM-1_10000420`. Freier App-Flash / freies SRAM in Byte gegenüber 0.4.19 bei [Standard](docs/hardware-tests/0.4.20-standard.md) 29708 / 35848 → 28528 / 35848 und [m-card](docs/hardware-tests/0.4.20-mcard.md) 31784 / 35560 → 30192 / 35560.
- Im Step-Editor bis zu vier Töne einzeln antippen, vorhören und wieder entfernen. Bereits gesetzte Töne erscheinen beim Öffnen.
- Akkordnamen für gelernte Griffe im Raster und zusätzliche Grifftöne in LIVE KEYS. [Anleitung](docs/SHROOM-HANDBUCH.md#akkord-direkt-im-step-bearbeiten).

## 0.4.19 · Hardwaretest offen · Build 086C1544

- Gerätebuild aus `e1e555c`. [Standard](docs/hardware-tests/0.4.19-standard.md) hat 29708 Byte App-Flash und 35848 Byte SRAM frei, [m-card](docs/hardware-tests/0.4.19-mcard.md) 31784 und 35560 Byte. Gegenüber 0.4.18 belegt die Firmware 388 bzw. 428 Byte mehr Flash. Der freie SRAM bleibt gleich.
- Breitere Reglerfelder für große Schrift. Der USB-Audiotest wechselt auf der tonalen Spur in WRITE. Ein neuer Test wertet den USB-MIDI-Mitschnitt aus und prüft das erneute Anschlagen derselben Taste.

- Fix: Ein Arp-Ton blieb bei laufendem Beat für immer hängen, wenn man die Tasten genau dann losließ, als die Engine den nächsten Arp-Ton schon vorausgeplant hatte (oft am Taktwechsel bemerkt). Ein live gesendetes Note-Off streicht jetzt das noch wartende Note-On aus der Look-ahead-Warteschlange (`app/engine.c`, auch für MIDI-Out). Test: `tests/scenarios/shroom_arp_stuck.xy`. Der Fehler stammt aus LOOM-8.
- MIDI-Out zum Arp-Fix nachgeschärft (Codex' Prüffrage): Das wartende MIDI-Note-On wird nur noch zusammen mit dem gestrichenen Synth-Ton verworfen. Ein Step-Ton gleicher Tonhöhe, der zufällig im selben Block wie das Loslassen einer Taste startet, geht jetzt wieder per MIDI raus und endet sauber. Tests: `shroom_arp_midi.xy`, `shroom_arp_stuck.xy` prüft jetzt auch die MIDI-Leitung (Host-Erwartungen `wireon`/`wireons`).

## 0.4.18 · Hardwaretest offen · Build 9A426A4B

- SEQ + ARP öffnet [CHORD LEARN](docs/SHROOM-HANDBUCH.md#chord-learn--einen-griff-mit-einer-taste-spielen) aus PLAY, WRITE und LIVE KEYS. Pro tonaler Spur lassen sich zwei bis acht Töne mit der ersten Taste als Bezugston lernen. Der flüchtige Griff folgt der Conductor-Skala oder festen Halbtonabständen und gilt auch für einstimmige Steps. Das Projektformat bleibt unverändert.
- Gerätebuild aus `9a2b512`. [Standard](docs/hardware-tests/0.4.18-standard.md) hat 30.096 Byte App-Flash und 35.848 Byte SRAM frei, [m-card](docs/hardware-tests/0.4.18-mcard.md) 32.212 und 35.560 Byte. Gegenüber 0.4.17 belegt die Firmware 2.084 bzw. 1.680 Byte mehr Flash und jeweils 128 Byte mehr SRAM.

## 0.4.17 · Hardwaretest offen · Build EEA5FAA6

- PLAY/STOP pulsiert bei aktivem Licht mit beiden Dioden gleichzeitig zwischen voller und niedrigster Helligkeit. Das gilt auch bei Pause und Aufnahme. Die vier Helligkeitsstufen von SEQ bleiben erhalten.
- Gerätebuild aus `51c006a`. [Standard](docs/hardware-tests/0.4.17-standard.md) hat 32.180 Byte App-Flash und 35.976 Byte SRAM frei, [m-card](docs/hardware-tests/0.4.17-mcard.md) 33.892 und 35.688 Byte. Gegenüber 0.4.16 belegt die Firmware 4 bzw. 8 Byte mehr Flash. Der freie SRAM bleibt gleich.

## 0.4.16 · Hardwaretest offen · Build CFFECDE4

- Gerätebuild aus `90a3080`. [Standard](docs/hardware-tests/0.4.16-standard.md) hat 32.184 Byte App-Flash und 35.976 Byte SRAM frei, [m-card](docs/hardware-tests/0.4.16-mcard.md) 33.900 und 35.688 Byte. Gegenüber 0.4.15 belegt die Firmware 1.080 bzw. 1.060 Byte mehr Flash. Der freie SRAM bleibt gleich.
- Tonale Spuren starten im 16-Step-Raster mit PLAY. SEQ allein 500 ms halten wechselt zwischen PLAY und WRITE. Die Linie zwischen den Reihen zeigt den Fortschritt. Der Doppeltipp öffnet weiterhin LIVE KEYS. Die Piano Roll zeigt gedrückte und gelatchte Töne.
- PLAY/STOP zeigt den Beat auch bei Pause. SEQ leuchtet in WRITE konstant und wird in PLAY pro Takt in vier Stufen dunkler.

## 0.4.15 · Hardwaretest offen · Build 102BCE11

- Gerätebuild aus `e554134`. Freier App-Flash und SRAM bei [Standard](docs/hardware-tests/0.4.15-standard.md) 33.264 und 35.976 Byte, bei [m-card](docs/hardware-tests/0.4.15-mcard.md) 34.960 und 35.688 Byte. Gegenüber 0.4.14 belegt die Anzeige 1.036 bzw. 912 Byte mehr Flash. Der freie SRAM bleibt gleich.
- Die Drumspur zeigt elf Symbole in Tastenreihenfolge und bei Platz eine Mini-Klaviatur. Der Emulator trägt die Instrumente über den schwarzen Tasten. Die [Drumleiste](docs/drumleiste.html) lässt sich auf die eigene Tastaturbreite skalieren.

## 0.4.14 · Hardwaretest offen · Build 04D8199E

- Gerätebuild aus `b6936af`. Freier App-Flash und SRAM bei [Standard](docs/hardware-tests/0.4.14-standard.md) 34.300 und 35.976 Byte, bei [m-card](docs/hardware-tests/0.4.14-mcard.md) 35.872 und 35.688 Byte. Gegenüber 0.4.13 belegt die Anzeige 1.072 bzw. 1.048 Byte mehr Flash. Der freie SRAM bleibt gleich.
- [Vier Reglerfarben](docs/img/shroom-caps.gif) und ein bis vier Punkte kennzeichnen die belegten Reglerfelder. Der Rahmen folgt dem zuletzt gedrehten Regler. Steps, Latch und Throws haben bei normaler Schrift zusätzliche Symbole. Der Emulator zeigt die passenden Kappen. Groove und Matrix-Depth zeigen die Richtung ab der Mitte.

## 0.4.13 · Hardwaretest offen · Build 6AF35199

- Gerätebuild aus `fd911e5`. Freier App-Flash und SRAM bei [Standard](docs/hardware-tests/0.4.13-standard.md) 35.372 und 35.976 Byte, bei [m-card](docs/hardware-tests/0.4.13-mcard.md) 36.920 und 35.688 Byte. Gegenüber 0.4.12 belegt der Startbildschirm 1.896 bzw. 1.908 Byte mehr Flash. Der freie SRAM bleibt gleich.
- [Startanimation](docs/img/shroom-0.4.13.gif) mit 19 Bildern, eigenem SHROOM-Schriftzug, leuchtendem Hauptpilz und 27 weiteren Pilzen. Die Firmware zeichnet die Szene in 60 Zeilen hohen Streifen. Die GIF-Vorschau hält das Schlussbild länger fest. Das Tempo am Gerät hängt vom Displaytransfer ab.

## 0.4.12 · Hardwaretest offen · Build AA51EF3B

- Gerätebuild aus `10ebf30`. Freier App-Flash und SRAM bei [Standard](docs/hardware-tests/0.4.12-standard.md) 37.268 und 35.976 Byte, bei [m-card](docs/hardware-tests/0.4.12-mcard.md) 38.828 und 35.688 Byte. Gegenüber 0.4.11 belegt die Anzeige 424 bzw. 420 Byte mehr Flash. Der freie SRAM bleibt gleich.
- Auf Throws erscheinen die summierten Änderungen pro Ziel. Gleichen sich zwei Zeilen aus, verschwindet das Ziel. Bei offenem WEAVE-Gate bleibt die Gate-Anzeige sichtbar. „Also row“ verweist auf die nächste Zeile mit derselben Quelle.

## 0.4.11 · Hardwaretest offen · Build 14F0BD2A

- Gerätebuild aus `f1db1e2`. Freier App-Flash und SRAM bei [Standard](docs/hardware-tests/0.4.11-standard.md) 37.692 und 35.976 Byte, bei [m-card](docs/hardware-tests/0.4.11-mcard.md) 39.248 und 35.688 Byte. Gegenüber 0.4.10 kostet die Anzeige 1.604 bzw. 1.608 Byte Flash. Der freie SRAM bleibt gleich.
- Throws zeigt die gedrückten Tasten, Effektnamen, das WEAVE-Gate und die Beats bis zum Scene-Wechsel. Bei gehaltener CANCEL-Taste erklärt die Matrix die ausgewählte Zeile einschließlich Only, Gate und Schwellenwerten. Die Bedienung bleibt gleich.

## 0.4.10 · Hardwaretest offen · Build 1C8F4212

- Gerätebuild aus `95f814a`. Freier App-Flash und SRAM bei [Standard](docs/hardware-tests/0.4.10-standard.md) 39.296 und 35.976 Byte, bei [m-card](docs/hardware-tests/0.4.10-mcard.md) 40.856 und 35.688 Byte. Gegenüber 0.4.9 sind 184 bzw. 188 Byte mehr Flash frei.
- Die interaktive [Throws-Übersicht](https://heiah.github.io/HeiaH-Shroom/throws/) ergänzt das Handbuch im Browser.

### Drum-Tabelle gekürzt (Claude, nach Codex' Versuch aus docs/SHROOM-048.md) · nicht im Gerätebuild 0.4.9
- `app/dsp/d909.c`: Die tanh-Tabelle der 909-Modelle endet bei Index 400. Ab dort stand in allen 113 restlichen Einträgen 65535; der Code liefert dafür jetzt direkt 1.0f. 65535 × (1/65535.0f) ist in einfacher Genauigkeit exakt 1.0f, daher ist das Ergebnis bitgleich.
- **Prüfung:** `d9_tanh` alt gegen neu für alle 4.278.190.082 nicht-NaN-Float-Eingaben verglichen: 0 Abweichungen. Alle 168 Host-Szenarien (WAV, PNG, Ausgaben) bytegleich mit `shroom-next`.
- **Speicher Standard** (PR-CI, Release-Build, gemessen gegen 0.4.8 vor dem Wegfall von Bluetooth-Audio): App 595.116 → 594.928 B, Flash frei 2.832 → 3.020 B (+188 B), SRAM frei 3.576 B unverändert.
- **Speicher m-card:** App 687.736 → 687.540 B, Flash frei 4.420 → 4.616 B (+196 B), SRAM frei 3.336 B unverändert.
- Musikalisches Verhalten unverändert.

## 0.4.9 · Hardwaretest offen · Build 62F48111

- Quellstand `abe430c`. Freier App-Flash und SRAM im Gerätebuild [Standard](docs/hardware-tests/0.4.9-standard.md) 39.112 und 35.976 Byte, bei [m-card](docs/hardware-tests/0.4.9-mcard.md) 40.668 und 35.688 Byte.

- Standard und m-card verzichten auf Bluetooth-Audio. Bluetooth-MIDI mit Rechner oder Smartphone sowie die direkte Verbindung zu MIDI-Keyboards und Controllern bleiben verfügbar. USB-Audio bleibt erhalten.

## 0.4.8 · Hardwaretest offen · Build AE16F29F

Gerätebuild aus `6923b4a`. Standard hat 2840 Byte freien App-Flash, m-card 4436 Byte. Das freie SRAM ist gegenüber der Vorschau unverändert. Die Paketkennungen entsprechen denen der Vorschau. Die Geräteversion zeigt `SHROOM 0.4.8` ohne Suffix.

### Vorschau A8870379

- **Commits:** a359489, 6a0ac4c (Codex) · **Kennung:** FM-1_10000408 (Standard), FM-1_16000408 (m-card)
- **Hardware:** nicht geflasht. Gerätereferenz bleibt 0.4.7b.
- **Speicher Standard** (0.4.7b → 0.4.8-next): App 595.112 → 595.116 B, Flash frei 2.836 → 2.832 B, SRAM frei 3.576 B (davon 1.520 B Reserve) unverändert. Löst die Flash-Warnung des Budgets aus.
- **Speicher m-card:** App 687.736 B, Flash frei 4.420 B, SRAM frei 3.336 B (davon 600 B Reserve).
- Musikalisches Verhalten unverändert: 1.603 DSP-Prüfsummen identisch mit 0.4.7b. Am Gerät ändert sich nur das Startbild, es zeigt jetzt die Build-Version (`APP_VERSION`, Vorschau „0.4.8-next“).
- Notizen: [docs/SHROOM-048.md](docs/SHROOM-048.md)

### Build-Kennung und Speicher
- Eigene Paketkennung je Gerätebuild: `SHROOM_VERSION` (X.Y.Z), Register [docs/SHROOM-BUILDS.md](docs/SHROOM-BUILDS.md), `tools/shroom_version.py check|record`. Ein Suffix wie `b` oder `-next` ändert die Kennung nicht.
- `--release`-Builds laufen über `tools/shroom_device.py`: Quellcommit ins Log (nur bei sauberem Baum), Log unter `build/shroom-<variante>.log`, Speicherbudget `tools/shroom_budget.py` (Warnung unter 4.096 B Flash / 2.048 B SRAM über Reserve, Fehler unter 1.024 / 512 B).
- Release-CI: Tag muss `SHROOM_VERSION` entsprechen, Build-Logs, Speicherinventur (`tools/shroom_inventory.py`, CSV) und SHA256SUMS als Release-Dateien. Branch-Vorschauen heißen `<version>-next` statt `0.3-next`.
- Installer-Prüfung kontrolliert Version und Paketkennung beider Varianten (`tests/host/shroom_bundle.py`).

### Tests und Werkzeuge
- Offline-Tests für Kennung, Herkunft und Speichergrenzen (`tests/host/shroom_build_test.py`), laufen in PR- und Release-CI.
- Jeder PR gegen `shroom-next` baut Standard und m-card als Release-Build und führt Host- und Kartentests aus (`.github/workflows/pr.yml`, #11).
- Regressionstest für das Grundlicht in LIVE PADS/KEYS (`tests/scenarios/shroom_keyglow.xy`, #10).
- `modview`-Test an die adaptive ADSR-Kurve aus 0.4.6 angepasst (#9).

### Analyse ohne Auslieferung
- Isolierte Versuche zum 0.4.6-Startabsturz: nur die gepackten Zeichenmaße (B) reproduzieren den Code von `loom_adv` aus 0.4.6; Ursache weiter offen, keine dieser Änderungen kommt zurück.
- Zeichenpuffer mit 54 statt 60 Zeilen spart 2.880 B SRAM, bleibt aber außerhalb der Firmware (Laufzeit am Gerät ungeprüft).

### Doku
- Hardware-Testprotokoll als Vorlage (`docs/HARDWARE-TEST.md`, #13).
- `docs/SHROOM-NEXT-UX.md` verweist auf 0.4.7b (#10).
- Changelog und Doku-Struktur (#14). Hauptsprache für Handbuch und Changelog: Deutsch (Q9).
- Entwurf des SHROOM-Handbuchs (`docs/SHROOM-HANDBUCH.md`, #15).

## 0.4.7b · Testbuild 1EB4B116 · 2026-12

- **Commit:** 3c19454 (Workshop-Stand 40398fa) · **Kennung:** FM-1_10000407 (gleich wie 0.4.7)
- **Hardware:** Standard läuft (HeiaH) · m-card nicht bestätigt
- **Speicher Standard:** 595.112 B App, 2.836 B Flash frei, 3.576 B SRAM frei (davon 1.520 B Reserve)
- Buildflags, Schriftzeichner und Performance-Verarbeitung wieder wie 0.4.4. Mittlere Schrift wird aus L bzw. B skaliert. Bedienabläufe aus 0.4.5/0.4.6 bleiben.
- Workshop „Erste Nacht“ für 0.4.7b aktualisiert.
- Notizen: [docs/SHROOM-047b.md](docs/SHROOM-047b.md)

## 0.4.7 · Testbuild 988B9FA3 · 2026-12

- **Commit:** 5ced83c · **Kennung:** FM-1_10000407 · **Hardware:** –
- Zeichenbreiten als direkt indizierte Tabelle statt gepackter Bitfelder (Reaktion auf die Startabstürze von 0.4.6).
- Notizen: [docs/SHROOM-047.md](docs/SHROOM-047.md)

## 0.4.6 · Build 40BB184E

- **Commit:** 4ca463c · **Kennung:** FM-1_10000406, m-card FM-1_16000406 · **Hardware:** Standard ❌ Start endet mit `resources stopped`, vier Crash-Einträge in `loom_adv`/`bot_line`
- Akkord-Latch (K4), betonte Eins, musikalisches Drum-Raster, adaptive ADSR-Kurve, zentrale Rückfragen. HOME trennt Track, Pattern, Mute und Ziel-Scene; GLO-Mix-Navigation über KALG/KPRE/KSEL.
- m-card: zweiter Sample-Startcache mit fünf statt sechs Sektoren.
- Notizen: [docs/SHROOM-046.md](docs/SHROOM-046.md)

## 0.4.5 · Build 69CEA7F6

- **Commit:** e92c6fb · **Hardware:** –
- Platz gespart: gepackte Zeichenmaße, zusätzliche Outliner-/Tail-Merge-Optionen, mehr Dateien auf Größe optimiert; Live-Offsets pro Ziel.
- Notizen: [docs/SHROOM-045.md](docs/SHROOM-045.md)

## 0.4.4 · Build DFE35ACC

- **Commit:** 1bab71a · **Hardware:** Standard läuft (Referenz für 0.4.7b)
- Throw-Tasten anlernen, Matrix-only-Gesten, Routen für Hüllkurven, LFO und Insert-Mix.
- Notizen: [docs/SHROOM-044.md](docs/SHROOM-044.md)

## 0.4.3 · Build A105E9AF

- **Commit:** f7d467a
- Performance-Routen werden gespeichert (optionaler MX01-Anhang; ältere Projekte erhalten Standardrouten), Spursteuerung, WEAVE-Gates.
- Notizen: [docs/SHROOM-043.md](docs/SHROOM-043.md)

## 0.4.2 · Build 23A0CF00

- **Commit:** bb0a26c
- Conductor-Anzeige, Live-Lichter, SEQ-Hilfe beim Halten, SEQ-Puls im Tempo auch in Pause.
- Notizen: [docs/SHROOM-042.md](docs/SHROOM-042.md), [docs/SHROOM-LIVE-042.md](docs/SHROOM-LIVE-042.md)

## 0.4.1 · Build 5737DC3C

- **Commit:** f477226
- Drum Grid und Piano Roll aus 9328e39 (Lucien Kreiser) zurückgeholt, mit Ansichtstests.
- Notizen: [docs/SHROOM-041.md](docs/SHROOM-041.md)

## 0.4

- **Commit:** e951ddc
- Startbild und Animation, Themes, Performance-Routing mit vier Makros, Ziel-Scene und DROP im Takt.
- Notizen: [docs/SHROOM-04.md](docs/SHROOM-04.md), [docs/SHROOM-04-LIVE.md](docs/SHROOM-04-LIVE.md)

## 0.3

- **Commit:** 309506c
- LOOM-8 v0.36 als Grundlage. Live-Eingabe per SEQ-Doppeltipp, Mixer-Kurzwege, getrennte Installer für Standard und m-card.
- Notizen: [docs/SHROOM-03.md](docs/SHROOM-03.md)

## 0.1 und 0.2 (Vorschau)

- Latched SEQ-Live-Eingabe als Prototyp, CI für Firmware und Emulator, Bedienfeld-Übersicht.
- Notizen: [docs/SHROOM-NEXT-UX.md](docs/SHROOM-NEXT-UX.md), [docs/SHROOM-PANEL.md](docs/SHROOM-PANEL.md)
