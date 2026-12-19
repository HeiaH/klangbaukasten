"""python3 tools/shroom_workshop.py build/check47b build/next047b"""
import base64
import subprocess
import sys
from pathlib import Path

root, out = map(Path, sys.argv[1:])
out.mkdir(exist_ok=True, parents=True)
parts = []
add = parts.append
add("""<!doctype html><html lang=de><meta charset=utf-8><meta name=viewport content="width=device-width, initial-scale=1">
<title>Erste Nacht · SHROOM Next 0.4.23</title>
<style>
*{box-sizing:border-box}body{margin:auto;max-width:820px;padding:5vw 16px;background:#0b1417;color:#e3eeee;font:18px/1.55 system-ui}
h1,h2{line-height:1.15;letter-spacing:-.04em}h1{font-size:clamp(44px,9vw,84px);margin:16px 0}
h2{border-top:1px solid #416269;padding-top:1em;margin-top:2em}a,b,h3,li::marker{color:#74ead9}
ol,figure{padding:1em 1em 1em 2.4em;background:#17262c;border-radius:16px}
li{font-weight:600;margin:.45em 0}figure{display:inline-block;vertical-align:top;padding:12px;width:264px;max-width:100%;margin:5px}
figcaption{color:#ffda69;font-size:16px}svg,audio{width:100%}button,a{font:inherit;display:inline-block;background:#21363e;color:#a6f6e8;border:none;border-radius:9px;padding:6px 10px;margin:3px;cursor:pointer}
aside{border-left:3px solid #ffda69;padding-left:14px;margin:1em 0}
</style><header id=top><b>FM-1　/　SHROOM NEXT　/　0.4.23</b><h1>Erste Nacht</h1>
Vom ersten Kick bis zum Live-Drop. Du brauchst fünf Spuren und nur weiße Tasten für die Melodie. Hör zuerst die sechs Teile des Songs aus dem Firmware-Host.<p>Für deinen ersten Übergang wähle HOME → Arrange → SEL → SWITCH SCENES AT → 2 bars. Starte PLAY und tippe im ersten Takt die nächste Scene an. Sie beginnt auf der Eins von Takt drei. Bei EDITED kurz warten und PRESETS nur dann erneut drehen, wenn du den Klang wechseln willst.</p></header>""")


def audio(folder, name, labels):
    path = root / ('shroom_' + folder) / name
    subprocess.run(['ffmpeg', '-loglevel', 'error', '-y', '-i', str(path)+'.wav',
                    '-af', 'loudnorm=I=-16:TP=-2:LRA=10', '-ar', '44100',
                    '-b:a', '160k', str(path)+'.mp3'], check=True)
    data = base64.b64encode(path.with_suffix('.mp3').read_bytes()).decode()
    add(f'<audio controls id="{name}" src="data:audio/mpeg;base64,{data}"></audio>')
    for t, label in labels:
        add(f"""<button onclick="const a=document.getElementById('{name}');a.currentTime={t};a.play()">{label}</button>""")


