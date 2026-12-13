#!/usr/bin/env python3
"""Extract original rune glyphs and research-record text for the dashboard.

python tools/rune_atlas.py ASSETS OUTPUT ITEM_ROOT

ASSETS contains raw/stage/Interface.mbs, png/Interface/*.png and
 dash/text/SystemMsg_KR.json. OUTPUT must be outside the repository.
Produces ui/7_runes.png (26 glyphs + 6 stones, 128px, 8 columns) and text/RuneWords.tsv.
The word order is the native combination-table order, not the research menu order.
"""
import json
import re
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image
from dish_atlas import Mbs

ROOT = Path(__file__).resolve().parents[1]
WORDS = ('LFS', 'SFC', 'TSK', 'DBG', 'THF', 'DSB', 'PAD', 'TPI', 'SOD', 'TEB', 'ECG',
         'EIS', 'TTF', 'CSW', 'SBS', 'PTF', 'OTS', 'DIE', 'SOL', 'GWS', 'RMZ')
CELL, COLS = 128, 8


def build(assets, output, items):
    assets, output = Path(assets).resolve(), Path(output).resolve()
    if assets.is_relative_to(ROOT) or output.is_relative_to(ROOT):
        raise ValueError('Keep game inputs and generated art outside the repository')
    bank = Mbs.__new__(Mbs)
    bank.d = data = (assets / 'raw/stage/Interface.mbs').read_bytes()
    if data[:4] != b'FMBS':
        raise ValueError('Interface.mbs is not FMBS')
    h = struct.unpack_from('<13Q', data, 0xa0)
    bank.uv, bank.pos, bank.parts, bank.sets, bank.keys, bank.anims, bank.tracks = (
        h[3], h[4], h[6], h[8], h[10], h[11], h[12])
    animations = {}
    for i in range(struct.unpack_from('<H', data, 0x64)[0]):
        o = bank.anims + i * 48
        name = data[o + 16:o + 40].split(b'\0')[0].decode('ascii', 'replace')
        animations[name] = struct.unpack_from('<HH', data, o + 40)
    track, count = animations['RUNE_ALPHABET']
    if count & 255 != 26:
        raise ValueError('Expected 26 native rune glyphs')
    bank.pages = {int(f.stem.split('_arranged0')[1][0]): Image.open(f).convert('RGBA')
                  for f in (assets / 'png/Interface').glob('Interface_arranged*.png')}
    atlas = Image.new('RGBA', (CELL * COLS, CELL * 4))
    # ITEM_ROOT/stage/UseItem00.{mbs,ftx} copied from the player bank.
    stones = Mbs(items, 'UseItem00')
    for i in range(32):
        if i < 26:
            key = struct.unpack_from('<H', data, bank.tracks + (track + i) * 24)[0]
            s = struct.unpack_from('<I', data, bank.keys + key * 32)[0]
            glyph = bank.render(s, bank.bbox(s))
        else:
            stone = stones.first_set('RuneStone_' + 'DESTRM'[i - 26])
            glyph = stones.render(stone, stones.bbox(stone))
        pixels = np.array(glyph, dtype=np.float32)
        pixels[..., :3] /= np.maximum(pixels[..., 3:4] / 255, 1 / 255)
        glyph = Image.fromarray(pixels.clip(0, 255).astype(np.uint8))
        bounds = glyph.getbbox()
        if not bounds:
            raise ValueError(f'Empty rune glyph {i}')
        glyph = glyph.crop(bounds)
        scale = min((CELL - 24) / glyph.width, (CELL - 24) / glyph.height)
        glyph = glyph.resize((round(glyph.width * scale), round(glyph.height * scale)), Image.Resampling.LANCZOS)
        atlas.paste(glyph, ((i % COLS) * CELL + (CELL - glyph.width) // 2,
                            (i // COLS) * CELL + (CELL - glyph.height) // 2))
    (output / 'ui').mkdir(parents=True, exist_ok=True)
    (output / 'text').mkdir(parents=True, exist_ok=True)
    atlas.save(output / 'ui/7_runes.png', optimize=True)
    messages = json.loads((assets / 'dash/text/SystemMsg_KR.json').read_text())
    records = {}
    for i in range(23):
        name, effect = messages[1564 + i], messages[1587 + i]
        initials = ''.join(word[0] for word in re.findall(r'[A-Za-z\']+', name))
        records[initials] = (name, effect.replace('##(LP)', 'LP'))
    lines = ['\t'.join(records[word]) for word in WORDS]
    (output / 'text/RuneWords.tsv').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    print(f'{output}: 26 glyphs, 6 stones, {len(lines)} research records')


if __name__ == '__main__':
    build(*sys.argv[1:])
