# SHROOM Next 0.4.2 · Live spielen

FM-1 Standard ohne m-card. Projekte und Samples vor dem Update sichern. Der Installer muss „SHROOM Next 0.4.2-next“ anzeigen. Die USB-Kennung der LOOM-Familie bleibt erhalten.

## Den Beat sehen

Die SEQ-Taste blinkt bei aktiver Beleuchtung auf allen Seiten, auch bei FX → Throws. Sie pulsiert einmal pro Viertelnote im Transporttempo, bei 120 BPM zweimal pro Sekunde. In 4/4 bedeutet das vier Pulse pro Takt. Ein Pattern mit fünf Steps verschiebt den Puls nicht. Auch vor dem ersten Start und nach dem Stoppen läuft der Puls im aktuellen Tempo weiter. PLAY synchronisiert ihn auf die Eins. Die Beleuchtung findest du unter GLO → SEL → Settings → Screen → Lights.

## Die Tasten ausprobieren

1. Auf einer Drumspur in Steps SEQ zweimal kurz antippen. Im PAD GRID blitzen die schwarzen Tasten für die tatsächlich ausgelösten Sounds auf. Das funktioniert auch beim Spielen über weiße Tasten. Die weißen Tasten zeigen beim Abspielen den Step-Verlauf.
2. Mit ALGORITHM auf eine Melodiespur wechseln. In LIVE KEYS zeigt die Piano-Roll bei normaler Schrift den Tonumfang. Mit OCT wechselst du die Oktave. Ein eingespielter Akkord lässt mehrere Tasten gleichzeitig aufleuchten.
3. Auf Steps mit ALGORITHM nach T8 zu COND wechseln. Bei Bedarf zweimal SEQ für LIVE KEYS drücken. Oben siehst du Tonart, Skala, Stufe und Grundton sowie die zuletzt gewählte Instrumentenspur mit ihrem Follow-Modus. Bei großer Schrift stehen die Angaben unter dem Raster.
4. Eine Taste drücken und die Stufe beobachten. Wenn die Spur dem Conductor folgt, kann sich die klingende Tonhöhe ändern. Bei direkter Eingabe leuchtet die gedrückte Taste auf. Bei der Pattern-Wiedergabe zeigt die Beleuchtung die resultierende Tonhöhe im sichtbaren Bereich.
5. SEQ allein etwa eine Viertelsekunde halten. Die Hilfe zeigt die für die aktuelle Spur passenden Gesten. Loslassen schließt die Hilfe. Ein einzelner kurzer Tipp aus LIVE KEYS oder LIVE PADS führt zur Step-Eingabe zurück.

Die Schrittfolge von SHROOM Next bleibt erhalten. Der ältere Integrationszweig startete automatisch im Live-Modus. Das bisherige SHROOM-Next-Verhalten mit Doppeltipp sowie Matrix und Throws bleibt in dieser Version bestehen.

## Herkunft und Prüfung

Der SEQ-Puls folgt dem Vorbild [557a288](https://github.com/HeiaH/HeiaH-Shroom/commit/557a288). Eine halbe Viertelnote hell, eine halbe gedimmt oder aus. Anders als die frühere KEYS-Beschränkung gilt das jetzt für alle Seiten. Der Phasenzähler läuft bei Stopp weiter.

Übernommen und angepasst aus HeiaH-Shroom 9328e39 von Lucien Kreiser. Die Taktanzeige nutzt den Taktzähler des Sequencers auch außerhalb der KEYS-Seite. Die neuen Host-Szenarien prüfen den Conductor, Aufnahme und Transposition, LED-Masken und lange SEQ-Tastendrücke. Die Simulatorprüfung kann weder die physische Helligkeit noch die Audiolast am Gerät oder den USB-Flashvorgang bestätigen.
