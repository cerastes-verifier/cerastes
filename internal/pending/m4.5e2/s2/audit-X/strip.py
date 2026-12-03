#!/usr/bin/env python3
# strip.py <file.vpr> ...: emulate the baseline (3d50a84a) for a kept Viper program of the snapshot: remove the Part X rows
# (the map rows whose message holds the phrase), the bindings `b__<n> := ...` and their declarations; run Silicon as the driver
# does on the result and print each error with the ORIGINAL vpr line and its map row (category, C line, message).
import os, re, subprocess, sys
PHRASE = 'which may point outside the structures this function holds'
env = os.environ
for vpr in sys.argv[1:]:
    lines = open(vpr).read().split('\n')
    rows = [l.split('\t') for l in open(vpr + '.map').read().split('\n') if l]
    xl = {int(r[0]) for r in rows if PHRASE in r[6]}
    keep = []
    nbind = 0
    for i, t in enumerate(lines, 1):
        if i in xl:
            continue
        if re.match(r'\s*b__\d+ := ', t) or re.match(r'\s*var b__\d+: Ref\s*$', t):
            nbind += 1
            continue
        keep.append((i, t))
    out = vpr[:-4] + '.base.vpr'
    open(out, 'w').write('\n'.join(t for _, t in keep))
    cmd = ['timeout', '600', env['CERASTES_JAVA'], '-Xss128m', '-jar', env['SILICON_JAR'], '--z3Exe', env['Z3_EXE'],
           '--numberOfErrorsToReport', '0', '--numberOfParallelVerifiers', '4', out]
    r = subprocess.run(cmd, capture_output=True, text=True)
    print('### BASE-EMULATION %s: removed %d Part X rows, %d binding lines; silicon exit=%d' % (os.path.basename(vpr), len(xl), nbind, r.returncode))
    seen = False
    for l in r.stdout.split('\n'):
        m = re.search(r'@(\d+)\.\d+', l)
        if not m:
            if 'No errors' in l or 'error' in l.lower():
                print('   | ' + l[:200])
            continue
        seen = True
        new = int(m.group(1))
        orig = keep[new - 1][0]
        hit = [x for x in rows if int(x[0]) == orig]
        what = '; '.join('%s C-line %s: %s' % (x[2], x[4], x[6][:150]) for x in hit) or 'NO MAP ROW'
        print('   orig vpr L%d: %s' % (orig, what))
        print('       silicon: ' + l.strip()[:230])
    if r.stderr.strip():
        print('   stderr: ' + r.stderr.strip()[:300])
