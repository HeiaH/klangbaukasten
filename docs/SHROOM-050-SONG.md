# Vom ersten Loop zum ganzen Stück

[Gesamtreview für 0.5.0](SHROOM-050-REVIEW.md) · [Bedienplan](SHROOM-050-MASTERPLAN.md) · [Handbuch 0.4.26](SHROOM-HANDBUCH.md)

**Fünf Teile zu je vier Takten im 4/4-Takt.** [Hör den Song und spring zu einem Takt](https://heiah.github.io/HeiaH-Shroom/20-takte/). Probier zuerst **↻ 8 und 9**. Im letzten Takt des Aufbaus hörst du Cmaj7. Auf die Eins von Takt 9 kommen Dm7, Bass und Kick. Auf das erste „und“ antwortet das Motiv.

Zähle **1 und 2 und 3 und 4 und**. Die Kick markiert die Zahlen. Die Hi-Hat spielt auf jedem „und“. In Takt 9 spielt T3 die ersten drei „und“ mit. Auf dem letzten hörst du die Hi-Hat allein im Vordergrund. Wechsle im Player zwischen 92, 120 und 148 BPM. Deine Position im Takt bleibt erhalten.

## Spielbar mit 0.4.26 und 0.4.27

Nimm ein leeres Übungsprojekt mit dem Standardkit, C-Dur, 4/4 und 16 Steps pro Takt. Arbeite zunächst im Stopp. **HOME** öffnet Arrange, dort stellt **K1** das Tempo auf 120. **W** zählt die weißen und **B** die schwarzen Tasten jeweils von links. **ALGORITHM** wählt die Spur.

> **REC aus lassen.** In 0.4.26 konnte eine über den Scene-Wechsel gehaltene Aufnahmenote beim Loslassen das falsche Pattern verändern. 0.4.27 korrigiert das im Simulator. Für dieses Stück genügen Steps und Scene-Links.

### 1 · Erst den vollen Groove bauen

1. **T1 → SEQ → Steps.** B1 für die Kick wählen, W1, W5, W9 und W13 antippen. B2 für die Snare wählen, W5 und W13 setzen. B3 für die geschlossene Hi-Hat wählen, W3, W7, W11 und W15 setzen. PLAY zum Anhören und noch einmal zum Stoppen.
2. **T3 → Steps.** Im blauen PLAY einen einzelnen Ton spielen, etwa D4 auf W6 in der Standardlage. Loslassen. SEQ allein halten, bis der Balken voll ist und WRITE erscheint. SEQ loslassen und W3, W7 und W11 antippen. Auf der vierten Hi-Hat bleibt Platz. Die drei kurzen Töne sind das Motiv. T3 folgt im neuen Projekt dem Conductor, daher kann der gehörte Ton mit jedem Akkord wechseln.
3. **T2 und T4** brauchen hier leere, eingeschaltete Patterns. T2 liefert den Bass, ein polyphoner Synth auf T4 die Akkorde. Steht dort „–“, in Arrange die Spur wählen und K4 auf ein leeres Pattern stellen.

### 2 · Der vierte Takt macht den Unterschied

HOME halten, **SEL** tippen, beide loslassen. Von Live Pitch aus **SELECT** einen Klick nach links zu Harmony. Prüfe, dass Out auf T4 steht. Nur falls nötig mit B4 wählen. Ein zweiter Tipp schaltet den Ausgang wieder aus.

| Platz | K1 Style | K2 Move | K3 Color | K4 Time | PRESETS | Aktion |
|---|---|---|---|---|---|---|
| 1 | Jazz | ii V I | Orig | Bar | C | W9 anhängen |
| 2 | Bridge | I | Orig | Bar | C | W9 anhängen |

Drücke **W14**. Zähle pro Akkord vier Schläge. Die ersten drei Takte sind **Dm7 → G7 → Cmaj7**. Im vierten Takt wird **Cmaj7** erneut angeschlagen. Erst danach kommt wieder Dm7. PLAY/STOP beendet die Probe.

**Warum zwei Plätze?** Time gilt pro Akkord. Die einzelne ii–V–I beginnt schon im vierten Takt wieder bei Dm7. Der zusätzliche Platz lässt die Auflösung länger stehen. Später brauchen wir deshalb **Chain** als Link. **Slot1** würde nur die drei Akkorde wiederholen.

Drehe SELECT einen Klick weiter nach links zu **Band**. Stelle K1 Bass auf **T2** und K2 Voice auf **Auto**. Wähle mit K3 nacheinander die Scene-Nummern **1 bis 5** und stelle K4 bei jeder auf **Chain**. Das geht bereits vor dem Anlegen der Scenes. K3 wählt nur das Ziel zum Bearbeiten.

### 3 · Fünf Teile aus demselben Material

Zurück zu **Arrange**. Der volle Groove liegt auf S1. Tippe im Stopp nacheinander **W2, W3, W4 und W5** an. Warte vor jedem nächsten Tipp auf die neue Scene-Nummer. Jede leere Scene übernimmt die aktuellen Pattern-Verweise. Lass zunächst alle Spuren eingeschaltet.

**Nur S5 bekommt mehr Schlagzeug.** Auf S5 T1 wählen, SEQ → Steps → SEL → **COPY TO EMPTY**. Im frischen Übungsprojekt sollte T1 jetzt P2 zeigen. Wähle B5 für Clap und setze W5 und W13. Wähle B3 und ergänze W1, W5, W9 und W13. In S3 muss weiterhin T1/P1 ohne Clap liegen. Zur Kontrolle beide Scenes einzeln abspielen.

In bestehenden Projekten zuerst den Zielplatz prüfen. Ein Pattern ohne Noten kann Automation enthalten oder als Pause einer anderen Scene dienen. Der Befehl [sucht nach leeren Steps](../app/pages.c) und [ersetzt die Automationsspuren des Ziels](../app/ui.c). Bei fehlendem Platz können Locks fehlen.

Nun in **Arrange** jede Scene einmal anwählen und die genannten schwarzen Tasten **einmal kurz** tippen. Das nimmt die Spur nur aus dieser Scene. GLO-Mutes wirken über alle Scenes hinweg.

| Takte | Teil | Scene | In Arrange stummschalten | Was du hören solltest |
|---|---|---|---|---|
| 1–4 | Intro | W1 | B1, B2, B3 | T4 spielt die vier Akkordanschläge allein. |
| 5–8 | Build | W2 | B3 | Beat und Bass kommen dazu. Die Bassgrundtöne sind D2, G2, C2, C2. |
| 9–12 | Drop | W3 | keine | Das Motiv antwortet auf die Kick. |
| 13–16 | Interlude | W4 | B1, B2 | Das Motiv läuft über den Akkorden ohne rhythmisches Fundament. |
| 17–20 | Climax | W5 | keine | Bass und Kick kehren mit Clap und dichteren Hi-Hats zurück. |

### 4 · Von Hand performen oder den Ablauf speichern

**Live.** In Arrange unter SEL den Scene-Wechsel auf **next bar** stellen. W1 wählen und PLAY drücken. Zähle die Takte vom Start an weiter. Die ersten vier Wechsel passieren jeweils auf der nächsten Eins.

| Wann | Was du machst | Was du danach hörst |
|---|---|---|
| Takt 4 | In Arrange W2 antippen. | Auf der Eins von Takt 5 kommen Beat und Bass. |
| Takte 5–7 | Mit HOME + FX zu Throws. Mit PRESETS S3 wählen. K1 Build über die Hälfte drehen, K2 Space etwas anheben. | Der Aufbau verdichtet sich. |
| Takt 8 | Auf Throws W16 DROP einmal drücken. Dort bleiben, bis S3 läuft. | Takt 9 beginnt mit dem Drop. Die erste Antwort von T3 liegt auf der „1 und“. |
| Takt 12 | Mit HOME zurück zu Arrange, W4 antippen. | Ab Takt 13 pausieren Beat und Bass. |
| Takt 16 | In Arrange W5 antippen. | Ab Takt 17 kommen Bass und Beat mit Clap und dichteren Hi-Hats zurück. |
| Ende von Takt 20 | Nach der letzten Hi-Hat stoppen. | Das Stück ist zu Ende. |

Wenn du den vorgemerkten DROP abbrechen willst, auf Throws **vor STOP B11 CANCEL** tippen. W15 BACK fährt zusätzlich die Makros zurück. In 0.4.26 kann ein vorgemerkter DROP ohne vorheriges CANCEL oder BACK beim Neustart noch die Ziel-Scene auslösen. Ab 0.4.27 verwirft auch STOP den vorgemerkten Wechsel.

**Song.** Im Stopp von Arrange mit SELECT auf **Song** wechseln. Bei leerem Song W1 bis W5 der Reihe nach tippen. Jede Taste fügt hier einen Slot ein. Mit K1 die Slots durchgehen und mit K3 jeweils vier Takte einstellen. K4 auf Stop, K1 zurück zu Slot 1, **SAVE** kurz drücken und PLAY starten. Die fünf Besetzungen sind gespeichert. Die von Hand gefahrenen Makros aus dem Live-Durchgang sind im Song nicht aufgezeichnet. Im Songbetrieb bestimmt der Song den Wechsel, W16 DROP ist gesperrt.

**Nur den Übergang üben.** Auf Song im Stopp mit K1 Slot 3 wählen, SEQ halten und PLAY tippen. Am Gerät hörst du bei vier Takten Vorlauf **Takte 5–10** in Schleife. Im Browser kannst du mit **↻ 8 und 9** die beiden Takte direkt an der Grenze isolieren. [Song und Übergangsprobe](../app/ui.c) · [Kettenwiedergabe](../app/seq/harmony.c)

## So ist das Hörbeispiel entstanden

Die [Host-Probe](../tests/host/shroom_song.xy) baut das Stück im Standard-Simulator von 0.4.26 auf, speichert es im simulierten Projektplatz und lädt es neu. Der Test setzt Patterns, Scenes und Song mit Host-Befehlen. Er prüft für jeden Takt die Scene, den Grundton und die Bassnote oder Basspause sowie am Ende den automatischen Stopp. Bei 92, 120 und 148 BPM waren jeweils 117 Prüfungen grün. Die Renderings und MIDI-Ereignisse von 0.4.27 Standard stimmen in allen drei Tempi bytegenau mit 0.4.26 überein. Der Test deckt die manuelle Performance und die Hardware noch nicht ab.

Mit gebautem Standard-Host vom Repository aus in einen frischen Ausgabeordner rendern. Für eine andere Geschwindigkeit in einer Kopie der Probe die Zeile `bpm 120` anpassen. Jede Fassung wurde separat gerendert. Das Hörbeispiel enthält den gespeicherten Song ohne Live-Makros.

```sh
out=$(mktemp -d)
app/build/host/loom_host tests/host/shroom_song.xy "$out"
ffmpeg -i "$out/twenty.wav" -af volume=17dB -b:a 128k "$out/120.mp3"
```

## Vorschläge für 0.5.0 · Noch keine Gerätefunktionen

| Moment | Hilfe auf dem Display | Probe ohne Erklärung |
|---|---|---|
| Der Groove soll eine Variante bekommen | Kettensymbol an geteilten Patterns. Zwei auseinanderlaufende Pfeile führen zu einer eigenen Kopie auf einem wirklich unbenutzten Platz. | Clap nur in S5 hinzufügen. S3 und alle früheren Automationen bleiben gleich. |
| Die Kadenz läuft einen Takt zu früh los | Drei Akkordfelder neben vier Taktstrichen. Nach dem Anhängen füllt sich der vierte Platz. | Den Wiederbeginn zeigen können, ohne die Akkordnamen zu lesen. |
| Ein Akkord soll sich erst beim Drop ändern | Stift für den Entwurf, Dreieck für die laufende Folge und Uhr für den vorgemerkten Start. | Den Platz im Lauf öffnen und ändern, ohne die Begleitung zu unterbrechen. |
| Der Übergang sitzt noch nicht | Schleifenpfeil über der Grenze zweier Song-Slots als sichtbarer Hinweis auf SEQ + PLAY. | Dieselben sechs Takte zweimal üben, ohne den ganzen Song neu zu starten. |

Der entscheidende Hörtest folgt nach dem erneuten Laden des Übungsprojekts. Stimmen Akkordfolge, Pausen und die zusätzliche Clap auf S5 noch? Für diese Probe benutzen wir gespeicherte Töne und die Harmony-Kette. Ein mit CHORD LEARN gelernter Griff ist kein gespeicherter Mehrton-Step. In 0.4.26 blieb er in der Host-Probe sogar nach dem Laden eines anderen Projekts aktiv. 0.4.27 löscht die Griffe beim Laden. Vor dem Vergleich den Griff abschalten oder nach gesichertem Speichern neu starten.
