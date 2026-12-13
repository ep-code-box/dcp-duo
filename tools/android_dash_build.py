#!/usr/bin/env python3
"""Makes every picture and text the Android bottom-screen dashboard uses from your own copy of the game.

    python3 tools/android_dash_build.py GAME_DIR WORK_DIR
    DCP_RUNE_UI=WORK_DIR/apk android/build-apk.sh

GAME_DIR holds the game's DRACRO.CPK and DRACRO_CK.CPK (its app0 folder). WORK_DIR is where the extracted game data and
the results go; it must be outside this repository, which never holds game data. The results are:

    WORK_DIR/apk/ui/6_menu_skin.png, ui/7_runes.png, text/RuneWords.tsv   packed into the APK by android/build-apk.sh
    WORK_DIR/apk/cache/...                                                 also packed; copied to files/dash_cache on start

so the APK alone carries the dashboard. Each step is skipped when its output is already there; delete WORK_DIR to start over.
"""
import json
import shutil
import subprocess
import sys
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
TOOLS = ROOT / 'tools'

# Crops of the Interface atlas page 2 (Interface_arranged022.png): x, y, width, height.
ORNAMENTS = {'2_divider': (530, 1448, 713, 56), '3_ribbon': (530, 530, 788, 224)}
MANUAL_SIZE = (1280, 720)


def run(*args):
    print('+', ' '.join(str(a) for a in args), flush=True)
    subprocess.run([sys.executable, *map(str, args)], check=True)


def done(path):
    return Path(path).exists()


def build(game, work):
    game, work = Path(game).resolve(), Path(work).resolve()
    if work.is_relative_to(ROOT):
        raise SystemExit('WORK_DIR must be outside the repository: it holds game data')
    cpk, ck = game / 'DRACRO.CPK', game / 'DRACRO_CK.CPK'
    for f in (cpk, ck):
        if not f.is_file():
            raise SystemExit(f'{f} not found: GAME_DIR is the folder with DRACRO.CPK and DRACRO_CK.CPK')

    # 1. Korean message sheets and the texture pages (manual, Interface, Menu, item icons) as PNG.
    dash = work / 'dash'
    if not done(dash / 'png/Interface') or not done(dash / 'text/ItemList_KR.json'):
        run(TOOLS / 'dash_assets.py', dash, cpk, ck)
    # 2. Raw sprite banks and the Korean font.
    raw = work / 'raw'
    if not done(raw / 'stage/camp_common00.ftx'):
        run(TOOLS / 'cpk_extract.py', 'extract', cpk, raw, 'stage/Menu.', 'stage/Interface.', 'stage/camp_', 'player/UseItem00.')
    if not done(raw / 'other/FOTK-YDParansaeM.OTF'):
        run(TOOLS / 'cpk_extract.py', 'extract', ck, raw, 'other/FOTK-YDParansaeM.OTF')
    # The tools read ASSETS/raw/stage, ASSETS/png/Interface, ASSETS/dash/png/Menu and ASSETS/dash/text.
    if not (work / 'png').exists():
        (work / 'png').symlink_to(dash / 'png')
    items = work / 'items/stage'
    items.mkdir(parents=True, exist_ok=True)
    for ext in ('mbs', 'ftx'):
        if not done(items / f'UseItem00.{ext}'):
            shutil.copy(raw / f'player/UseItem00.{ext}', items / f'UseItem00.{ext}')

    apk = work / 'apk'
    cache = apk / 'cache'
    # 3. Pictures the APK carries itself.
    if not done(apk / 'ui/7_runes.png'):
        run(TOOLS / 'rune_atlas.py', work, apk, work / 'items')
    if not done(apk / 'ui/6_menu_skin.png'):
        run(TOOLS / 'dashboard_skin.py', work, apk)
    # 4. The files the dashboard reads from files/dash_cache.
    if not done(cache / 'ui/5_dishes.png'):
        run(TOOLS / 'dish_atlas.py', raw, work / 'dishes')
        (cache / 'ui').mkdir(parents=True, exist_ok=True)
        shutil.copy(work / 'dishes/ui/5_dishes.png', cache / 'ui/5_dishes.png')
    page = Image.open(dash / 'png/Interface/Interface_arranged022.png').convert('RGBA')
    for name, (x, y, w, h) in ORNAMENTS.items():
        page.crop((x, y, x + w, y + h)).save(cache / f'ui/{name}.png', optimize=True)
    text = cache / 'text'
    text.mkdir(parents=True, exist_ok=True)
    names = json.loads((dash / 'text/ItemList_KR.json').read_text(encoding='utf-8'))
    (text / 'ItemList_KR.txt').write_text('\n'.join(names) + '\n', encoding='utf-8')
    (cache / 'fonts').mkdir(parents=True, exist_ok=True)
    shutil.copy(raw / 'other/FOTK-YDParansaeM.OTF', cache / 'fonts/game_kr.otf')
    manual = cache / 't3'
    manual.mkdir(parents=True, exist_ok=True)
    for i in range(10):
        pages = sorted((dash / f'png/KR_manual_{i + 1:03d}').glob('*.png'))
        if not pages:
            raise SystemExit(f'manual page {i + 1} missing in {dash}/png')
        im = Image.open(pages[0]).convert('RGB').resize(MANUAL_SIZE, Image.Resampling.LANCZOS)
        im.save(manual / f'{i:03d}.jpg', quality=90)
    print('done:', apk)
    print(f'next: DCP_RUNE_UI={apk} android/build-apk.sh')


if __name__ == '__main__':
    if len(sys.argv) != 3:
        raise SystemExit(__doc__)
    build(*sys.argv[1:])
