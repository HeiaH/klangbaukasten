# KlangBaukasten OS — Textfreies UX- & Firmware-Design für den M-VAVE FM-1

> [!IMPORTANT]
> **Leitstern („Der 5-Jahre-Test“):** Ein Kind, das **nicht lesen kann**, schaltet den M-VAVE FM-1 ein und erschließt sich rein über **Symbole, Farben (240×240 TFT), Tastengeometrie und Licht-Rhythmen (LEDs)** den gesamten Weg — vom ersten Herzschlag-Beat über Bass, Grooves, Akkorde, Arpeggios, Tonarten und Genre-Welten bis hin zu kompletten Song-Formteilen, automatisierten Makro-Übergängen und expressiver Live-Performance.

---

## 1. Reale Hardware-Wahrheit des M-VAVE FM-1 (Engineering-Fundament)

Ein gutes Hardware-UX-Design ignoriert niemals die physische Realität des Geräts. Jede Interaktion dieses Konzepts nutzt ausschließlich real vorhandene Komponenten des **M-VAVE FM-1 (SK15)**:

| Hardware-Zone | Physische Bedienelemente | Technische Realität (AC7911B / BSP) | Design-Konsequenz für Zero-Text-UX |
| :--- | :--- | :--- | :--- |
| **Display (Mitte)** | 1,54" TFT LCD, **240 × 240 px** | ST7789 über SPI1-DMA, 16-Bit RGB565 (~77 ms Vollbild, sehr schnelle Dirty-Rect-Teilupdates) | **Einziger Vollfarb-Träger!** Zeigt große geometrische Symbole, 4 farbcodierte Regler-Säulen unten und eine 1:1-Spiegelung der Klaviaturzonen. |
| **Linkes Feld** | `MASTER` (300°-Poti), `SELECT`, `PRESETS`, `ALGORITHM` (3× 360°-Encoder), `OCT-`, `OCT+` (2 LED-Tasten) | `MASTER` = absolutes 10-Bit-ADC-Poti; Encoder liefern Detent-Deltas; `OCT±` haben eigene Einzel-LEDs | **`MASTER` bleibt heilig (immer Lautstärke!)**. Linke Hand steuert Makro-Welt (Genre, Navigation, Energie/Variation, Lage). |
| **Rechtes Feld (Regler)** | `KNOB 1`, `KNOB 2`, `KNOB 3`, `KNOB 4` | 4× 360°-Endlos-Encoder in einer horizontalen Reihe | **Perfekte räumliche Korrespondenz (Don Norman):** Die 4 unteren Display-Spalten (je 60 px breit) gehören *immer* 1:1 zu Knob 1–4. |
| **Rechtes Feld (Tasten)** | 12 LED-Tasten in 2×6-Raster: Oben `FX SEL ENV LFO EDIT GLO`, Unten `HOME SAVE ARP SEQ PLAY/STOP REC` | 11×4 LED-Matrix über zwei 74HC595 @ 10 kHz (~909 Hz Voll-Refresh). `PLAY/STOP` = **Bi-Color (Grün + Amber/Rot)**, `REC` = **Rot**, übrige Tasten = **Einfarbig** | **Kein RGB auf Tasten nötig!** Durch 909-Hz-Software-PWM erzeugen wir **5 eindeutige Licht-Zustände** (Aus, Sanft-Glühen, Voll, Atmen, Blinken). |
| **Klaviatur (Unten)** | **27 Silikon-Tasten** (F3–G5): **16 weiße** + **11 schwarze** Tasten | Jede Taste hat eigene LED (unabhängig vom Tastendruck steuerbar!) + **Velocity (1–127)** & **Poly-Aftertouch** auf den unteren 20 Tasten | **16 weiße Tasten = exakt 16 Steps / 16 Song-Slots!** 11 schwarze Tasten = Drum-Stimmen / Bausteine / Live-Einwürfe. Druckstärke formt live den Klang! |
| **Compute & Audio** | Dual-Core 32-Bit pi32v2 @ 240 MHz, FPU, 2–8 MB SDRAM, 1 MB Flash, 24-Bit I²S-DAC, Lautsprecher + Kopfhörer | 20+ Stimmen (Hybrid FM + VA + Drum-Synth) problemlos machbar; Flash-Speicher in atomaren 4-KiB-Sektoren | **4 Spuren gleichzeitig** (Drums, Bass, Akkorde/Arp, Lead) + Master-FX-Kette + Makro-Automations-Engine in Echtzeit auf Core 1, UI/LEDs auf Core 0. |

---

## 2. Die 4 Montessori-Usability-Gesetze („Kindersicheres Instrument“)

Um die typischen Fallen klassischer Grooveboxen (Menü-Labyrinthe, kryptische Kürzel, stumme Zustände, Angst vor Zerstörung) zu eliminieren, gelten vier unbrechbare Systemregeln:

