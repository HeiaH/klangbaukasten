# HOME · Bedienprobe für 0.4.38

Dieser Test baut einen separaten Webemulator aus dem [Quellstand 0.4.37](https://github.com/HeiaH/HeiaH-Shroom/tree/a3c46ec616798937955528065de0b72b9884d9be). Der Patch gehört ausschließlich in die Testkopie. Der Webteil startet mit zwei kurzen Testfiguren, ohne gespeicherte Projekte zu laden oder zu sichern. Die 240 × 240 Pixel der vergrößerten Ansicht stammen direkt aus dem C-Renderer. Die Beschriftungen über den Tasten und die vier zusätzlichen Reglerfelder rechts sind Browserhilfen.

## Nachbauen

Vorausgesetzt sind vollständige Git-Historie einschließlich des verlinkten Commits, das passende initialisierte Submodul, GNU patch, die [Host- und Web-Toolchain](../../../BUILDING.md) und aktiviertes Emscripten. Im Stammverzeichnis des Projekts ausführen.

```sh
sh tests/ux/home038/preview.sh
python3 -m http.server 8080 --bind 127.0.0.1 --directory build/ux-home038
```

[Lokale Vorschau](http://127.0.0.1:8080/) öffnen. Das Skript meldet den separaten Ordner mit den Testbildern. Jeder Lauf erzeugt eine eigene Kopie in `build/ux-home038/study.*/`. Für eine Weitergabe der Vorschau genügt die erzeugte `index.html`. Keine FWSC erzeugen oder den Patch auf den Firmwarezweig anwenden.

## Sichtprüfung

1. **Probe starten.** B1 ist hell, B2 und B5 sind mittel, B3 ist schwach. B10 bleibt ohne passende Kopie aus. Die Helligkeitsabstände im Browser sind angenähert.
2. **K2 drehen.** Die Bassspur öffnet sich. HOME bis „Release HOME“ halten und loslassen. Die Bereiche erscheinen wieder. B2 leuchtet jetzt hell. Unter gehaltenem HOME bleibt das Zurücksetzen unterstützter Werte erhalten.
3. **B9, dann erneut HOME einrasten und B10.** „NOTES ONLY“ und das Ziel erscheinen. HOME bricht ab. Auf der Karte kennzeichnet ein Papierkorb W5.
4. **Rollen.** K1 folgt Drums, K2 Bass, K3 Lead (Melody). Mehrere Treffer leuchten zur direkten Auswahl. Fehlt die Rolle, bleibt die Spurwahl offen. K4 öffnet Harmony. W1 führt bei vorhandenem Rückweg zurück.
5. **Grenzen.** Der Test `lights.xy` prüft zusätzlich leere und stumme Spuren, „–“, reine Automation, zwei Bassspuren und B11 am Ende von 256 Steps. Im Host zählen die Testschlüssel ab null, im Display ab eins.

Die vorhandene Rückfrage vor Schreibaktionen bleibt in dieser Probe aktiv. H3 und H8 sind getrennte Änderungen. Vor einer Firmwareintegration Flash, Laufzeit der Musterprüfung und die LEDs am Gerät prüfen. Die Speicheranalyse läuft auf dem unveränderten Stand 0.4.37.

## Zwei Bassspuren · zweiter Durchlauf nach dem Review

Im Browser unter dem Gerät **Zwei Bassspuren ausprobieren** wählen oder [die lokale Doppelbesetzung](http://127.0.0.1:8080/?bass=2) öffnen. Das lädt die Probe neu und verwirft Änderungen. Im Testprojekt hat T3 zusätzlich zu T2 die Rolle Bass. Die Klang-Engine von T3 bleibt unverändert.

1. **Probe starten → K2 Bass.** T1 ist durchgehend hell. T2 und T3 pulsieren über einen Takt auf der Klaviatur und haben pulsierende Umrisse im Display. Ohne passende Rolle bietet die Probe alle verfügbaren Spuren an.
2. **T3 wählen**, dann HOME wieder einrasten und erneut K2 wählen. T3 ist jetzt selbst ein Treffer. Die Taste bleibt hell und die Markierung über ihrer Kachel pulsiert. Bei aktivierten Tastaturkürzeln funktioniert nach dem Klick auf K2 auch die Ziffer 3.
3. **Symbole vergleichen.** ENV zeigt eine Hüllkurve, Keys eine Klaviatur, Pluck ein Plektrum und SAVE einen Stern. Harmony zeigt drei Notenköpfe am selben Hals. Für SAVE die gehaltene Karte prüfen, die eingerastete Karte sperrt SAVE.
4. **Einfügen.** OLD und NEW sind grau und weiß. Bei tonalen Noten steht nur „NOTES ONLY“ im Kopf. Szenen behalten „PATTERN LINKS“. Locks am Ziel bleiben erhalten.

Die Tests `multi0.png`, `multi1.png`, `multi2.png` und `multi.png` zeigen vier aufeinanderfolgende Zählzeiten mit T3 als aktuellem Treffer. `pair.png` zeigt denselben Fall von T1 aus. Display und Tasten verwenden eine gemeinsame Belegungsprüfung je HOME-Bild. Die zusätzlichen Bytes und die Laufzeit am FM-1 sind offen. Die Lesbarkeit auf Armlänge bitte in Originalgröße beurteilen.

## Flash-Messung nach der UX-Freigabe

Getrennte Messkopie von `ffe0c85`, fm1-base `72e48cb`, reguläre Release-Optionen mit derselben Messversion 0.4.38. Die Pakete sind unveröffentlichte Vergleichsbuilds mit teils gleicher Kennung. Keine dieser Dateien zum Flashen verwenden. Der Browser-Test bleibt davon unabhängig.

| Messung | App-Flash frei | Abstand zu 4096 B | SRAM frei inkl. Reserve |
|---|---:|---:|---:|
| Standard, bisheriger App-Code | 5188 B | +1092 B | 34296 B |
| Standard, nur HOME | 3676 B | −420 B | 34296 B |
| Standard, HOME und CC-Beschriftungen | 4788 B | +692 B | 33456 B |
| m-card, HOME und CC-Beschriftungen | 6992 B | +2896 B | 33144 B |

[cc-labels.patch](cc-labels.patch) ersetzt im Versuch die 120 festen MIDI-Namen durch je sieben Byte statischen Speicher pro Name. Die erste Abfrage erzeugt den Text im eigenen Puffer. Die Adresse bleibt für die gesamte Laufzeit gültig. Im Standardbuild spart das 1112 B Flash und belegt zusätzlich 840 B SRAM. Der Versuch ändert weder MIDI-Zuordnungen noch die Compileroptionen. Bluetooth bleibt unverändert.

### Nachmessen

1. Im Repository mit der vollständigen Historie `python3 tests/ux/home038/check_cc.py` ausführen. Der Test kompiliert die neue Funktion separat und vergleicht alle 256 Eingabebytes und die Adressstabilität mit der Originaltabelle.
2. Für den Gerätevergleich eine isolierte Kopie des Stands `ffe0c85` mit initialisiertem Submodul und der [Geräte-Toolchain](../../../BUILDING.md) verwenden. Die Patches aus diesem Testordner außerhalb der Kopie bereithalten. `base` als echtes Verzeichnis einrichten, da die m-card-Werkzeuge relative Quellpfade verwenden.
3. `sh build.sh --release 0.4.38` zuerst unverändert ausführen, dann nach Anwendung von `home.patch` und zuletzt zusätzlich mit `cc-labels.patch`. Beide Patches mit `patch --batch --fuzz=0 -p1 < PFAD` im Stammverzeichnis der Kopie anwenden. Nach jedem Lauf den Budgetblock aufbewahren. Am Ende `sh build.sh --card --release 0.4.38` ausführen.
4. Mit beiden Patches die vier Host-Szenarien aus `preview.sh` wiederholen. Das Skript selbst erzeugt eine frische Kopie nur mit HOME. Hier waren 302 Einzelprüfungen plus Ressourcenprüfung grün. Alle 20 PNGs stimmten bytegenau mit der reinen HOME-Probe überein.

Die Vergleichsbuilds sichern weder die Laufzeit am Gerät noch den Platzbedarf späterer Änderungen ab. Vor einem Flashpaket den endgültigen Quellstand separat bauen, die gesamte Testsuite ausführen und die Build-Kennung registrieren.
