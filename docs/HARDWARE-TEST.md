# SHROOM · Hardware-Testprotokoll (Vorlage)

Für jeden Build, der auf ein FM-1 geht, eine Kopie dieser Vorlage ausfüllen:
`docs/hardware-tests/<VERSION>-<VARIANTE>.md`, z. B. `docs/hardware-tests/0.4.8-standard.md`.
Standard und m-card getrennt testen. Ein Haken gilt nur für das, was wirklich am Gerät geprüft wurde.

Zeichen: ✅ bestanden · ❌ Fehler (Notiz!) · ➖ nicht geprüft

---

## Build

| Feld | Wert |
|---|---|
| Version laut Build-Log | |
| Wortlaut des Startbilds inklusive Suffix, z. B. SHROOM 0.4.8 | |
| Variante | Standard / m-card |
| Paketkennung (`package … identity`) | |
| Build-ID (`build XXXXXXXX` aus dem Build-Log) | |
| Commit | |
| Datei und SHA-256 der `.fwsc` | |
| App-Flash frei / SRAM frei (Build-Log oder CI-Zusammenfassung) | |
| Host-Tests (`tests/run_tests.sh`, CI-Link) | |
| `sh tests/host/shroom_boot_check.sh` nach Host-Release-Build | |
| Getestet von, Datum | |
| FM-1 (Seriennummer/Revision, m-card ja/nein) | |

## Vorbereitung

| # | Schritt | Ergebnis | Notiz |
|---|---|---|---|
| V1 | Projekte und Samples extern gesichert (Backup) | | |
| V2 | Rückweg bereit: letzte funktionierende `.fwsc` (z. B. 0.4.7b) liegt griffbereit | | |
| V3 | Crash-Verlauf vorher gelesen und geleert (`python3 base/tools/fm1_remote.py crashes --clear`) | | |

## Installation

| # | Schritt | Ergebnis | Notiz |
|---|---|---|---|
| I1 | Installer zeigt die erwartete Version | | |
| I2 | Firmware-Übertragung abgeschlossen | | |
| I3 | Nach dem Neustart: Ressourcen bis `resources done` (nicht `resources stopped`) | | |
| I4 | Startbild stimmt einschließlich Suffix mit der vorgesehenen Geräteversion überein | | |

## Start und Stabilität

| # | Schritt | Ergebnis | Notiz |
|---|---|---|---|
| S1 | Kaltstart **mit** USB, danach mindestens 1 Minute warten | | |
| S2 | Kaltstart **ohne** USB (Akku), 1 Minute warten | | |
| S3 | Drei weitere Kaltstarts im Wechsel | | |
| S4 | Seiten mit viel Text durchblättern (Hinweiszeilen, GLO, Settings, Listen) | | |
| S5 | Große Schrift an, dieselben Seiten noch einmal | | |
| S6 | Acht Spuren spielen gleichzeitig, 5 Minuten ohne Aussetzer oder Knacken | | |

## Bedienung

