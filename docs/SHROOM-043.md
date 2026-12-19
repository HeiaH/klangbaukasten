# SHROOM Next 0.4.3 · Live-Matrix

Vor dem Flashen Projekte sichern. Standard-FM-1 ohne m-card. Bestehende Projekte ohne Matrix laden die neun Standardrouten. Neue Zuweisungen werden beim Projektspeichern als optionaler MX01-Anhang an die Einstellungen geschrieben. Speichern mit älterer Firmware kann diese Zuweisungen entfernen. Reglerstände bleiben temporär.

## Bass im Aufbau verdichten

1. Auf T2 unter ARP → WEAVE mit FROM eine rhythmische Quelle, z. B. T4, und mit PATTERN deren Pattern wählen. KEEP auf pitch, PLAYS auf on WEAVE. Erst mit always vorhören und zurückschalten.
2. FX → SELECT → Throws. Vor dem Vormerken des DROP die zweithöchste Taste Fis5 (CANCEL) halten. Mit PRESETS die freie Zeile 10 wählen. K1 Build, K2 T2 Wv, K3 +100, K4 0 einstellen. Loslassen und Projekt speichern.
3. Build auf 60 drehen. Ab dem nächsten ausgewerteten Step übernimmt der Bass das fremde Timing. Unter 50 endet der Live-Eingriff. Bei 55 bleibt der vorherige Zustand bestehen. Die Standardroute senkt ab der Hälfte außerdem T2 ab.
4. Zum Vergleich in Zeile 10 K1 auf Key8 drehen. Jetzt schaltet C4 zusammen mit dem Drum Build den Bass um. Für einen reinen Reglerweg K1 wieder auf Build setzen. Mit Gate 8 wäre zusätzlich die gehaltene Taste nötig.
5. Mit PRESETS eine andere belegte Szene wählen, bei laufender Wiedergabe G5 für DROP antippen. Beim Wechsel enden die Live-Eingriffe. BACK fährt Makros in einem Beat zurück. Verlassen der Seite löscht die Live-Eingriffe und verwirft den vorgemerkten Wechsel.

## Matrix lesen

16 Zeilen. K1 off, Build, Space, Move, Fill oder Key1–24, gezählt ab tiefstem F einschließlich schwarzer Tasten. K2 zuerst DrFilt und Sn FX2, dann T1–8 Wv und je Spur Vol, FX1, FX2, Cut und Res. FX1/2 sind Sends. Die Wirkung von Filter und Sends hängt vom Instrument und Routing ab. K3 regelt die Tiefe von −100 bis +100. Vol ist relativ zum Ausgangspegel. K4 ist eine zusätzliche Tastenbedingung, 0 bedeutet immer.

WEAVE wertet die Summe aller Beiträge pro Spur aus. Bei +100 Tiefe entspricht sie bei einer einzelnen Route dem Reglerwert. Negative Beiträge können positive abschwächen. Always, Latch und programmierte WEAVE-Schritte bleiben unabhängig aktiv. Die Matrix reagiert auf live gedrückte Throw-Tasten. REC reproduziert die zusätzlichen Matrixbewegungen noch nicht.