1. **Immer-Klang & Null-Sackgassen (`Always-Sound`):** Auf jeder Ebene erzeugen Klaviaturtasten sofortiges hörbares + sichtbares Feedback. Ein einziger Druck auf `HOME` (Haus-Symbol) bringt das Kind jederzeit ohne Datenverlust zurück auf die sichere Live-Bühne.
2. **Kein falscher Ton möglich (`Harmonic Safety Net`):** Die gewählte Tonart sperrt/magnetisiert alle tonalen Tasten. Nur harmonisch passende Tasten glühen sanft. Unbeleuchtete Tasten schnappen entweder weich auf den nächsten Tonart-Ton ein (Kinder-Modus) oder bleiben stumm — Frustration durch Dissonanz ist ausgeschlossen.
3. **Keine Pflicht-Shift-Kombos (`One-Hand-First`):** Jede Kernfunktion ist über **1 Tastendruck** oder **1 direktes Drehen** erreichbar. Erweiterte Aktionen nutzen nur intuitive physische Kausalität (*„Taste halten + Regler drehen = diesen Baustein verformen“*).
4. **Hörbare Vorschau vor Veränderung (`Audition & Safe Undo`):** Beim Drehen an Genre-, Groove- oder Progressions-Vorlagen hört man sofort das Ergebnis im laufenden Takt. `SAVE` erstellt einen lautlosen Schnappschuss; doppeltes Tippen auf `SAVE` (oder Zurückdrehen) holt den letzten Zustand zurück — **keine Ja/Nein-Textdialoge!**

---

## 3. Visuelle Designsprache: Formen, Farben & 5-Stufen-LED-Grammatik

### 3.1 Die 5 universellen LED-Vokabeln (für alle 27 Tasten & 14 Knöpfe)

Da die Hardware-LEDs (außer `PLAY/STOP` Grün/Amber und `REC` Rot) monochrom sind, kodiert die Firmware Bedeutung über **Helligkeit und Bewegung (909 Hz Software-PWM)**:

| LED-Zustand | Technisches Signal | Universelle Bedeutung für das Kind |
| :--- | :--- | :--- |
| **AUS** | `0 % Duty` | Leer / Inaktiv / Hier passiert gerade nichts. |
| **SANFTES GLÜHEN** | `15 % PWM` | **„Sicherer Weg / Verfügbar“** — z. B. erlaubte Töne der Tonart, wählbare Bausteine. |
| **VOLLES LEUCHTEN** | `100 % PWM` | **„Aktiv / Eingeschaltet / Magnet-Anker“** — belegter Step, aktive Spur, Grundton (I) / Quinte (V). |
| **WEICHES ATMEN** | Sinus `10 % ↔ 100 %` im Beat-Takt | **„Schau her! / Wartet auf dich / Kommt als Nächstes“** — z. B. vorgemerkter Formteil (Queued) oder Lern-Hinweis im Guide-Modus. |
| **SCHNELLES BLINKEN / LAUFLICHT** | Impuls im 16tel- oder 8-Hz-Takt | **„JETZT passiert es!“** — Playhead-Lauflicht, ausgelöster Live-Einwurf, aktive Aufnahme (`REC` rot). |

> [!TIP]
> **Transport-Ampel (`PLAY/STOP` Bi-Color + `REC` Rot):**
> - **Amber/Rot ruhig:** Musik schläft (Pause).
> - **Grün pulsierend im Vierteltakt:** Musik läuft (Herzschlag!).
> - **Grün + Rot blinkend (4er-Lauflicht auf Tasten 1–4):** Einzähler! Gleich nimmt es auf.
> - **Grün + Rot leuchtend:** Aufnahme / Live-Overdub läuft!

### 3.2 Die 4 Farb- & Form-Charaktere (Farbsehschwäche-sicher!)

Jede der 4 Musik-Spuren besitzt **immer** eine feste Kombination aus **Farbe (auf dem 240×240 TFT)** und **geometrischer Urform**:

| Spur | Farbe (RGB565) | Urform / Symbol | Musikalische Rolle |
| :--- | :--- | :--- | :--- |
| **Spur 1: Rhythmus** | **Korallrot** `#FF4D5A` | ● **Kreis / Trommel-Ringe** | Drumkit (Kick, Snare, Hi-Hat, Percussion) |
| **Spur 2: Bass** | **Tief-Cyan / Blau** `#2CC8FF` | ■ **Massiver Block / Anker** | Monophoner Bass & Bass-Grooves |
| **Spur 3: Harmonie** | **Sonnengelb / Gold** `#FFC933` | ▲ **Dreieck / Kristall-Stapel** | 1-Finger-Akkorde, Progressionen & Arpeggiator |
| **Spur 4: Melodie** | **Violett / Magenta** `#D05BFF` | ★ **Stern / Singende Welle** | Live-Melodie, Lead-Synth & tonale Variationen |

### 3.3 Das 240×240 TFT-Raster (Immer gleicher Aufbau = sofortige Orientierung)

