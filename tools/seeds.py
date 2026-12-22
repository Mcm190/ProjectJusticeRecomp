#!/usr/bin/env python3
"""Classify a run's untranslated call targets and seed the real holes.

    tools/seeds.py REPORT.log... [--write]

An address inside no translated function is a hole: --write adds it to [functions] extra in
game/projectjustice.toml. One inside a function is listed but never seeded, because a seed there
truncates the function around it (dreamcomp/engine/docs/per-game-bring-up.md, step 4).
"""
import json, re, sys, bisect, pathlib
R = pathlib.Path(__file__).resolve().parent.parent
write = '--write' in sys.argv
logs = [a for a in sys.argv[1:] if not a.startswith('--')]
want = set()
for l in logs:
    t = open(l, errors='replace').read()
    m = re.search(r'untranslated call targets: \d+\n((?:0x[0-9a-f]+ r4 x\d+\n)*)', t)
    if m:
        want |= {int(x, 16) & 0x1FFFFFFF for x in re.findall(r'^(0x[0-9a-f]+)', m[1], re.M)}
d = json.load(open(R / 'build/game/gen/projectjustice.functions.json'))
d = d if isinstance(d, list) else d['functions']
fns = sorted((int(f['entry'], 16), int(f['end'], 16)) for f in d)
holes, inside, low = [], [], []
for a in sorted(want):
    if a < 0x0C010000:
        low.append(a)
        continue
    c = [f for f in fns if f[0] <= a < f[1]]
    (inside if c else holes).append((a, c))
p = R / 'game/projectjustice.toml'
s = p.read_text()
m = re.search(r'extra = \[(.*?)\]', s, re.S)
have = {int(x, 16) for x in re.findall(r'0x[0-9A-Fa-f]+', m[1])}
new = sorted(have | {a for a, _ in holes})
print('holes', len(holes), 'new', len(set(new) - have), [hex(a) for a, _ in holes][:60])
print('inside a function:', [(hex(a), [tuple(map(hex, f)) for f in c][:2]) for a, c in inside])
if low: print('below the image (relocations):', [hex(a) for a in low])
if write:
    rows = [', '.join('0x%08X' % a for a in new[i:i + 8]) for i in range(0, len(new), 8)]
    p.write_text(s[:m.start()] + 'extra = [\n  ' + ',\n  '.join(rows) + (',\n' if rows else '') + ']' + s[m.end():])
