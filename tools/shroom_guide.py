"""Rebuild the self-contained guide from host scenario outputs and the tutorial template."""
import argparse
import os
import tempfile
import io
from PIL import Image
import base64
import json
import re
import subprocess
from pathlib import Path

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--scenarios', type=Path, default=root / 'app/build/scenarios')
parser.add_argument('--host', type=Path, default=root / 'app/build/host/loom_host')
args = parser.parse_args()
src = args.scenarios
html = Path(__file__).with_name('wegweiser.html').read_text(encoding='utf-8')
# Reuse the firmware's actual HOME and drum glyphs, including its bit order.
def pixels(source, label, count, height=7):
    code = (root / 'app' / source).read_text().split(label, 1)[1].split('};', 1)[0] + '}'
    rows = [[int(v, 0) for v in group.split(',')]
            for group in re.findall(r'\{([0-9a-fx, ]+)\}', code)]
    assert len(rows) == count and all(len(row) == height for row in rows)
    return json.dumps(rows)

knobs = (root / 'app/shroom_knobs.c').read_text().split('cap_ink[4]', 1)[1].split('};', 1)[0]
colors = ['#%02x%02x%02x' % tuple(map(int, rgb.split(','))) for rgb in re.findall(r'RGB\(([^)]+)\)', knobs)]
assert len(colors) == 4
html = html.replace('CAP_COLORS', json.dumps(colors))
html = html.replace('HOME_PIXELS', pixels('shroom_home.c', 'icon[16][7]', 16))
html = html.replace('LOCK_PIXELS', pixels('shroom_home.c', 'lock[7]', 1))
html = html.replace('DRUM_PIXELS', pixels('shroom_drums.c', 'kit_pic[NDRUM][7]', 11))
html = html.replace('MARK_PIXELS', pixels('shroom_home.c', 'marks[][7]', 11))
html = html.replace('START_PIXELS', pixels('shroom_start.c', 'shapes[4][13]', 4, 13))
bass = (root / 'docs/spielprobe/bass-0430.mp3').read_bytes()
html = html.replace('src="BASS_DEMO"', 'src="data:audio/mpeg;base64,' + base64.b64encode(bass).decode() + '"')
for demo in ('rhythm', 'pair', 'figure'):
    sound = (root / f'docs/spielprobe/{demo}-0432.mp3').read_bytes()
    html = html.replace(f'src="{demo.upper()}_DEMO"', 'src="data:audio/mpeg;base64,' + base64.b64encode(sound).decode() + '"')
def embed_image(path):
    buf = io.BytesIO()
    with Image.open(path) as im:
        im.convert('RGB').save(buf, format='PNG', optimize=True)
    return 'data:image/png;base64,' + base64.b64encode(buf.getvalue()).decode()


images = {}
with tempfile.TemporaryDirectory() as tmp:
    walk = Path(tmp)
    # Normal tests skip the startup selector. Exercise a genuine cold start here.
    subprocess.run([args.host, root / 'tests/host/shroom_walk.xy', walk],
                   env={**os.environ, 'SHROOM_START': '1'}, check=True)
    for shot in sorted(walk.glob('*.png')):
        images['walk/' + shot.stem] = embed_image(shot)
    for clip in ('beat', 'bass', 'melody', 'harmony', 'cadence'):
        sound = subprocess.check_output(['ffmpeg', '-v', 'error', '-i', str(walk / (clip + '.wav')),
                                         '-af', 'volume=18dB', '-b:a', '128k', '-f', 'mp3', '-'])
        html = html.replace('src="WALK_' + clip.upper() + '"',
                            'src="data:audio/mpeg;base64,' + base64.b64encode(sound).decode() + '"')

for name in sorted(set(re.findall(r"'([@a-z0-9_/-]+)'", html))):
    path = name[1:] if name.startswith('@') else 'shroom_' + (name if '/' in name else 'workshop/' + name)
    image = src / (path + '.png')
    if image.is_file():
        images[name] = embed_image(image)
band = subprocess.check_output(['ffmpeg', '-v', 'error', '-i', str(src / 'shroom_band/band.wav'),
                                '-af', 'volume=15dB', '-b:a', '128k', '-f', 'mp3', '-'])
html = html.replace('src="BAND_DEMO"', 'src="data:audio/mpeg;base64,' + base64.b64encode(band).decode() + '"')
cadence = subprocess.check_output(['ffmpeg', '-v', 'error', '-i', str(src / 'shroom_harmony/changes.wav'),
                                   '-af', 'volume=15dB', '-b:a', '128k', '-f', 'mp3', '-'])
html = html.replace('src="CADENCE"', 'src="data:audio/mpeg;base64,' + base64.b64encode(cadence).decode() + '"')
song = subprocess.check_output(['ffmpeg', '-v', 'error', '-i', str(src / 'shroom_workshop/song.wav'),
                                '-b:a', '112k', '-f', 'mp3', '-'])
html = html.replace('src="AUDIO"', 'src="data:audio/mpeg;base64,' + base64.b64encode(song).decode() + '"')
(root / 'docs/wegweiser.html').write_text(html.replace('const shots=IMAGES', 'const shots=' + json.dumps(images)), encoding='utf-8')