def shot(name, label, *boxes):
    folder, _, file = name.rpartition('/')
    path = root / ('shroom_' + (folder or 'workshop')) / (file+'.png')
    src = base64.b64encode(path.read_bytes()).decode()
    add(f'<figure><svg viewBox="0 0 240 240"><image width="240" height="240" href="data:image/png;base64,{src}"/>')
    for x, y, w, h in boxes:
        add(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="4" stroke="#ffda69" stroke-width="2" fill="none"/>')
    add(f'</svg><figcaption>{label}</figcaption></figure>')


def steps(*lines):
    add('<ol>'+''.join(f'<li>{line}</li>' for line in lines)+'</ol>')


titles = ['Orientierung', 'Beat', 'Bass', 'Akkorde & ARP', 'Melodie & Mix', 'Mutes', 'Scenes', 'Throws']


def chapter(n, text):
    add(f'<h2 id="c{n}">{n:02}　{titles[n-1]}</h2><p>{text}</p>')


audio('workshop', 'song', zip([0, 8, 16, 24, 40, 48, 64],
                              ['Intro', 'Beat', 'Aufbau', 'Drop', 'Interlude', 'Climax', 'Ausklang']))
add('<nav>'+''.join(f'<a href="#c{i}">{i} {t}</a>' for i, t in enumerate(titles, 1))+'</nav>')
chapter(1, 'Ein Track ist eine Instrumentenspur. Ihr Pattern ist die wiederholte Notenfolge. Steps sind die Zeitplätze darin. Oben links steht die Spur, unten über den Reglern findest du Track, Pattern und Scene. Eine Scene hält fest, welche Patterns zusammen spielen und welche Spuren stumm sind.')
add('<aside>Erster Test ohne Änderungen am Song. Lass die Klaviatur los und halte HOME. Die Anzeige folgt den zwei Tastenreihen. Lass HOME ohne Auswahl los. Später öffnet HOME + ARP auf T3 den Akkordeditor CHORD LEARN. HOME + SEQ führt zu Feel.</aside>')
shot('home/home','HOME gedrückt halten. Tippe eine zweite Taste oder lass HOME zum Zurückkehren los.')
shot('home/large','Mit großer Schrift stehen die Kombinationen in vier Zeilen.')
if (root / 'em.png').is_file():
    device = base64.b64encode((root / 'em.png').read_bytes()).decode()
    add(f'<svg viewBox="0 0 1040 667"><image width="1040" height="667" href="data:image/png;base64,{device}"/>')
    for x, y, label in [(223,105,'KSEL'),(109,215,'KPRE'),(223,215,'KALG'),(635,105,'K1'),(743,105,'K2'),(851,105,'K3'),(959,105,'K4')]:
        add(f'<circle cx="{x}" cy="{y}" r="32" fill="none" stroke="#ffda69" stroke-width="3"/><text x="{x}" y="{y+12}" text-anchor="middle" fill="#ffda69" font-size="19">{label}</text>')
    add('<rect x="174" y="475" width="46" height="146" rx="22" fill="#ffda69"/><text x="197" y="550" text-anchor="middle" font-size="24">W3</text></svg>')
add('<p>Links sitzen die Drehregler KSEL (Select, Unterseite oder Liste), KALG (Algorithm, hier Track) und KPRE (Preset). SEL ist die Auswahltaste. K1 bis K4 entsprechen den vier Parameterfeldern von links nach rechts. Antippen heißt sofort wieder loslassen.</p>')
add('<svg viewBox="0 0 800 164" aria-label="Klaviatur ab F" font-size="17" text-anchor="middle">')
for i in range(16):
    x = i*50
    color = '#ffda69' if i == 2 else '#eff6f2'
    add(f'<rect x="{x}" width="48" height="160" fill="{color}" rx="5"/><text x="{x+24}" y="119">{"FGAHCDE"[i%7]}</text><text x="{x+24}" y="147">W{i+1}</text>')
for i, gap in enumerate([1, 2, 3, 5, 6, 8, 9, 10, 12, 13, 15]):
    add(f'<rect x="{gap*50-18}" width="34" height="90" fill="#17262c"/><text x="{gap*50-1}" y="76" fill="white">B{i+1}</text>')
add('</svg><p>W3 ist die dritte weiße Klaviertaste. In WRITE setzt sie Step 3, in LIVE KEYS spielt sie A und in HOME wählt sie Scene 3. B1 ist die erste schwarze Taste. Die Notennamen folgen der internationalen Schreibweise.</p>')
steps('Stelle den Master leise ein.', 'Stoppe bei laufender Wiedergabe mit PLAY.', 'Sichere deine aktuelle Arbeit mit SAVE auf einem dafür vorgesehenen Platz.',
      'Tippe GLO an. Du bist in GLOBAL.', 'Tippe SEL an. Du siehst die Auswahlliste.',
      'Drehe KSEL bis PROJECTS.', 'Tippe SEL an. Du siehst die Projektplätze.',
      'Prüfe, ob ein Platz empty ist. Falls alle belegt sind, sichere zuerst ein Projekt extern.',
      'Drehe KSEL bis NEW PROJECT.', 'Tippe SEL an. Du arbeitest jetzt im neuen Projekt.',
      'Tippe HOME an. Du bist auf Arrange.', 'Drehe K1 bei Bedarf auf 120 BPM.', 'Tippe SEQ an. Du bist in Steps auf T1.')
shot('start', 'W3 → dritte Spalte des Drum Grid', (73, 46, 13, 89))
shot('choose', 'Später auf T2 → W3 spielt A3 in LIVE KEYS', (1, 206, 80, 32), (1, 22, 94, 20))
chapter(2, 'Die Kick gibt den Puls, die Snare antwortet und die Hi-Hat füllt die Zwischenräume. In Steps wählt Schwarz den Klang und Weiß setzt den Zeitpunkt.')
steps('Warte nach dem Wechsel in Steps eine halbe Sekunde, damit der nächste Doppeltipp separat erkannt wird.', 'Tippe SEQ zweimal kurz an. LIVE PADS bleibt aktiv.', 'Tippe B1, B2 und B3 nacheinander an. Du hörst die Klänge, das Raster bleibt leer.', 'Tippe SEQ einmal an. Du bist wieder in Steps.')
for key, sound, hits in [('B1','Kick','W1, W5, W9 und W13'),('B2','Snare','W5 und W13'),('B3','Hat','W3, W7, W11 und W15')]:
    steps(f'Tippe {key} für {sound} an.', f'Tippe {hits} nacheinander an.')
shot('pads', 'Doppeltipp → LIVE PADS', (2,1,234,21))
shot('beat', 'W3 → erstes & in der Hat-Zeile', (73,103,13,31), (51,36,178,15))
steps('Tippe PLAY an.', 'Zähle mit der Kick eins, zwei, drei, vier.', 'Tippe PLAY zum Stoppen an.')
add('<aside>1 e &amp; a sind die vier Sechzehntel eines Beats. Hörst du „bum – ts – klatsch – ts“? Ein falsches Feld verschwindet beim erneuten Antippen in derselben Zeile.</aside>')
chapter(3, 'Der Bass spielt in den Lücken der Kick. Wähle erst den Ton und danach seine Zeitplätze. REC bleibt aus.')
steps('Drehe KALG, den Algorithm-Drehregler auf der linken Seite, einen Klick nach rechts. Du bleibst in Steps. Oben links erscheint T2.')
shot('t2', 'KALG → T2 oben links', (14,1,26,22))
add('<p>Im blauen PLAY kannst du mit beiden Daumen spielen. Probiere W3 aus. Das Raster bleibt leer. Zum Schreiben hältst du SEQ eine halbe Sekunde allein. Zwischen den Reihen wächst eine Linie nach außen. Sobald oben WRITE steht, lass los. Noch einmal halten bringt dich zurück zu PLAY.</p>')
shot('gridplay/hold', 'So sieht der Wechsel aus. Die Linie wächst zwischen den Steps.')


def melody(rows):
    for key, tone, positions in rows:
        steps('Tippe SEQ zweimal kurz an. Du bist in LIVE KEYS.',
              f'Tippe {key} für {tone} an.', 'Tippe SEQ einmal an. Du bist in Steps.',
              'Prüfe die Anzeige. Falls PLAY leuchtet, halte SEQ eine halbe Sekunde bis WRITE und lass los.',
              f'Tippe {positions} an.')


melody([('W3','A','W3 und dann W7'),('W7','E','W6'),('W2','G','W11 und dann W15'),('W6','D','W14')])
steps('Halte SEQ gedrückt.', 'Tippe OCT− einmal an.', 'Lass SEQ los. Die Bassfolge liegt jetzt eine Oktave tiefer.', 'Tippe PLAY an. Höre auf den Wechsel von A nach G.', 'Tippe PLAY zum Stoppen an.')
shot('bass','T2 → sechs Bassnoten', (3,45,233,98))
chapter(4, 'T3 zerlegt zwei Akkorde in schnelle Einzeltöne. T4 hält dieselben Akkorde als Fläche. Latch merkt sich bis zu vier Töne, die du einzeln hinzufügst oder entfernst. Hold lässt gespielte Töne nach dem Loslassen weiterlaufen. Lass Hold und REC für diese Übung aus.')
steps('Drehe KALG einen Klick weiter. In Steps erscheint T3.')


add('<aside>Optionaler Test mit leerem Pattern und polyphonem Klang. Halte SEQ und tippe sofort ARP an. Tippe C4, E4 und G4, drehe K1 einen Klick und spiele D4. In C-Dur hörst du D-Moll. Öffne SEQ + ARP erneut, drehe K2 nach rechts und K3 nach rechts. D4 ergibt jetzt D-Dur. Bevor du mit der Übung weitermachst, öffne SEQ + ARP und drehe K3 nach links. Dadurch schaltest du den Griff wieder aus.</aside>')
shot('grip/learn','CHORD LEARN · Gelb markiert den Bezugston, Grün die weiteren Noten.')
add('<aside>Für später, wenn du nur einen Step korrigieren willst. In WRITE den Step halten, SEQ kurz antippen und den Step loslassen. Tippe einen Ton zum Hinzufügen oder Entfernen an. Bis zu vier Töne bleiben ausgewählt. Jede Änderung gilt sofort. Mit SEQ verlässt du den Editor. Für die folgende Übung lassen wir das Pattern noch leer.</aside>')
add('<aside>Vorlagen ausprobieren. Öffne SEQ + ARP, tippe C4 an und drehe SELECT langsam vier einzelne Klicks nach rechts. Cmaj7 erscheint. Tippe B4 erneut an, um C-Dur zu hören. Drehe K4 zum Abbrechen, damit die Übung unverändert bleibt.</aside>')
shot('templates/maj7','Cmaj7 aus einem einzigen Bezugston mit SELECT aufbauen.')
shot('chordedit/chord','Ein einzelner Step mit Cmaj7. B4 liegt in der Standardlage auf W11.')
shot('grip/diat','LIVE KEYS · D4 gedrückt, F4 und A4 kommen vom gelernten Griff.')

def chords():
    for name, keys, start, end in [('A-Moll','W3, W5 und W7','W1','W8'),('G-Dur','W2, W4 und W6','W9','W16')]:
        add(f'<h3>{name}</h3>')
        steps('Tippe SEQ zweimal kurz an. Du bist in LIVE KEYS.',
              'Drehe K4 einen Klick nach links, um die Auswahl zu leeren.',
              'Drehe K4 einen Klick nach rechts. Latch zeigt on.',
              f'Tippe {keys} einzeln nacheinander an.')
        if start == 'W1':
            shot('amin','W3 → A3, W5 → C4, W7 → E4. K4 → Latch', (2,22,93,19),(181,157,56,50))
            steps('Tippe W5 erneut an. C4 verschwindet und die LED erlischt.',
                  'Tippe W5 noch einmal an. Du hörst den vollständigen Akkord.')
        steps('Tippe SEQ einmal an. Du bist wieder in Steps. Der Akkord ist vorgemerkt.',
              'Bei PLAY halte SEQ eine halbe Sekunde bis WRITE und lass los. Steht dort schon WRITE, geht es direkt weiter.',
              f'Tippe {start} an. Jetzt steht der Akkord im Raster.',
              f'Halte {start} gedrückt.', f'Tippe {end} an.', f'Lass {start} los. Die Linie reicht über acht Steps.')


chords()
add('<aside>Für mehrere kurze Anschläge kannst du nach dem Wechsel in Steps weitere freie Felder antippen. Für unseren Song bleiben nur W1 und W9 belegt. OCT± ändert in LIVE KEYS den sichtbaren Tonbereich. Die LEDs zeigen die dort erreichbaren Töne.</aside>')
steps('Tippe PLAY an. Hör auf die zwei Akkordanschläge.', 'Tippe ARP an. Du befindest dich jetzt in der ARP-Ansicht.',
      'Drehe K1 unter Mode einen Klick auf arp. Du hörst die Töne nacheinander.')
shot('arp','Players oben · K1 → Mode · K2 → rate', (42,1,93,22),(3,157,115,49))
add('<p>Der Arpeggiator spielt bei 1/16 pro Step einen Ton, up läuft aufwärts. Strum versetzt die Einsätze wie beim Anschlagen einer Gitarre.</p>')
steps('Drehe K1 zum Vergleich auf strum.', 'Drehe K1 zurück auf arp.', 'Tippe PLAY zum Stoppen an.',
      'Tippe SEQ an. Du bist wieder in Steps.', 'Drehe KALG einen Klick weiter auf T4.',
      'Wiederhole die beiden Akkordfolgen oben auf T4. Bleibe danach in Steps und lass ARP auf T4 aus.')
shot('t4','T4 → Am und G mit je acht Steps', (3,45,232,96))
add('<p>Die Step-Linie bestimmt, wie lange eine Taste gehalten wird. Die Envelope (Hüllkurve) bestimmt, was du davon hörst. K1 attack regelt das Anschwellen, K2 decay das Abfallen bis zum Haltepegel K3 sustain. K4 release regelt das Ausklingen nach dem Loslassen.</p>')
audio('adsr','env',[(0,'1 Step'),(2.36,'8 Steps'),(4.72,'Mehr Decay'),(7.08,'Sustain + Release')])
add('<p>Hörversuch mit einem einzelnen C auf T4. Die ersten beiden Töne sind bei 3 ms Decay und 0 % Sustain fast lautlos. Lass die Lautstärke gleich. Im dritten Beispiel fällt der Ton langsamer ab. Erst im vierten hörst du den Haltepegel über die acht Steps und danach den Ausklang.</p>')
shot('adsr/short','Kurz · Sustain 0 %', (61,156,117,51))
shot('adsr/tail','Lang gehalten · Sustain 71 %', (61,156,174,51))
steps('Tippe ENV an. Du bist in Amp env.', 'Notiere die vier Werte von T4.', 'Tippe PLAY an.',
      'Drehe K3 auf 0 %.', 'Drehe K2 auf 3 ms. Die Fläche fällt fast weg.',
      'Drehe K2 auf etwa 286 ms.', 'Drehe K3 auf etwa 71 %. Die Fläche trägt wieder.',
      'Stelle die vier ursprünglichen Werte wieder her.', 'Tippe PLAY zum Stoppen an.', 'Tippe SEQ an. Du bist wieder in Steps.')
chapter(5, 'Die Melodie setzt fünf Akzente über die Fläche. Halte den Mix so leise, dass der Bass noch deutlich bleibt.')
steps('Drehe KALG einen Klick weiter. In Steps erscheint T5.')
melody([('W7','E','W1'),('W9','G','W4'),('W10','A','W7'),('W8','F','W10'),('W6','D','W13')])
steps('Tippe PLAY an.', 'Tippe GLO an. Du bist in Mix.', 'Drehe KALG einen Klick zurück auf T4.', 'Drehe K4 auf etwa −11 dB. Die Melodie tritt hervor.', 'Tippe PLAY zum Stoppen an.')
shot('mixpad','KALG → Kanal 4 · K4 → level', (55,26,19,87),(180,158,56,48))
add('<p>KSEL wechselt Unterseiten. KPRE führt von Mix durch Master EQ, Master filter und Master out zurück zu Mix. Auf Effektseiten wählt KPRE weiterhin Presets. Bleibe für den Song auf Mix.</p>')
chapter(6, 'Wir verändern jetzt das Arrangement, indem wir einzelne Tracks muten. Mute schaltet eine Spur stumm. Ihr Pattern bleibt erhalten.')
steps('Tippe HOME an. Du bist in Arrange.', 'Tippe bei gestoppter Wiedergabe W1 für Scene 1 an.',
      'Tippe B1 an. T1 zeigt mute, die Drums fehlen.', 'Tippe B2 an. Der Bass fehlt.', 'Tippe B3 an. Das Arpeggio fehlt.', 'Tippe B5 an. Die Melodie fehlt.',
      'Tippe PLAY an. Nur die Fläche spielt.', 'Tippe PLAY zum Stoppen an.')
shot('scene1','B1–B8 → T1–T8 · W1 → Scene 1', (6,23,37,77),(137,22,31,57),(171,27,62,54))
add('<p>P1 bedeutet Pattern 1 der jeweiligen Spur. Die schwarzen Tasten schalten dieselbe Spur beim nächsten Antippen wieder ein. Jede neue, leere Scene übernimmt hier den bisherigen Zustand. Arbeite bei gestoppter Wiedergabe in dieser Reihenfolge.</p>')
for n, keys, result in [(2,'B1','Fläche und Beat'),(3,'B3','zusätzlich Arpeggio'),(4,'B2','zusätzlich Bass'),(5,'B1, B2, B3 und B5','nur Fläche und Melodie'),(6,'B1, B2 und B3','alle fünf Spuren')]:
    steps(f'Tippe W{n} für Scene {n} an.', f'Tippe {keys} an. Beim Abspielen hörst du {result}.')
steps('Tippe W1 für das Intro an.', 'Halte auf Arrange SAVE gedrückt.', 'Tippe die weiße Taste des freien Projektplatzes W1, W2 oder W3 an.', 'Lass SAVE los.')
shot('navigation/confirm','Nur bei belegtem Ziel · SEL bestätigt, HOME bricht ab', (61,84,119,26))
add('<aside>Bei REPLACE PROJECT brich mit HOME ab, falls du den Inhalt behalten willst. Ein kurzes Antippen von SAVE speichert später direkt.</aside>')
chapter(7, 'Mit Scenes kannst du ganze Instrumentengruppen zusammen starten. Bei 120 BPM dauert ein Beat eine halbe Sekunde, ein Takt mit vier Beats zwei Sekunden. Unsere 16 Steps bei Scale 1 ergeben genau einen Takt. Ein längeres Pattern kann mehrere Takte umfassen.')
steps('Halte im Stillstand REC gedrückt.', 'Drehe K1 bei CLICK auf on.', 'Lass REC los.', 'Tippe PLAY an. Du hörst das Intro und den Klick.',
      'Zähle viermal von eins bis vier.', 'Tippe im vierten Takt auf der Drei W2 einmal an. Die 1 bleibt kurz groß, darunter erscheint das Ziel 2.',
      'Hör auf die nächste Eins. Mit der Kick wird die 2 groß.')
shot('navigation/queued','Zeitlupe bei 60 BPM · Punkte → Abspielposition · rechts → Ziel und Restbeats', (49,26,90,104),(171,27,61,87))
add('<p>Die Balken zeigen die Patternlängen. Die Punkte darauf sind die Playheads, also die aktuellen Positionen. PLAY/STOP pulsiert auch in Pause im Tempo. Rot und Grün bleiben zwischen den Schlägen gemeinsam gedimmt. Beim Abspielen ist der erste Puls länger. Die Restbeats sind keine Sekundenanzeige.</p><p>Auf Arrange gilt unter SEL → SWITCH SCENES AT entweder next bar (nächster Takt) oder T1 end (Ende des ersten Tracks). Für diese Übung gilt next bar. Zweites Antippen des Ziels springt sofort. Die aktive Scene erneut anzutippen verwirft die Vorwahl.</p>')
for label, bars, key in [('Beat',4,3),('Aufbau',4,4),('Drop',8,5),('Interlude',4,6),('Climax',8,1)]:
    steps(f'{label} · Zähle {bars} Takte ab dem Wechsel.', f'Tippe im letzten Takt auf der Drei W{key} an.')
steps('Lass das Intro zwei Takte ausklingen.', 'Tippe PLAY zum Stoppen an.', 'Halte REC gedrückt.', 'Drehe K1 auf CLICK off.', 'Lass REC los.')
chapter(8, 'Throws sind kurze Live-Eingriffe. In Scene 3 spielen die Drums, das Arpeggio und die Fläche. In Scene 4 kommt der Bass dazu. Genau auf diesen Einsatz bauen wir hin.')
steps('Tippe auf Arrange im Stillstand W3 an.', 'Tippe PLAY an. Prüfe, ob die Kick hörbar ist.',
      'Tippe FX an. Du bist in der FX-Ansicht.', 'Drehe KSEL, bis oben links Throws steht. Du bist jetzt auf Throws.',
      'Drehe KPRE bis TARGET 4.', 'Drehe K1 Build langsam auf 40. Höre auf den Drumfilter.')
shot('target','KSEL → Throws · KPRE → TARGET 4', (28,1,63,21),(46,30,149,37))
shot('dropping','K1 → Build · W16 → DROP 4', (3,156,54,49),(62,29,116,38))
steps('Halte auf Schlag drei W5 gedrückt. Das erste C heißt hier Key8, weil schwarze Tasten mitzählen. Du hörst den Snare-Wirbel.',
      'Tippe vor der nächsten Eins W16 an. DROP 4 erscheint.', 'Lass W5 beim Wechsel los. Der Bass setzt ein und die Makros gehen zurück.',
      'Tippe HOME an. Du bist wieder in Arrange.', 'Tippe W5 an. Beim Wechsel zum Interlude bleiben nur Fläche und Melodie.')
add('<h3>Zum Weiterprobieren</h3>')
steps('Speichere deinen Song. Wähle GLO und drehe SELECT bis LFO. Stelle K1 auf pump.', 'Wähle mit den schwarzen Tasten nur Bass und Fläche als Ziele. K2 wählt die Kick, K3 die Stärke und K4 die Erholungszeit.', 'Für ein Intro ohne Bass kannst du in Arrange bei T2 mit K4 unter P1 auf „–“ drehen. Beim nächsten zugewiesenen Pattern setzt der Bass auf Step 1 ein.')
add('<aside>Einhandvariante für den ersten Durchgang · Lass den Wirbel weg. Drehe erst Build auf und tippe dann W16 an. Auf Arrange ist W16 wieder eine Scene.</aside><a href="#top">Zurück zum Song</a></html>')
(out / 'erste-nacht.html').write_text('\n'.join(parts), encoding='utf-8')
