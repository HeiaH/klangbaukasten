# SHROOM · Builds und Kennungen

Jeder Build, der auf ein FM-1 geht, bekommt eine **eigene Paketkennung**. Die Kennung ist `FM-1_10` plus Major, Minor
und Patch mit je zwei Stellen (`--release 0.4.8` → `FM-1_10000408`). Ein Buchstabe oder Suffix wie `0.4.7b` oder
`-next` ändert die Kennung **nicht**. Deshalb melden 0.4.7 und 0.4.7b beide `FM-1_10000407`.

## Verfahren

1. In `SHROOM_VERSION` steht die nächste freie Nummer in der Form `X.Y.Z`. Jede Komponente umfasst 0 bis 99 ohne führende Null. Vor einem Release `python3 tools/shroom_version.py check` ausführen. Standard und m-card haben die Präfixe `FM-1_10` und `FM-1_16`. Die Tabelle ist ein historisches Teilverzeichnis. Auch ältere, hier fehlende Nummern nicht wiederverwenden.
2. Aus einem sauberen Git-Stand mit initialisierten Submodulen beide Varianten vor dem ersten Eintrag bauen. Seit 0.4.34 zeigt der Start keine Version mehr. Vor dem Flashen die Kennung im Installer prüfen. PRs verwenden die reine Testnummer 0.0.0-pr. Die Webvorschau mit Suffix -next verwendet dieselbe numerische Kennung wie der Kandidat. Deshalb Vorschauen weder als separate Hardwareversion registrieren noch zum Gerätetest verteilen.
3. Build-Logs, FWSC, Ressourcen, ELF, Größenwerte und Prüfsummen je Variante sichern. Dann für jede tatsächlich weitergegebene Variante den Eintrag aus ihrem Log erzeugen. Das Skript prüft den Paketnamen, die Variante, die Kennung und den erfolgreichen Budgetcheck. Es übernimmt den Commit aus dem Log. Bei unbestätigter Herkunft oder mehreren Builds im Log bricht es ab. Die Build-ID kann für Standard und m-card übereinstimmen. Zur Diagnose immer auch die Paketkennung verwenden.
4. Tags auf den gebauten Quellcommit vor dem Registereintrag setzen. Register ergänzen und SHROOM_VERSION gemeinsam in einem Folgecommit erhöhen. Aufeinanderfolgende CI-Läufe derselben Vorschau sind keine getrennten Releases.

```sh
v=$(cat SHROOM_VERSION)
./build.sh --card --release "$v"
./build.sh --release "$v"
python3 tools/shroom_version.py record build/shroom-standard.log "Hardwaretest"
python3 tools/shroom_version.py record build/shroom-card.log "Hardwaretest" m-card
```

## Speicherprüfung

Geräte-Releases über build.sh prüfen automatisch die App-Größe sowie den freien SRAM nach Abzug von pool_spare. Für Standard und m-card gilt aktuell eine Warnung unter 4096 B Flash oder 2048 B zusätzlichem SRAM. Unter 1024 B Flash oder 512 B zusätzlichem SRAM schlägt der Build fehl. Das sind vorsorgliche Projektgrenzen, konfiguriert in tools/shroom_budget.json. Die technischen Grenzen der Toolchain bleiben bestehen. Die Prüfschritte laufen lokal und in der CI, einschließlich PRs. Bei Warnungen den Vergleich zum letzten Build dokumentieren. Auch bei vorhandener Paketdatei gilt ein abgebrochener Build als gesperrt.

## Bekannte Builds