```
┌────────────────────────────────────────┐  y = 0
│ [Spur-Form]  [Genre-Planet]  [Tonart]  │  Status-Band (36 px): Farbe = aktive Spur
├────────────────────────────────────────┤  y = 36
│                                        │
│         GROSSE SYMBOL-BÜHNE            │  Haupt-Bühne (140 px):
│   (animierte Geometrie, tanzende       │  KEIN TEXT! Nur Icons, Wellen,
│    Balken, Song-Landschaft,            │  Bausteine & Live-Animationen
│    Arp-Treppen, Makro-Wellen)          │
│                                        │
├──────────┬──────────┬──────────┬───────┤  y = 176
│ [Icon 1] │ [Icon 2] │ [Icon 3] │[Icon4]│  4 Knob-Säulen (64 px, je 60 px breit)
│ ████░░░  │ ██████░  │ ██░░░░░  │ █████ │  Exakt ausgerichtet auf KNOB 1–4!
└──────────┴──────────┴──────────┴───────┘  y = 240
```

---

## 4. Vollständiges Hardware-Mapping (Tasten & Drehregler)

Das Mapping schlägt eine Brücke zwischen **Positions-/Symbol-Logik für Kinder** und **den physischen Aufdrucken für Erwachsene**:

### 4.1 Die 8 Drehregler

| Regler | Typ | Globale / Kontext-Funktion | Kindgerechte Metapher |
| :--- | :--- | :--- | :--- |
| **`MASTER`** | 300°-Poti | Immer globale Lautstärke (mit Ohr-Symbol-Ring auf TFT beim Drehen) | *„Leiser / Lauter“* |
| **`PRESETS`** | Encoder | Im Welt-Modus (`GLO`): **Genre-Planet wechseln**. In einer Spur: **Klang/Kit wechseln** (mit Live-Vorhören!). | *„Anderes Kostüm / Andere Welt“* |
| **`ALGORITHM`** | Encoder | **Muster- & Groove-Variator**: Dreht stufenlos/stufig durch **Groove-Vorlagen**, Arp-Muster oder Akkord-Farben. | *„Andere Idee / Mehr los!“* |
| **`SELECT`** | Encoder | **Baukasten-Wähler**: Wählt Baustein, Drum-Instrument, Formteil oder Seite (mit großem Rahmen-Fokus auf TFT). | *„Zeigefinger / Auswählen“* |
| **`KNOB 1–4`** | 4× Encoder | Steuern **immer** die 4 farbcodierten Symbol-Säulen am unteren Rand des TFT (1:1 von links nach rechts). | *„Die 4 Zauber-Regler“* |

### 4.2 Die 14 Funktionstasten

| Physische Taste | TFT-Icon | Primär-Funktion (1 Klick) | Halten (Optional für Fortgeschrittene) |
| :--- | :--- | :--- | :--- |
| **`HOME`** | 🏠 Haus | **Live-Bühne** (sicherer Hafen: Formteile triggern, spielen, Einwürfe) | 1,5 s halten = Sofort Stille (All Notes Off) |
| **`SEQ`** | ●●●● Perlenkette | **Rhythmus- & Groove-Baukasten** (16 weiße Tasten = 16 Steps) | Halten + `ALGORITHM` = Sofort neuer Groove-Vorschlag |
| **`ARP`** | ✦↗ Funken-Treppe | **Akkord- & Arpeggio-Baukasten** (1-Finger-Akkorde + Arp-Muster) | Halten + Taste = Akkord einrasten (Latch) |
| **`EDIT`** | ⛰ Song-Landschaft | **Formteil- & Song-Baukasten** (Verse/Build/Drop/Chorus/Interlude/Break + Progressionen) | Halten + weiße Taste = Slot löschen |
| **`FX`** | ⚡ Blitz / Welle | **Übergänge, Makros & Mixer-Performance** (Filter, Riser, Break, Stutter) | Halten + Taste = Makro einfrieren (Latch) |
| **`SEL`** | ●■▲★ 4 Formen | **Spur wechseln** (zyklisch: Rot→Blau→Gelb→Violett) | Halten + Tasten 1–4 = Spuren stumm/solo schalten |
| **`GLO`** | 🌍 Planet & Sonne | **Genre-Welt & Tonart-Farbrad** (ändert Kits, Sounds, Grooves & Skala) | Halten = Tempo tappen (Tap-Tempo mit Herz-Puls!) |
| **`ENV`** | ☁↔⚡ Form | **Klang-Charakter** (4 Makros: Weich/Kurz, Hell/Dunkel, Dick/Dünn, Raum) | — |
| **`LFO`** | 〰 Welle | **Bewegung & Variation** (Swing, Wobble, Dynamik, tonale Variation) | — |
| **`SAVE`** | ⭐ Stern | **Sofort-Speichern** (pulsierender Stern, kein Dialog!) | 2× schnell tippen = **Undo** (letzter Schritt zurück!) |
| **`OCT-` / `OCT+`** | ⬇ / ⬆ Pfeil | **Tiefer / Höher** (Oktave; im Song-Modus: vorheriger/nächster Formteil) | Beide zusammen = Mitte (Standardlage) |
| **`PLAY/STOP`** | ▶ / ■ | **Start / Stopp** (Bi-Color: Grün pulsiert im Takt, Amber = Stopp) | — |
| **`REC`** | ● Roter Punkt | **Aufnehmen / Live-Overdub** (4-Beat-Einzähler) | 1,5 s halten = Aktuelle Spur leeren (mit Rückwärts-Animation) |