| # | Schritt | Ergebnis | Notiz |
|---|---|---|---|
| B1 | Bestehendes Projekt laden, Pattern unverändert | | |
| B2 | Steps setzen und löschen (Drum und Melodie) | | |
| B3 | SEQ-Doppeltipp: LIVE PADS und LIVE KEYS, Einzeltipp zurück zu Steps | | |
| B3a | T2 im Raster. PLAY ohne Aufnahme testen. SEQ nach 0,4 s loslassen, dann 0,5 s halten. Linie zwischen beiden Reihen, WRITE bleibt. Step setzen. Erneut halten bis PLAY, Step bleibt beim Spielen erhalten. Beide Schriftgrößen prüfen | | |
| B3b | Bei 120 BPM im 4/4-Takt PLAY/STOP in Pause, Wiedergabe und Aufnahme prüfen. Rot und Grün pulsieren gemeinsam zwischen hell und gedimmt, ohne Dunkelphase. SEQ in WRITE konstant, in PLAY auf der Eins hell, dann stufenweise dunkler | | |
| B3c | T3 polyphon, Player aus, C-Dur. SEQ + ARP aus PLAY, WRITE und LIVE KEYS testen. C4 E4 G4, K1. D4 ergibt D F A. SEQ + ARP, K2 rechts, K3 rechts. D4 ergibt D Fis A. K3 links deaktiviert den Griff | | |
| B3d | Acht Töne inklusive schwarzer Tasten und None, K4 abbrechen. Keine hängenden Stimmen. Einzelnoten im Pattern, ARP und Strum prüfen. Nach Neustart Griff erneut lernen | | |
| B3e | Auf T2 ARP bei 120 BPM starten. Tasten vor und nach dem Taktwechsel loslassen, dieselbe Taste sofort erneut spielen. Mit und ohne CHORD LEARN prüfen. Am Gerät und am externen MIDI-Ziel auf fehlende Anschläge und hängende Töne achten | | |
| B3f | T3 poly, Player und Griff aus. In WRITE leeren Step halten, SEQ tippen, loslassen. C4 E4 G4 B4 einzeln antippen. Cmaj7 und vier LEDs prüfen. B4 entfernen, SEQ tippen, erneut öffnen. C E G erhalten? Nach Verlassen keine gehaltenen Stimmen? Mit gelerntem C-Dur-Griff in LIVE KEYS D4 spielen und D F A in Diat bzw. D Fis A in Chrom prüfen. | ➖ | |
| B3g | T3 C4 in CHORD LEARN, SELECT vier Klicks bis Cmaj7, B4 entfernen, übernehmen und abbrechen getrennt prüfen. | ➖ | |
| B3h | DROP zu Scene mit T2 „–“. Kein Pattern hörbar, PLAY und LIVE KEYS weiß und schwarz testen. Rückkehr auf Step 1 und Makro-Reset prüfen. | ➖ | |
| B3i | Shared Pump nur T2/T3, CLEAR HAT und Undo, jet/deep Sync und Plate-Ausklang unter Last prüfen. | ➖ | |
| B3j | USB und TRS jeweils externe Clock, SPP im Stopp und Continue, danach Start ab Slot 1 prüfen. | ➖ | |
| B3k | HOME halten, Lampen und beide Schriftgrößen prüfen. Loslassen ohne Aktion. HOME + FX, SEL, ENV, LFO, EDIT, GLO, ARP und SEQ einzeln prüfen. HOME + SAVE mit HOME abbrechen. Undo und Redo separat testen. | ➖ | |
| B3l | PLAY und LIVE KEYS auf T3. C-Dur, dann andere Tonart. Grundtöne, Skalentöne, leiterfremde Tasten und LED bei Anschlag vergleichen. LIVE PADS, SEQ 500 ms und Doppeltipp erneut prüfen. | ➖ | |
| B3m | Arrange → SEL → SWITCH SCENES AT. 120 BPM, 4/4. Beat, 1, 2 und 4 Takte sowie T1 end prüfen. Zweiter Tipp springt sofort. | ➖ | |
| B3n | Settings → Screen → KEY GLOW. Normal, bright, off auf Pads und T3 testen. Gespielte Tasten sichtbar? HOME + ARP auf T1 gedimmt? | ➖ | |
| B3o | T3 EDIT, K1 ändern. PRESETS schnell drehen, Sound bleibt. 0,5 s pausieren, erneut drehen, Sound wechselt. | ➖ | |
| B3p | Auf Testprojekt T3 ohne Pattern aufnehmen, Regler bewegen. Zurück auf P1 keine neue Automation. Mit P1 wiederholen, Aufnahme hörbar. | ➖ | |
| B3q | Freies Testprojekt in C, REC aus. HOME + SEL loslassen, SELECT einmal links. Harmony, Out T4. W16 dreimal ergibt Dm7, G7, Cmaj7 mit sauberem Ende. Große Schrift prüfen. | ➖ | |
| B3r | K4 auf 1/4, W9. B10 zweimal, PRESETS drei Klicks links, W9 und W14. Folge C nach Am über Bm7b5, E7b9, Am9. W1 und W14 im Lauf wechseln je auf der Eins. W15 lässt PLAY laufen. | ➖ | |
| B3s | T2 mit Bass-Pattern und Follow transpose. T1 unverändert, B4 schaltet den direkten Klang ab. W14, PLAY, STOP und Spur-Mute ohne Hänger prüfen. Mit K4 Bar in 3/4 wiederholen. | ➖ | |
| B3t | Nur Testprojekt speichern und laden. W1, W2, Out und Matrix prüfen. W12 in Am ändert den Conductor sofort. W11 zweimal löscht genau einen Platz. | ➖ | |
| B3u | Band über HOME + SEL, SELECT zweimal links. Leeres Testprojekt, Out T4, BASS T2, Drop2. W16 spielt Dm7 und D2. Alle sechs Lagen und große Schrift prüfen. | ➖ | |
| B3v | S1 → Slot1 in C und S2 → Slot2 in Am. Start auf S1, W2 in Arrange. Wechsel bei next bar gemeinsam auf der Eins, alternativ beat in 6/8. Keep, Chain und Stop prüfen. | ➖ | |
| B3w | Mute, Spur „–“, Out off, W15 und PLAY/STOP ohne Hänger prüfen. Eigene T2-Noten unverändert? Speichern, laden und Scene-Links erneut testen. | ➖ | |
| B3x | 0.4.24-Projekt mit Kette als Kopie öffnen. Bass off, Voice Auto, Links Keep. Vor erneutem Speichern vorhandene Matrix und beide Slots prüfen. | ➖ | |
| B3y | Throws, Tension über Build und Resolve über Only1. G7b9 auf C, bei Am E7b9 auf Am. Resolve vor der Eins antippen, Loslassen, BACK und DROP mit Slot2 prüfen. Keine hängenden Stimmen. | ➖ | |
| B4 | Grundlicht in LIVE PADS/KEYS sichtbar, gehaltene Taste hell, in WRITE aus, in PLAY an | | |
| B5 | K4-Latch: bis zu vier Töne sammeln, Ton durch erneutes Tippen entfernen | | |
| B6 | Aufnahme und Overdub bei laufender Wiedergabe, keine hängenden Noten nach Spurwechsel | | |
| B7 | Szenen: Ziel-Scene wählen, DROP im Takt | | |
| B8 | Throws/Matrix: Makro anlernen, BACK fährt zurück | | |
| B9 | Workshop „Erste Nacht“ bis zum Live-Drop durchgespielt | | |

