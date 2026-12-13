#!/usr/bin/env python3
"""Development-only: collects bottom-screen dashboard material from the game's CPKs into a folder outside the repo.

    python tools/dash_assets.py OUTDIR DRACRO.CPK DRACRO_CK.CPK

Writes OUTDIR/text/<sheet>.json (Korean message sheets, record index = ID) and OUTDIR/png/<pack>/<texture>.png
(manual pages, Interface/Menu atlases, treasure art, item packs)."""
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'scripts' / 'prompts'))
sys.path.insert(0, str(ROOT / 'scripts' / 'localization'))
import cpk_extract as cx  # noqa: E402
import fms  # noqa: E402
import ftex  # noqa: E402

PACKS = re.compile(r'^(other/(KR_manual_\d+|treasure_art\d+)|stage/(Interface|Menu|Rune\d+)|player/(PlayerItem|UseItem)\d+'
                   r'|character/(PickUpItem|TreasureBox)\d+|stage/E_Item\d+)\.ftx$', re.I)


def main(out, *archives):
    out = Path(out)
    for path in archives:
        cpk = cx.Cpk(path)
        for entry in cpk.entries:
            name = entry[0]
            if re.match(r'^msgsheet/.*_KR\.fms$', name) or name in ('msgsheet/CustomItem.fms',):
                try:
                    recs = fms.parse(cpk.read(entry)).records
                except ValueError as e:
                    print('skip', name, e)
                    continue
                dst = out / 'text' / (Path(name).stem + '.json')
                dst.parent.mkdir(parents=True, exist_ok=True)
                dst.write_text(json.dumps(recs, ensure_ascii=False, indent=0), encoding='utf-8')
                print(name, len(recs))
            elif PACKS.match(name):
                dst = out / 'png' / Path(name).stem
                if dst.exists() and any(dst.iterdir()):
                    continue
                blob = cpk.read(entry)
                try:
                    texs = ftex.textures(blob)
                except Exception as e:  # noqa: BLE001
                    print('skip', name, e)
                    continue
                dst.mkdir(parents=True, exist_ok=True)
                for t in texs:
                    ftex.decode(blob, t).save(dst / (t['name'].replace('.gnf', '') + '.png'))
                print(name, len(texs), 'textures', flush=True)


if __name__ == '__main__':
    main(*sys.argv[1:])
