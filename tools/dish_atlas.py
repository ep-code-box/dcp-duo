#!/usr/bin/env python3
"""Development-only: renders the plated dish of every ingredient (frying pan and cooking pot) from the camp sprite banks
and packs them into the bottom-screen dashboard's dish atlas. Game data in, game data out: keep both outside the repo.

    python tools/cpk_extract.py extract DRACRO.CPK GAMEDIR stage/camp_
    python tools/dish_atlas.py GAMEDIR OUTDIR

Reads GAMEDIR/stage/camp_{a00,b00,c00,common00}.{mbs,ftx}; writes OUTDIR/dish/<item>_<pan|pot>.png (160 px high) and
OUTDIR/ui/5_dishes.png (10 x 7 cells of 192 x 160, cell = (item - 118) * 2 + variant), which the dashboard loads as
texture slot 5. docs/ANDROID_DASHBOARD.md describes the FMBS layout used here."""
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'scripts' / 'prompts'))
import ftex  # noqa: E402

# Ingredient code in the camp animation names -> item id (ItemList order, 118..152).
ITEMS = {'KSNK': 118, 'KMIR': 119, 'NUSG': 120, 'KRRT': 121, 'SSUO': 122, 'GIZA': 123, 'NSN': 124, 'OIST': 125,
         'MRGI': 126, 'BRKD': 127, 'RBST': 128, 'KRKN': 129, 'ENDM': 130, 'INSS': 131, 'MTRS': 132, 'KTMR': 133,
         'KUMR': 134, 'NKBT': 135, 'NNG': 136, 'NNZN': 137, 'HEBI': 138, 'HAPI': 139, 'ENK': 140, 'JGIM': 141,
         'MKND': 142, 'WAM': 143, 'OOGT': 144, 'KMG': 145, 'SSR': 146, 'DMN': 147, 'SRMM': 148, 'SOBT': 149,
         'WIBN': 150, 'RDRG': 151, 'TRNK': 152}
FIRST_ITEM, CELL_W, CELL_H, COLS = 118, 192, 160, 10
SHADOW_PART = 1501  # drawn subtractively by the game; left out


class Mbs:
    """One FMBS sprite bank: header offsets at 0xa0 (u64 each), see docs/ANDROID_DASHBOARD.md."""

    def __init__(self, game, camp):
        self.d = d = (Path(game) / 'stage' / (camp + '.mbs')).read_bytes()
        if d[:4] != b'FMBS':
            raise ValueError(camp + '.mbs is not FMBS')
        h = struct.unpack_from('<13Q', d, 0xa0)
        self.uv, self.pos, self.parts, self.sets, self.keys, self.anims, self.tracks = h[3], h[4], h[6], h[8], h[10], h[11], h[12]
        count = struct.unpack_from('<H', d, 0x64)[0]
        self.anim = {}
        for i in range(count):
            o = self.anims + i * 0x30
            name = d[o + 0x10:o + 0x28].split(b'\0')[0].decode('ascii', 'replace')
            self.anim[name] = struct.unpack_from('<HH', d, o + 0x28)
        blob = (Path(game) / 'stage' / (camp + '.ftx')).read_bytes()
        self.pages = {}
        for t in ftex.textures(blob):
            name = t['name'].replace('.gnf', '')
            if '_arranged0' in name:
                self.pages[int(name.split('_arranged0')[1][0])] = ftex.decode(blob, t).convert('RGBA')

    def first_set(self, name):
        track, _ = self.anim[name]
        key = struct.unpack_from('<H', self.d, self.tracks + track * 0x18)[0]
        return struct.unpack_from('<I', self.d, self.keys + key * 0x20)[0]

    def bbox(self, s):
        return struct.unpack_from('<4f', self.d, self.sets + s * 0x1c)

    def render(self, s, box):
        d = self.d
        first, _, count = struct.unpack_from('<IHH', d, self.sets + s * 0x1c + 16)
        x0, y0, x1, y1 = box
        w, h = int(x1 - x0) + 2, int(y1 - y0) + 2
        out = np.zeros((h, w, 4), np.float32)
        for p in range(first, first + count):
            part_id, _, _, page, _, uv_quad, _, pos_quad = struct.unpack_from('<IBBHHHHH', d, self.parts + p * 16)
            image = self.pages.get(page >> 8)
            if part_id == SHADOW_PART or image is None:
                continue
            iw, ih = image.size
            uv = [struct.unpack_from('<2f', d, self.uv + 8 * (6 * uv_quad + j)) for j in range(1, 5)]
            ps = [struct.unpack_from('<2f', d, self.pos + 8 * (6 * pos_quad + j)) for j in range(1, 5)]
            dst = np.array([[px - x0, py - y0, 1] for px, py in ps[:3]])
            src = np.array([[u * iw, v * ih] for u, v in uv[:3]])
            m = np.linalg.solve(dst, src)
            layer = image.transform((w, h), Image.AFFINE, (m[0, 0], m[1, 0], m[2, 0], m[0, 1], m[1, 1], m[2, 1]), Image.BILINEAR)
            mask = Image.new('L', (w, h), 0)
            ImageDraw.Draw(mask).polygon([(px - x0, py - y0) for px, py in ps], fill=255)
            a = np.asarray(layer, np.float32) / 255
            a[..., 3:] *= np.asarray(mask, np.float32)[..., None] / 255
            al = a[..., 3:]
            out[..., :3] = a[..., :3] * al + out[..., :3] * (1 - al)
            out[..., 3:] = al + out[..., 3:] * (1 - al)
        return Image.fromarray((out * 255).clip(0, 255).astype(np.uint8), 'RGBA')