| Version | Paketkennung | Build-ID | Commit | Variante | Notiz |
|---|---|---|---|---|---|
| 0.4.1 | FM-1_10000401 | 5737DC3C | f477226 | Standard | laut docs/SHROOM-041.md |
| 0.4.2 | FM-1_10000402 | 23A0CF00 | bb0a26c | Standard | archiviertes Build-Log |
| 0.4.3 | FM-1_10000403 | A105E9AF | f7d467a | Standard | archiviertes Build-Log |
| 0.4.4 | FM-1_10000404 | DFE35ACC | 1bab71a | Standard | lief am Gerät, Referenz für 0.4.7b |
| 0.4.5 | FM-1_10000405 | 69CEA7F6 | e92c6fb | Standard | archiviertes Build-Log |
| 0.4.6 | FM-1_16000406 | 40BB184E | 4ca463c | m-card | archiviertes Build-Log |
| 0.4.6 | FM-1_10000406 | 40BB184E | 4ca463c | Standard | Startabsturz `resources stopped`, siehe docs/SHROOM-047.md |
| 0.4.7 | FM-1_10000407 | 988B9FA3 | 5ced83c | Standard | Testbuild |
| 0.4.7b | FM-1_10000407 | 1EB4B116 | 3c19454 | Standard | läuft am Gerät; Kennung doppelt mit 0.4.7 |
| 0.4.8 | FM-1_10000408 | AE16F29F | 6923b4a5b761d6dda907dec38e993ba1ccd521f2 | Standard | Hardwaretest offen |
| 0.4.8 | FM-1_16000408 | AE16F29F | 6923b4a5b761d6dda907dec38e993ba1ccd521f2 | m-card | Hardwaretest offen |
| 0.4.9 | FM-1_10000409 | 62F48111 | abe430ceac31b571b24279be99ddff7102942236 | Standard | Hardwaretest offen |
| 0.4.9 | FM-1_16000409 | 62F48111 | abe430ceac31b571b24279be99ddff7102942236 | m-card | Hardwaretest offen |
| 0.4.10 | FM-1_10000410 | 1C8F4212 | 95f814a0734f8ae443569e4601a8ed522270fb3f | Standard | Hardwaretest offen |
| 0.4.10 | FM-1_16000410 | 1C8F4212 | 95f814a0734f8ae443569e4601a8ed522270fb3f | m-card | Hardwaretest offen |
| 0.4.11 | FM-1_10000411 | 14F0BD2A | f1db1e2c4069da494a2f33847c13999be3283125 | Standard | Hardwaretest offen |
| 0.4.11 | FM-1_16000411 | 14F0BD2A | f1db1e2c4069da494a2f33847c13999be3283125 | m-card | Hardwaretest offen |
| 0.4.12 | FM-1_10000412 | AA51EF3B | 10ebf307a63ca0a35ce0279874477c1423243d4c | Standard | Hardwaretest offen |
| 0.4.12 | FM-1_16000412 | AA51EF3B | 10ebf307a63ca0a35ce0279874477c1423243d4c | m-card | Hardwaretest offen |
| 0.4.13 | FM-1_10000413 | 6AF35199 | fd911e5fc3fa0e4e724392555d87d5a6b8a562c8 | Standard | Hardwaretest offen |
| 0.4.13 | FM-1_16000413 | 6AF35199 | fd911e5fc3fa0e4e724392555d87d5a6b8a562c8 | m-card | Hardwaretest offen |
| 0.4.14 | FM-1_10000414 | 04D8199E | b6936afbf1ed4f5a43afe873edef0f9cb7c8a0d1 | Standard | Hardwaretest offen |
| 0.4.14 | FM-1_16000414 | 04D8199E | b6936afbf1ed4f5a43afe873edef0f9cb7c8a0d1 | m-card | Hardwaretest offen |
| 0.4.15 | FM-1_10000415 | 102BCE11 | e554134e46c59a5d2fa48b34ab16246a776aa162 | Standard | Hardwaretest offen |
| 0.4.15 | FM-1_16000415 | 102BCE11 | e554134e46c59a5d2fa48b34ab16246a776aa162 | m-card | Hardwaretest offen |
| 0.4.16 | FM-1_10000416 | CFFECDE4 | 90a308061a88d313dc0cbea8c4083664fcf19e1d | Standard | Hardwaretest offen |
| 0.4.16 | FM-1_16000416 | CFFECDE4 | 90a308061a88d313dc0cbea8c4083664fcf19e1d | m-card | Hardwaretest offen |
| 0.4.17 | FM-1_10000417 | EEA5FAA6 | 51c006a78c85eb680a9235d8b5e7642f4c54d276 | Standard | Hardwaretest offen |
| 0.4.17 | FM-1_16000417 | EEA5FAA6 | 51c006a78c85eb680a9235d8b5e7642f4c54d276 | m-card | Hardwaretest offen |
| 0.4.18 | FM-1_10000418 | 9A426A4B | 9a2b5129f23cd281df92f673ddeb008ab0a547e7 | Standard | Hardwaretest offen |
| 0.4.18 | FM-1_16000418 | 9A426A4B | 9a2b5129f23cd281df92f673ddeb008ab0a547e7 | m-card | Hardwaretest offen |
| 0.4.19 | FM-1_10000419 | 086C1544 | e1e555ce7a875b04e9ee373476853dd9a96a6e2e | Standard | Hardwaretest offen |
| 0.4.19 | FM-1_16000419 | 086C1544 | e1e555ce7a875b04e9ee373476853dd9a96a6e2e | m-card | Hardwaretest offen |
| 0.4.20 | FM-1_10000420 | E9C67961 | dcee5cc448b039dcce5459d72852b5d5777c54b8 | Standard | Hardwaretest offen |
| 0.4.20 | FM-1_16000420 | E9C67961 | dcee5cc448b039dcce5459d72852b5d5777c54b8 | m-card | Hardwaretest offen |
| 0.4.21 | FM-1_10000421 | 799EC5A1 | 9447920f1d03996309e23e854eae96c7abde5be8 | Standard | Hardwaretest offen |
| 0.4.21 | FM-1_16000421 | 799EC5A1 | 9447920f1d03996309e23e854eae96c7abde5be8 | m-card | Hardwaretest offen |
| 0.4.22 | FM-1_10000422 | 45920724 | 0d5861e4d3a6621aca016435c41646484d6456cf | Standard | Hardwaretest offen |
| 0.4.22 | FM-1_16000422 | 45920724 | 0d5861e4d3a6621aca016435c41646484d6456cf | m-card | Hardwaretest offen |
| 0.4.23 | FM-1_10000423 | DAA28426 | 840ab3301fad4eee49fab1663b1b8e4ca7ffcd2a | Standard | Hardwaretest erfolgt |
| 0.4.23 | FM-1_16000423 | DAA28426 | 840ab3301fad4eee49fab1663b1b8e4ca7ffcd2a | m-card | Hardwaretest offen |
| 0.4.24 | FM-1_10000424 | B1716086 | 05f3dc6ecf1fdcd71ee322a4d53c9f668dd9a3ae | Standard | Hardwaretest offen |
| 0.4.24 | FM-1_16000424 | B1716086 | 05f3dc6ecf1fdcd71ee322a4d53c9f668dd9a3ae | m-card | Hardwaretest offen |
| 0.4.25 | FM-1_10000425 | C1BEDF62 | fa09e426d4750e43d49cb0437003db7305e79e5c | Standard | Hardwaretest offen |
| 0.4.25 | FM-1_16000425 | C1BEDF62 | fa09e426d4750e43d49cb0437003db7305e79e5c | m-card | Hardwaretest offen |
| 0.4.26 | FM-1_10000426 | 945148CD | 3875fa007548a1bd4a720a173c1a608bb152c9d4 | Standard | Hardwaretest offen |
| 0.4.26 | FM-1_16000426 | 945148CD | 3875fa007548a1bd4a720a173c1a608bb152c9d4 | m-card | Hardwaretest offen |
| 0.4.27 | FM-1_10000427 | B6198016 | 7803be89ae6872e01fb9b25e5c6002eff8be2358 | Standard | Hardwaretest offen |
| 0.4.27 | FM-1_16000427 | B6198016 | 7803be89ae6872e01fb9b25e5c6002eff8be2358 | m-card | Hardwaretest offen |
| 0.4.28 | FM-1_10000428 | CFEC1E78 | 143e80485b4d93ced496c07a3d547cf593e4e223 | Standard | HOME und Rückweg · Gerätetest offen |
| 0.4.28 | FM-1_16000428 | CFEC1E78 | 143e80485b4d93ced496c07a3d547cf593e4e223 | m-card | HOME und Rückweg · Gerätetest offen |
| 0.4.29 | FM-1_10000429 | 6CAC4E7B | 7f974774c37fe90137a6975706ad609832df3d6c | Standard | SEQ und Drum Grid · Gerätetest offen |
| 0.4.29 | FM-1_16000429 | 6CAC4E7B | 7f974774c37fe90137a6975706ad609832df3d6c | m-card | SEQ und Drum Grid · Gerätetest offen |
| 0.4.30 | FM-1_10000430 | FD9F1251 | eae93704b173d7991845d79901cc13f1ae9f96c4 | Standard | Bassauswahl · Gerätetest offen |
| 0.4.30 | FM-1_16000430 | FD9F1251 | eae93704b173d7991845d79901cc13f1ae9f96c4 | m-card | Bassauswahl · Gerätetest offen |
| 0.4.31 | FM-1_10000431 | E4662F02 | 1bccccf0d75059fa0a0efd0b2642772229b353bb | Standard | Rollen pro Projekt · Gerätetest offen |
| 0.4.31 | FM-1_16000431 | E4662F02 | 1bccccf0d75059fa0a0efd0b2642772229b353bb | m-card | Rollen pro Projekt · Gerätetest offen |
| 0.4.32 | FM-1_10000432 | F7151942 | 2f5cf77abe965c4254c66f8bdd79fbe55d261e2d | Standard | Kompositionshilfen · Testbuild |
| 0.4.32 | FM-1_16000432 | F7151942 | 2f5cf77abe965c4254c66f8bdd79fbe55d261e2d | m-card | Kompositionshilfen · Testbuild |
| 0.4.33 | FM-1_10000433 | 1FFA0986 | 08b2dd955d93ba926d6b8b68839df47e393e2e53 | Standard | Ringflug · privater Testbuild |
| 0.4.33 | FM-1_16000433 | 1FFA0986 | 08b2dd955d93ba926d6b8b68839df47e393e2e53 | m-card | Ringflug · privater Testbuild |
| 0.4.34 | FM-1_10000434 | 7D132CF4 | 3408fb2973aef219b9cfe698fa6a40430bdf76af | Standard | Direktstart ohne Animation · privater Testbuild |
| 0.4.34 | FM-1_16000434 | 7D132CF4 | 3408fb2973aef219b9cfe698fa6a40430bdf76af | m-card | Direktstart ohne Animation · privater Testbuild |
| 0.4.35 | FM-1_10000435 | C2886A02 | 5e1c5a4d36e4746cc3029acfa602c206fb946cd9 | Standard | Startauswahl und HOME-Griffe · privater Testbuild |
| 0.4.35 | FM-1_16000435 | C2886A02 | 5e1c5a4d36e4746cc3029acfa602c206fb946cd9 | m-card | Startauswahl und HOME-Griffe · privater Testbuild |
| 0.4.36 | FM-1_10000436 | FA13EE01 | 52f5b059740796058354f1132acaf1e2009a7605 | Standard | HOME-Spurwahl und Licht · privater Testbuild |
| 0.4.36 | FM-1_16000436 | FA13EE01 | 52f5b059740796058354f1132acaf1e2009a7605 | m-card | HOME-Spurwahl und Licht · privater Testbuild |
| 0.4.37 | FM-1_10000437 | BADEBF43 | 91814a161d400efea0e61abfdb3332b73c2964b1 | Standard | HOME-Bearbeitung · privater Testbuild |
| 0.4.37 | FM-1_16000437 | BADEBF43 | 91814a161d400efea0e61abfdb3332b73c2964b1 | m-card | HOME-Bearbeitung · privater Testbuild |
| 0.4.38 | FM-1_10000438 | 5671E669 | ca6c0426df19dc0480c51f3a33317ea60daec5b4 | Standard | HOME-Karte und MIDI-Labels · privater Testbuild |
| 0.4.38 | FM-1_16000438 | 5671E669 | ca6c0426df19dc0480c51f3a33317ea60daec5b4 | m-card | HOME-Karte und MIDI-Labels · privater Testbuild |
| 0.4.39 | FM-1_10000439 | DEE17D8B | 3bbe6af1f06341820e21c7dd99e62f86bb29fa35 | Standard | Klingendes Startbild und Stufenakkorde · privater Testbuild |
| 0.4.39 | FM-1_16000439 | DEE17D8B | 3bbe6af1f06341820e21c7dd99e62f86bb29fa35 | m-card | Klingendes Startbild und Stufenakkorde · privater Testbuild |
| 0.4.40 | FM-1_10000440 | 83454ACA | 3d717167e7abd3f47e34fae89d2676378954fedf | Standard | Kompakte Namen und Harmony-Tabellen · privater Testbuild |
| 0.4.40 | FM-1_16000440 | 83454ACA | 3d717167e7abd3f47e34fae89d2676378954fedf | m-card | Kompakte Namen und Harmony-Tabellen · privater Testbuild |
| 0.4.41 | FM-1_10000441 | A5C80094 | be6a5385c1010d3d58ee7e28b27862e8d962d024 | Standard | Harmony Build · privater Testbuild |
| 0.4.41 | FM-1_16000441 | A5C80094 | be6a5385c1010d3d58ee7e28b27862e8d962d024 | m-card | Harmony Build · privater Testbuild |
| 0.4.42 | FM-1_10000442 | 4B9E02ED | 95c0c0052c6855b0a9cf9822b9f3dc550fbe31f6 | Standard | Harmonie pro Scene · privater Testbuild |
| 0.4.42 | FM-1_16000442 | 4B9E02ED | 95c0c0052c6855b0a9cf9822b9f3dc550fbe31f6 | m-card | Harmonie pro Scene · privater Testbuild |
| 0.4.43 | FM-1_10000443 | FC52308C | 88c97981ce552ffce1f58f9383e4d067aa234130 | Standard | Test A · Compiler 23.1.8-1 · privat |
| 0.4.43 | FM-1_16000443 | FC52308C | 88c97981ce552ffce1f58f9383e4d067aa234130 | m-card | Test A · Compiler 23.1.8-1 · privat |
| 0.4.44 | FM-1_10000444 | B17E185A | 21d5bbb859532179d2282ac4b9c628aa59d5dbbd | Standard | HG01 · AUTO · privat |
| 0.4.44 | FM-1_16000444 | B17E185A | 21d5bbb859532179d2282ac4b9c628aa59d5dbbd | m-card | HG01 · AUTO · privat |
| 0.4.45 | FM-1_10000445 | 4079E5D8 | 3f3ea66ea31c216063844d6684df0d3181deae6a | Standard | Live Harmony · ARP + W1–W8 · privat |
| 0.4.45 | FM-1_16000445 | 4079E5D8 | 3f3ea66ea31c216063844d6684df0d3181deae6a | m-card | Live Harmony · ARP + W1–W8 · privat |
| 0.4.46 | FM-1_10000446 | 710548AF | f2504625c83c0101fb0217642404707ced161e7c | Standard | UPKR · CRC16 · privat · FM-1 von HeiaH per „weiter“ freigegeben |
| 0.4.46 | FM-1_16000446 | 710548AF | f2504625c83c0101fb0217642404707ced161e7c | m-card | UPKR · CRC16 · privat |
| 0.4.47 | FM-1_10000447 | ACE0EB26 | 15468e61708334165eca7d305b8d2a966abaac0d | Standard | zurückgezogen · chain.wav · durch 0.4.48 ersetzt |
| 0.4.47 | FM-1_16000447 | ACE0EB26 | 15468e61708334165eca7d305b8d2a966abaac0d | m-card | zurückgezogen · chain.wav · durch 0.4.48 ersetzt |
| 0.4.48 | FM-1_10000448 | 8A06850F | b976d3d82c618cb326445d8f1a7011f6845c3643 | Standard | Delay · Loop-Throws · Altprojekt · privat |
| 0.4.48 | FM-1_16000448 | 8A06850F | b976d3d82c618cb326445d8f1a7011f6845c3643 | m-card | Delay · Loop-Throws · Altprojekt · privat |