---

## 5. Die 9-Stufen-Lernreise (Wie ein Kind das gesamte Gerät selbst entdeckt)

Jede der 9 musikalischen Fähigkeiten baut logisch auf der vorherigen auf — **ohne dass man eine Reihenfolge erzwingt**:

```mermaid
flowchart LR
    S1["1. Rhythmus (SEQ + Rot)"] --> S2["2. Bass & Grooves (SEL Blau + ALGORITHM)"]
    S2 --> S3["3. 1-Finger-Akkorde (SEL Gelb / ARP)"]
    S3 --> S4["4. Arp-Muster & Baukasten (ARP + KNOB 1-4)"]
    S4 --> S5["5. Tonart-Farbrad (GLO + Sonne/Mond)"]
    S5 --> S6["6. Genre-Planeten (GLO + PRESETS)"]
    S6 --> S7["7. Akkordprogression & Formteile (EDIT)"]
    S7 --> S8["8. Makro-Übergänge (EDIT / FX)"]
    S8 --> S9["9. Live-Perform, Fills & Variationen (HOME)"]
```

### Stufe 1: Rhythmus aufbauen (`SEQ` + Spur ● Rot)
- **Klaviatur-Rolle:**
  - **16 weiße Tasten = 16 Steps** eines Taktes. Das Lauflicht wandert im Tempo von links nach rechts. Tippen schaltet einen Step sofort an (voll hell) oder aus (dunkel).
  - **Untere 4 schwarze Tasten (links) = 4 Drum-Stimmen** mit klaren TFT-Symbolen:
    1. Großer dicker Kreis = **Kick** (Bauch-Schlag)
    2. Kreuz / Blitz = **Snare** (Klatsch)
    3. Kleine Funken/Punkte = **Hi-Hat** (Tick-Tick)
    4. Dreieck / Glocke = **Percussion / Clap**
- **Zauber-Regler (`KNOB 1–4`):**
  - `K1` **Dichte** (wenige Punkte ↔ viele Punkte — füllt/lichtet Euklidische Rhythmen automatisch!)
  - `K2` **Groove/Swing** (gerade Roboter-Schritte ↔ hüpfende Welle)
  - `K3` **Klangfarbe / Punch** (weich ↔ knallig)
  - `K4` **Lautstärke dieser Spur** (Balken-Höhe)

### Stufe 2: Bass einspielen & Grooves benutzen (`SEL` → Spur ■ Blau)
- **Zwei nahtlose Wege:**
  - **Weg A (Groove-Baukasten):** Drehe `ALGORITHM` — 8 zum aktuellen Genre passende **Bass-Groove-Bausteine** (z. B. Hüpf-Bass, Offbeat-Pump, Funk-Slide, Roll-Bass) werden sofort sichtbar als blaue Wellen-Blöcke und klingen live mit dem Beat!
  - **Weg B (Selbst einspielen):** Drücke `REC` (4-Step-Einzähler) und spiele die sanft glühenden Tasten der Tonart — die Töne rasten sauber ins Raster ein (sanfte Quantisierung) und folgen automatisch den Akkorden!
- **Velocity & Druck:** Festeres Drücken auf die Silikon-Tasten öffnet den Bass-Filter (mehr Knurren — physisch spürbar!).

### Stufe 3 & 4: Akkorde spielen, Arpeggiator-Muster & Baukasten-Sequencer (`ARP` / Spur ▲ Gelb)
- **1-Finger-Akkord-Zone (Linke 7 weiße Tasten):** Jede Taste spielt einen kompletten, warmen Dreiklang/Vierklang der aktuellen Tonart.
  - Die 3 **„Magnet-Tasten“ (I, IV, V — Zuhause, Ausflug, Spannung)** leuchten etwas kräftiger als die übrigen 4 sanft glühenden Stufen. So findet ein 5-Jähriges intuitiv harmonische Kadenz-Wege!
- **Arpeggiator-Baukasten (`ARP` an):** Sobald `ARP` leuchtet, zerlegt die Engine jeden gedrückten/gehaltenen Akkord in ein **visuelles Geometrie-Muster** (wählbar über `ALGORITHM` oder `KNOB 1`):
  - `↗` **Treppe hoch** · `↘` **Treppe runter** · `⛰` **Berg (hoch-runter)** · `⚡` **Zickzack-Hüpfen** · `🎲` **Funkel-Zufall** · `💓` **Akkord-Puls (Stabs)**
- **Zauber-Regler (`KNOB 1–4` in `ARP`):**
  - `K1` **Muster-Form** (Symbol wechselt live)
  - `K2` **Tempo-Teiler** (Schildkröte 1/4 ↔ Hase 1/8 ↔ Rakete 1/16)
  - `K3` **Höhen-Sprung** (1, 2 oder 3 Oktaven — Symbol: kleine/mittlere/hohe Treppe)
  - `K4` **Notenlänge / Gate** (kurze Tropfen ↔ lange Wolken)

