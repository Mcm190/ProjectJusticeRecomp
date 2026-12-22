#!/usr/bin/env python3
"""Coverage bot: headless runs with scripted menu entry and random fight inputs, in parallel.

    tools/monkey.py [--runs 8] [--frames 16000] [--seed 0] [--exe FILE] [--gamecode DIR] [--out DIR]

Run i picks the i-th entry of PLAY MODE SELECT, then mashes. Feed the logs to tools/seeds.py.
With --exe on a DREAM_DEV_INTERPRETER=OFF build any gap in the translation is a fault (exit 1).
"""
import argparse, json, pathlib, random, subprocess, tempfile, re, sys
from concurrent.futures import ThreadPoolExecutor
R = pathlib.Path(__file__).resolve().parent.parent
a = argparse.ArgumentParser(); a.add_argument('--runs', type=int, default=8); a.add_argument('--frames', type=int, default=16000)
a.add_argument('--seed', type=int, default=0); a.add_argument('--exe', default=str(R / 'build/game/ProjectJusticeRecomp'))
a.add_argument('--out', default=str(R / 'local/monkey')); a.add_argument('--jobs', type=int, default=8); a.add_argument('--print-press', type=int)
a.add_argument('--gamecode', help='gamecode folder of a finished setup, for the player build (its --prepare --data DIR)')
o = a.parse_args(); disc = json.load(open(R / '.dreamcomp/local.json'))['disc']

def press(i):
    rnd = random.Random(o.seed * 1000 + i)
    ev = ['start@600', 'start@900', 'start@1200']
    f = 1330
    for _ in range(i % 8):
        ev.append(f'down@{f}'); f += 24
    f = max(f + 40, 1560)
    while f < o.frames:
        # Mostly attacks and directions; A often enough to walk menus, start now and then.
        b = rnd.choices(['a', 'b', 'x', 'y', 'left', 'right', 'up', 'down', 'start'], [9, 5, 7, 7, 4, 7, 2, 2, 1 if f < 4000 else .15])[0]
        ev.append(f'{b}@{f}'); f += rnd.randint(9, 26)
    return ','.join(ev)

if o.print_press is not None:
    print(press(o.print_press)); sys.exit()
o.exe = str(pathlib.Path(o.exe).resolve())
out = pathlib.Path(o.out).resolve(); out.mkdir(parents=True, exist_ok=True)

def run(i):
    log = out / f'seed{o.seed}_run{i}.log'
    with tempfile.TemporaryDirectory() as t, open(log, 'w') as l:
        if o.gamecode: pathlib.Path(t, 'gamecode').symlink_to(pathlib.Path(o.gamecode).resolve())
        rc = subprocess.run([o.exe, '--config', str(R / 'game/projectjustice.toml'), '--disc', disc, '--rtc-seed', '1000000', '--no-audio', '--unthrottled',
                             '--vmu', t + '/vmu.bin', '--settings', t + '/settings.ini', '--max-frames', str(o.frames), '--press', press(i)], cwd=t, stdout=l, stderr=l).returncode
    t = open(log, errors='replace').read()
    g = lambda p: (re.search(p, t) or [None, '?'])[1]
    return f'run {i}: rc {rc} stop {g(r"stop: (.*)")} | fault {g(r"fault: (.*)")[:90]} | untranslated {g(r"untranslated call targets: (.*)")} unmapped {g(r"unmapped memory accesses: (.*)")} | {g(r"host: (.*)")}', rc

with ThreadPoolExecutor(o.jobs) as ex:
    res = list(ex.map(run, range(o.runs)))
print('\n'.join(r[0] for r in res)); sys.exit(any(r[1] for r in res))
