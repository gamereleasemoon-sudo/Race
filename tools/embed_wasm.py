#!/usr/bin/env python3
"""Embed the compiled Wasm into a local copy of web/race.html."""

import base64
from pathlib import Path
import sys

root = Path(__file__).resolve().parent.parent
template_path = root / "web" / "race.html"
wasm_path = (
    Path(sys.argv[1])
    if len(sys.argv) > 1
    else root / "target" / "wasm32-unknown-unknown" / "release" / "race.wasm"
)
output_path = root / "build" / "wasm" / "race-embedded.html"

template = template_path.read_text(encoding="utf-8")
old = """    async function load() {
      const response = await fetch('race.wasm');
      if (!response.ok) throw new Error(`HTTP ${response.status}`);
      const bytes = await response.arrayBuffer();
"""
if template.count(old) != 1:
    sys.exit("error: web/race.html does not contain the expected Wasm loading block")

encoded = base64.b64encode(wasm_path.read_bytes()).decode("ascii")
new = f"""    const WASM_BASE64 = '{encoded}';
    async function load() {{
      const binary = atob(WASM_BASE64);
      const bytes = new Uint8Array(binary.length);
      for (let i = 0; i < binary.length; i++) {{
        bytes[i] = binary.charCodeAt(i);
      }}
"""
output_path.parent.mkdir(parents=True, exist_ok=True)
output_path.write_text(template.replace(old, new, 1), encoding="utf-8")
print(f"wrote {output_path} ({len(encoded)} base64 characters)")