### Stufe 5: Tonarten auswählen (`GLO` — Ohne Musiktheorie-Worte!)
Wie wählt ein Kind ohne Lesen eine Tonart? Über **Stimmung (Helligkeit)** + **Farbkreis (Klanghöhe)**!
- **4 Stimmungs-Symbole (`KNOB 1` oder obere schwarze Tasten in `GLO`):**
  - ☀️ **Sonne (Dur / Major)** — fröhlich, hell, offen (warmes Gold)
  - 🌙 **Mond (Moll / Minor)** — geheimnisvoll, cool, emotional (tiefes Blau-Violett)
  - 🧭 **Kompass (Dorisch / Funky)** — abenteuerlich, groovig (Türkis)
  - ✨ **Sternenstaub (Pentatonik)** — absolut zauberhaft, 5 Töne, unmöglich falsch zu spielen (Magenta-Gold)
- **Grundton-Wahl (`KNOB 2` oder 12 Tasten C–H):** Auf dem TFT dreht sich ein **12-teiliger Farb-Regenbogenring**. Sobald man eine Taste tippt oder dreht, erklingt ein warmer Bestätigungs-Akkord und **alle 27 Klaviatur-LEDs aktualisieren sich sofort**, sodass nur die neuen Tonart-Tasten glühen!

### Stufe 6: Genre wechseln (`GLO` + `PRESETS` — Die 6 Genre-Planeten)
Ein Dreh am `PRESETS`-Rad im `GLO`-Modus wechselt den **Genre-Planeten**. **Ein Wechsel tauscht atomar und synchron:**
1. Das komplette **Drumkit** (z. B. 808 vs. 909 vs. Akustik/Dusty vs. Chiptune-Noise),
2. Alle **3 Synth-Instrumente** (Bass, Akkord-Pad/Keys, Lead),
3. Die **Bibliothek der verfügbaren Grooves & Arp-Muster**,
4. Das **Standard-Tempo** (sanft anpassbar) und die **Master-FX-Charakteristik**!

| Planet-Symbol | Genre-Welt | Drumkit & Sounds | Verfügbare Grooves | Standard-BPM |
| :--- | :--- | :--- | :--- | :---: |
| 🤖 **Roboter** | **Electro / House** | 909 Punch, Rubber-FM-Bass, Pluck-Chords, Bright Lead | Four-on-the-floor, Offbeat-Bass, Pump-Hats | 124 |
| 🛹 **Skateboard** | **Lo-Fi / Hip-Hop** | Dusty Boom-Bap, Sub-Bass, Warm Rhodes-FM, Tape-Bell | Laid-back Swing, Boom-Bap, Broken Groove | 88 |
| 🚀 **Rakete** | **Techno / Trance** | Hard Kick, Rolling Acid-Bass, Hypersaw-Chords, Trance-Arp | Rolling 16ths, Driving Offbeat, Acid-Steps | 136 |
| 🌴 **Palme** | **Funk / Pop** | Tight Snare/Clap, Slap-FM-Bass, Brass/Clav, Synth-Whistle | Syncopated Funk, Disco-Octave, Bounce | 112 |
| 👾 **Pixel-Alien** | **Chiptune / Arcade** | Noise-Snare/Bit-Kick, Pulse-Bass, Fast-Arp-Chords, Square-Lead | 8-Bit Hero, Boss-Rush, Fast-Jump | 140 |
| 🌌 **Wolke/Galaxie** | **Ambient / Dream** | Soft Rim/Shaker, Deep Drone-Bass, Glass-Pad, Crystal-Bell | Sparse Pulse, Floating Polyrhythm, Breath | 76 |

### Stufe 7: Akkordprogressionen & Formteile aneinanderreihen (`EDIT`)
Hier wird aus einem Loop ein **echter Song** — wie mit bunten Lego-Steinen!

1. **Akkordprogressions-Vorlagen (`ALGORITHM`-Rad in `EDIT`):**
   Auf dem TFT erscheinen **4 farbige Kristall-Blöcke** (z. B. 4 Takte). Jeder Dreh an `ALGORITHM` wählt eine musikalisch bewährte Baustein-Progression (visuell als Höhen-Treppe + Farbmuster):
   - **„Held / Episch“** (I – V – vi – IV): Hoch–Mitte–Warm–Offen
   - **„Nachtfahrt / Cool“** (vi – IV – I – V): Tief–Offen–Hell–Spannung
   - **„Tanzfläche“** (i – VI – III – VII): Treibend–Groß–Strahlend–Schub
   - **„Träumer“** (IV – V – iii – vi): Schwebend–Steigend–Sanft–Warm
   - **„Spannung / Boss“** (i – i – VI – V): Tief–Tief–Hoch–Bremse
   - *(Eigener Baustein: 4 beliebige Akkord-Tasten antippen überschreibt die 4 Blöcke sofort!)*

