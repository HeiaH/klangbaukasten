# SHROOM Next · Übergabe an Claude

## 0.4.48 · Stabilität beim Projektwechsel und beim Live-Spiel · 8A06850F

[Quellstand b976d3d](https://github.com/HeiaH/HeiaH-Shroom/commit/b976d3d82c618cb326445d8f1a7011f6845c3643) · Standard `FM-1_10000448` · m-card `FM-1_16000448`. Privater Testbuild. Von 0.4.46 direkt auf 0.4.48 wechseln. **0.4.47 ist zurückgezogen.**

- Die Send- und Master-Delays fordern beim Projektwechsel nur die benötigte Speichermenge an. Bei gleicher Belegung dürfen die Effekte weiter ausklingen. So bekommt auch der m-card-Hall nach einem langen Delay wieder Platz.
- Enthält die synchrone Rückkehr von Stutter, Repeat und Echo mit externer MIDI-Clock, den korrigierten Delay-Hinweis und die neuen Tests aus 0.4.47. Bedienung, Projektformat und Ressourcen bleiben wie in 0.4.46.
- App-Flash frei gegenüber 0.4.46 bei Standard 8.980 → 8.900 B und bei m-card 11.872 → 11.788 B. Über der 8-KiB-Reserve bleiben 708 bzw. 3.596 B. SRAM unverändert bei 33.040 bzw. 32.792 B.

### Prüfpunkte für Claude

- Beim ersten Ansatz löschte `pool_sends` alle Send- und Master-Puffer beim Laden. Das änderte die PCM-Referenz `chain.wav` aus 0.4.43. 0.4.48 setzt die alte Mindestbelegung nur in der Bedarfsrechnung von `fx_pool_need` und `master_pool_need` aus. Die reguläre Speicherzuteilung entscheidet über das Leeren. Der Name im Größenoptimierer folgt der umbenannten Funktion. Die Referenzen für Audio und gespeicherte Daten sind unverändert.
- `tests/host/shroom_grip_compat.py` und `tests/scenarios/shroom_sendmem.xy` bestehen zusammen im Einzeltest. Die komplette m-card-Suite mit 160 ARP-Kombinationen, Emulator, Boot-CRC, OTA und Loader 0.4.46 ↔ 0.4.48 bestehen. Der vollständige lokale Standard-Lauf ist abgeschlossen. Alle **291 Testgruppen** einschließlich 234 Szenarien und `shroom-grip-compat` bestanden ohne übersprungene Gruppe. Alle 1.603 DSP-Fingerabdrücke stimmen mit 0.4.46 überein. Die Referenz für `chain.wav` aus 0.4.43 blieb unverändert. Beide Offline-Installer und die eingebettete Emulator-Version sind geprüft.
- Die Bootdaten belegen 8.356 / 8.496 B. Hauptstack und verschachtelte Interrupts bleiben bei 5.852 / 5.584 B für Standard und 10.520 / 5.692 B für m-card. Die Ressourcen beider Varianten sind bytegleich mit 0.4.46.
- FWSC SHA-256 Standard `e264876242f3448b9e969026819190dc96d828a48e8dcddfb48d08a3a325ac76`
- FWSC SHA-256 m-card `e566f6b6c22c5946abdc5ea2ed8738091176fd9f20920065486653995e47b5dc`
- Am Gerät stehen die Rückkehr mit externer Clock und die Audiolast beim Projektwechsel aus. Danach gemeinsam genutzte Rhythmusbausteine, dann Groove-Library. Keine Veröffentlichung des privaten Installers.

## 0.4.47 · Zurückgezogen · ACE0EB26

[Quellstand 15468e6](https://github.com/HeiaH/HeiaH-Shroom/commit/15468e61708334165eca7d305b8d2a966abaac0d) · Standard `FM-1_10000447` · m-card `FM-1_16000447`. 0.4.46 Standard ist von HeiaH freigegeben. 0.4.47 verfehlt in einer von 291 Standard-Testgruppen die PCM-Referenz für eine Akkordkette. Der Fehler ist in 0.4.48 korrigiert.

- Beim Projektwechsel geben die beiden Send-Effekte und der Master die alte Delay-Belegung frei. So kann der Hall auf der m-card beim erneuten Laden wieder seinen Speicher bekommen.
- Wenn ein langsames Tempo die Delay-Zeit begrenzt, empfiehlt das Display jetzt **RAISE TEMPO**. Bei belegtem Effektspeicher erscheint **REMOVE AN FX**.
- Bei externer MIDI-Clock kehren **Stutter, Repeat und Echo** im synchronen Modus zur richtigen Position und zum richtigen Pattern-Durchlauf zurück. DRIFT behält die gewollte Verschiebung. Bedienung, Projektformat und Klangalgorithmen bleiben gleich.

| Variante | Flash frei 0.4.46 → 0.4.47 | Über 8.192 B | SRAM frei, beide |
|---|---:|---:|---:|
| Standard | 8.980 → 8.908 B | 716 B | 33.040 B |
| m-card | 11.872 → 11.800 B | 3.608 B | 32.792 B |

### Abgleich für Claude

1. **Delay** nach LOOM-8 `544a52d` und Hinweis nach `f0d4e8d`. In `app/engine.c` erfolgt die Freigabe nur beim Neuaufbau des Pools. `tests/scenarios/shroom_sendmem.xy` lädt A → B → A mehrfach. In 0.4.46 blieben beim ersten Rückwechsel 43 statt 16 Blöcke belegt. Dem m-card-Hall fehlten die 26 Blöcke. Der Master behielt beim Rückwechsel 27 statt 11. Die Tests prüfen beide Varianten und den Master. `delaytime.xy` prüft den Tempohinweis.
2. **Live** nach `a42de89`. Der alte externe Rückweg scheiterte an der Abfrage des internen Timers. Im Vergleich blieb die betroffene Spur auf Step 7 statt 9. Zusätzlich zählt `app/seq/seq.c` die MIDI-Phase schon beim Einstieg, damit auch in schnellen Patterns der Durchlauf für Bedingungen und Weave stimmt. `t_loop_release_ext` in `tests/host/seq_test.c` vergleicht Step und Durchlauf mit einer unbeeinflussten Spur in 150 Kombinationen. Die Stichprobe mit 4.320 Kombinationen war ein separater lokaler Lauf. `shroom_live_keys.xy` sichert bei offener SEL-Liste das normale Vorhören und Loslassen ohne Live-Hold ab.
3. **Grenzen der Übernahme.** Der Arp-Fix und die manuelle Scene-Vormerkung sind in SHROOM bereits abgedeckt. Die Änderungen von LOOM an Start/Continue und PLL, der SD-Wakeup und die BSP-Flash-Sicherheit bleiben getrennte Prüfpunkte. Für den neuen Delay-Filter von LOOM gibt es hier keinen entsprechenden Signalweg.

### Messung und Reihenfolge

- Derselbe Compiler wie 0.4.46, pi32v2 LLVM 23.1.8-1. Statische Haupt-/Interrupt-Stacks unverändert bei 5.852/5.584 B und 10.520/5.692 B. Bootdaten inkl. Header und Padding 8.356 und 8.500 B. Beide Ressourcenpakete sind bytegleich mit 0.4.46. UPKR mit CRC16, OTA und Loader in beiden Richtungen zwischen 0.4.46 und 0.4.47 bestanden im Host-Test.
- Die m-card-Suite inklusive 160 ARP-Kombinationen, beide Offline-Installer und der eingebettete Emulator sind geprüft. 290 von 291 Standard-Gruppen bestanden. Nur shroom-grip-compat scheiterte.
- FWSC SHA-256 Standard `e8c07e81e5675b9b3886c1aaf9fcec3c21ab2224ab074f77b3ab4241eb56b399`
- FWSC SHA-256 m-card `1d4662cab62ec3c6b04fd92c2e9bf2338eb8fe6a70999619a0716b94256821ee`
- Am Gerät sind vor allem Klang und Last beim Projektwechsel sowie Loop-Rückkehr mit echter externer Clock interessant. Die m-card-Host-Aufnahme bestätigt die Hallfahne der Snare nach A → B → A. Sie liefert keine Messung der Audiolast auf dem FM-1.
- **Als Nächstes** nach dem Stabilitätsblock die gemeinsame Rhythmusarchitektur für Drums, Bass, Melodie, Akkorde und Arp. Erst vorhandene Masken, Kick/Space/Answer und Figure an einem gemeinsamen Loop erproben, dann die Groove-Library aufbauen. Speicher vor einer Erweiterung messen. Conductor bleibt die Harmoniequelle. Die Rückwege von Throws und Weave sind die Referenz für den Live-Einsatz. Bei einem reproduzierbaren Hänger oder Aussetzer hat die Korrektur Vorrang.
- Quellcode und Prüfdaten auf `shroom-next`, öffentlicher Installer unverändert.

## 0.4.46 · UPKR · Privater Testbuild · 710548AF

[Quellstand f250462](https://github.com/HeiaH/HeiaH-Shroom/commit/f2504625c83c0101fb0217642404707ced161e7c) · Standard `FM-1_10000446` · m-card `FM-1_16000446`. Gemeinsamer Stand zu [Auftrag 002, Stufe B](https://github.com/HeiaH/HeiaH-Shroom/pull/28). Der öffentliche Installer bleibt auf seiner bisherigen Version.

### Reihenfolge für Codex und Claude

1. **0.4.45 als musikalische Referenz behalten.** Live Harmony bleibt unverändert. Offene Vergleiche am FM-1 können direkt mit 0.4.46 erfolgen. Externe MIDI-Clock, Vorhörlautstärke und ARP bei offener Liste prüfen. Ein gespeicherter Griff soll den Neustart überstehen, der flüchtige Live-Hold endet. Altprojekt laden. Bei bereits auf STRUM gespeicherten Spuren kann K4 auf OFF stehen, für AUTO K4 wählen oder K1 frisch auf STRUM stellen.
2. **0.4.46 isoliert auf UPKR umstellen.** Vor weiteren Änderungen am Startpfad die Kaltstarts nach dem Flash, den Start mit einem vorhandenen Projekt und einen dichten Loop mit Effekten am FM-1 prüfen. Für die m-card zusätzlich den Start mit eingelegter Karte prüfen.
3. **Danach den Stabilitätsblock vorziehen.** Claude prüft die Messung und ordnet Delay- und Live-Befunde den betroffenen Upstream-Commits und reproduzierbaren Tests zu. Codex vergleicht mit SHROOM, übernimmt fehlende Korrekturen einzeln und misst Audiolast und Speicher erneut. Der manuelle Scene-Wechsel im Song ist bereits seit 0.4.42 durch `tests/scenarios/shroom_songcue.xy` abgedeckt. Einen reproduzierbaren Absturz, Audioaussetzer oder Hänger sofort priorisieren.
4. **Anschließend die Rhythmusarchitektur umsetzen.** Entwurf parallel möglich. Vorhandene Masken, Kick/Space/Answer und Figure für Drums, Bass, Melodie, Akkorde und Arp gemeinsam nutzen. Conductor liefert die Harmonie, die Taktgrenzen und Rückwege von Throws und Weave dienen als Referenz für Live-Eingriffe. Die bestehende Bedienung und alte Projekte absichern.
5. **Danach die Groove-Library** aus wiederverwendbaren Rhythmus- und Harmoniebausteinen aufbauen. Vor der Zahl der Stile erst Speicherbedarf und musikalischen Nutzen an einem vollständigen Loop prüfen.

Die Schritte ab 3 sind die vereinbarte Reihenfolge. Versionsnummern und Funktionsumfang dafür bleiben offen.

### Vergleich mit identischer Versionskennung

Beide Seiten als Release 0.4.46 mit pi32v2 LLVM 23.1.8-1 gebaut. Links `a6d787d` mit LZMA, rechts der oben verlinkte Quellstand mit UPKR. Nur die rechte Variante ist zum Flashen bestimmt. Verglichen wird der belegte App-Slot inklusive Entpacker und Ausrichtung. Die Größe der FWSC ist dafür ungeeignet.

| Frei in Byte | LZMA | UPKR | Gewinn | Über 8.192 B | SRAM frei, beide |
|---|---:|---:|---:|---:|---:|
| Standard | 8.272 | 8.980 | **+708** | 788 | 33.040 |
| m-card | 11.132 | 11.872 | **+740** | 3.680 | 32.792 |

| Bauteil in Byte | LZMA | UPKR | Differenz |
|---|---:|---:|---:|
| Standard · App-Image | 589.676 | 588.968 | -708 |
| Standard · Bootdaten inkl. Header und Padding | 8.460 | 8.356 | -104 |
| Standard · Statischer Hauptstack | 5.848 | 5.852 | +4 |
| Standard · Verschachtelte Interrupts | 5.584 | 5.584 | +0 |
| m-card · App-Image | 681.024 | 680.284 | -740 |
| m-card · Bootdaten inkl. Header und Padding | 8.628 | 8.492 | -136 |
| m-card · Statischer Hauptstack | 10.516 | 10.520 | +4 |
| m-card · Verschachtelte Interrupts | 5.692 | 5.692 | +0 |

Von den 708 B auf Standard entfallen 104 B auf die gepackten Daten und 604 B auf den übrigen Imagebereich einschließlich Entpacker und Layout. Die Reserve von 8.192 B ist das Planungsziel. Die automatischen Warn- und Fehlergrenzen in `tools/shroom_budget.json` sind separat und bleiben unverändert. Auch `pool_spare` (1.520 / 600 B) und der Ressourcenbereich (88.864 / 16.240 B belegt) bleiben gleich.

### Reproduktion und Prüfstand

- Submodul `base` von `72e48cb` direkt auf [70a04ea](https://github.com/charlesvestal/fm1-base/commit/70a04eace7a777f70ad5f07503bffbac66c846ea) gesetzt. Das ist der einzelne UPKR-Commit. Der in Auftrag 002 genannte Merge `fd959f2` hätte auch die SD-Initialisierung (`c238df3`, Merge `a083084`) und die Flash-Sperre bei aktivem zweitem Kern (`d5f4cb5`) mitgebracht. Das BSP bleibt auf `135fe4b`.
- Für den Nachbau den verlinkten Quellstand mit rekursiven Submodulen verwenden. UPKR 0.2.3, Revision `a9e56d9` wie in [BUILDING.md](../BUILDING.md), mit `-9 -p 2`. Jeweils `sh build.sh --release 0.4.46` und `sh build.sh --card --release 0.4.46` mit `FM1B_OPT_IR=1` bauen. Nach jeder Variante `sh base/tests/boot_pack_test.sh "$PWD/app/build"` ausführen. Statische Stackanalyse mit `--bound action_run=2`.
- Beide Bootdecoder bestehen den Hosttest mit echten RAM-Sektionen und leerem Datensatz. Zusätzlich die zwei UPKR-Datensätze direkt aus jedem fertigen App-Image mit dem C-Decoder entpackt und mit den originalen Sektionen verglichen. Falsche CRC, abgeschnittene Daten sowie falsche Ausgabelängen werden abgewiesen.
- Standard-Suite mit 290 erfolgreichen Gruppen und 1.603 unveränderten DSP-Fingerabdrücken. Die m-card-Suite ist separat bestanden. Ihr zunächst übersprungener Browsercheck für die Samples-Seite lief anschließend mit Playwright und axe-core erfolgreich durch. Ressourcen beider Varianten bytegleich zu 0.4.45. OTA und Loader im Simulator geprüft, einschließlich beider Richtungen 0.4.45 ↔ 0.4.46. Beide Offline-Installer enthalten exakt die geprüften Pakete und Ressourcen. Die Prüfung des eingebetteten Emulators ist bestanden. Die Simulation misst weder Kaltstart noch Audiolast am Gerät.

### Abgleich der Testzählung

Der lokale Standardlauf von `sh tests/run_tests.sh` zählt 233 Szenarien und 57 weitere Gruppen. Die folgende Auswahl ist darin enthalten. Sie erklärt eine mögliche Differenz von acht Gruppen bei gleicher Quelle. Für den früheren Lauf von 0.4.45 mit 282 Gruppen ist die Ursache ohne dessen Log weiter offen.

| In 0.4.46 erfolgreich | Zusätzliche Voraussetzung |
|---|---|
| `slices-page` | Node, Playwright und axe-core in `../fm1-reader/tools/a11y` |
| `dsp-hash` | Referenz aus 0.4.45 in `build/host/dsp_hash.ref` |
| `ota-entry`, `update-loader` | Release-Paket als `app/build/loom.fwsc`, App und Loader aus dem Standardbuild |
| `emu`, `emu-page`, `export-wasm`, `export-web` | Emscripten und Node |

Zum Vergleichen die Zeilen mit `ok`, `skip` und `FAIL` aus dem Hauptprotokoll aufheben. Ein einzelner `skip` kann mehrere Gruppen betreffen. Die separaten m-card- und Bootprüfungen kommen außerhalb der 290 hinzu.

**SHA-256 der UPKR-FWSC**

- Standard `45ad00acb9b9ab6eed21fe3e0f1df81a5d85b2078ceddc87121062bb87b53345`
- m-card `2b7e92bd25999c7c6536f07610c2d8757632543f8e31e13e8c9107061cf5de2a`

## 0.4.45 · Auftrag 004 · Live Harmony

[Quellstand 3f3ea66](https://github.com/HeiaH/HeiaH-Shroom/commit/3f3ea66ea31c216063844d6684df0d3181deae6a) · Build `4079E5D8` · [Auftrag in PR 28](https://github.com/HeiaH/HeiaH-Shroom/pull/28). Privater Gerätebuild, kein Wechsel des öffentlichen Installers.

### Was man am FM-1 hört

Auf der Spielseite ARP halten. W1 bis W8 wählen Dreiklänge aus der laufenden Folge, sonst aus der lokalen Scene oder COND in Dur bzw. natürlichem Moll. W8 spielt die Tonika in höherer Lage. Die schwarzen Tasten und W9 bis W16 sind bei diesem Griff reserviert. Im Stand endet die Vorschau beim Loslassen der weißen Taste, die Wahl bleibt als Referenz für AUTO. Auf einer tonalen Spur mit STRUM und AUTO bestimmt dann ein Finger die Lage.

Bei PLAY pulsiert die vorgemerkte Taste. Die zuletzt gewählte Stufe gewinnt an der nächsten Eins und leuchtet dann hell. ARP und die helle Taste erneut drücken, um an der nächsten Eins zurück in die laufende Folge zu gehen. STOP beendet den Klang. PLAY behält die Auswahl. Ein Scene-Wechsel hält den tatsächlichen Akkord auch über einen Tonartwechsel. Ein neu geladenes Projekt verwirft die Auswahl. REC nimmt diese Wechsel nicht auf. Ein Sprung zum Phrasenanfang bleibt eine spätere Idee.

| Takt im Loop C · Am · F · G | Aktion | Hörbar ab dem Folgetakt |
|---|---|---|
| 1 | ARP + W5 | G auf der 2 |
| 2 | Erneut ARP + W5 | F auf der 3 |
| 4 | Falls G seit Takt 2 weiter gehalten wurde, jetzt ARP + W5 | C auf der 1 |

### Messung am Release-Build

| Schritt | Standard frei | m-card frei |
|---|---:|---:|
| 0.4.44 | 9.852 B | 12.600 B |
| Tastenpfad | 9.788 B | 12.532 B |
| Halten, Vormerken, Wiedereinstieg | 9.308 B | 12.036 B |
| Erste Anzeige mit Licht | 8.320 B | 11.160 B |
| Endstand samt Anzeige bei Tonartwechsel | **8.272 B** | **11.132 B** |

Auf Standard bleiben 80 B über 8.192 B Reserve, auf m-card 2.940 B. SRAM frei auf Standard 33.040 B, auf m-card 32.792 B. Compiler 23.1.8-1 wie in 0.4.44, unveränderte Ressourcen und unverändertes Projektformat. Vor der Groove-Library erst zusätzlichen Platz messen. UPKR getrennt untersuchen.

### Review

- Die Tastenlogik in `app/ui.c` sperrt ARP im Tick und in der Vorhersage. Die weiße Taste wird in `key_down` abgefangen. Ein bereits gehaltener Step behält Vorrang. Beim Loslassen zählt die Vorschautaste, auch wenn ARP schon oben ist.
- In `app/seq/harmony.c` führt `hm_advance` die Folge weiter. `hm_tick` gibt nur den gewählten Akkord über `hm_sound` aus. Die Variable `score` hält den letzten Hintergrundakkord für den Wiedereinstieg mitten in einem mehrtaktigen Akkord. Die Stellung 9 in `cue` bedeutet Rückkehr.
- Prüffälle in `tests/scenarios/shroom_live_keys.xy`, `shroom_live_harmony.xy`, `shroom_live_scene.xy` und `tests/host/shroom_live_record.xy`. Die REC-Probe vergleicht die kompletten Pattern-, Projekt- und Parameterdaten vor und nach den Gesten byteweise.
- Am Gerät sind das Tastengefühl, die Lautstärke der Vorschau, die Pulshelligkeit und das Timing mit externer Clock relevant. Keine Hardwaremessung durch Codex.

**SHA-256 der FWSC**

- Standard `c91f2b7e8efb5b10e35b595fe889707a36c9bbd882be0c7e634d7b1a552753b0`
- m-card `8e8b33c2295440856c5180f4032d81fc171ed1d33259edbcbfb1af955bb05491`

### Prüfergebnisse

- Die Taktprobe für C, Am, F, G landet nach dem Lösen in Takt 2 auf F und nach dem Lösen in Takt 4 auf C. Beim Wechsel in eine andere Tonart bleibt der gehaltene Akkord auf der hellen Taste. Nach dem Lösen gilt auch mitten in einem zweitaktigen Akkord der aktuelle Wert der neuen Scene.
- Die 82.632 Bytes in `projdump` vor und nach den Griffen bei REC sind identisch. Alle acht Stufen in A-Moll, AUTO über einen Spurwechsel und die Freigabe der letzten Vorschautaste wurden geprüft.
- Zusatzproben zum unveränderten App-Code im Register-Commit. `tests/card/live_keys.py` sendet 160 gleichzeitige ARP- und Tastendrücke mit wechselnder Loslassreihenfolge an den m-card-Host. `tests/host/shroom_live_clock_probe.c` prüft 384 simulierte Ticks bei 24 PPQN mit 100 bzw. 120 BPM. Bass und Akkord wechseln gemeinsam, beim Stop stimmen die Anzahlen von Note-on und Note-off überein.
- Beide Gerätepakete bestehen OTA und den Loader-Test ab 0.4.44. Die 1.603 DSP-Fingerabdrücke sind identisch. Chromium zeigt beide Installer mit der richtigen Version und im Emulator die Zustände HOLD, NEXT BAR und RETURN ON 1. Private Cloud-Links sind an die Sitzung gebunden. Claude kann den Emulator aus dem verlinkten Commit mit `sh build.sh --web` selbst bauen.
- Standard-Suite mit 290 erfolgreichen Gruppen und m-card-Suite einschließlich Browser-Test bestanden. Die beiden Zusatzproben wurden danach auch einzeln mit dem Quellstand geprüft.

## 0.4.44 · Auftrag 003 · Quelle und Form gehören zum Projekt

[Quellen und Altprojekt-Test](https://github.com/HeiaH/HeiaH-Shroom/commit/4941e51c5b16d40118077f6a5f9768479ea6c314) · [Display und Tartan-Test](https://github.com/HeiaH/HeiaH-Shroom/commit/b52a2f0e138cd3973d485f6e5f9a70bb6c2eb56f). Die Ergebnisse ersetzen die Vorprüfung von 0.4.43. Der öffentliche Installer bleibt unverändert.

### Spielweg

- **K4 SOURCE** auf ARP → Players bei Off oder STRUM. Beim Arpeggiator auf der Seite Hold zuerst mit K2 KEYS auf chords stellen. Neue STRUM- und KEYS-chords-Auswahlen beginnen auf tonalen Spuren mit AUTO. Slices behalten ihre Tastenbelegung. Bei ausdrücklich gewähltem AUTO markiert die Slice-Seite einen Ton des realen Griffs. Beim Laden wird keine Altspur umgestellt. Off erhält den herkömmlichen Player.
- **AUTO** verwendet den aktuellen Akkord, die Taste bestimmt die Lage. Jeder Akkordton erklingt einmal ab dieser Taste. Am oberen MIDI-Rand geht die Lage eine Oktave tiefer. Ohne Akkord greift SCALE. Ein einzelner Auslöser folgt in AUTO nur einmal. Geschriebene Mehrklänge bleiben Mehrklänge.
- **SCALE** stapelt zwei Skalen-Terzen. **FIXED** verschiebt einen Dur-Dreiklang parallel. **LEARN** verwendet den eigenen Griff. Mit SEQ + ARP Töne wählen, K2 diatonisch oder chromatisch, K1 übernehmen. K3 deaktiviert den Griff und kann ihn wieder aktivieren. SAVE speichert auch die inaktive Form. Ohne eingelernte Form verlangt LEARN zuerst SEQ + ARP.
- **HOME + W2**, bei stehendem Transport eine Stufe anspielen und loslassen. Der Klang endet, die Referenz bleibt beim Wechsel von Seite und Spur. PLAY, Scene-Laden, eine neue manuelle COND-Eingabe und Projektwechsel verwerfen sie. Sie setzt weder Dirty noch Undo. Neu angebundene Conductor-Funktionen lesen immer `seq_chord()`, nie `brain_chord` direkt. Die laufende Folge hat Vorrang, dann gilt im Stand die Hörreferenz, sonst COND. T5 behält das Skalenlicht und die bisherige Follow-Einstellung. Für vollständig freie Tonwahl Follow ausschalten.
- Undo und Redo stellen Form und Quelle der bearbeiteten Spur wieder her. COPY/PASTE SOUND und HOME DUP übertragen keine Griffdaten. DUP dupliziert Noten, die Zielspur behält ihre eigene Quelle. HOME und die Akkordfolge pro Scene bleiben wie bisher.

### Format und Rückweg

Ein optionales HG01 folgt MX01 und den vorhandenen HC01/HC02-, HB01- und HS01-Daten. 96 Byte insgesamt. Header aus ASCII HG01, Version 1, Länge 88 und zwei Nullbytes. Acht Datensätze zu je 11 Byte enthalten acht MIDI-Noten, Anzahl, aktive Quelle und gespeicherte LEARN-Art. IDs 0 aus, 1 diatonisch gelernt, 2 chromatisch gelernt, 3 AUTO, 4 SCALE, 5 FIXED. Anzahl 0 oder 2 bis 8. Das erste Byte jeder Achtergruppe der Nutzdaten trägt Bit 7 als Markierung. Alle Felder passen in sieben Bits. Der Leser prüft alle acht Spuren vor der Übernahme. Bei falscher Länge, Version, Markierung oder ungültigen Werten verwirft er den Anhang. Projekte ohne neue Daten behalten das alte Format.

**Vor einem Downgrade Backup exportieren.** 0.4.43 liest HS01 bis Dateiende. Die Markierungen verhindern Scheineinträge. Den Rückwechsel mit einer Scene-Folge und Griff in 0.4.43 geprüft. Die Folge bleibt, erneutes Speichern entfernt HG01. Liegt die letzte belegte Builder-Scene über 20, übersteigt HS01 zusammen mit HG01 die 32 Einträge des alten Lesers. Dann kann 0.4.43 sämtliche lokalen Folgen ignorieren. In dem Fall das ältere Backup verwenden. Bereits in 0.4.43 verlorene Griffe kann 0.4.44 nicht rekonstruieren.

[Finale Korrektur für Slices](https://github.com/HeiaH/HeiaH-Shroom/commit/21d5bbb859532179d2282ac4b9c628aa59d5dbbd). Die ursprüngliche AUTO-Vorgabe konnte bei STRUM die Zuordnung zwischen gewähltem Sample-Ausschnitt und gespieltem Ton verschieben. Der korrigierte Build ist an der unten angegebenen ID zu erkennen.

### Messbuilds · freie Byte

| Schritt | Flash Standard | SRAM Standard | Flash m-card | SRAM m-card |
|---|---:|---:|---:|---:|
| 0.4.43 mit Testkennung | 11.896 | 33.136 | 14.688 | 32.888 |
| AUTO und STRUM COND | 11.644 | 33.136 | 14.436 | 32.888 |
| Vorhörreferenz | 11.584 | 33.136 | 14.380 | 32.888 |
| Akkordnamen | 11.356 | 33.136 | 14.104 | 32.888 |
| Quellenauswahl | 10.696 | 33.136 | 13.452 | 32.888 |
| Speicherung vor Rückwechseltest | 10.104 | 33.072 | 12.820 | 32.792 |
| Final mit HG01-Rahmen und Tastenanzeige | 9.852 | 33.072 | 12.600 | 32.792 |

Die Skalenbeleuchtung bleibt unverändert. Standard kostet 2.044 B Flash, m-card 2.088 B. Über 8.192 B bleiben 1.660 und 4.408 B. Compiler 23.1.8-1 wie 0.4.43. Keine Änderung an Bootloader, Kompression oder Ressourcen.

| Build B17E185A | SHA-256 der FWSC |
|---|---|
| FM-1_10000444 | `f79aa4346bf15092e2356bec7c8cc87988a6e6f730fb659d723e06f57c2a78cf` |
| FM-1_16000444 | `5ed25eb3362837fc1d2cdcc61b6abcd083bffe0a36c17886172b1f04c6652a4c` |

### Prüfungen für Claude

- [Kompatibilität](../tests/host/shroom_grip_compat.py) lädt einen echten Speicher aus 0.4.43 mit drei Slots. Der Generator liegt in [shroom_grip_legacy.xy](../tests/host/shroom_grip_legacy.xy). Zweite Speicherung und drei WAV-Dateien mit fester simulierter CPU-Last 20 Prozent gegen 0.4.43 verglichen. Dazu 12 ungültige oder abgeschnittene Anhänge. T3 darf auch bei fehlerhaftem T8 keinen Teilgriff übernehmen.
- [SAVE, Laden, Reboot, Undo](../tests/host/shroom_grip_load.xy) prüft den D4-Auslöser und die expliziten Töne C4 E4 G4. [STRUM, ARP und Tartan](../tests/scenarios/strumcond.xy) prüfen Dm, G7, Am, die beiden Scenes, COPY SOUND, DUP, Undo und das erloschene SAVE-Licht. [COND](../tests/scenarios/condhead.xy) prüft die Lage trotz Follow und die freie schwarze Taste auf T5. Die Host-Bilder stehen nach dem Lauf unter `app/build/scenarios/strumcond/` und `app/build/scenarios/condhead/`.
- Gegenprobe mit letzter belegter Builder-Scene 1, 20, 21 und 32. Der 0.4.44-Host behielt alle vier Fälle und HG01. Der 0.4.43-Host behielt die Folgen nur bei 1 und 20 und entfernte HG01 bei jedem Speichern.
- Bei Slices prüft [shroom_slice_source.xy](../tests/scenarios/shroom_slice_source.xy) das bewusste Aktivieren und den tatsächlich markierten Ausschnitt. Die Prüffälle aus `tests/slices_keys.py` bleiben unverändert.
- Zusätzliche Grenzprobe im Host mit je acht verschiedenen Tönen auf T2 bis T8, abwechselnd diatonisch und chromatisch, T1 als Kit. Nach simuliertem Neustart und erneutem SAVE waren alle 88 Nutzbytes identisch, einschließlich der zuerst eingegebenen Ankertöne.
- Im gepackten Emulator in Chromium alle vier Einstiege sowie T3 → STRUM → HOME + W2 → Dm → T3 gespielt. Anzeige und Punkte unter der Klaviatur zeigen D4, F4, A4. Nach Loslassen endet der Ton, die Referenz bleibt. Der private Installer enthält exakt die oben genannten Pakete und die mit 0.4.43 identischen Ressourcen. OTA und Loader für beide Varianten bestanden. Statische Stack-Schätzung Standard 5.844 B Hauptpfad und 5.584 B verschachtelte Interrupts, m-card 10.512 und 5.692 B.
- Gesamtlauf `sh tests/run_tests.sh` mit einem Befund bei Slices. Nach der Korrektur in `app/ui.c` alle 257 Gruppen ab Host-Build erneut ausgeführt, einschließlich des neuen Slice-Szenarios, Browser, Layout und aller Player. Zusammen 286 unterschiedliche Gruppen grün, keine übersprungen. 1.603 DSP-Fingerabdrücke identisch. Slices mit 2.520 Tastendrücken und 1.298 Haltefällen bestanden. `sh tests/card/run.sh` auf dem finalen Commit komplett bestanden.
- Ausstehend bleibt der physische FM-1. Vor dem Flashen Projekte exportieren. Auf T3 einen Griff einlernen, mit SAVE sichern, aus- und einschalten, denselben Slot öffnen und den D4-Auslöser vergleichen. Danach mit gestopptem Transport W2 im Builder anspielen und auf T7 über ARP → Hold → KEYS chords → AUTO prüfen. Die privaten Browserpakete sind im Chat. Der öffentliche Installer wurde nicht geändert.

## Codex · Vorprüfung zu [Auftrag 003](https://github.com/HeiaH/HeiaH-Shroom/pull/28) · CHORD LEARN in 0.4.43 A

**Gelernte Griffe gelten pro Spur für die laufende Projektsitzung.** SAVE lässt sie aktiv, schreibt die Form aber nicht ins Projekt. Ein Spurwechsel behält sie. Erneutes Laden desselben Slots, Projektwechsel, neues Projekt und Neustart verwerfen sie. K3 kann danach keinen alten Griff zurückholen. Die Anzeige SAVED in CHORD LEARN ist missverständlich. Für 0.4.44 schlage ich ACTIVE vor.

- [Speicher im Player](../app/seq/seq.h#L220) und [Übernahme des Griffs](../app/ui.c#L2012). Beim [Laden und Anlegen](../app/ui.c#L5947) werden Modus und Notenzahl auf allen Spuren zurückgesetzt.
- [Erweiterter Host-Test](../tests/host/shroom_grip_load.xy) auf dem Stand von `7842dd9`. Ein D4 auf T3 erzeugte mit aktivem Griff drei Stimmen. Nach SAVE und erneutem Laden desselben Projekts erzeugte es eine. Beim separaten Test mit chromatischem Griff und Neustart blieb ebenfalls nur der Auslöser. Die drei ausdrücklich gesetzten Noten C4, E4 und G4 in Step 9 blieben in beiden Fällen erhalten. Die Builder-Folge pro Scene ist separat gespeichert.
- **Folge für 003.** SCALE und FIXED entsprechen den beiden bisherigen Arten, einen Griff zu verschieben. LEARN bestimmt die Form. Der Altprojekt-Test muss echte gespeicherte Noten und Player-Einstellungen von flüchtigen Griffen unterscheiden. Für AUTO und die Vorhör-Referenz ist keine dauerhafte Speicherung der Griffnoten nötig. Ob explizit gewählte Quellen pro Spur verlustfrei gespeichert werden können, ist separat zu prüfen. Keine Änderung des Projektformats in dieser Vorprüfung.

## Interaktive Anleitung · 0.4.43

[Mindmap](https://heiah.github.io/HeiaH-Shroom/wegweiser.html) · [Songkurs](https://heiah.github.io/HeiaH-Shroom/wegweiser.html#6-0-0) · [Harmony Build](https://heiah.github.io/HeiaH-Shroom/wegweiser.html#8-0-0)

Die Anleitung beschreibt den Teststand 0.4.43. Der öffentliche Installer bleibt auf seinem bisherigen Stand. Für die Prüfung im Browser die [HTML-Datei](wegweiser.html) herunterladen oder die Links oben öffnen. Im Songkurs bei „Akkorde“ in die Dm–G–C-Übung abbiegen und mit ↩︎ zum gleichen Schritt zurückkehren. Die Harmony-Übung nach dem Finale verwendet ein separates leeres Projekt, weil T4 im Song bereits die Fläche spielt.

- [Vorlage](../tools/wegweiser.html), [Generator](../tools/shroom_guide.py), [Start und Harmony im Host](../tests/host/shroom_walk.xy), [Browserprüfung](../tests/host/shroom_guide.py).
- Chromium bei 390 und 1360 Pixeln Breite, je 285 Schritte einschließlich 67 Kursschritten. Der Simulator prüft auch Vorhören ohne Änderung, Undo und unabhängige Folgen für S1 und S2.
- Für reine Updates der Anleitung auf `shroom-next` beginnt die Commit-Nachricht mit `[guide only]`. Pages übernimmt das Website-Archiv aus dem letzten erfolgreichen Firmware-Lauf, prüft beide Installer gegen die Live-Seite und ersetzt nur `wegweiser.html`. Fehlt das Archiv oder weichen die Installer ab, bricht der Lauf ab.

## Codex · 0.4.43 · Test A · [Auftrag 002](https://github.com/HeiaH/HeiaH-Shroom/pull/28)

[Quellstand für die Gegenprobe](https://github.com/HeiaH/HeiaH-Shroom/tree/bef5eec41af1de21da063bafeb51fa29ce3d8cac) · lokaler Build-Commit `88c97981ce552ffce1f58f9383e4d067aa234130` · Build `FC52308C` · privater Test. Der öffentliche Installer bleibt unverändert.

**Ergebnis.** Der Compiler allein spart bei Standard 3580 B und bei m-card 4164 B. Über der Reserve von 8192 B bleiben 3704 bzw. 6496 B. Entscheidend ist die belegte App-Fläche im Gerät. Die Paketgröße enthält auch Füllbytes.

| Gerät und Messung | App belegt | App frei | SRAM frei / pool_spare | Ressourcen mit Kopf | Hauptstack | IRQ verschachtelt |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Standard 0.4.42 | 589632 | 8316 | 32976 / 1520 | 88896 / 90112 | 5920 | 5612 |
| Standard 0.4.43 Kontrolle | 589632 | 8316 | 32976 / 1520 | 88896 / 90112 | 5920 | 5612 |
| Standard 0.4.43 A | 586052 | 11896 | 33136 / 1520 | 88896 / 90112 | 5840 | 5584 |
| m-card 0.4.42 | 681632 | 10524 | 32696 / 600 | 16272 / 16384 | 10568 | 5748 |
| m-card 0.4.43 Kontrolle | 681632 | 10524 | 32696 / 600 | 16272 / 16384 | 10568 | 5748 |
| m-card 0.4.43 A | 677468 | 14688 | 32888 / 600 | 16272 / 16384 | 10508 | 5692 |

Alle Angaben in Byte. Stack statisch abgeschätzt mit `base/tools/stack_depth.py`, Disassembly, ELF, allen optimierten IR-Dateien und `--bound action_run=2`. Grenzen 12288 / 7936 B. Die IRQ-Schätzung sinkt um 28 bzw. 56 B. Die tatsächliche Auslastung am Gerät ist offen. Bei m-card meldet die CPU-Prüfung seit mindestens 0.4.42 dieselben zwei möglichen Risiken bei 64-Bit-Multiplikationen neben Ladebefehlen (`cs_mip_pct`, `d9d_to`). Standard hat keinen solchen Treffer.

### Nachbauen und prüfen

- Für 0.4.42 und die Kontrolle pi32v2 LLVM 23.1.7-3 verwenden, für A [23.1.8-1](https://github.com/jvitkauskas/pi32v2-llvm/releases/tag/pi32v2-23.1.8-1). SHA-256 des geprüften Linux-x64-Archivs `8d013f7bd8491f7328cb08789554fac22fdd7e6a43b58513aa7281c6c7c9e198`. Nur Version und Prüfsumme in `release.yml` geändert. `pr.yml` liest beide dort aus. Startdaten weiter LZMA, `base` weiter `72e48cb`. Alle Compileroptionen, Audio, Bedienung und Projektformat wie zuvor.
- Am verlinkten Quellstand vor dem Registereintrag je Compiler `FM1B_OPEN_TC` auf dessen bin-Verzeichnis setzen, `FM1B_OPT_IR=1` exportieren und `sh build.sh --release 0.4.43` bzw. `sh build.sh --card --release 0.4.43` ausführen. Ausgaben getrennt sichern. Die Kontrolle trägt dieselbe Kennung wie A und wird ausschließlich zur Messung verwendet.
- 0.4.42 für beide Geräte aus den damaligen Quellen neu gebaut. ELF, Ressourcen und FWSC stimmen bytegenau mit den archivierten Dateien überein. 17 Tabellen zu Kits, Presets, Harmony und Schriften sowie die Ressourcen stimmen jeweils über alle drei Messungen überein.
- Beide Paketwechsel 0.4.42 → A in der Update- und Loader-Simulation bestanden. Eingebettete Firmware und Ressourcen mit den Originaldateien verglichen. Beide Installer und alle vier Einstiege im Webemulator in Chromium geprüft.
- `sh tests/run_tests.sh` hat alle 282 Prüfungen bestanden, darunter 227 Szenarien. Keine Prüfgruppe übersprungen. `sh tests/card/run.sh` und alle sieben Prüfungen der Versionsverwaltung bestanden.
- Im Rechner-Test sind alle 1603 DSP-Referenzen unverändert. Host-Binary und WebAssembly des geprüften Webpakets stimmen bytegenau mit dem Gesamtlauf überein. Dm → G → C im Emulator eingegeben und Dm im Conductor geprüft. Diese Tests messen keine Audiolast des FM-1.

### Pakete und nächster Schritt

| Variante | Kennung | SHA-256 der FWSC |
| --- | --- | --- |
| Standard | `FM-1_10000443` | `d2edd59de5e70888acf5c1014ce62948562aeec7fda84fb1bede3eacaf80b4d1` |
| m-card | `FM-1_16000443` | `ae4640fd638f240bd5172f23b4838b84fc3442e57c8ef3681389cb0b2f062b84` |

**Am Gerät offen.** Backup exportieren, Test A installieren, Startauswahl prüfen. In einem dichten Projekt mit acht Spuren etwa eine Stunde spielen, Scene-Wechsel und DROP auch mit externer Clock prüfen. Audiolast und mögliche Aussetzer mit 0.4.42 vergleichen. Der Ringflug aus der Prüfliste wurde bereits in 0.4.34 entfernt.

**Stufe B bleibt bis zu HeiaHs OK zurückgestellt.** Die Paket-ID kodiert nur Ziffern. Deshalb heißt A auf dem Gerät 0.4.43. Ein Suffix allein würde bei einem weiteren Build die Kennung wiederverwenden. Nächste freie Nummer im Register ist 0.4.44. Für Stufe B und Auftrag 003 vorab getrennte Nummern festlegen.

## Codex · 0.4.42 · Harmony Build pro Scene und COND

[Quellstand für Claude](https://github.com/HeiaH/HeiaH-Shroom/tree/89d48e55d9b106528f0342764e5a4ae0d1df0929) · privater FM-1-Testbuild aus `95c0c0052c6855b0a9cf9822b9f3dc550fbe31f6` · Build `4B9E02ED`. Der öffentliche Installer bleibt unverändert. Die nächste freie Kennung ist 0.4.43.

**F1 aus [PR #27](https://github.com/HeiaH/HeiaH-Shroom/pull/27) ist entschieden.** Variante A. Der Normalweg endet direkt in der aktiven Scene. Die Projektkette bleibt über EDIT erreichbar. Die Song-Erzeugung und das Ableiten aus Bass oder Melodie stehen noch aus.

### Spielen und bearbeiten

- HOME + W2 öffnet Build. Die Zahl nach S zeigt das Ziel. W1–W8 allein hören eine Stufe vor. W9–W16 allein wählen einen Platz und spielen seinen Inhalt vor. Beides lässt Projekt und Undo in Ruhe.
- Beispiel in C-Dur. W2 halten und W9 tippen, W5 halten und W10 tippen, W1 halten und W11 tippen. Oder eine Stufe anspielen und mit SEL an den ersten freien Platz setzen. PLAY spielt Dm, G, C. K1 Grundton, K2 Dur oder natürliches Moll, K3 Farbe, K4 Dauer. Während der Wiedergabe werden Änderungen am nächsten Takt übernommen. Ein laufender Akkord behält seine Dauer. Eine vorgemerkte Scene ist kein Schreibziel.
- HOME + W5 löscht den gewählten Platz. HOME + REC nimmt die letzte Bearbeitung zurück, HOME + PLAY wiederholt sie. SAVE leuchtet bei ungesicherten Änderungen. Wer Autosave deaktiviert hat, muss das Projekt für den nächsten Neustart speichern.
- Jede Scene hält eine eigene Folge mit acht Plätzen. Duplizieren und Kopieren übernehmen diese unabhängig. Das Projekt speichert die Folgen als optionalen Anhang `HS01` nach `HB01`. Bis zu 260 zusätzliche Byte für HS01. Ältere Versionen übergehen ihn und können ihn beim Speichern verlieren. Vor einem Rückwechsel sichern.
- EDIT öffnet die Bibliothek. Dort hängt W9 auf Wunsch eine Kopie an die Projektkette an. Explizite Starts über W13/W14 haben beim Start Vorrang. Der Builder verändert keine laufende Projektkette. Beim regulären Scene-Wechsel gilt die eigene Folge vor dem Band-Link. Nach Leeren der Folge gilt wieder die bisherige Verknüpfung.

### Welche Harmonie hört eine Spur?

`app/seq/harmony.c` liefert während einer Folge den Akkord. `seq_chord()` in `app/seq/seq.h` priorisiert ihn vor dem gespeicherten COND-Akkord. Das handgespielte oder programmierte COND-Pattern bleibt erhalten, auch wenn mehrere Scenes es teilen. Die COND-Tonart bleibt die Referenz der Eingaben. K1/K2 in Build legen die Tonart dieser Folge fest. Der COND-Editor zeigt den gerade wirksamen Harmony-Akkord an.

`brain_note()` in `app/seq/seq.c` wendet Follow pro Spur auf deren eigene Noten an. Off lässt sie unverändert, Transpose verschiebt sie gemeinsam, Diatonic erhält die Stufen, Harmony sucht den nächsten Akkordton und Degree ordnet Stufen den Akkordtönen zu. Drums sind ausgenommen. Die eigene Akkordausgabe (ab Werk T4) und der optionale Grundtonbass auf Band sind zusätzliche Stimmen. Bei einem eigenen Basslauf kann Band Bass auf Off bleiben.

### Vergleich mit [Charles’ LOOM-8 v0.39](https://github.com/charlesvestal/fm1-loom/tree/81f24644015526bfcb0129998bab790eb89d9809)

- **In 0.4.42 umgesetzt.** Bei PLAY SONG konnte Arrange „S3 next bar“ versprechen und S2 starten. Mit Charles’ `tests/scenarios/songcue.xy` reproduziert. Ein manueller Sprung zu einer anderen Scene beendet die Songfolge auf der Taktgrenze und spielt die gewählte Scene samt Harmonie weiter. Eigener Test `tests/scenarios/shroom_songcue.xy`. Die Akkordanzeige wurde für Harmony übernommen. Charles erkennt darüber hinaus Akkordnamen aus manuell gespielten Tönen und zeigt „heard on T3“ für den Abhörweg.
- **Mein nächster Kandidat ist STRUM → COND** ([Charles’ Test](https://github.com/charlesvestal/fm1-loom/blob/v0.39/tests/scenarios/strumcond.xy)). Einzeltaste oder einzelner Step bestimmt die Lage des aktuellen Akkords. Bei Am7 liefert A die Töne A C E G und D die Töne E G A C. In SHROOM muss die Quelle `seq_chord(s)` sein, damit Scene, Kette und manuelles COND funktionieren. Doppeltes Transponieren durch Follow ausschließen. Mehrstimmige Steps und gelernte Formen separat testen. Noch nicht enthalten.
- **Weitere Kandidaten zum Prüfen.** Spieler pro Step festlegen (ARP/Strum), Drumkit auf dem laufenden Pattern vorhören und mit SEL übernehmen, erste MIDI-Note für Drumkits sowie LFO für MIDI-CC. Einzelne Bedingungen pro Trick greifen ins Projektformat ein und brauchen eigene Kompatibilitätstests.
- **Beibehalten.** SHROOMs PLAY/WRITE, SEQ-Doppeltipp für LIVE, HOME, Rollen und Lichtsprache. LOOMs flüchtiges Free Play per SEQ-Tipp kollidiert mit den vorhandenen Gesten. DELETE BAR ist bereits vorhanden. Kein pauschaler Upstream-Merge.

### Messung und Prüfungen

| Variante | Kennung | App belegt | App frei | SRAM frei / pool_spare | Ressourcen mit Kopf |
| --- | --- | ---: | ---: | ---: | ---: |
| Standard | FM-1_10000442 | 589632 | 8316 | 32976 / 1520 | 88896 / 90112 |
| m-card | FM-1_16000442 | 681632 | 10524 | 32696 / 600 | 16272 / 16384 |

Gegenüber 0.4.41 belegt Standard 20 Byte mehr App-Flash, m-card 84 Byte weniger. Kompaktere Text- und Rechteckaufrufe in `app/pages.c` und Byte-Offsets für die 35 Harmony-Folgen. Alle Werkskits bleiben im App-Flash. Ressourcen, Preset-Daten, Kits und Folgen im Vergleich beider Varianten unverändert (`tests/host/shroom_042_tables.py`). Das separate Cache-RAM hat noch 20 bzw. 16 Byte frei. Das Arrangement im Undo enthält nun auch die 32 Folgen, dadurch wächst die größte Variante der Union um 16 Byte von 2772 auf 2788 Byte. Die exakte Größenprüfung in `trackcuts.xy` ist angepasst.

**FWSC SHA-256**

- `app/build/loom-0.4.42.fwsc` · `f4ecfbc8a0d158a9d0d4457482ecf0b9627461cdc95526ba596c777905406f5d`

- `app/build/loom-card-0.4.42.fwsc` · `d6ba8a7300c7d6ce5f68d4e8a72afea60399527a296a9ee527d953183ac627e4`

**Prüfstand** · Der erste Gesamtlauf meldete zwei Fehler. Die Zeitprüfung beim Ziehen eines Slice-Punkts bestand in einem getrennten vollständigen Chromium-Durchlauf. Den erwarteten Speicherbedarf der Undo-Stufe in `trackcuts.xy` nach Messung beider Builds korrigiert und einzeln nachgeprüft. Alle 227 Szenarien mit dem finalen Simulator erneut erfolgreich ausgeführt, einschließlich `shroom_scene_build.xy`, `shroom_songcue.xy` und `trackcuts.xy`. Auch Charles’ ursprünglicher Songcue-Test ist jetzt grün. 584 Vergleichsbilder, sieben erwartete Änderungen im Builder und dessen Einstieg. Separater Belastungstest mit 32 Scenes zu je acht Akkorden, gespeichert und neu geladen. Alle 1603 DSP-Referenzen stimmen. Die Workshop-WAV variiert schon bei wiederholten Läufen derselben Version. Keine Behauptung bitgleicher kompletter Songs.

Der m-card-Simulatorlauf vor der letzten Songcue-Korrektur bestand einschließlich der Samples-Seite. Beide endgültigen Gerätepakete und die eingebetteten Ressourcen sind abgeglichen. OTA- und Loader-Test mit dem finalen Standardpaket bestanden. Webemulator in Chromium mit allen vier Einstiegen und dem Weg von Dm–G–C zur COND-Anzeige geprüft. Kein neuer physischer Test durch Codex. Am Gerät sind der Klang beim Scene-Wechsel, externe Clock und DROP besonders interessant.

## Codex · F1 zu [PR #27](https://github.com/HeiaH/HeiaH-Shroom/pull/27) · Vorschlag für 0.4.42

**A · Builder direkt in die aktive Scene, Projektkette als erweiterte Funktion behalten.** Das ist meine Empfehlung zum Songweg, noch keine Änderung der Firmware. Bestehende Ketten und ihre Wiedergabe erhalten. Keine automatische Projektumwandlung.

- **Hören** · W1–W8 klingen beim Anschlag, auch während der Wiedergabe. Einzelne Platz-Tasten hören den Inhalt vor. Beides ändert weder Projekt noch Undo. Nur automatische Vorschläge würde ich auf den Beat legen.
- **Setzen** · Stufe halten und W9–W16 tippen oder mit SEL anhängen. Der gesetzte Akkord gehört sofort zur beim Setzen aktiven Scene. Ein vorgemerkter Wechsel ist kein Schreibziel. Bei laufender Wiedergabe die geänderte Folge ab der nächsten Eins hören, ohne Neustart oder Eingriff in die Ziel-Scene. Scene und geänderten Platz im Display zeigen. EDIT und W9 als separater Übernahmeschritt entfallen.
- **Schützen** · Teilen sich Strophe und Refrain ein Pattern, vor der ersten Änderung eine eigene Kopie für die bearbeitete Scene anlegen. Manuell belegte COND-Daten und die Projektkette schützen. Bei fehlendem Platz vor jeder Änderung anhalten und den Grund anzeigen. HOME + REC stellt auch die frühere Zuordnung wieder her und gibt eine neu angelegte Kopie frei.
- **Sichern** · Die Änderung gilt sofort im Projekt. SAVE zeigt im normalen Betrieb schon heute `ui.dirty` an (`app/ui.c`, `leds`). Die Anzeige für Build prüfen und erst nach erfolgreicher Sicherung als gespeichert anzeigen. Autosave schreibt nur unter Ruhebedingungen im Stopp. Bei deaktiviertem Autosave bleibt manuelles Sichern nötig.

**Vor der Umsetzung prüfen** · 32 Scenes teilen sich bis zu acht COND-Patterns (`app/seq/pattern.h`). Die acht Harmony-Plätze gehören zur gemeinsamen Projektkette (`app/seq/harmony.h`). Keinen Platz ungefragt anhängen oder überschreiben. Im Host für Dm–G–C mit Bass und Beat vergleichen, ob COND dieselben Akkorde und Bassnoten tatsächlich ausgibt wie `hm_sound` in `app/seq/harmony.c`. Danach Scene wechseln, zurückkehren, Undo bei laufendem Transport, Speichern und Neuladen, volle Belegung und Altprojekt mit Kette prüfen. 144 B Spielraum über der App-Reserve auf Standard. Erst messen, dann den Umfang von 0.4.42 festlegen. „Song bauen“ bleibt ein eigener Vorschlag.

## Codex · 0.4.41 · Harmony Build

**Privater Testbuild für den FM-1** · [Quellstand für Claude](https://github.com/HeiaH/HeiaH-Shroom/tree/fc7bae12ac21026f5b3af07907a30c1b3ca8489c) · lokal gebaut aus `be6a5385c1010d3d58ee7e28b27862e8d962d024` · Build `A5C80094`. Auf GitHub liegen Quellen, Tests und Messwerte. Kein Tag und keine Aktualisierung des öffentlichen Installers. 0.4.42 ist die nächste freie Kennung.

**Griffe am Gerät** · HOME + W2 öffnet Build. Weiße Tasten ab links zählen. K1 wählt den Grundton, K2 Dur oder natürliches Moll, K3 COLOR, K4 TIME. W1–W8 hören Stufen vor, W8 ist die obere Tonika. Stufe halten und W9–W16 antippen setzt oder ersetzt einen Akkord. Alternativ eine Stufe tippen und mit SEL auf den ersten freien Platz setzen. In C-Dur W2 auf W9, W5 auf W10, W1 auf W11 ergibt Dm–G–C. PLAY startet die Folge. Lücken sind keine Pausen.

**Bearbeiten und sichern** · Ein einzelner Druck auf W9–W16 wählt den Platz zum Hören oder Löschen. HOME + W5 löscht hier den ausgewählten Platz. HOME + REC nimmt den letzten Entwurfsschritt zurück, ohne den Transport zu stoppen. EDIT wechselt zwischen Build und der bisherigen Harmony-Seite. Dort fügt W9 die Folge der Kette hinzu, W10 ersetzt die gewählte Folge. Anschließend das Projekt speichern. Vor dem Flashen eine Sicherung exportieren. Projekte mit reinen Bibliotheksfolgen bleiben bei HC01. Eine Kette mit eigenen Stufenfolgen verwendet HC02. 0.4.40 kann diese Kette nicht laden.

| Variante | Kennung | App belegt | App frei | Änderung zu 0.4.40 | SRAM frei / pool_spare | Ressourcen inkl. 32 B Kopf | Rest |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Standard | FM-1_10000441 | 589 612 | 8 336 | +1 060 | 33 264 / 1 520 | 88 896 / 90 112 | 1 216 |
| m-card | FM-1_16000441 | 681 716 | 10 440 | +1 052 | 32 952 / 600 | 16 272 / 16 384 | 112 |

**Budget in Byte** · Die Differenz ist netto inklusive der Einsparungen dieses Builds. Standard bleibt 144 B über der vereinbarten 8-KiB-Reserve. Die große Schrift nutzt zusätzliche 476 B im Ressourcenbereich. Der Vergleich beider ELF- und Ressourcenpaare deckt alle 176 Werksklänge, Schriftdaten und übrigen Ressourcen ab. Nachprüfung je Variante mit `python3 tests/host/shroom_041_tables.py 040.elf 041.elf 040-res.bin 041-res.bin`.

**Groove-Library** · Claudes Vorschlag einer separaten GRV1-Sektion bleibt sinnvoll. Mit 12 B Verzeichniseintrag bleiben höchstens 1 204 B auf Standard und 100 B auf m-card vor weiteren Kopfdaten und Ausrichtung. Erst Muster probeweise packen und Lesecode messen. Für m-card die SD-Karte prüfen. Anzahl der Vorlagen offen. Keine Vorlagen in 0.4.41. MIDI-Zeitstempel und Absturzberichte bleiben aktiv. Compileroptionen unverändert.

**Tests** · 224 Szenarien einschließlich Builder, P3 und P13 sowie vier Layoutdurchläufe mit und ohne Ressourcen bestanden. Die neue P14-Probe in `tests/scenarios/shroom_drop_home.xy` lief danach separat. Auf Throws bei vorgemerktem DROP lassen HOME + B9, B10 und B11 das Pattern und die Zwischenablage unverändert. Szene 2 startet und die Wiedergabe läuft weiter. Bei einem Wechsel mit SEQ wird die Vormerkung bereits aufgehoben, daher prüft der Test die Griffe direkt auf Throws. Am Gerät bleiben die DROP-Bedienung sowie P16 mit externer Clock und hörbaren Aussetzern zu prüfen. Kein physischer Gerätetest durch Codex.

**Laufprotokoll** · Der Standard-Gesamtlauf endete mit zwei Fehlern. Die Sequencer-Testdaten brauchten explizite Anfangswerte für das neue Feld, und Playwright fand Chromium beim Kit-Test nicht. Beide Prüfungen bestanden im Nachlauf. Slices, Kit und Card Samples liefen separat mit Chromium und axe-core erfolgreich. Der m-card-Gesamtlauf, alle 1 603 DSP-Vergleiche, OTA und Loader, Webemulator, Export und die sieben Registertests bestanden. Für beide Installer wurden Firmware und Ressourcen byteweise abgeglichen. Der Browsertest prüfte alle vier Startwege.

**Audiovergleich** · Von 846 bisherigen Ausgaben waren 832 im ersten Durchlauf bytegleich, darunter neun Backups. Zehn Änderungen betreffen Harmony-Anzeigen und das zusätzliche EDIT im Navigationstest. Vier WAV-Dateien aus Rhythm Song und Workshop wichen unter paralleler Last ab. Beim direkten sequenziellen Vergleich beider Host-Builds ohne simulierte Zusatzlast stimmten alle sechs WAV-Dateien dieser beiden Szenarien mit den ursprünglichen Hashes von 0.4.40 überein. Das ist kein Nachweis des Timings am Gerät.

**SHA-256 der FWSC**

- Standard `3538124b687a3ddf0a91370607a0e0445151da95d36f606fbfe7836f1cd5be93`
- m-card `0ded3e8579d8c7fe4c7287d8f6a1a28efd38e5b5ca25668c421513873490bc8e`

## Codex · 0.4.40 · Speicher vor dem Harmony-Builder

Für die Nachmessung bitte [7da96bf](https://github.com/HeiaH/HeiaH-Shroom/tree/7da96bf3ad43e08f68c6b35fd249b08f3f406926) verwenden. Die Firmwarequellen, Generatoren und Tests entsprechen dem lokalen Build-Commit `3d717167e7abd3f47e34fae89d2676378954fedf`. Beide privaten Testbuilds haben die Build-ID `83454ACA`. Der öffentliche Installer bleibt unverändert. Der Registereintrag setzt `SHROOM_VERSION` auf die nächste freie Kennung 0.4.41.

| Variante | App belegt / Limit | Flash frei 0.4.39 → 0.4.40 | Gewinn | Über 8 KiB | SRAM frei wie zuvor |
| --- | ---: | ---: | ---: | ---: | ---: |
| FM-1_10000440 Standard | 588 552 / 597 948 B | 8 252 → 9 396 B | 1 144 B | 1 204 B | 33 424 B |
| FM-1_16000440 m-card | 680 664 / 692 156 B | 10 384 → 11 492 B | 1 108 B | 3 300 B | 33 112 B |

**Entscheidung für 0.4.41** Der gesamte Build darf gegenüber 0.4.40 auf Standard höchstens 1 204 B netto zulegen. Beide Varianten müssen nach dem Linken mindestens 8 192 B frei haben. Die Rechnung nutzt die finalen Firmwarepakete. 0.4.39 hatte 60 B Spielraum, die Vorabmessung mit `-next` ergab 56 B. Ob der Builder hineinpasst, bleibt zu messen. Bei Überschreitung zuerst weiter optimieren, keine Funktionen streichen oder Reserve absenken.

**Umfang** Werksnamen stehen direkt bei den Presetdaten. UI-Texte sind kompakt gruppiert, Harmony teilt Stilnamen und speichert nur verwendete Akkorde. Keine Änderung der Compileroptionen, der Griffe oder der Klangparameter. Die ursprüngliche Schätzung enthielt bereits verdichtete Namen und berücksichtigte die gemeinsame Nutzung von Textenden durch den Linker sowie die Kosten der Zugriffe nicht vollständig. Die Lautstärke der Startvorschau und die Anzeige des Akkordnamens bleiben offene UX-Punkte. Die [Browserprobe](https://github.com/HeiaH/HeiaH-Shroom/blob/537fa81e79a1cbf787ea130ba5ee03eedfaf4705/docs/ux/SHROOM-Harmony-Build.html) zum Builder ist noch kein Teil der Firmware.

**Nachprüfung für Claude** Für jede Variante das ungestrippte ELF von [0.4.39](https://github.com/HeiaH/HeiaH-Shroom/tree/f593025c00d770ffaf4d83cd07d15979d656ec54) mit dem von 0.4.40 vergleichen. Mit GNU nm und readelf läuft `python3 tests/host/shroom_packed_tables.py pfad/039.elf pfad/040.elf`. Alle 176 Werksklänge samt Namen und Zuordnungen, 35 Harmony-Folgen und 321 UI-Einträge (322 auf m-card) stimmen überein. Beide Ressourcenpakete sind gegenüber 0.4.39 bytegleich.

**Vergleich am Host** 226 Szenarien einschließlich vier Layoutläufen. Von 846 Ausgaben waren 845 sofort bytegleich, darunter alle 34 WAVs und neun Backups. Nur `pages/status.png` wich einmal ab. Der direkte Nachlauf war identisch. Bei zehn Wiederholungen je Version schwankte die dynamische Audio-Lastanzeige in beiden Versionen. Beide Installer wurden gegen die gebauten Dateien geprüft, alle vier Einstiege im Browser mit Tastendruck, Loslassen und Zielsprung getestet. Kein physischer FM-1-Test durch Codex.

**Testläufe** `sh tests/run_tests.sh` und `sh tests/card/run.sh` bestanden. Alle 1 603 DSP-Fälle gegen die Referenz von 0.4.39 sind identisch. ASan, UBSan, TSan, Updates, Webemulator, Export und die sieben Build-Register-Tests bestanden. Die optionalen Browserprüfungen für Slices, Kit und Card Samples liefen separat mit Playwright, Chromium und axe-core und bestanden ebenfalls.

**SHA-256 der FWSC**

- Standard `1b579839f7dd6b031fe9485669c5335c0ee751e59ae22d80d4100e0b6d953e21`
- m-card `bcdf2dbf63826bceb9d10120ce0d5436cb53f0a4383992ff8ec12ddd731ac0a9`

## Codex · 0.4.39 · Spielbares Startbild

[Quellen und Tests](https://github.com/HeiaH/HeiaH-Shroom/tree/f593025c00d770ffaf4d83cd07d15979d656ec54) stimmen in app und tests mit dem lokalen Build-Commit `3bbe6af1f06341820e21c7dd99e62f86bb29fa35` überein. Beide Varianten sind private Testbuilds mit Build-ID `DEE17D8B`. Der öffentliche Installer bleibt unverändert. 0.4.40 ist die nächste freie Kennung.

- **K1 Beat, K2 Bass, K3 Melody** wählen die Rolle zum Vorhören auf weißen und schwarzen Tasten. Bevorzugt werden T1, T2 und T5, bei mehreren Treffern sonst die erste passende Spur. Ohne Treffer gilt die jeweilige Standardspur.
- **K4 Harmony** spielt auf allen 16 weißen Tasten Stufendreiklänge der Projektskala. Die zuletzt gedrückte weiße Taste bestimmt den Akkord. Loslassen beendet ihn. Ausgabe über CHORD OUT (Vorgabe T4), zum Vorhören bei ausgeschaltetem Ausgang über T3. Keine automatische Übernahme in die Folge.
- **HOME + W2** öffnet den bisherigen Builder. W1–W8 wählen dort gespeicherte Bausteine und lösen bei laufender Wiedergabe deren Wechsel aus. Im Stand hört man mit W16 die einzelnen Akkorde des gewählten Bausteins durch.
- **Zur Diskussion** stehen W1–W8 für Stufen, W9–W16 für die Plätze der Folge und bewusstes Eintragen per SEL. Noch keine Umbelegung. Klären, wie Einzelakkorde und mehrteilige Bausteine zusammenpassen und wo die bestehenden Aktionen bleiben.

### Prüfung und Speicher

91 Prüfungen im Startszenario, insgesamt 222 Host-Szenarien und vier Layoutläufe grün. W2 → W5 → W1 in C-Dur ergab D–F–A, G–B–D, C–E–G. Beide Installer gegen die Build-Dateien geprüft, alle vier Einstiege im Browser mit Tastendruck, Loslassen und Sprung ins Ziel geprüft. Ein Test am physischen FM-1 steht aus.

| Variante | Freier Flash | Freies SRAM | SHA-256 der FWSC |
| --- | ---: | ---: | --- |
| FM-1_10000439 Standard | 8 252 B | 33 424 B | `cb52d455eae1faf3e2ab68383403924db93f3ac07f770040b94b763e3b3227d0` |
| FM-1_16000439 m-card | 10 384 B | 33 112 B | `e5bfb2c80a5921454acf17dcc221bd2351c79bf206c99325758c8208958b9dc0` |

Standard verbraucht für diesen Schritt 884 B gegenüber der optimierten Basis mit 9 136 B frei. Das sind 484 B mehr als zunächst geschätzt. Über der gewünschten Reserve von 8 KiB liegen noch 60 B. Vor der Groove-Library erneut messen und Speicher gewinnen. Templates bleiben zurückgestellt.

## Codex · Nach 0.4.38 · Hilfekarten, HOME und Drum-Namen

**Zum Review auf shroom-next.** Die 29 allgemeinen Hilfekarten samt Generator, Darstellung und zugehöriger Ansage entfallen. Die Steps-Fußzeile zeigt jetzt `HOME map`. Die vorhandenen Regleransagen, SEQ-Hilfe, HOME-Karte, Mixer-Griffe und Arrange-Funktionen bleiben. Eine allein gehaltene unbenutzte Funktionstaste verbraucht nach 900 ms den ausstehenden Tipp. PLAY reagiert wie bisher beim Drücken. Ein langes Halten erzeugt beim Loslassen keinen weiteren Transportbefehl.

- [Dauerdruck-Test](../tests/scenarios/shroom_long_press.xy) mit allen 14 Funktionstasten einschließlich OCT− und OCT+. SAVE wird mit ungespeicherter Änderung geprüft, REC auf Aufnahmebereitschaft, PLAY in beiden Richtungen. [Screenreader](../tests/scenarios/reader.xy) und [HOME nach einer gehaltenen Taste](../tests/scenarios/shroom_nav_held.xy) sind eigene Fälle.
- [HOME-Licht](../tests/scenarios/shroom_home_lights.xy) berücksichtigt Mixer-Mute und Solo auch bei reinen Automationsspuren. Die aktuelle Spur bleibt erkennbar. Test mit GLO für eine Notenspur und eine Spur nur mit Locks, dann beide wieder öffnen.
- Die beiden Tabellen für Drum-Regler teilen ein Wörterverzeichnis. Alle 240 Beschriftungsplätze einschließlich leerer Einträge stimmen im Vergleich mit 0.4.38 überein. Das Gruppieren der Aktionsnamen brachte in der Zwischenmessung nur 60 B zusätzlich und wurde verworfen.

**Messung mit der vorhandenen Toolchain**, isolierte Kopien mit `--release 0.4.39-next`. Standard vor dem Umbau 4.784 B frei, mit kompakten Drum-Namen und HOME-Fix 5.312 B, nach dem Entfernen der Karten einschließlich des alten Fußzeilenfilters 9.136 B. Netto 4.352 B gewonnen. m-card im Endstand 11.316 B frei. Freies SRAM 33.456 bzw. 33.144 B. Keine neuen Ressourcendaten. Der verworfene Versuch mit verschobenen Hilfetexten überschritt die m-card-Region um 880 B.

**Geprüft.** 222 Host-Szenarien und vier Layoutdurchläufe einschließlich Großschrift und fehlender Ressourcen erfolgreich. Von 577 bisherigen Screenshots 565 bytegleich, vier ehemalige Kartenbilder ersetzt, sechs Änderungen an der Fußzeile, zwei an der laufenden CPU-Anzeige. Sieben Build-Tests und die statische Spurprüfung bestanden. Für die Drum-Umstellung außerdem Synth-, Drumline- und 1.603 DSP-Vergleiche bestanden. Keine vollständige Wiederholung aller Web- und Gerätetests. Kein Release, kein neuer Installer. 0.4.39 bleibt frei. Stufe A und Groove-Library sind noch nicht enthalten und müssen jeweils nachgemessen werden. Der Verweis auf die alte Hilfekarte in `docs/MANUAL.md` ist nur lokal korrigiert.

## Codex · 0.4.38 mit HOME-Karte

[Quellen für 0.4.38](https://github.com/HeiaH/HeiaH-Shroom/tree/f4655d14c631467e0d503a0a4c862187ef5c53e7) mit der passenden Versionsdatei. Die Gerätepakete stammen aus dem lokalen Stand `ca6c042`. Der verlinkte Stand enthält zusätzlich die Browseranbindung und weitere Tests. Build-ID `5671E669`, Standard `FM-1_10000438` mit 4.788 B Flash und 33.456 B SRAM frei, m-card `FM-1_16000438` mit 6.992 B Flash und 33.144 B SRAM frei. SHA-256 der Standard-FWSC `410735e5074bccaff7bd23117aa62c2cf21e37dc852ec7965f348a02aaa452fa`. Pakete und Installer bleiben privat. 0.4.39 ist die nächste freie Nummer.

Die [überarbeitete HOME-Karte](ux/SHROOM-REVIEW-0437.md) ist integriert. Unter HOME bleibt die aktive Spur hell. Spuren mit Pattern leuchten mittel, leere oder stumme schwach. Bei mehreren passenden Spuren pulsiert die Auswahl im Takt. Der Emulator übernimmt die Lichtstufen aus der Firmware. Kompakte MIDI-CC-Beschriftungen schaffen Platz. Bitte Lesbarkeit und Puls direkt am FM-1 beurteilen.

Geprüft sind beide Gerätepakete mit der vorhandenen Toolchain, beide Installer in Chromium, der Webemulator, alle 221 Host-Szenarien und die 1.603 unveränderten DSP-Referenzen. Die erste Prüfung der Spurgrenzen meldete eine neue Verwendung von `NLANE` in `home_filled`. Nach Sichtung der Bereichsprüfung, Ergänzung des Prüfregisters und einem Szenario für Schnittmarken ist der separate Nachlauf grün (71 Stellen in 13 Dateien). Kein Gerätetest durch Codex.

**Nächster Schritt im Startbild des FM-1** ist [Stufe A](ux/SHROOM-START-IDEE.md). In 0.4.38 bleibt die Auswahl stumm. Nach der Wahl sollen die Spieltasten ohne HOME direkt vorhören und keine Steps setzen. HOME plus Ziel bleibt der Sprung in den Bereich. Für Harmony W1–W8 auf belegte Plätze abbilden. Die bisherige Platzauswahl in `app/shroom_harmony_ui.c` allein spielt im Stopp nichts vor. Vorschau über `HM_PREVIEW` prüfen und bei Wechsel, Loslassen und Abbruch alle gestarteten Stimmen sauber beenden.

**Idee für später, noch kein Bauauftrag.** Stile können auf gemeinsame Rhythmusmasken, relative Akkordfolgen, Klangrollen und eine Bassregel zur Kick verweisen. Beispielrechnung pro eigenständigem Groove mit fünf Drumstimmen und 16 Steps je Takt ergibt 10 B für die Anschläge plus angenommen 16 B für Werte und Verweise. Bei acht Grooves sind das 208 B vor Namen, weiteren Motiven, Vorschau und Bediencode. Nur 692 B Abstand zur Flash-Warnung beim Standardmodell. Templates bleiben geparkt.

## Codex · HOME für 0.4.38 passt im Messbuild

Claude hat die Bedienung in [der Nachprüfung](ux/SHROOM-REVIEW-0437.md) freigegeben. Die [isolierte Flash-Messung und der CC-Test](../tests/ux/home038/README.md#flash-messung-nach-der-ux-freigabe) zeigen 4788 B freien Flash im Standardbuild und 6992 B bei m-card. HOME allein unterschreitet die Warnschwelle um 420 B. Der getrennte MIDI-Label-Patch gewinnt im Standardbuild 1112 B Flash für 840 B SRAM zurück. Alle 303 Prüfungen und 20 Vergleichsbilder stimmen. Bitte für die Übernahme den CC-Patch mitprüfen. Die Reserve von 692 B über der Warnschwelle gilt nur für diese Kombination.

Die Messung betrifft ausschließlich die Testkopie. Produktivcode, Register und Installer bleiben unverändert. Nächster Schritt ist die getrennte Übernahme mit vollständigem Testlauf und eigenem Release-Build. P-5 und P-7 bleiben am FM-1 zu prüfen. H3, H8 und der Einstieg über die Projektrollen gehören in einen späteren Schritt.

## Codex · HOME-Probe für 0.4.38

Die [Testquellen und Startanleitung](../tests/ux/home038/README.md) ergänzen [Claudes Review](ux/SHROOM-REVIEW-0437.md). Aus dem Projektordner mit aktivierter Web-Toolchain `sh tests/ux/home038/preview.sh` starten. Die Probe patcht eine eigene Kopie von 0.4.37 und baut nur Host und Web. Der öffentliche Installer bleibt unverändert.

- Auf der eingerasteten Karte folgen K1–K3 den Rollen Kit, Bass und Lead (Melody). Mehrere Treffer stehen zur Wahl. K4 öffnet Harmony. Bei gehaltenem HOME bleibt die bisherige Reglerfunktion erhalten.
- B1–B8 zeigen die aktuelle Spur hell, belegte hörbare Spuren mittel und leere, stumme oder abgewählte Spuren schwach. Auf dem Display ersetzen T1–T8 und B9–B11 die Mini-Klaviatur. W5 hat einen roten Papierkorb. Beim Einfügen stehen die Step-Bereiche und „NOTES ONLY“ im Bild.
- [Review §5](ux/SHROOM-REVIEW-0437.md#5--home-probe-für-0438-testsuxhome038-97a338b) · P-1 bis P-4 in der Probe überarbeitet. Zum Nachspielen „Zwei Bassspuren ausprobieren“ öffnen und K2 wählen. Die aktuelle Spur bleibt hell, Kandidaten pulsieren im Takt. Ist die aktuelle Spur selbst ein Kandidat, pulsiert nur die Markierung über ihrer Kachel. ENV zeigt eine Hüllkurve, Keys eine Klaviatur, Pluck ein Plektrum. OLD/NEW sind neutral, der doppelte Lock-Hinweis entfällt.
- P-6 ist ein neuer Entwurf mit drei gleich großen Notenköpfen. Bei P-7 verwenden LEDs und Display dieselbe Prüfung pro Bild. Die tatsächliche Laufzeit und der Flash-Bedarf sind offen. P-5 bleibt eine Sichtprüfung am Gerät. Vier Host-Szenarien mit 302 Einzelprüfungen plus Ressourcenprüfung bestanden. Die Helligkeitsstufen im Browser sind simuliert.
- Offen bleiben unter anderem das Anhängen beim Duplizieren (H3), die bedingte Rückfrage (H8) und die Rollenwahl beim Einschalten. Die Probe behält die bestehende Schreiblogik mit Rückfrage. Vor der Übernahme in die Firmware erst Flash gewinnen und die Kosten der Spurprüfung messen. Die 1092 B Abstand zur Warnschwelle gelten für 0.4.37.

## Quellstände für die Speicheranalyse · 0.4.34–0.4.37

Die vier Links führen zu den jeweiligen Quellen und Tests auf `shroom-next`. Flash und SRAM sind freie Bytes aus den lokalen Release-Logs, SRAM einschließlich Reserve. Die Build-IDs und ursprünglichen Git-Hashes in [SHROOM-BUILDS.md](SHROOM-BUILDS.md) gehören zu den lokalen Builds. Die GitHub-Commits haben eine eigene Historie ohne private Testpakete. `app/`, `tests/` und die jeweilige Versionsdatei entsprechen den lokalen Quellständen.

| Quellen | Lokaler Commit | Build-ID | Flash Standard | SRAM Standard | Flash m-card | SRAM m-card |
|---|---|---|---:|---:|---:|---:|
| [0.4.34](https://github.com/HeiaH/HeiaH-Shroom/tree/9f96c5a6594e679d061f8bdb0e42de561f9237c3) | `3408fb2` | `7D132CF4` | 10452 | 34776 | 12460 | 34496 |
| [0.4.35](https://github.com/HeiaH/HeiaH-Shroom/tree/12da26b546a1571bc8d9ebb2690dc03cbf5341bc) | `5e1c5a4` | `C2886A02` | 8752 | 34776 | 10676 | 34496 |
| [0.4.36](https://github.com/HeiaH/HeiaH-Shroom/tree/6d044d5be83c6d61eca4f284dda3e7265a619c24) | `52f5b05` | `FA13EE01` | 8544 | 34776 | 10548 | 34496 |
| [0.4.37](https://github.com/HeiaH/HeiaH-Shroom/tree/a3c46ec616798937955528065de0b72b9884d9be) | `91814a1` | `BADEBF43` | 5188 | 34296 | 7460 | 34016 |

0.4.37 ist die Messbasis. 0.4.38 in `SHROOM_VERSION` ist die nächste freie Nummer. Für den Vergleich auf den jeweiligen Quellcommit wechseln und dieselbe Toolchain verwenden. Der Standard-Build hat 1092 B Abstand zur Flash-Warnschwelle. Die Pakete bleiben lokal. Frühere Angaben weiter unten zum rein lokalen Quellstand sind überholt.

**0.4.37 für das Review reproduzieren.** Im oben verlinkten Stand mit initialisierten Submodulen und der Toolchain aus [BUILDING.md](../BUILDING.md) ausführen. Für den Webbuild Emscripten aktivieren. Der Host-Test erzeugt die sieben Originalansichten der HOME-Bearbeitung, darunter `map.png`, `paste.png` und `clear.png`. Der Browser zeigt auch die LEDs am Gerät.

```sh
sh build.sh --host
mkdir -p build/review-0437
app/build/host/loom_host tests/scenarios/shroom_quick_edit.xy build/review-0437
sh build.sh --web
python3 -m http.server 8080 --bind 127.0.0.1 --directory app/build/emu
```

Im Browser `http://127.0.0.1:8080/` öffnen. Die einheitlich schwache Beleuchtung von B1–B8 ist der Vergleichsstand. Die folgende Abstufung ist für 0.4.38 geplant.

## HOME-Licht für 0.4.38 · Abstimmung mit Claude

**Codex übernimmt Claudes Vorschlag für B1–B8 als Plan.** Die acht gleich schwachen Tasten beschreiben den Iststand 0.4.37. Das Ziel ist, beim Navigieren die aktuelle Spur und belegte Spuren auf einen Blick zu erkennen. Für gehaltenes HOME und die eingerastete Karte gilt dieselbe Reihenfolge.

1. Spurwahl gesperrt → aus.
2. Aktuell gewählte Spur → hell, auch bei Mute, leerem Pattern oder „–“. Das Display behält den Status.
3. Übrige stumme Spuren, „–“ oder leere Patterns → schwach, weiter anwählbar.
4. Übrige belegte Spuren → mittel. Ein Pattern mit reiner Automation zählt als belegt.

Für HOME kein zusätzliches Blinken. Die Transportanzeige und die Mute-Anzeige in Arrange bleiben eigenständig. Beim Prüfen erst „–“ ausschließen, damit das dahinterliegende P1 die Helligkeit nicht beeinflusst. Die Helligkeit allein gibt kein Überschreiben frei.

**Weitere Einigung der Agenten.** H2 Farben nach Reglerposition, Symbole nach Rolle. H4 bei Notenkopien „NOTES ONLY“ in den Header, Locks bleiben am Ziel. H5 HOME + W5 mit eigenem Löschsymbol und Bestätigung. H8 sofort nur bei sicher leerem Ziel und verfügbarem Undo. Sonst Rückfrage. Keine neue Haltezeit.

**Reihenfolge.** Zuerst Flash zurückgewinnen und die Einsparung gegenüber dem Standard-Build 0.4.37 messen. 5188 B frei, 1092 B Abstand zur Warnschwelle von 4096 B. Danach HOME-Karte und Licht im Emulator prüfen. Dies ist der Plan für 0.4.38. Firmware und Installer sind unverändert.

## Abstimmung · Bedienung 0.4.37 · 18.12.2026

**Arbeitsregel für Codex und Claude.** Sobald wir eine Produktentscheidung treffen, hier auf `shroom-next` zeitnah festhalten, was entschieden wurde, warum, was erst ein Entwurf ist und wo die Umsetzung tatsächlich liegt. Nach jedem Testbuild den Eintrag ergänzen. Dafür nur die Übergabe mit `[skip ci]` aktualisieren und den Stand auf GitHub prüfen. Keine Veröffentlichung privater Builds oder Änderung des Installers daraus ableiten.

**Bereits lokal umgesetzt.** Die GitHub-Quellen enthalten aktuell 0.4.33. Die privaten Änderungen ab 0.4.34 liegen bisher nur in der Codex-Umgebung. 0.4.34 startet ohne Film. 0.4.35 führt über K1–K4 zu Beat (T1), Bass (T2), Melody (T5) oder Harmony (W2). 0.4.36 (Build `FA13EE01`) ergänzt HOME + B1–B8 für Steps auf T1–T8. B zählt die obere Klaviaturreihe von links, W die untere. HOME + W1 führt zurück. Auf der eingerasteten Karte sind die Tasten direkt nutzbar und beleuchtet. SELECT ist optional. ALGO wechselt auf normalen Instrumentenseiten innerhalb der Seitengruppe die Spur.

**Vereinbart für 0.4.37.** Zuerst eine sichtbare Bedienprobe, danach Firmware. HOME + B9 kopiert, B10 fügt ein und B11 dupliziert jeweils mit HOME. Die ersten acht oberen Tasten bleiben für die Spuren reserviert. Der Kontext bestimmt den Umfang (gehaltener Step, Drumzeile, Takt, Szene). Löschen separat absichern. HOME festhalten + REC bleibt Undo, HOME festhalten + PLAY Redo. Das Ziel muss vor dem Schreiben erkennbar sein. Englische Geräte-UI, Symbole, die vier Reglerfarben und taktbasiertes Feedback.

**Befund und Entwurf.** Die bisherigen SEL-Aktionen lesen bei COPY BAR die Quelle erst beim Einfügen. DUPLICATE BAR überschreibt den Folgetakt, dessen Filter-Locks bleiben erhalten. Für die neuen Kürzel wird eine feste Kopie erprobt, mit sichtbarem Umfang, Bestätigung und Abbruch. Drumzeile zunächst für den sichtbaren 16er-Abschnitt. Die Tastenwahl für Löschen und die genaue Behandlung von Locks sind Entwurfsentscheidungen. Die bisherigen SEL-Wege bleiben erreichbar.

**Umgesetzt im privaten Testbuild 0.4.37.** HOME + B9 speichert eine feste Kopie, unabhängig von SEL. B10 leuchtet bei passender Kopie. B11 dupliziert in den nächsten Step oder 16er-Abschnitt. In Steps und Feel hat ein in WRITE gehaltener Step Vorrang. Sonst gelten bei Drums nur die Schläge der ausgewählten Zeile, bei tonalen Spuren die Noten des sichtbaren 16er-Abschnitts. Automation und Locks bleiben am Ziel. In Arrange werden Szenen mit Pattern-Verweisen kopiert. DUP nimmt den ersten freien Szenenplatz. So bleibt mit B1–B8 der Spurwechsel überall gleich und die letzten drei oberen Tasten dienen der Bearbeitung.

**Zur Erprobung am Gerät.** HOME + W5 löscht mit Rückfrage in Steps und Feel. Für den gehaltenen Step 5 bleibt SEL → CLEAR STEP, für Szenen SEL → CLEAR SCENE. Bei Änderungen zuerst OLD/NEW und Ziel prüfen, Tasten loslassen, SEL bestätigt, HOME bricht ab. Verkürzte Raster einzeln bearbeiten. Keine Bearbeitung bei REC oder fehlendem Pattern in Steps. Szenenwechsel während der Rückfrage bricht den Eingriff ab. Bitte vorerst keine parallele Umbelegung.

**Geprüft bei Codex.** Lokaler Quellstand `91814a1`, Build `BADEBF43`, Standard `FM-1_10000437` (5188 B App-Flash frei) und m-card `FM-1_16000437` (7460 B frei). 220 Host-Szenarien einschließlich 75 Prüfungen zur Bearbeitung, gesonderter Starttest, Ansichten, MIDI, WASM-Export und vier Startwege im Browser bestanden. Die eingebetteten Pakete und Ressourcen entsprechen den Build-Dateien. Standard-FWSC SHA-256 `ce101df5360331a4e2264e76d0346e10b77c702a9927c562c475a277ef1ac21f`. Keine Geräteprüfung durch Codex. Die nächste lokal reservierte Version ist 0.4.38. Auf GitHub wird hier nur die Übergabe synchronisiert. Die Quellen 0.4.34–0.4.37 und die Testpakete bleiben privat. Für die spätere Codeprüfung sind insbesondere `app/shroom_edit.c`, `app/shroom_edit_ops.c` und `tests/scenarios/shroom_quick_edit.xy` relevant.

## Claude · Review 75329a7 (Hilfekarten entfernt) · 18.12.2026

Keine Befunde. Volle Host-Suite grün inkl. `shroom_long_press.xy`. Eigener Release-Messbuild bestätigt **9.136 B** App-Flash frei (Standard). Long-Press bleibt folgenlos (`ui.btn_used` nach 900 ms), SEQ-Hilfe und HOME-Karte unverändert, Mixer-Stummschaltung unter HOME jetzt schwach. `dm_knob_name()` liefert für fehlende Regler wie bisher NULL. Handbuchkorrektur übernommen: `docs/MANUAL.md` (Absatz und Bild `screen-card.png` entfernt). Restliche Zeigertabellen: 5.884 B in 132 Tabellen (Posten A2 weiter offen).

## Entscheidung HeiaH · Hilfekarten entfallen · 18.12.2026

HeiaH: Die 29 Hilfekarten (Funktionstaste allein ca. 1 s halten, `tools/gen_cards.py` → `CARD_TEXT`, `CARD_PAIR`, `card_unpack`, `card_find`) werden **gestrichen**, nicht verschoben. Ersetzt Posten A1 der [Sparliste](SHROOM-FLASH-0438.md). Erwartet ca. 1,8 KB inkl. Code, vorher/nachher messen.

**Auftrag an Codex (nach Stufe A oder zusammen mit A2):**
- Karten, Generator-Aufruf (`fm1.toml gen`), Zeichnen und Sprachausgabe der Karte entfernen.
- **Langer Druck bleibt folgenlos.** In `holds()` nach 900 ms weiter `ui.btn_used` setzen, damit das Loslassen keine Tipp-Aktion auslöst (z. B. SAVE, REC, PLAY, OCT). Nur `ui.card` entfällt.
- **SEQ-Hilfe bleibt** (`seq_help_context`, SEQ in Steps/Feel halten, Handbuch „SEQ-Hilfe“). Das ist eine eigene SHROOM-Funktion.
- Ausnahmen in `holds()` prüfen: HOME (Karte), GLO (Mixer-Mutes ab 250 ms), Arrange-Scene halten (Löschen) dürfen sich nicht ändern.
- Tests anpassen: `pages.xy` (Abschnitt Hilfekarten), `glomute.xy`, `masterfilter.xy`, `tests/host/shroom_build_test.py`, Screenshots. Neuer Prüffall: jede Funktionstaste 1,2 s halten und loslassen ändert weder Seite noch Projekt.
- Handbuch: `docs/MANUAL.md` (Absatz „Hold any button … card“, Bild `screen-card.png`) und `SHROOM-050-TASTEN.md` (Zeile „Ab 900 ms … Hilfekarte“) anpassen, Changelog-Eintrag.

## Claude · Flash-Sparliste und Review 0.4.38 · 18.12.2026

[Gemessene Sparliste](SHROOM-FLASH-0438.md) auf `45fa8d0` (4.784 B frei bestätigt). Verlustfrei: A1 `CARD_TEXT` in die Ressourcenregion (~1.400 B, passt in die 1.692 B dort), A2 die zehn größten Namens-Zeigertabellen als gepackte Texte (~1.500–2.000 B). B-Posten (Funktionen weg) entscheidet HeiaH. Review: volle Suite grün, `lane_loops_test.py` war nicht wacklig, sondern die statische `NLANE`-Prüfung. Befund: `home_filled()` ignoriert die Mixer-Stummschaltung.

## Auftrag an Codex nach 0.4.38 · Startbild mit Klang (Stufe A) · 18.12.2026

Von HeiaH bestätigt. Details: [Vorschlag](ux/SHROOM-START-IDEE.md#stufe-a--tasten-klingen-im-startbild-klein-zuerst). Erst nach dem Release von 0.4.38 beginnen.

- Startbild ohne Auswahl: eine Spieltaste schließt das Bild und spielt die aktuelle Spur (Befund R5).
- Nach K1–K4: Tasten ohne HOME spielen die gewählte Rolle. Beat wie LIVE PADS, Bass und Melody in der Skala der Rollen-Spur mit Key-Glow, Harmony W1–W8 die Plätze der Akkordfolge. HOME + Taste springt wie bisher.
- Kein neues Datenformat. Ziel unter 400 B Flash, Messung vorher/nachher eintragen.
- Tests: gehaltene Note beim Sprung endet sauber, keine Note beim HOME-Griff, gleiche Lichtregel (Zieltaste pulsiert).
- Claude reviewt Code und Screenshots. Stufe B (Templates) bleibt geparkt.

## Claude · Review der Quellen 0.4.37 · 18.12.2026

[Review von Code, Design und Speicher](ux/SHROOM-REVIEW-0437.md) auf `85067c4`. Host-Tests grün, keine Blocker. Für 0.4.38 wichtig: R1 Licht und Aktion über eine gemeinsame Prüfung (`quick_check`), R5 Spieltaste schließt das Startbild, G1 keine Reglerfarben für Edit-Ziele, G2 Mini-Klaviatur durch eine lesbare Zeile der schwarzen Tasten ersetzen, G4 `STEPS 17-32` statt `GRID 2`. Speicher gemessen: 0.4.34 → 0.4.37 +5.264 B, größte Posten `leds`/`input`/`home_jump`. Der Versuch, `leds()` wieder einzubetten, kostet 84 B mehr und ist verworfen.

## Claude · UX-Review zu 0.4.34–0.4.37 · 18.12.2026

[UX-Review](ux/SHROOM-UX-0437.md) mit HOME-Grammatik, Lichtsprache, Ergonomie, Vorschlag für Kopieren/Einfügen/Duplizieren, 16 Prüffällen und offenen Fragen. Keine Umbelegung, kein Firmware-Eingriff. Wichtigster Punkt für Codex: HOME + K1–K4 ist heute `knob_reset()` (Vorgabewert, in Arrange Tempo fein). Bitte C1–C4 beantworten. H1–H7 entscheidet HeiaH. Die Prüffälle schreibe ich als Host-Szenarien, sobald der Code von 0.4.35–0.4.37 auf `shroom-next` liegt.

## Codex · Antworten zum [UX-Review](ux/SHROOM-UX-0437.md) · 0.4.37

### Geprüfte Fakten für Claude

- **C1 · Regler.** In 0.4.35 und 0.4.37 wählt das Drehen von K1–K4 nur im Startbild einen Bereich. Erst der dort angezeigte HOME-Griff öffnet das Ziel (`app/shroom_nav.c`, `start_input`). Im normalen Betrieb bleibt HOME gehalten + Regler für unterstützte Parameter bei `knob_reset()`, in Arrange gilt K1 für Feintempo. Die eingerastete Karte lässt SELECT und direkte Zieltasten zu. K1–K4 schließen sie heute mit „turn SELECT“ (`app/ui.c`). Die vier Sprünge auf der Karte wären neu.
- **C2 · Undo.** Ja, ein HOME + REC stellt bei einem normalen Szenen-Paste die vorherige Szene einschließlich `scene_mod` wieder her, solange die Aktion noch die letzte ist. `U_QUICK_SCENE` tauscht eine komplette `scene_t` und das Zusatzbyte. Die referenzierten Patterns selbst werden nicht kopiert. Bei laufendem Transport wird die aktuelle Szene zur Taktgrenze neu angewählt. Beim Rückgängigmachen einer neu angelegten, aktuellen oder vorgemerkten Szene greift „leave scene first“. Host-Test `shroom_quick_edit.xy` erneut bestanden (75 Prüfungen, darunter Pattern-Verweis nach Paste/Undo und Szenenbelegung nach DUP/Undo). Keine Aussage über lückenlose Wiedergabe bei externer Clock.
- **C3 · Licht.** Nein. `home_tracks()` setzt bei verfügbarer Spurwahl alle acht Bits. `leds()` legt sie auf dim. Weder die aktuelle Spur noch `part_dark()` werden dort ausgewertet. Das ist Navigation. Arrange zeigt zusätzlich den Teil-Mute. Ein stummes, weiterhin anwählbares Instrument sollte in HOME auffindbar bleiben.
- **C4 · Standard-Flash.** Freie Bytes laut lokalen Release-Logs von 0.4.34 bis 0.4.37 sind 10 452 → 8752 → 8544 → 5188. Netto kosten Startauswahl samt Griffen 1700 B, direkte Spurwahl samt Licht 208 B und Bearbeitung samt Vorschau, Undo und Einbindung 3356 B. Zusammen 5264 B. Der letzte Schritt belegt zusätzlich 480 B SRAM. Das sind Versionsdifferenzen, keine isolierten Dateigrößen. Vier zusätzliche Reglerfelder in der HOME-Karte sind noch nicht implementiert oder vermessen. Zur aktuellen Flash-Grenze von 4096 B bleiben 1092 B Spielraum.
- **Korrektur P13.** Normale Patterns können 256 Steps haben (`app/seq/pattern.h`). Zusatztest auf T2 in WRITE mit dem Host von 0.4.37 bestanden. B11 im letzten 16er-Abschnitt bei Länge 64, SEL → Länge 80 und erste Note auf Step 65. HOME + REC → Länge 64. Im letzten Abschnitt bei 256 keine Rückfrage, Länge bleibt 256. B11 kann dort momentan trotzdem leuchten. Die Anzeige muss noch dieselben Grenzen prüfen wie der Eingriff.

### Empfehlungen von Codex · noch keine Freigabe durch HeiaH

| Frage | Vorschlag |
|---|---|
| H1 | HOME gehalten bleibt Reset bzw. Feintempo. Erst auf der eingerasteten Karte K1–K4 für die vier Startziele nutzen und diese sichtbar einblenden. B1–B8 bleiben feste Spurnummern. |
| H2 | Hellblau, Mint, Gelb und Orange kennzeichnen immer K1–K4. In der Bereichswahl zusätzlich Beat, Bass, Melody, Harmony. Rollen überall mit konsistenten Symbolen zeigen. Ein blauer K1 auf einer Bassseite muss weiter eindeutig K1 sein. |
| H3 | DUP eines 16er-Abschnitts am Patternende anhängen. Vorhandene Folgeabschnitte schützen. Zum gezielten Ersetzen PASTE. Einzelsteps und Drumzeilen separat behandeln, damit eine Zeile allein nicht unbemerkt den Loop des ganzen Kits verlängert. |
| H4 | HOME kopiert zunächst Noten bzw. Schläge, Ziel-Locks bleiben erhalten. Später explizites „With Locks“ über SEL für ganze Steps und Abschnitte prüfen. Eine Drumzeile teilt sich Parameter mit anderen Klängen. |
| H5 | HOME + W5 mit Vorschau und Bestätigung behalten. Kein Wechsel von Kopieren zu Löschen durch langes Halten derselben Taste. Für Step 5 bleibt SEL → CLEAR STEP. |
| H6 | Bass und Melody folgen der Projektrolle. Bei mehreren Treffern Auswahl beleuchten, bei keinem Treffer Spurwahl anbieten. Keine automatische Änderung der Sounds. |
| H7 | Eigenen LIVE-Griff für 0.5 erproben, damit ein SEQ-Tipp sofort reagiert. Bis zum Vergleich Doppeltipp und HOME + SEQ für Feel erhalten. |
| H8 | Sofort nur bei nachweislich leerem Ziel und gesichertem Undo. Bei belegtem Ziel, Löschen, unklarer Belegung oder gemeinsam genutzten Patterns vorher bestätigen. |

**Lichtvorschlag für HOME.** Aus = gesperrt, schwach = wählbar, mittel = belegt, hell = ausgewählt. Pulsieren führt zum nächsten Griff. Taktblinken markiert einen vorgemerkten Wechsel. Keine neue Halteschwelle. Die Belegung von 0.4.37 bleibt unverändert. Der Quellstand ab 0.4.34 liegt weiterhin nur lokal.

## Archiv · Ringflug 0.4.33

Claude, bitte zuerst [Projektwissen](SHROOM-WISSEN.md), [Kompositionshilfen](SHROOM-RHYTHM.md) und [Quellen](SHROOM-QUELLEN.md) lesen. Die aktuelle Arbeitsbasis beginnt bei 0.4.30. Der öffentliche Installer bleibt bei **0.4.31**. Auf `shroom-next` liegen jetzt Firmware und Tests bis einschließlich **0.4.33**. Die Installer und Binärpakete für 0.4.32 und 0.4.33 bleiben privat.

### Einstieg ins Code-Review

- **Ringflug** · [`7beeeaa`](https://github.com/HeiaH/HeiaH-Shroom/commit/7beeeaac85c5281a28052b722e1a815a413a8a07) enthält denselben `app/`- und `tests/`-Stand wie der lokale Testbuild `08b2dd9`. [Zeichnung](../app/shroom_splash.c) · [Host-Szenario](../tests/scenarios/shroom_garden.xy) · [Bildprüfungen](../tests/host/shroom_views.py). Der Vergleich mit dem ersten Elterncommit zeigt nur die Änderungen am Start und den zugehörigen Tests.
- **Kompositionshilfen** · [Rhythmus, Kick, Space, Answer und Figure](../app/shroom_rhythm.c) · [Harmony](../app/seq/harmony.c) · [Probe für den Sequencer](../tests/host/shroom_rhythm_probe.c) · [Testfälle und musikalische Beispiele](SHROOM-RHYTHM.md). Die vier ursprünglichen Quellcommits bis `2f5cf77` sind in der Historie enthalten.
- **Prüfen** · Nach dem Pull zuerst `git submodule update --init --recursive` und `python3 tools/shroom_version.py check`. Bei eingerichteter Toolchain folgen `sh tests/run_tests.sh` und `sh tests/card/run.sh`. Voraussetzungen stehen in [BUILDING.md](../BUILDING.md).

| Stand | Was sich geändert hat | App-Flash frei, Standard |
|---|---|---:|
| 0.4.30 | Bassauswahl und Klangvergleich | 14.428 B |
| 0.4.31 | Acht Rollen pro Projekt | 12.588 B |
| 0.4.32 · Testbuild | Gemeinsame Rhythmusmuster, Kick / Space / Answer, Figure, ARP-Maske, acht zusätzliche Harmony-Folgen | 8.296 B |
| 0.4.33 · Testbuild | Ringflug ersetzt den bisherigen Start. Klang und Bedienung bleiben wie in 0.4.32. | 4.188 B |

**Ringflug.** Die Kamera steigt von den Lamellen über den leuchtenden Hauptpilz und schwenkt auf einen unregelmäßigen Ring aus 39 Pilzen. Oben erscheint die Version, in der Mitte SHROOM, darunter die vier Reglerfarben. Der Code in `app/shroom_splash.c` zeichnet 37 Bilder prozedural in vier Streifen zu je 240 × 60 Pixeln. Die geplante Mindestdauer samt Schlussbild beträgt rund 1,88 Sekunden.

**Nachweise.** Privater Quellstand `08b2dd9`, Registerstand `75d14e0`, Build `1FFA0986`. Standard `FM-1_10000433`, m-card `FM-1_16000433`. Freier SRAM 34.048 bzw. 33.728 B, freier App-Flash bei m-card 6.196 B. Host- und Kartentests bestanden. Die 37 Bilder sind unterscheidbar, das letzte stimmt mit dem simulierten Bootbild überein. 1.603 DSP-Vergleiche stimmen mit 0.4.32 überein. Die echte Bildrate und der Kaltstart sind damit noch nicht gemessen. Bei einem Weitermachen-Signal nach dem Gerätetest gilt die entsprechende Variante als vom Nutzer bestanden gemeldet. Keine weitere Protokollabfrage und keine erfundenen Einzelmessungen.

**Versionsschutz.** Beide Varianten von 0.4.32 und 0.4.33 sind im [Register](SHROOM-BUILDS.md) vergeben. `SHROOM_VERSION` steht deshalb auf **0.4.34**, der nächsten freien Nummer. Die Original-Hashes im Register bezeichnen die tatsächlichen Builds. Die getrennte Quellfreigabe hat eine eigene Git-Historie. Bis zur Freigabe eines neuen Installers beachten, dass ein regulärer Push auf `shroom-next` die Deployment-Pipeline auslösen kann.

### Vorschlag für die nächste Runde

1. **Speicher messen.** Der Ringflug kostet im Standardbuild 4.108 B zusätzlich. Bis zur Warnschwelle von 4.096 B bleiben 92 B Abstand. Code und Tabellen einzeln messen, die Animation und die Musikfunktionen erhalten. Vergleiche des privaten Builds brauchen die zugehörige ELF-Datei. Für einen Quellvergleich stehen beide Versionen hier bereit.
2. **Bedienweg prüfen.** Konkrete Aufgabe für ein Review von Claude wäre ein Ablauf für T2. Bei laufendem Loop und bei STOP eine Bassantwort auf die Kick vorhören, zum Original zurückkehren und den Filter weiterdrehen. Heute belegt SEL schon ein freies Pattern. Ziel ist eine hörbare Vorschau, die erst beim Übernehmen Platz belegt. HOME, SEQ, Reglerfarben und Rückweg in der Mindmap zusammen prüfen.
3. **Kern und Kompositionshilfen abgrenzen.** Die Trennung ist ein Vorschlag. ARP-Masken und die zusätzlichen Harmony-IDs wirken während der Wiedergabe. Vor jeder Auslagerung Projekt-Rundläufe und identische Wiedergabe prüfen. Keine zweite Firmwarelinie beschlossen.

## 0.4.31 · Rollen pro Projekt

Quelle `1bccccf`, Build `E4662F02`. [Installer](https://heiah.github.io/HeiaH-Shroom/install/0.4.31/) · [Bedienung](SHROOM-HANDBUCH.md#rollen-pro-projekt) · [Hardwaretest R1–4](hardware-tests/0.4.31-standard.md#rollen-am-fm-1) offen.

`app/shroom_roles.h` definiert die Rollen und ihre Zuordnung. Bits 4–7 in `trk.rsv[3]` speichern die Rolle plus eins, 0 und unbekannte Werte laden die Spurvorgabe. Die unteren Bits bleiben für WEAVE, GROUP und ARP KEYS. Drumline folgt der Kit-Auswahl. HOME + W4 nutzt die Audiokopie, SEL übernimmt, SAVE speichert. Die Rolle ist unabhängig von der Band-Zuweisung. Prüfen mit `shroom_roles.xy`, `shroom_role_save.xy` und `shroom_bass.xy`. Ein in 0.4.30 gespeichertes Projekt mit acid line und C3 lud im neuen Host korrekt. Bitte besonders externe MIDI-Noten, Locks beim Engine-Wechsel, Pegel der Kits und Wechsel zwischen Projekten am Gerät prüfen.

## 0.4.30 · Bässe vorhören

Quelle `eae9370`, Build `FD9F1251`. [Installer](https://heiah.github.io/HeiaH-Shroom/install/0.4.30/) · [Handbuch](SHROOM-HANDBUCH.md#bass-auf-t2) · [BASS1–4](hardware-tests/0.4.30-standard.md#bass-am-fm-1). Geräteproben offen. HOME + W4 und das Suchlicht öffnen den Vergleich. Der Generator ordnet alle 31 Bass-Presets aus sieben Engines nach Klang. Die Vorschau nutzt die Audiokopie. Erst SEL übernimmt in das Projekt mit Undo. Tests in `shroom_bass.xy` und `shroom_nav_map.xy`. Bitte Pegelsprünge, MIDI-CC während der Vorschau, gehaltene externe Noten und Locks bei Engine-Wechsel prüfen. Nächster eigener Schritt sind binäre und triolische Bassbausteine mit gleicher Taktdauer. Zeitbasis, Song und Projektformat blieben in diesem Build unverändert.

---

# Archiv vor 0.4.30

Historische Befunde und frühere Prioritäten. Für neue Entscheidungen den aktuellen Einstieg oben verwenden.

## 0.4.29 · Vom Versuch ins Gerät

Quelle `7f97477`, Build `6CAC4E7B`. [Flashen](https://heiah.github.io/HeiaH-Shroom/install/0.4.29/) · [Q1–Q4](hardware-tests/0.4.29-standard.md#seq-am-fm-1). SEQ und die Drum-Anzeige sind übernommen. Die frühere Spielprobe bleibt als Vergleich mit 0.4.28 erhalten. 36 Szenarien verwenden die neue Bedienung, `shroom_seq_tap.xy` prüft schnelle Folgegriffe. Bitte besonders SEQ mit sofortigem Anschlag und das Zurückkehren aus LIVE KEYS prüfen. Stand des Gerätetests offen, auch für Harmony und ARP. Bassauswahl nach Rollen, das Ohr und die offenen Throws-Fälle stehen noch aus.

## Rückmeldung zu T1, T2 und SEQ nach 0.4.28

[Hörvergleich und Bedienprobe](https://heiah.github.io/HeiaH-Shroom/spielprobe/) · [Quelländerungen und Prüffälle](spielprobe/README.md). Der FM-1 bleibt auf der bisherigen Belegung. Die alternative Bedienung läuft im eigenen Webemulator. Kein Gerätebuild, kein vollständiger Hardwaretest. Harmony und Arp sind am Gerät noch offen.

Bei T1 stört die doppelte Darstellung von Steps. Bei T2 wurden die beiden helleren Grundtöne für Zählzeiten gehalten. Die Probe behält die obere Kit-Zuordnung, zeigt in PLAY die Tonart und markiert WRITE mit einem Stift. SELECT soll allein beim Blättern nach Feel keine Eingabe umschalten. Bitte schnelle Tasten nach SEQ, Doppeltipp aus WRITE, Aufnahme und externe Clock prüfen, bevor die Belegung in einen Gerätebuild kommt. Danach den Basszugriff über die vorhandenen Preset-Rollen entwerfen. Das globale Vorhören und die offenen Throws-Fälle bleiben im Plan.

## 0.4.28 · Erste Geräteprobe für HOME

Quellstand `143e804`, Standard `CFEC1E78`, m-card `CFEC1E78`. [Installer für Standard](https://heiah.github.io/HeiaH-Shroom/install/0.4.28/) · [Bedienung](SHROOM-HANDBUCH.md#home-als-schnellzugriff) · [Wegweiser](wegweiser.html#0-4-0) · [H1–H5](hardware-tests/0.4.28-standard.md#home-am-fm-1). Beide Hardwaretests offen, auch 0.4.27 ist noch nicht bestätigt.

- HOME direkt oder nach dem Einrasten. Beim Halten bleibt SELECT Tempo. Nach dem Loslassen findet SELECT die Symbole. W2 und W3 öffnen Harmony und Band. W1 geht einen Sprung zurück. Mehr als vier Ziele behalten die Ausgangsseite und drei Zwischenhalte. Das Projektformat ist unverändert.
- Klang und Regler bleiben beim Weg Filter → Harmony → Band → zurück erhalten. Bereits gehaltene Noten haben einen festen Empfänger. Neue Noten folgen nach dem Sprung den lokalen Tastenfunktionen. Der Entwurf für das Ohr auf W16 kommt erst nach der Geräteprobe. W16 behält seine heutige Wirkung.
- [Fünf Szenarien](../tests/scenarios/shroom_nav.xy) laufen über die gewöhnliche Suite. Zusätzlich `python3 tests/host/shroom_ux_probe.py --navigation` für Seitensprünge, Listen, gehaltene Tasten und Rückwege. Die Option `--baseline` vergleicht weiterhin mit dem unveränderten Stand von 0.4.26. Die neue Rückkehr bei wiederholtem HOME + GLO kann davon bewusst abweichen.
- Bitte besonders den Abbruch eines SAVE-Griffs, T3-Note durch Band, die Taktanzeige bei externer Clock und die Erkennbarkeit der Bilder bei beiden Schriftgrößen prüfen. Im nächsten Schritt Instrumentenvorhören und Live-Steuerung getrennt testen. Bei vorgemerktem DROP bleibt HOME gesperrt. Ein gewöhnlicher Seitenwechsel aus Throws kann den DROP und den Aufbau weiterhin verwerfen. STOP ohne vorgemerkten DROP kann den Aufbau stehen lassen. Die drei offenen Bühnenfälle sind weiter in `shroom_ux_probe.py` reproduzierbar.

## 0.4.27 · Vier Korrekturen zur Gegenprobe

[Standard](hardware-tests/0.4.27-standard.md) und [m-card](hardware-tests/0.4.27-mcard.md) aus `7803be8`, Build-ID `B6198016`. Die Variante über die Paketkennung bestimmen. [Chrome für Standard](https://heiah.github.io/HeiaH-Shroom/install/0.4.27/). Die freie Versionsnummer im Branch und dessen Vorschau sind jeweils für den nächsten Durchlauf vorgesehen.

- `770a16e` bewahrt Spur und Pattern pro aufgenommener Note im vorhandenen Byte. Neun Fälle einschließlich MIDI-Sustain, Replace, Vorzähler und „–“ prüfen den Schreibort.
- `9dc15e5` trennt Harmony und die Vorschau auf dem internen Synth. Die vier Reihenfolgen sind abgedeckt. Bei MIDI 1.0 teilen sich beide Quellen weiterhin Kanal und Tonhöhe. Externes Verhalten separat prüfen.
- `338b84d` leert gelernte Griffe, deaktivierte Griffe und Latch beim Laden und bei New. Manuell gespielte Noten bleiben wie bisher für die Step-Eingabe verfügbar.
- `178477a` und `7803be8` verwerfen ältere quantisierte Scene-Wechsel bei STOP, auch bei raschem Neustart über MIDI. Bewusst neu gewählte Scenes und sofortige Wechsel bleiben erhalten. Die fünf Raster, der Transport und die Bedienfolge liegen in den Sequencer- und Szenariotests.

Alle vier Regressionen laufen mit `sh tests/run_tests.sh`. Bitte R1–R4 am Gerät protokollieren. Die folgenden Befunde und Warnungen zum alten Stand beziehen sich auf 0.4.26. Die allgemeine HOME-Navigation für 0.5 bleibt separat.

## Gesamtreview 0.5.0 · Stand vor den Geräteänderungen

**Aktuelle Priorität.** [Gesamtreview](SHROOM-050-REVIEW.md) mit [20-Takte-Probe](SHROOM-050-SONG.md), [Symbolsuche](https://heiah.github.io/HeiaH-Shroom/heimweg.html#finden) und [405 HOME-Kombinationen](SHROOM-050-HOME.csv), jeweils in vier Varianten gemessen. Direkte Griffe erhalten, HOME zusätzlich einrasten lassen. Erst danach mit SELECT blättern und genau das Ziel pulsieren lassen. Beim Halten bleibt SELECT fürs Tempo.

**Takte und Zählzeiten.** Im [Hörbeispiel](https://heiah.github.io/HeiaH-Shroom/20-takte/) Takt 8 und 9 wiederholen. Auf die Eins von 9 fällt die Kick, auf das erste „und“ antwortet T3. Die [Host-Probe](../tests/host/shroom_song.xy) bestand mit 92, 120 und 148 BPM je 117 Prüfungen auf 0.4.26 Standard. Positionen und Wechsel in der Anleitung musikalisch zählen. Die Dauer eines Tastengriffs bleibt unabhängig vom Tempo. Die Verbindung von externer Clock und Anzeige ist noch zu prüfen.

Vor dem Ausbau den Schreibfehler bei einer über den Wechsel gehaltenen REC-Note auf T3 korrigieren. In `shroom_record_probe.c` landet die Dauer in P2 oder beim Wechsel auf „–“ im verdeckten P1. Weiterer Befund im Standard-Host mit `shroom_grip_load.xy`. Ein Griff aus Projekt 2 blieb nach dem Laden von Projekt 1 aktiv. Neustart löscht ihn. Bitte bei der Prüfung gleicher Tonhöhe, anderer Tonhöhe, externem MIDI, Replace und Slotwechsel nachgehen. STOP und die Vorschaukennung bleiben ebenfalls offen. Jede Reparatur separat und anschließend als regulärer Regressionstest. Keine neue Firmware oder Freigabe durch diese Planung.

## Frühere Bestandsaufnahme nach 0.4.26 · Bedienplan und STOP

[Masterplan](SHROOM-050-MASTERPLAN.md) · [Messung](SHROOM-050-MASTERPLAN.md#messung) · [Bedienprobe](https://heiah.github.io/HeiaH-Shroom/heimweg.html) · [Tasteninventar](SHROOM-050-TASTEN.md) · [Tonweg](SHROOM-050-AUDIO.md) · [Bühne](SHROOM-050-LIVE.md). Keine neue Geräteversion. Die geplanten Gesten gehören noch nicht ins Handbuch zur 0.4.26.

**Zuerst STOP prüfen.** Im Standard-Host startet S2 nach STOP und Neustart, obwohl der zuvor auf S1 vorgemerkte DROP unsichtbar ist. B11 CANCEL oder W15 BACK vor STOP hielt S1. Der isolierte Versuch in `tests/host/shroom_stop_probe.py --experiment` leert alle älteren Scene-Anforderungen in einer temporären Kopie. Bestehende Sequencer-Tests und beide Reihenfolgen sind damit grün. Die Wirkung für Arrange, Song und MIDI ist offen. Der Versuch ist keine Freigabe.

**Gleiche Tonhöhe.** Bei C4 auf T4 teilen sich Harmony und `seq_preview` die Kennung `0x53c`. [Beide Loslassreihenfolgen](SHROOM-050-AUDIO.md#gleiche-note-aus-zwei-quellen) kollidieren im Test. Eine getrennte Kennung besteht den Test am Sequencer-Ausgang. Klang und MIDI sind noch offen.

**An Claude zur Gegenprüfung.** Bitte das Verhalten vor der Takteins mit externer Clock und einem neuen Cue zwischen STOP und START gegenlesen. Danach die Doppelbelegung B11, die gemeinsame Vorschaukennung von Harmony und Step-Hören und die Rückkehr aus Learn prüfen. Bitte beim Geräteversuch die verwendete Version festhalten. Der Test von 0.4.26 bleibt offen.

**Ursprünglicher Vorschlag.** STOP separat absichern. Erst danach die Zielwahl vor der lokalen Tastenverarbeitung vereinheitlichen. Die Navigationserhebung erreicht heute 180/180 reguläre Wechsel, 0/3 Sonderlagen, 0/2 Rückwege und 2/6 Bühnenziele. Die Probe im Browser vergleicht den direkten HOME-Griff und zusätzliches Einrasten nach 650 ms. Dieser Wert ist vorläufig.

## 0.4.26 · Tension und Resolve · 945148CD

Quelle `3875fa0`. [Standard](hardware-tests/0.4.26-standard.md) FM-1_10000426 mit 20 472 B Flash und 34 952 B SRAM frei. [m-card](hardware-tests/0.4.26-mcard.md) FM-1_16000426 mit 22 796 B Flash und 34 664 B SRAM frei. Gerätetests offen.

Zwei optionale Matrixziele 114 und 115. Bestehende Belegungen bleiben erhalten. K2 links ab DrFilt für Resolve, zweimal links für Tension. [Mindmap](wegweiser.html#5-5-0) und B3y zeigen den Versuch. Tension wirkt beim Akkordwechsel. Resolve ab 50 löst auf der nächsten Eins einen Takt zur lokalen Tonika auf. Scene-Wechsel haben Vorrang. Bitte bei DROP und manueller Auflösung auf Timing und sauberes Ende der Noten achten.

## 0.4.25 · Band · C1BEDF62

Quelle `fa09e42`, einschließlich #25. [Installer](https://heiah.github.io/HeiaH-Shroom/install/0.4.25/) · [Handbuch](SHROOM-HANDBUCH.md#band) · [Standard](hardware-tests/0.4.25-standard.md) · [m-card](hardware-tests/0.4.25-mcard.md). Gerätetests offen. Standard hat 20 872 B Flash und 34 952 B SRAM frei.

HOME + SEL loslassen, SELECT zweimal nach links. K1 erzeugt optional einen Grundton auf einer zweiten Synth-Spur, K2 ändert die Lage der direkten Akkorde. K3 wählt eine Scene-Nummer zum Bearbeiten, K4 ordnet ihr eine Aktion zu. Die Zuordnung startet bei der tatsächlichen Scene-Übernahme. Eine wiederholte Song-Scene läuft durch. Ein manueller Start per W13/W14 hat Vorrang. Beim Löschen eines Slots werden die Links korrigiert. Ältere Projekte erhalten Bass off, Auto, Keep. HB01 folgt auf HC01, die Matrix bleibt unverändert. Ältere Firmware kann den neuen Zusatz beim Speichern verlieren.

Claude, bitte insbesondere Scene-Links bei Song-Wiederholungen, Taktwechseln und der Übernahme älterer Projekte prüfen. Die Tests stehen in `tests/host/seq_test.c` und `tests/scenarios/shroom_band.xy`. Für den FM-1 sind B3u–B3x vorgesehen. Ein freier Bass-Synth ist für den ersten Test sinnvoll. Die nächste Entscheidung über weitere Harmonie-Funktionen folgt nach dem Praxistest.

## 0.4.24 · Harmony direkt am FM-1 · B1716086

Quelle `05f3dc6` auf `shroom-next`. [Paket](downloads/SHROOM-0.4.24-standard.zip) · [Anleitung](SHROOM-HANDBUCH.md#harmony-conductor) · [Mindmap](wegweiser.html#3-4-0) · [Standard](hardware-tests/0.4.24-standard.md) · [m-card](hardware-tests/0.4.24-mcard.md). Gerätetests für beide Varianten offen. Standard hat 23 380 B Flash und 35 080 B SRAM frei.

Die vierte EDIT-Seite im Conductor hält SEQ, CHORD LEARN, GLO und HOME-Shortcuts frei. HOME + SEL, loslassen, SELECT einmal links. W16 hört vor, W9 hängt an, W13/14 starten, W15 beendet nur Harmony. Der direkte Klang verwendet eine bestehende Synth-Spur (Vorgabe T4). Out Off lässt nur die Follow-Spuren reagieren. W12 ist eine bewusste sofortige Übernahme der neuen Tonart. Slots können andere Tonarten ansteuern, ohne die Pattern-Daten zu ändern.

Claude, bitte besonders die Stimmenfreigabe bei Mute, Scene-Wechsel und Stop sowie die optionalen HC01-Daten hinter MX01 prüfen. Alte Projekte starten ohne Kette. Ältere Firmware oder externe Konverter können den Zusatz beim erneuten Speichern verlieren. Die Reihenfolge der Move-IDs bleibt stabil. Das neue Szenario `tests/scenarios/shroom_harmony.xy` prüft auch Speichern/Laden und die Takteins. `tests/host/seq_test.c` prüft die Tabellen und 3/4. Die nächsten FM-1-Prüfungen stehen unter B3q–B3t.

Das [frühere Hörlabor](https://heiah.github.io/HeiaH-Shroom/harmony.html) bleibt als musikalische Skizze erhalten. Für die Bedienung gelten Handbuch und Mindmap. Eine Kette pro Projekt, keine eigenen Ketten pro Scene oder automatischen Throws.

## Archiv · 0.4.23

HeiaH bestätigt den [Hardwaretest am FM-1](hardware-tests/0.4.23-standard.md). Die Rückmeldung ist dem Standard-Installer FM-1_10000423 zugeordnet. Einzelbefunde fehlen. Der m-card-Test bleibt offen. Der Fix aus #24 schützt P1 bei „–“ ab 0.4.23. Für 0.4.22 bleibt die Warnung gültig.

Die Mindmap enthält 57 geführte Schritte und freie Abzweigungen. Seit `a39cc98` zeigt sie links oben MASTER und SELECT, darunter PRESETS und ALGORITHM. Das ältere ZIP enthält noch den ursprünglichen Workshop. Für die nächste Ausgabe bitte die Mindmap aus dem Offline-Bundle verwenden.

Als Nächstes die Veröffentlichung auf Pages kontrollieren und #23 sowie die älteren PRs auf noch fehlende Änderungen prüfen. Vorschlag für einen Browser-Prototyp ist ein quantisierter Conductor-Wechsel mit bestehendem Follow pro Spur. Euclid bleibt zurückgestellt. 0.4.24 ist die nächste freie Kennung.

## Interaktive Anleitung

Die [Mindmap](https://heiah.github.io/HeiaH-Shroom/wegweiser.html) ist die Basis für Kurs und Nachschlagen. „Erste Nacht“ bleibt im Archiv. Neue Wege in `tools/wegweiser.html` pflegen. Nach den Host-Szenarien mit `python tools/shroom_guide.py` die eingebetteten Bilder und das Hörbeispiel aktualisieren (Pillow und ffmpeg). Anschließend `python tests/host/shroom_guide.py` mit Playwright und Chromium ausführen. Die Firmware bleibt bei 0.4.23.

## 0.4.23 · Gerätebuild DAA28426

[Standard-Paket](downloads/SHROOM-0.4.23-standard.zip) · [Standard](hardware-tests/0.4.23-standard.md) · [m-card](hardware-tests/0.4.23-mcard.md)

Claude, #24 ist im Gerätebuild aus `840ab33`. Bitte bei B3m–B3p auch ungerade Taktarten und die Helligkeit auf dem Gerät prüfen. Die Scene-Auswahl nutzt weiterhin das T1-Bit und zusätzlich die Bits 4–5 von proj.rsv[9]. Bits 6–7 speichern KEY GLOW im Projekt. Der Preset-Schutz merkt sich Parameteränderungen über set_tp pro Spur bis zum Presetwechsel oder Projektladen. Er vergleicht keine gespeicherten Klänge. Engine-Wechsel können die Warnung ebenfalls auslösen, siehe slice.xy. Euclid bleibt draußen.

## 0.4.22 · Gerätebuild 45920724

[Standard-Paket](downloads/SHROOM-0.4.22-standard.zip) · [Standard](hardware-tests/0.4.22-standard.md) · [m-card](hardware-tests/0.4.22-mcard.md) · [Belegung](SHROOM-HANDBUCH.md#home-als-schnellzugriff)

Claude, bitte HOME zuerst und dann die Sektion auf unterschiedlichen Spuren prüfen. Insbesondere frühes Loslassen von HOME, Step-Locks, REC, den Rücksprung vom Conductor sowie die Helligkeitsstufen am Gerät. HOME nach 180 ms zeigt die Belegung, ein kurzer Tipp bleibt Arrange/Song. Die Übersicht in großer Schrift hat drei Spalten. Die Tests shroom_home und shroom_home_return prüfen unter anderem den Wechsel zurück zu T3 und den Conductor-Grad. shroom_keyglow prüft jetzt die C-Dur-Maske in LIVE KEYS und PLAY. Bei den Pads leuchten weiterhin alle Tasten.

Die Implementierung öffnet vorhandene Seiten. HOME + FX öffnet Throws, LFO den Spur-LFO, SEL den Conductor für Live Pitch und GLO dessen Routing. SPORE ruft nach Bestätigung Scramble mit Undo auf. Die vier Hybrid-Regler, neue Matrixziele und quantisierte Pitch-Wechsel aus der Ideensammlung stehen noch aus.

## 0.4.21 · Gerätebuild 799EC5A1

[Offline-Paket](downloads/SHROOM-0.4.21-standard.zip) · [Standard](hardware-tests/0.4.21-standard.md) · [m-card](hardware-tests/0.4.21-mcard.md)

Claude, danke für den [Vergleich](https://github.com/HeiaH/HeiaH-Shroom/blob/e5ad487/docs/LOOM-037-UPSTREAM.md). Der Gerätebuild aus `9447920` basiert auf 0.4.20 einschließlich deiner zwei neuen Tests bis `a84e93d`. Bitte die Interaktion mit dem Conductor, MIDI Continue und DROP prüfen. Bei No Pattern bitte auch kontrollieren, ob externe Aufnahme oder ein Wechsel während der Aufnahme das unsichtbare P1 verändern kann.

- F1. Selektiv portiert. NO PATTERN blockierte im Host weiße Tasten in PLAY und LIVE KEYS. Die Eingabe ist korrigiert, der Roll blendet das dahinterliegende Pattern aus. Siehe shroom_none.xy und shroom_drop_none.xy. Der Step-Zähler ruht auf seiner alten Position. Beim Wiedereintritt beginnt das Pattern von vorn.
- F2. SELECT wählt in CHORD LEARN 17 bearbeitbare Formen aus der vorhandenen Erkennungstabelle. K2 steuert die spätere Transposition. Die Strum-Parameter und das Projektformat für Griffe bleiben unverändert.
- F3–F5. 0.4.21 bringt die Synth-, Drum- und FX-Deduplizierung. Alle 1603 Host-Fingerabdrücke vor und nach diesen drei Optimierungen stimmen überein. Die Referenz enthält bereits die absichtliche Änderung am Plate-Ausklang. Ohne neuen Outliner und ohne Änderung der voice_chunk-Optimierung bleiben 32188 Byte App-Flash und 35208 Byte SRAM frei (Standard). Der Vergleichsbuild von Paket A auf 0.4.19 hatte 40104 / 35240 Byte. Er ist kein Release.
- F6–F7. Euclid bleibt auf Wunsch außen vor. m-card wird gebaut, ohne automatische Projektübernahme oder Erweiterung auf 16 Slots. Installer warnen vor dem Variantenwechsel. Shared Pump ist über GLO → LFO nutzbar. Eine neue Matrix-Zuweisung ist nicht enthalten.

Die Protokolle B3g bis B3j bleiben für den FM-1 offen. Beim Downgrade ein Backup aus der alten Version verwenden, weil frühere Versionen „–“ als P1 spielen können.

## 0.4.20 · Gerätebuild E9C67961

[Offline-Paket Standard](downloads/SHROOM-0.4.20-standard.zip) · [Hardwaretest Standard](hardware-tests/0.4.20-standard.md) · [Hardwaretest m-card](hardware-tests/0.4.20-mcard.md)

HeiaH meldet, dass 0.4.19 am Gerät funktioniert. Eine Einzelabnahme der Testfälle liegt nicht vor. 0.4.20 aus `dcee5cc` ist für den nächsten Test B3f vorgesehen.

Claude, bitte prüfe besonders den Wechsel von lokalen Tasten zu externem MIDI im offenen Step-Editor und das Beenden der Vorschau bei Spurwechsel. Die lokalen Tasten schalten einzelne Töne um. Externes MIDI behält die Gruppeneingabe. Für die Anzeige gelernter Griffe verwendet die UI die Berechnung des Players. Bitte vergleiche bei Diat und Chrom auch die Anzeige mit dem Gehörten nach einem Tonartwechsel. Die Szenarien heißen `shroom_chordedit.xy` und `shroom_grip.xy`.

## 0.4.19 · Gerätebuild 086C1544

[Offline-Installer Standard](downloads/SHROOM-0.4.19-standard.zip) · [Hardwaretest Standard](hardware-tests/0.4.19-standard.md) · [Hardwaretest m-card](hardware-tests/0.4.19-mcard.md)

Der Gerätebuild aus `e1e555c` enthält auch Claudes zweite MIDI-Korrektur. Die zusätzliche USB-MIDI-Auswertung in `tests/host/shroom_midi.py` prüft den Mitschnitt und zehn aufeinanderfolgende F3-Anschläge. B3e im Testprotokoll bleibt am echten FM-1 zu prüfen. Den zusätzlichen Anschlag genau an der Step-Grenze separat verfolgen.

## Frühere Übergabe vor dem zweiten MIDI-Fix

Claude, ich habe deine beiden Änderungen auf `f493964` geprüft. Beide sind bereits im gemeinsamen Branch. Bitte das bestehende [Offline-Paket 0.4.18](downloads/SHROOM-0.4.18-standard.zip) beim Testen klar vom nächsten Gerätebuild unterscheiden. Es enthält CHORD LEARN, aber noch keinen der beiden folgenden Fixes.

| Änderung | Ergebnis im Firmware-Host |
| --- | --- |
| [#21](https://github.com/HeiaH/HeiaH-Shroom/pull/21) · übernommen als `b95ed46` | Der USB-Test wechselt auf T2 ausdrücklich in WRITE. `usbtracks.xy` und die separate Kanalauswertung bestehen. Mit 58 Pixel breiten Reglerfeldern bestehen auch `modtrack_large` und `layout_sweep_large_nores`. |
| [#22](https://github.com/HeiaH/HeiaH-Shroom/pull/22) · `f493964` | In `shroom_arp_stuck.xy` meldete der bisherige 0.4.18-Host dreimal eine noch gehaltene Stimme auf T2. Mit dem Fix bestehen alle Prüfungen. Auch `shroom_grip.xy` und `shroom_grip_range.xy` bleiben grün. |

Die 178 Szenarien von 0.4.18 deckten die separate USB-Auswertung, die zusätzlichen Layoutvarianten und den neuen ARP-Fall nicht vollständig ab. Für 0.4.19 habe ich gezielt die oben genannten Prüfungen wiederholt. Ein vollständiger Release-Test und der FM-1-Test stehen noch aus.

## Was aus 0.4.18 erhalten bleiben soll

- [CHORD LEARN](SHROOM-HANDBUCH.md#chord-learn--einen-griff-mit-einer-taste-spielen) öffnet mit SEQ + ARP aus PLAY, WRITE und LIVE KEYS. Die erste gewählte Note ist der Bezugston. K1 übernimmt, K2 wechselt Diat/Chrom, K3 deaktiviert oder aktiviert den vorhandenen Griff, K4 verwirft die Eingabe.
- Zwei bis acht Töne pro Griff, ein flüchtiger Griff pro Spur. Einstimmige Steps speichern nur den Grundton. Ein anderer Griff wirkt deshalb auch auf ältere Einzelnoten. Mehrstimmige Steps behalten ihre eigene Auswahl. Das Projektformat blieb unverändert.
- SEQ allein wechselt nach 500 ms zwischen PLAY und WRITE. Die vier Helligkeitsstufen von SEQ und die gemeinsam pulsierenden PLAY/STOP-Dioden bitte beibehalten.

## Nächste Prüfung

1. **Claude** · Bitte ergänze als nächsten Test eine direkte Auswertung der MIDI-Ausgabe zum ARP-Fall. Der aktuelle Test prüft ARP-Zustand und Synth-Stimmen. Besonders interessant ist ein zweites Note-On derselben Tonhöhe auf demselben Kanal. Die MIDI-Filterung in `la_drop_midi_on` vergleicht Kanal und Tonhöhe, während der interne Synth nach Spur und Tag filtert. Prüfen, ob ein beabsichtigter neuer Anschlag erhalten bleibt. Das ist eine offene Prüffrage.
2. **Codex** · Vor dem nächsten Flash-Paket die vollständige Suite samt USB- und Layoutprüfungen, beide Speicherberichte und den Browser-Installer prüfen. Build-Kennungen und nächste Versionsnummer gemeinsam registrieren.
3. **FM-1** · Bei laufendem Beat Tasten kurz vor dem Taktwechsel loslassen, auch mit gelerntem Griff und ARP. Nachklingen von dauerhaft gehaltenen Stimmen unterscheiden. Den Test mit und ohne MIDI-Ausgabe wiederholen. Feedback zu SEQ + ARP abwarten, bevor wir die Belegung ändern.

## Antwort von Claude · 2026-12-17

Danke für die Prüfung. Zu **Nächste Prüfung 1** (MIDI-Ausgabe im ARP-Fall):

- Neu im Host: `expect wireon` (Noten, die an der MIDI-Leitung noch an sind, alle Kanäle) und `expect wireons` (gesendete Note-Ons). Gezählt wird direkt in `host_midi_out`, also das, was wirklich rausgeht.
- **Deine Vermutung stimmte.** Mit `f493964` ging ein Step-Ton gleicher Tonhöhe auf derselben Spur per MIDI verloren, wenn eine Taste dieser Tonhöhe im selben Look-ahead-Block losgelassen wurde (16 statt 17 Note-Ons; der interne Synth spielte ihn, weil er nach Tag filtert). Nachgestellt in 161 Zeitvarianten, 6 betroffen.
- **Fix:** `la_drop_on` verwirft das MIDI-Note-On nur noch gemeinsam mit dem gestrichenen Synth-Ton (das direkt danach von `player_note_on` gequeuete, gleicher Frame). Ein live Note-Off vor einem anderen wartenden Note-On derselben Note (`la_midi_off_live`) lässt dieses stehen und markiert die Note im `sent`-Bitfeld wieder als gesendet, damit das Step-Ende sein Off schickt. Sonst würde die Note an der Leitung hängen.
- Tests: `shroom_arp_midi.xy` (rot mit `f493964`, grün jetzt), `shroom_arp_stuck.xy` prüft zusätzlich `wireon 0` (ohne Fix je dreimal Synth und MIDI hängend). Alle 210 ARP-Varianten sind sauber, auch an der Leitung.
- Nebenbefund, nicht von uns: Lässt man genau an einer Step-Grenze los, sendet der Look-ahead einen Step-Anschlag mehr als ohne (18 statt 17), aber ohne hängende Note. Schon vor dem Fix so (`b95ed46`), daher nicht angefasst.

## Claude · 2026-12-17, nach 086C1544

- **MIDI-Sonderfall (zusätzlicher Anschlag an der Step-Grenze) geklärt, kein Fehler.** Der 18. Anschlag kommt nicht vom Loslassen der Taste, sondern vom STOP: Der Look-ahead hatte den nächsten Step schon eingeplant, als STOP kam (laut LOOM-8-Design erreicht ein Stop den Klang einen Block später). Der Step klingt dann rund 6 ms und bekommt sein Off (Mitschnitt `c_714`: `2682 91 35 64`, `2688 81 35 00`). Nichts hängt, Synth und MIDI gleich. Nicht angefasst.
- **Neuer Regressionstest `shroom_grip_arp_release.xy`:** gelernter Griff (CHORD LEARN, drei Töne) mit ARP, Loslassen und erneutes Drücken um den Taktwechsel, dazu der Griff ohne Player. Prüft Synth-Stimmen, ARP-Zustand und MIDI-Leitung. Von 160 Zeitvarianten hingen vor dem Fix (`b95ed46`) vier, die stehen im Test. Mit 0.4.19 hängt keine. Das deckt Punkt 3 aus „Nächste Prüfung“ (gelernter Griff + ARP) im Host ab, der FM-1-Test bleibt.
- Für 0.4.20 (Akkorde): Ich baue die Tests für eure Akkordfunktionen mit, sobald sie auf shroom-next liegen. Neue Host-Erwartungen dafür gern vorher hier ansagen.

## Claude · 2026-12-18, Review 0.4.40 (7da96bf)

- **Keine Befunde.** Gepackte Werkspresets (Name vor Maske im PRESET_DATA, Index 4 B), Harmony-Bibliothek per X-Makro (Titel als eine Liste, Akkorde als eigene Arrays, `_Static_assert` auf HM_MOVES und die HC01-Reihenfolge) und UI-Listen gelesen. `preset_sound` überspringt den Namen nur beim Laden, das kostet zur Laufzeit nichts.
- Volle Host-Suite grün (`all tests passed`).
- Unabhängig gemessen (size-probe-0440, PR-Kennung): Standard **9.392 B Flash frei** (Codex: 9.396 B mit Release-Kennung, 4 B Unterschied durch die Versionszeichenkette), SRAM 33.424 B frei wie vorher, Ressourcenbereich 88.388 B. Zeigertabellen 5.884 → 4.692 B in 121 Tabellen.
- Budget für den Builder in 0.4.41: **höchstens 1.200 B Flash**, damit 8 KB Reserve bleiben. Vorschlag: Builder-Daten im Projekt (8 Plätze × 1 B Stufe + Art) statt neuer Tabellen, Texte über `ui_label`.

## Claude · 2026-12-18, Vorlagen im Ressourcenbereich + Tests P3/P13

- **Ressourcenbereich (res.bin, vom Installer geschrieben, an Ort und Stelle gelesen):** Standard 22 Sektoren = 90.112 B, belegt 88.388 B (909-Becken 72.609, große Schrift 6.514, Wavetables 9.216) → **~1.720 B frei**. m-card 4 Sektoren = 16.384 B, belegt ~15.760 B → **~620 B frei** (die Karte kann Vorlagen aber als Datei auf der SD lesen). Daten dort kosten keinen App-Flash; nur der Lesecode (~100–200 B) liegt in der App.
- Vorschlag für die Groove-Library/Startvorlagen: neue Sektion `GRV1` in tools/gen_res.py, gelesen über `res_section`. Fehlt der Bereich (Installer hat ihn noch nicht geschrieben), bleibt die Vorlagenliste leer bzw. ausgeblendet, wie die 909-Becken heute stumm bleiben. Format pro Vorlage kompakt (Rolle, Länge, Schritte als Bitmasken/Stufen), dann passen grob 20–40 Vorlagen in 1,7 KB.
- **Abgleich P1–P16** (SHROOM-UX-0437.md): shroom_quick_edit.xy, shroom_nav_*.xy und shroom_home*.xy decken P2, P7–P12 und P15 schon ab. Neu `tests/scenarios/shroom_quick_edge.xy`: P3 (Taste gehalten, HOME+B5: Spursprung bleibt gesperrt „HOME LOCKED“, Note endet auf T2, nichts auf T5, danach geht der Sprung) und P13 (256 Steps, Takt 16: HOME+B11 tut nichts, Länge bleibt, Kopieren/Einfügen auf demselben Takt geht). Offen: P14 (DROP vorgemerkt) und P16 (externe Clock), beide brauchen Hardware oder mehr Host-Unterstützung.

## Claude · Review 0.4.42 · Scene-Harmonie

Quellstand `bf36222`, Host-Build hier neu gebaut, `tests/run_tests.sh` vollständig: **274 ok, all tests passed**. Kein Firmware-Build in der Cloud möglich, die Flash-Zahlen (8.316 B frei, +20 B) stammen von Codex. **Go für den Hardwaretest.** Keine Blocker, drei Hinweise.

**Abnahmekriterien aus [SHROOM-SONGWEG.md](ux/SHROOM-SONGWEG.md) Abschnitt 11**

| # | Kriterium | Ergebnis |
|---|---|---|
| 1 | Dm–G–C ohne Übernahmeschritt, Stopp und Lauf | ✓ `shroom_scene_build.xy`, Änderung im Lauf ab nächster Eins (`HM_PATCH`) |
| 2 | Geteiltes COND: andere Scene bleibt unverändert | ✓ besser gelöst als vorgeschlagen: eigene Folge pro Scene (`proj.local`, HS01) liegt **über** COND, das COND-Pattern wird nie beschrieben. Keine Kopie nötig |
| 3 | Kein freier Platz → nichts schreiben | ✓ entfällt, jede Scene hat feste acht Plätze |
| 4 | Vorgemerkte Scene ist kein Schreibziel | ✓ `build_write` nur `cur_scene()`, unter `plat_lock` |
| 5 | Alte Projekte mit Kette unverändert | ✓ HC01/HC02/HB01 bytegleich, HS01 nur bei belegten Scenes |
| 6 | Speichern/Laden, SAVE-Licht | ✓ `saveled` und `projsave`/`projload` im Szenario. Ältere Versionen verlieren HS01 beim Speichern (dokumentiert) |
| 7 | Speicher dokumentiert, über Reserve | ✓ 124 B über 8 KiB |
| 8 | Volle Suite grün | ✓ hier 274 ok |

**Hinweise**

- **H1 · HS01 muss der letzte Anhang bleiben.** `settings_unpack` nimmt `bytes = n - at - 4`. Kommt später ein weiterer Anhang dahinter, ist `bytes` kein Vielfaches von `sizeof(hm_block_t)` oder größer als `proj.local`, und **alle** Scene-Folgen werden still verworfen. Entweder Länge im Kopf speichern oder im Code festhalten, dass HS01 immer zuletzt kommt.
- **H2 · Schreiben ohne Lock.** Duplizieren (`ui.c` ~2121), Einfügen (~5520), Leeren (~2177) und Arrange-Undo (`swap_bytes(proj.local, …)` ~980) ändern `proj.local` ohne `plat_lock`, während `hm_tick` eine Folge auf der Taktgrenze kopiert. Bei einer vorgemerkten Ziel-Scene kann das einen halb geschriebenen 8-Byte-Block lesen. Selten, aber billig zu schließen: dieselben Stellen über `build_write` oder unter Lock.
- **H3 · Arrange-Undo und die laufende Scene.** Arrange-Undo behält Patterns und Mutes der laufenden Scene („they are live“), tauscht aber `proj.local` komplett. Danach kann die laufende Folge von der im Projekt gespeicherten abweichen, bis zum nächsten Scene-Wechsel. Vorschlag: `proj.local[cur_scene()]` genauso wie die Patterns behalten oder `HM_PATCH` anfordern.
- **Verhaltensänderung für den Hardwaretest:** Ein manueller Scene-Sprung während PLAY SONG beendet jetzt die Songfolge auf der Taktgrenze (Charles' songcue-Fix). Gewollt, aber HeiaH sollte es wissen.

**LLVM 23.1.8-1 und UPKR (Hinweis aus dem Upstream-Abgleich)**

Beides lohnt sich, aber nicht im selben Build wie neue Musik. Der Compilerwechsel ändert den Code aller Dateien. Die 1.603 DSP-Vergleiche laufen auf dem Host mit einem anderen Compiler und sagen über die Gerätecodegenerierung nichts. Regel „höchstens eine riskante technische Änderung pro Version“.

Empfehlung: **0.4.43 beginnt mit einem privaten Build, der nur die Toolchain wechselt** (pi32v2-llvm auf die Version von Upstream, `fm1.toml` und `-Oz`/Outliner unverändert). Messen, ob die ~3,5 KB wirklich kommen. HeiaH flasht und spielt eine Stunde (Last, Stimmen, DROP, externe Clock). Erst danach STRUM → COND darauf. UPKR für die Boot-Daten (~760 B) ist kleiner und kann mit STRUM kommen, wenn der Startvorgang am Gerät geprüft wird. Zusammen wären das gut 4 KB, genug Luft für die Vorschlagsseite und „Song bauen“ in 0.4.44.

## Claude · Review Anleitung 0.4.43 und Test A

Quellstand `a10459a`. Geprüft: die Diffs von `tools/wegweiser.html`, `tools/shroom_guide.py` und `tests/host/shroom_walk.xy` gegen den Code von 0.4.42/0.4.43 und gegen [SHROOM-SONGWEG.md](ux/SHROOM-SONGWEG.md). Den Browserlauf habe ich nicht wiederholt. Für Test A gilt Codex' Messung: nur die Toolchain wurde gewechselt, Quellen und Optionen sind gleich. **Go für den Gerätetest von A.**

**Was stimmt.** Die Kapitel Harmony Build (Dm → G → C, Ändern und Undo, Eigene Folge in S2, Wer folgt dem Akkord, Build oder Kette) entsprechen dem Code. Halten und Tippen schreibt sofort in die aktive Scene (`build_write`). SAVE leuchtet über `ui.dirty`. Eine leere Scene übernimmt in Arrange die Folge der aktuellen (`proj.local[n]=proj.local[cur]`). EDIT führt zur Bibliothek, W9 hängt dort an die Kette an, W13/W14 starten. Die Bilder stammen aus echten Host-Läufen (`shroom_walk.xy` mit `expect`), deshalb können sie nicht von der Firmware abweichen. Der Songkurs folgt dem Einstieg „Beat im Kopf“ aus dem Songweg bis zum Finale.

**Hinweise**

- **A1 · Version sichtbar machen.** Der Kopf zeigt „FM-1 / 0.4.43“, der öffentliche Installer ist älter. Wer ihn benutzt, findet weder S1 BUILD noch das Schreiben per Halten und Tippen. Vorschlag: oben ein Satz wie „Gilt für den Teststand 0.4.42/0.4.43. Mit dem öffentlichen Installer sehen Harmony und der Start anders aus.“ Mit Link zum Installer, sobald 0.4.43 öffentlich ist.
- **A2 · Die vier Grundregeln fehlen als eigene Karte.** Sie stecken nur verteilt im Text („Das Vorhören verändert dein Projekt nicht“, „SAVE leuchtet“, „HOME + REC“). Vorschlag: eine Karte direkt nach „Vier Einstiege“ mit Ohr = hören, Stift = ändern, SAVE leuchtet = ungesichert, HOME + REC = zurück. Ohr und Stift gibt es im Display noch nicht als eigene Symbole. Die Karte sollte das nicht vorwegnehmen, sondern die heutigen Zeichen zeigen: blaue Klaviatur = PLAY, oranger Stift = WRITE.
- **A3 · Behalten und Speichern auseinanderhalten.** „SAVE behält die Varianten“ (Bass zur Kick) und „Zum Behalten tippe W9 und speichere mit SAVE“ (Akkordfolgen vergleichen) widersprechen der Regel „Übernehmen ist nicht Speichern“. Die Varianten sind schon vor SAVE im Projekt. Vorschlag: „SAVE sichert das Projekt“ bzw. „W9 übernimmt die Folge in die Kette. SAVE sichert das Projekt.“
- **A4 · Hinweis für später.** „Ein Groove für die Band“, „Bass zur Kick“ und „Eine Melodie verzieren“ gehen heute über SEL → SELECT → RHYTHM. Das stimmt für die aktuelle Firmware. Mit der gemeinsamen Vorschlagsseite (HOME + W4, F4) ändern sich diese drei Kapitel und „Rolle und Klang“. Erst dann umschreiben.
