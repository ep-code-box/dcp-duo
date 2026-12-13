#!/usr/bin/env python3
"""Pack original Menu sprites for the Android dashboard; all game inputs/outputs stay outside this repository.

python tools/dashboard_skin.py ../dcp-android-assets /tmp/dcp-dashboard-skin

Reads raw/stage/Menu.mbs and the already unpacked dash/png/Menu/*.png (or png/Menu/*.png).
Writes ui/6_menu_skin.png. Fixed atlas regions match gpu/shim/dcp_dash.cpp.
"""
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image

from dish_atlas import Mbs

ROOT = Path(__file__).resolve().parents[1]


def build(assets, destination):
    assets, destination = Path(assets).resolve(), Path(destination).resolve()
    if assets.is_relative_to(ROOT) or destination.is_relative_to(ROOT):
        raise ValueError('Game assets and generated PNGs must stay outside the repository')
    pages = assets / 'dash/png/Menu'
    if not pages.exists():
        pages = assets / 'png/Menu'
    bank = Mbs.__new__(Mbs)
    bank.d = data = (assets / 'raw/stage/Menu.mbs').read_bytes()
    if data[:4] != b'FMBS':
        raise ValueError('Menu.mbs is not FMBS')
    h = struct.unpack_from('<13Q', data, 0xa0)
    bank.uv, bank.pos, bank.parts, bank.sets, bank.keys, bank.anims, bank.tracks = (
        h[3], h[4], h[6], h[8], h[10], h[11], h[12])
    bank.anim = {}
    for i in range(struct.unpack_from('<H', data, 0x64)[0]):
        offset = bank.anims + i * 48
        name = data[offset + 16:offset + 40].split(b'\0')[0].decode('ascii', 'replace')
        bank.anim[name] = struct.unpack_from('<HH', data, offset + 40)
    bank.pages = {int(f.stem.split('_arranged0')[1][0]): Image.open(f).convert('RGBA')
                  for f in pages.glob('Menu_arranged*.png')}

    def sprite(name):
        index = bank.first_set(name)
        im = bank.render(index, bank.bbox(index))
        # Mbs.render returns premultiplied colors; Android's texture path expects straight RGBA.
        pixels = np.array(im, dtype=np.float32)
        alpha = pixels[..., 3:4] / 255
        pixels[..., :3] /= np.maximum(alpha, 1 / 255)
        return Image.fromarray(pixels.clip(0, 255).astype(np.uint8))

    atlas = Image.new('RGBA', (2048, 2048))

    def put(im, box):
        x, y, w, h = box
        im = im.resize((w, h), Image.Resampling.LANCZOS)
        atlas.paste(im, (x, y))

    put(sprite('TownMenu'), (0, 0, 1280, 960))
    put(sprite('TOWER_GROUND'), (1280, 0, 256, 112))
    # The inn's actual wooden menu nameplate, without its hanging guild banner.
    sign = np.array(sprite('INN_1').crop((0, 264, 442, 315)))
    # The silver banner cords cross above the sign in the composed inn menu; they are separate decoration.
    neutral = (sign[..., :3].max(axis=2).astype(int) - sign[..., :3].min(axis=2)) < 12
    sign[..., 3][neutral & (sign[..., 0] > 60)] = 0
    put(Image.fromarray(sign), (1280, 224, 442, 64))
    props = Image.open(pages / 'Menu_arranged036.png').convert('RGBA')
    # Coordinates in the original 4096 x 2048 prop atlas: chest, food still life, open book.
    for crop, box in [((740, 1510, 1810, 1825), (0, 1024, 280, 180)),
                      ((930, 0, 1840, 570), (320, 1024, 280, 180)),
                      ((0, 0, 930, 640), (640, 1024, 280, 180))]:
        im = props.crop(crop)
        im = im.crop(im.getbbox())
        im.thumbnail((box[2], box[3]), Image.Resampling.LANCZOS)
        atlas.paste(im, (box[0] + (box[2] - im.width) // 2, box[1] + (box[3] - im.height) // 2))
    # The Adventurers' Guild emblem (party members) for the Online tab, from the 2048 x 2048 guild sign page.
    guild = Image.open(pages / 'Menu_arranged014.png').convert('RGBA').crop((975, 495, 1405, 915))
    guild = guild.crop(guild.getbbox())
    guild.thumbnail((280, 180), Image.Resampling.LANCZOS)
    atlas.paste(guild, (960 + (280 - guild.width) // 2, 1024 + (180 - guild.height) // 2))
    highlight = sprite('F_GUILD_CURSOR')
    # Keep the continuous selection glow, excluding the animation's detached trailing sparks.
    pixels = np.array(highlight)
    solid = (pixels[..., 3] > 128) & (pixels[..., :3].min(axis=2) > 180)
    columns = np.flatnonzero(solid.sum(axis=0) > highlight.height * 0.2)
    if not len(columns):
        raise ValueError('Guild selection highlight was not found')
    highlight = highlight.crop((max(0, int(columns[0]) - 8), 0,
                                min(highlight.width, int(columns[-1]) + 9), highlight.height))
    put(highlight, (1280, 352, 512, 64))
    target = destination / 'ui/6_menu_skin.png'
    target.parent.mkdir(parents=True, exist_ok=True)
    atlas.save(target, optimize=True)
    print(target)


if __name__ == '__main__':
    build(*sys.argv[1:])