2. **Die 6 Formteil-Bausteine (Linke 6 schwarze Tasten in `EDIT`):**
   Jeder Formteil ist ein intelligentes **Arrangement-Rezept** (Spur-Aktivierung + Energie-Profil + automatisches Übergangs-Verhalten):

| Schwarze Taste | TFT-Silhouette | Formteil | Aktive Spuren (Standard) | Energie | Automatische Klang-Charakteristik |
| :---: | :--- | :--- | :--- | :---: | :--- |
| **1** | `≈` Ruhige Welle (Türkis) | **VERSE** (Strophe) | Drums (leicht) + Bass + dezente Akkorde | 2 / 5 | Klar, luftig, Raum für Melodie |
| **2** | `▁▂▄▆█` Rampe (Orange) | **BUILD** (Aufbau) | Snare-Beschleunigung + steigender Filter + Arp | 3 → 5 | **Auto-Riser-Makro** über 4 Takte! |
| **3** | `█████` Vulkan/Blitz (Rot) | **DROP** (Höhepunkt) | Alle 4 Spuren voll, maximale Bass-Dichte | 5 / 5 | Voller Punch, Sidechain-Pump, Brillanz |
| **4** | `✦` Sonne/Krone (Gold) | **CHORUS** (Refrain) | Volle Akkorde + Gesangs-Lead + voller Groove | 4 / 5 | Breit (Chorus/Delay), euphorisch |
| **5** | `☁` Wolke/Brücke (Violett) | **INTERLUDE** | Nur Akkorde + funkelndes Arp (ohne Kick) | 2 / 5 | Verträumter Hall-Raum, schwebend |
| **6** | `▎ ▕` Lücke (Weiß-Cyan) | **BREAK** | Kurz-Stille / Solo-Fill / Filter-Tauchgang | 1 / 5 | Hohe Spannung vor dem nächsten Drop! |

3. **Aneinanderreihen auf der 16-Slot-Song-Kette (16 weiße Tasten):**
   - Tippe eine **schwarze Formteil-Taste** (z. B. `BUILD` ▁▂▄▆█) → dann tippe eine **weiße Slot-Taste** (z. B. Slot 3) → **Zack, gestempelt!**
   - Auf dem TFT siehst du sofort deine farbige **Song-Berglandschaft** (z. B. `Verse → Build → Drop → Chorus → Break → Build → Drop`).
   - Jeder Slot erbt eine Progression, die du mit `ALGORITHM` pro Slot variieren kannst!

### Stufe 8: Übergänge mit vorgemappten Makro-Automationen (`EDIT` / `FX`)
Zwischen zwei Formteilen (oder live per Tastendruck!) laufen **vorgefertigte Makro-Übergänge**, die gleichzeitig **Mixer, Effekte und Klangerzeuger-Parameter** automatisieren — das Kind wählt nur ein **Bewegungs-Symbol** (rechte 4 schwarze Tasten in `EDIT`, oder `KNOB 1–4` im `FX`-Modus):

| Übergangs-Symbol | Name (intern) | Automatisch gemappte Parameter (Mixer + FX + Synth) |
| :--- | :--- | :--- |
| **↗ Raketen-Rampe** | **Filter-Build & Riser** | Master-HPF `40 Hz → 2,2 kHz` · Synth-FM-Index `+60 %` · Snare-Roll `1/4 → 1/8 → 1/16` · Noise-Riser-Pegel `0 → 80 %` → harter Reset auf „1“! |
| **🌊 Wellen-Tauchgang** | **Reverb-Wash / Dream** | Reverb-Mix `15 % → 85 %` · Delay-Feedback `30 % → 75 %` · LPF-Cutoff `16 kHz → 900 Hz` · Drums-Pegel sanft `-12 dB` |
| **⏻ Brems-Strudel** | **Tape-Stop / Vinyl-Break** | Global Pitch-Envelope `-24 Halbtöne` über 2 Beats · LPF schließt · Stille auf letztem 16tel → voller Wiedereinstieg! |
| **🥁 Trommel-Wirbel** | **Drum-Fill & Duck** | Bass/Chords ducken `-9 dB` · Genre-passender 1-Takt-Drum-Fill + Crash-Akzent auf der neuen „1“ |

### Stufe 9: Live-Performance — Teile triggern, Kette spielen, Einwürfe & Variationen (`HOME`)
Zurück auf `HOME` wird der FM-1 zur **ultimativen Live-Performance-Bühne**:

- **Modus-Schalter Kette vs. Freies Triggern (`KNOB 1` oder `PLAY` + `EDIT`):**
  - **🔗 Ketten-Symbol (Auto-Song):** Spielt alle belegten Formteil-Slots automatisch nacheinander ab, inklusive aller Makro-Übergänge!
  - **🎯 Ziel-Symbol (Live-Trigger):** Der aktuelle Formteil loopt endlos; ein Druck auf **eine der unteren 8 weißen Tasten (Slots 1–8)** merkt diesen Teil vor (LED **atmet** im Takt!) und wechselt mit dem zugehörigen Makro-Übergang exakt auf die nächste Takt-„1“!
