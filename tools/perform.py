# SPDX-License-Identifier: MPL-2.0
"""After ./build.sh --host and ./build.sh --web, make the isolated performance lab."""
from pathlib import Path
import base64
import subprocess

src = Path('app/web/perform')
out = Path('build/perform')
out.mkdir(parents=True, exist_ok=True)
subprocess.run(['app/build/host/loom_host', src/'set.xy', out], check=True)
page = (src/'page.html').read_text()
data = ''
for key, path in [('wasm', Path('app/build/emu/app.wasm')), ('worklet', src/'audio.js'), ('demo', out/'set.bkp')]:
    raw = path.read_bytes()
    if key == 'wasm' and b'lab_state' not in raw:
        raise SystemExit('Rebuild with ./build.sh --web first')
    data += f'const {key}64="{base64.b64encode(raw).decode()}";\n'
page = page.replace('/*DATA*/', data).replace('/*PANEL*/', Path('base/web/fm1panel.js').read_text())
(out/'index.html').write_text(page.replace('/*CONTROLS*/', (src/'control.js').read_text()))
