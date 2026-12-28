#!/usr/bin/env python3
# tally.py: for every probe with a finished m1 run, each line marked "// <- " must carry an error or a note of an error; each line marked "control: verifies" must carry none
import re, sys, glob, os
P = os.path.dirname(os.path.abspath(__file__)) + '/p'
tot_w = tot_ok = tot_c = tot_cok = 0
bad = []
for src in sorted(glob.glob(P + '/*.c') + glob.glob(P + '/*.cpp')):
    base = src.rsplit('.', 1)[0]
    out = base + '.m1.out'
    log = base + '.m1.log'
    if not os.path.exists(out) or not os.path.exists(log):
        continue
    logt = open(log).read()
    m = re.search(r'rc=(\d+)', logt)
    if not m:
        continue
    rc = int(m.group(1))
    text = open(out).read()
    if 'did not finish' in text:
        print(f'{os.path.basename(src):12} rc={rc} TIMEOUT')
        continue
    if 'error #cerastes-' in text or re.search(r'error #\d+', text):
        print(f'{os.path.basename(src):12} rc={rc} REJECTED (not counted)')
        continue
    name = os.path.basename(src)
    flagged = set(int(x) for x in re.findall(re.escape(name) + r':(\d+): (?:error|note)', text))
    w = ok = c = cok = 0
    for n, line in enumerate(open(src), 1):
        if '// <- ' in line:
            w += 1
            if n in flagged:
                ok += 1
            else:
                bad.append(f'{name}:{n} UNFLAGGED wrong line: {line.strip()[:110]}')
        elif 'control: verifies' in line or 'control: still verifies' in line or '/* control */' in line:
            c += 1
            if n not in flagged:
                cok += 1
            else:
                bad.append(f'{name}:{n} control FLAGGED: {line.strip()[:110]}')
    internal = text.count('internal check')
    print(f'{name:12} rc={rc} wrong {ok}/{w} flagged, controls {cok}/{c} clean' + (f', INTERNAL x{internal}' if internal else ''))
    tot_w += w; tot_ok += ok; tot_c += c; tot_cok += cok
print(f'TOTAL wrong {tot_ok}/{tot_w} flagged; controls {tot_cok}/{tot_c} clean')
for b in bad:
    print(b)