- **Obere 8 weiße Tasten (rechts) = Live-Melodie & Tonale Variation:**
  - Spielen immer in der aktuellen Tonart (Spur ★ Violett).
  - **Polyphonic Aftertouch** (Fester drücken!) morpht live Vibrato / FM-Brillanz!
- **Schwarze Tasten auf `HOME` = Sofort-Einwürfe (Momentary Punch-In FX — loslassen = sauber zurück im Groove!):**
  - **Linke 5 schwarze Tasten (Rhythmische Einwürfe):**
    1. `1/8`-Beat-Repeat (Stutter)
    2. `1/16`-Snare/HiHat-Wirbel (Roll)
    3. Drum-Fill (Genre-spezifisch)
    4. Half-Time-Drop (Plötzlich halbes Tempo-Gefühl!)
    5. Kick-Mute (Spannungs-Lücke)
  - **Rechte 6 schwarze Tasten (Tonale & Harmonische Variationen):**
    6. **+1 Oktave Lift** (Akkorde & Arp heben ab!)
    7. **Spannungs-Würze** (Fügt Sus4 / 7th / 9th hinzu)
    8. **Filter-Sweep-Up** (Live-Build solange gehalten!)
    9. **Echo-Wolke** (Delay-Freeze)
    10. **Arp-Turbo** (Verdoppelt Arp-Geschwindigkeit)
    11. **Harmonie-Überraschung** (Vorübergehender Parallele-/Dominant-Wechsel)

---

## 6. Software- & Firmware-Architektur für den M-VAVE FM-1 (AC7911B)

```mermaid
flowchart TD
    subgraph Core0["CPU0 (Control, UI & Matrix @ 240 MHz)"]
        SCAN["10 kHz Panel-Scanner (74HC595 + Touch ADC)"]
        PWM["909 Hz LED-PWM-Engine (5 Licht-Zustände)"]
        FSM["Mode & Song State Machine (Lock-Free Ringbuffer)"]
        UI["240×240 Zero-Text Vector/Sprite Renderer (SPI1-DMA Dirty-Rects)"]
        STORE["Atomare Flash-Snapshots (F1S2 CRC32 @ 0xD4000)"]
    end
    subgraph Core1["CPU1 (Real-Time Audio DSP @ 44.1 kHz, 256-Frame DMA)"]
        CLK["Master-Clock & Quantizer (24 PPQN + Swing)"]
        ENG["4-Spur Hybrid-Engine: Drum-Synth + VA/FM-Bass + 6-Op-FM-Chords + Lead"]
        MACRO["Makro-Automations-Engine (Interpolation pro Audio-Block)"]
        FX["Master-FX-Bus (SVF-Filter, Chorus, Tempo-Delay, Reverb, Tape-Stop)"]
        DAC["ALNK0 24-Bit Stereo I²S DMA + UAC1 USB Audio"]
    end

    SCAN --> FSM
    FSM --> PWM
    FSM --> UI
    FSM -->|"Lock-Free Event Queue"| CLK
    FSM --> STORE
    CLK --> ENG
    CLK --> MACRO
    MACRO --> ENG
    MACRO --> FX
    ENG --> FX
    FX --> DAC
```

### Kritische Engineering-Eckpunkte (Aus FM-1 Hardware-Reverse-Engineering)
- **Bootloader-Sicherheit:** `REC` beim Einschalten + USB-MIDI SysEx Upgrade-Handler bleiben **immer** intakt (verhindert Soft-Brick, da der FM-1 keine Hardware-Reset-Pads besitzt).
- **Audio-Priorität & Zero-Glitch:** Flash-Speicher-Commits (`SAVE`) parken CPU1 kooperativ (`cpu1_checkpoint()`) nur während kurzer Fade-Out/Fade-In-Fenster oder bei gestopptem Transport; Live-Edits leben im SDRAM (2–8 MB — riesig für Patterns & Makro-Kurven!).
- **Display-Performance:** Statt 77 ms Vollbild-Transfer zeichnet der Renderer nur geänderte Bereiche (**Dirty Rects**: z. B. 4 Knob-Säulen à 60×64 px in ~4 ms, Beat-Puls-Icon in ~1 ms), sodass die UI mit butterweichen **30–60 FPS** reagiert.
- **Speicherbudget (1 MB Flash):** Code (~280 KB) + 6 Genre-Welten mit prozeduralen Drum-/FM-Presets + 48 Groove-/Arp-/Progressions-Tabellen (~64 KB) + Vector-Icon-Atlas (~24 KB) = **< 400 KB** — massig Platz für User-Songs in den F1S2-Flash-Slots!

---

## 7. Usability-Testplan & Heuristische Evaluation (Kinder-Testprotokoll)

Bevor auch nur eine Zeile DSP-Code finalisiert wird, durchläuft das UX-Design **5 echte Test-Aufgaben** mit drei Zielgruppen (**A: 4–6 J. Nichtleser**, **B: 7–10 J. Einsteiger**, **C: Erwachsene Musiker**):

