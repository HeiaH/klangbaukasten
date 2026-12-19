# SHROOM 0.4.7 · FM-1 Standard · Testbuild 988B9FA3

Beim gemeldeten Gerät lief 0.4.6 (40BB184E). Der Installer fand die Anwendung nach dem Reboot wieder. Die Bestätigung für die Ressourcen blieb aus. Die vier Crash-Einträge führen über RETS 02033F94 zur Zeichenbreitenberechnung loom_adv und über 0204291A zu bot_line. Die gemeldeten PCs liegen im Datenbereich. Die Rücksprungadresse allein beweist die Absturzursache nicht.

0.4.7 ersetzt die gepackten Bitfelder der Schrift durch eine direkt indizierte Byte-Tabelle für die Zeichenbreiten und zwei Bytes je Zeichen für die übrige Geometrie. Die oberen Bits der Breitentabelle ergänzen die Zeichenhöhe. Der Zugriff in loom_adv verwendet keine Multiplikation mit drei mehr. Die Ressourcen sind bytegleich. Die Prüfung tests/host/shroom_font.py vergleicht alle 444 Zeichen mit den Quelldaten.

App 597640 Byte, 308 Byte frei. SRAM 3768 Byte frei inklusive 1520 Byte Reserve. Kein geändertes Projektformat oder Flashlayout.

Am Gerät zunächst Projekte sichern. Nur den Standard-Installer verwenden. Auf resources done achten, dann mindestens 30 Sekunden laufen lassen. Nach einem Neustart Steps mit der Hinweiszeile prüfen. Bei einem weiteren Absturz vor dem Ausschalten Read the crash report wählen und die neuen Einträge anhand der Build-ID prüfen. Der Hardwaretest steht aus.