def plated(common, bank, anim):
    """The plate's back, the dish, the plate's front: all three share the slot's origin."""
    back, front = common.first_set('DISHUP_IDLE_DISH1_1'), common.first_set('DISHUP_IDLE_DISH1_2')
    food = bank.first_set(anim)
    boxes = [common.bbox(back), common.bbox(front), bank.bbox(food)]
    box = (min(b[0] for b in boxes), min(b[1] for b in boxes), max(b[2] for b in boxes), max(b[3] for b in boxes))
    image = common.render(back, box)
    image.alpha_composite(bank.render(food, box))
    image.alpha_composite(common.render(front, box))
    return image.crop(image.getbbox())


def main(game, out):
    out = Path(out)
    (out / 'dish').mkdir(parents=True, exist_ok=True)
    (out / 'ui').mkdir(parents=True, exist_ok=True)
    common = Mbs(game, 'camp_common00')
    done = {}
    for camp in ('camp_a00', 'camp_b00', 'camp_c00'):
        bank = Mbs(game, camp)
        for anim in bank.anim:
            if not anim.startswith('S5_DISHUP_'):
                continue
            kind, code = anim[len('S5_DISHUP_'):].split('_', 1)
            code = code.strip('_')
            if code not in ITEMS or (code, kind) in done:
                continue
            image = plated(common, bank, anim)
            image = image.resize((round(image.size[0] * CELL_H / image.size[1]), CELL_H), Image.LANCZOS)
            path = out / 'dish' / ('%d_%s.png' % (ITEMS[code], kind.lower()))
            image.save(path)
            done[(code, kind)] = path
            print(path.name, flush=True)
    missing = [(c, k) for c in ITEMS for k in ('PAN', 'POT') if (c, k) not in done]
    if missing:
        print('missing', missing)
    atlas = Image.new('RGBA', (CELL_W * COLS, CELL_H * 7), (0, 0, 0, 0))
    for (code, kind), path in done.items():
        cell = (ITEMS[code] - FIRST_ITEM) * 2 + (kind == 'POT')
        image = Image.open(path)
        image.thumbnail((CELL_W, CELL_H), Image.LANCZOS)
        atlas.alpha_composite(image, ((cell % COLS) * CELL_W + (CELL_W - image.size[0]) // 2,
                                      (cell // COLS) * CELL_H + CELL_H - image.size[1]))
    atlas.save(out / 'ui' / '5_dishes.png', optimize=True)
    print('atlas', out / 'ui' / '5_dishes.png', len(done), 'dishes')
    return 1 if missing else 0


if __name__ == '__main__':
    if len(sys.argv) != 3:
        print(__doc__)
        sys.exit(2)
    sys.exit(main(*sys.argv[1:]))