| Test-Aufgabe | Beobachtungskriterium (Erfolg ohne Hilfe) | Abbruch-/Risikofaktor & UX-Gegenmaßnahme |
| :--- | :--- | :--- |
| **T1: Erster Beat (60 Sek.)** | Kind startet `PLAY`, tippt blinkende/leere weiße Tasten und hört sofort Rhythmus-Änderung. | *Risiko:* Kind drückt versehentlich `EDIT` und wundert sich. **Fix:** `HOME` leuchtet bei Inaktivität sanft als Rettungsanker; jeder Modus spielt sofort Sound. |
| **T2: Welt wechseln** | Kind findet `GLO`, dreht `PRESETS` und erkennt am Icon + Sound, dass „alles anders klingt“. | *Risiko:* Genre-Wechsel klingt ohne laufenden Beat leer. **Fix:** Beim Drehen ertönt sofort ein kurzer 1-Takt-Signatur-Jingle der neuen Welt! |
| **T3: Eigener Akkord + Arp** | Kind drückt `ARP` + linke Tasten und variiert das Muster mit Knob 1–2. | *Risiko:* Finger rutschen von den kleinen Silikon-Tasten ab. **Fix:** Sanftes Auto-Latch im Kinder-Modus (1× tippen hält Akkord, erneut tippen wechselt!). |
| **T4: Song-Berg bauen** | Kind stempelt 3 Formteile (z. B. Welle → Rampe → Vulkan) auf weiße Tasten und spielt sie ab. | *Risiko:* Reihenfolge „erst Formteil, dann Slot“ unklar. **Fix:** Sobald eine schwarze Formteil-Taste gedrückt wird, **atmen** alle 16 weißen Slot-Tasten einladend! |
| **T5: Live-Show!** | Kind löst im laufenden Song mindestens 2 schwarze Einwurf-Tasten aus und triggert einen Drop. | *Risiko:* Zu wildes Drücken zerstört den Song. **Fix:** Alle Live-Einwürfe sind **Momentary** (beim Loslassen springt der Song unbeschädigt weiter!). |

---

## 8. Progressive „Wachstums-Ringe“ (Vom 4-jährigen Kind bis zum Live-Performer)

Ein einziges Gerät, das mitwächst — umschaltbar über ein **3-Stufen-Pflanzen-Symbol** (🌱 Keimling → 🌿 Pflanze → 🌳 Baum) in `GLO`:
- **🌱 Keimling (4–6 Jahre):** Auto-Latch für 1-Finger-Akkorde, nur 100 % harmonische Töne, direkte Makro-Übergänge, sanfte Hilfe-Atmung auf dem jeweils sinnvollsten nächsten Knopf.
- **🌿 Pflanze (7–12 Jahre):** Freie Step-Programmierung auf allen 4 Spuren, eigene 4-Akkord-Progressionen, individuelles Tempo & Swing, freies Formteil-Arrangement.
- **🌳 Baum (Profi / Erwachsene):** Vollzugriff auf alle 4 Spur-Mixer, eigene Makro-Tiefe, Velocity + Poly-Aftertouch-Routing, MIDI-Clock-Sync (USB/BLE/TRS) und manuelles Überschreiben einzelner Akkord-Voicings.

---

## 9. Brücke zur bestehenden `HeiaH-Shroom`-Architektur (Codex-Labs & Songbogen)

Das Konzept dockt nahtlos an die bereits existierende Architektur in [`HeiaH/HeiaH-Shroom`](https://github.com/HeiaH/HeiaH-Shroom) (`shroom-next`, inkl. `SHROOM-SONGBOGEN.md` und den Codex-Browser-Labs `home-lab.html`, `harmony.html`, `SHROOM-Harmony-Build.html`) an:

- **Eine Scene = Ein Songteil:** Jede Scene trägt visuell eine der 6 Energie-Silhouetten (`Verse ≈`, `Build ▁▄█`, `Drop █`, `Chorus ✦`, `Interlude ☁`, `Break ▎▕`), ihre Conductor-Akkordfolge und ihr Weave-Level.
- **SHROOM 4-Farben-Regler (`#9edbff` Cyan, `#97f5bf` Mint, `#ffcf36` Gelb, `#ff712b` Orange):** Die vier unteren Arc-Gauge-Karten auf dem 240×240 TFT sind 1:1 farbcodiert auf `KNOB 1–4` — im Kinder-Modus mit reinen Symbol-Piktogrammen statt Text-Kürzeln.
- **Throws = Makro-Übergänge:** Die vier Makro-Übergänge (`Build-Riser`, `Space-Wash`, `Tape-Break`, `Drum-Roll`) entsprechen direkt dem bestehenden Throw-Matrix-Prinzip (`Build / Space / Move / Fill + DROP zur nächsten Eins`).
- **Voice-Leading & Non-Stop-Undo:** Akkordwechsel nutzen nahe Umkehrungen (wie in `harmony.html`), und `Undo` schneidet niemals den laufenden Beat oder klingende Töne ab (wie in `SHROOM-Harmony-Build.html`).