## Seit 0.4.27 · Vier Prüfungen am Instrument

Nur mit gesicherten Übungsprojekten arbeiten. Ein Test im Simulator ist keine Bestätigung am Gerät. Bei einer Abweichung die Scene, das Pattern, die Zählzeit, die Eingangsquelle und den letzten Tastengriff notieren.

| Nr. | Versuch und erwartetes Ergebnis | Ergebnis | Notiz |
|---|---|---|---|
| R1 | Zwei Übungs-Scenes in 4/4 vorbereiten. T3 in S1 auf P2 und in S2 auf „–“. In P1 einen kurzen C4-Step als Kontrolle setzen. Mit Overdub im letzten Viertel von S1 ein C4 an derselben Step-Position aufnehmen und über die Eins von S2 halten. Erst den Ton loslassen, dann REC beenden. Nur P2 enthält die längere Note. P1 bleibt unverändert. Mit zwei aktiven Patterns wiederholen. | ➖ | |
| R2 | S1 spielen, HOME + FX, mit PRESETS S2 wählen. Auf die Zwei W16 DROP drücken, auf die Drei STOP. Neu starten. S1 bleibt über die nächste Eins hinaus aktiv. Anschließend W16 erneut drücken. Jetzt kommt S2 auf der nächsten Eins. Auch bei MIDI Stop und Start oder Continue prüfen. | ➖ | |
| R3 | Übungsprojekt A auf T3 mit polyphonem Klang und Player Off. Mit SEQ + ARP die Töne C4, E4 und G4 lernen, mit K1 übernehmen. Nach Speichern und Spurwechsel spielt eine Taste den Griff. Projekt B laden. Auf T3 spielt eine Taste nur einen Ton. SEQ + ARP und K3 rechts holt den alten Griff nicht zurück. Auch mit einem neuen Übungsprojekt prüfen. | ➖ | |
| R4 | Auf T4 einen polyphonen Klang mit langem Sustain verwenden. Harmony auf T4 mit Cmaj7 laufen lassen. C4 auf T4 im Akkordeditor vorhören und wieder lösen. Die Akkordstimme bleibt bis zum Akkordwechsel stehen. Umgekehrte Reihenfolge und externes MIDI separat prüfen. | ➖ | |

## Speichern und Wiederherstellen

| # | Schritt | Ergebnis | Notiz |
|---|---|---|---|
| D1 | Projekt speichern, Neustart, Projekt unverändert | | |
| D2 | ⚠ **Destruktiv, nur auf einem separaten Testgerät:** Backup erstellen und wiederherstellen (siehe Hinweis unten). Auf dem eigenen FM-1 überspringen (➖) | | |
| D3 | Älteres Projekt (vor 0.4.3, ohne Matrix-Routen) lädt mit Standardrouten | | |
| D4 | Nur m-card: Samples von der Karte, Startcache, Belastungstest | | |

> ⚠ **Restore ist nicht gezielt.** Ein Restore überschreibt **alle drei Projekte und die Benutzer-Presets**,
> mit enthaltenen Samples zusätzlich die **Sample-Bank**. Es gibt keinen „leeren Platz“ für einen Restore.
> D2 daher nur auf einem Testgerät ohne wichtige Daten und erst nach einem frischen, geprüften Backup (V1)
> ausführen. Auf dem eigenen FM-1 keinen Restore durchführen, solange die Projekte funktionieren. Gezielt in
> einen einzelnen Slot speichert nur **SAVE TO** am Gerät. Quelle: [MANUAL.md, Saving](MANUAL.md#saving).

## Nach dem Test

| # | Schritt | Ergebnis | Notiz |
|---|---|---|---|
| N1 | Crash-Verlauf gelesen (`fm1_remote.py crashes`, mit `--elf` für Symbole) | | |
| N2 | Startbild, Paketkennung, Build-ID, SHA-256 und Quellcommit oben erfasst und mit dem [Build-Register](SHROOM-BUILDS.md) abgeglichen | | |

## Ergebnis

- **Freigabe:** ja / nein / nur für Tests
- **Bekannte Grenzen:**
- **Fehlerberichte (Build-ID, Crash-Einträge, Fotos):**
