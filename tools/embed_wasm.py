#!/usr/bin/env python3
"""Generate docs/index.html from web/phone.html with the compiled Wasm embedded as base64.

Usage: python3 tools/embed_wasm.py [path-to-race.wasm]
Defaults to build/wasm/race.wasm.
"""

import base64
import pathlib
import sys

root = pathlib.Path(__file__).resolve().parent.parent
template = (root / 'web' / 'phone.html').read_text(encoding='utf-8')

if '__WASM_BASE64__' not in template:
    sys.exit('error: web/phone.html is missing the __WASM_BASE64__ placeholder')

wasm_path = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else root / 'build' / 'wasm' / 'race.wasm'
encoded = base64.b64encode(wasm_path.read_bytes()).decode('ascii')

output = root / 'docs' / 'index.html'
output.write_text(template.replace('__WASM_BASE64__', encoded), encoding='utf-8')
print(f'wrote {output} ({len(encoded)} base64 chars from {wasm_path})')
