#!/usr/bin/env python3
# audit C-f phase A table: per probe and mode: the base binary's and e2-j45's class (R = rejected, exit 2; A = accepted: Viper written; other rc as is), the first diagnostic of each when rejected,
# whether the diagnostics agree (line numbers and count; the texts when both reject with the same wording), and whether the kept Viper is byte-identical.
import os, re, sys, filecmp
H = os.path.dirname(os.path.abspath(__file__))
A = os.path.join(H, 'A')
def read(p):
    try:
        return open(p, errors='replace').read()
    except OSError:
        return None
def rc(t):
    m = re.search(r'rc=(\d+)\s*$', t or '')
    return m.group(1) if m else '-'
def diags(t):
    out = []
    for line in (t or '').splitlines():
        m = re.match(r'"[^"]*", line (\d+): (?:error|catastrophic error|internal error)[^:]*: (.*)', line)
        if m:
            out.append((int(m.group(1)), m.group(2)))
            continue
        m = re.match(r'[^ ]*:(\d+): error: ([a-z-]+):', line)
        if m:
            out.append((int(m.group(1)), m.group(2)))
            continue
        if 'internal' in line.lower():
            out.append((0, 'INTERNAL ' + line[:100]))
    return out
def short(d):
    if not d:
        return ''
    t = d[0][1]
    tag = 'NEW' if 'cannot be applied to a pointer at an offset' in t else t[:58]
    return 'L%s %s' % (','.join(str(x[0]) for x in d), tag)
names = sorted(set(re.sub(r'\.(c23|c\+\+20)\.txt$', '', f) for f in os.listdir(A + '/out')))
pre = sys.argv[1:]
print('file | mode | base | now | Viper | base diagnostics | now diagnostics')
agree = differ = 0
for n in names:
    if pre and not any(n.startswith(p) for p in pre):
        continue
    for m in ('c23', 'c++20'):
        tn = read('%s/out/%s.%s.txt' % (A, n, m)); tb = read('%s/base-out/%s.%s.txt' % (A, n, m))
        if tn is None and tb is None:
            continue
        rn, rb = rc(tn), rc(tb)
        cn = 'R' if rn == '2' else ('A' if rn in ('0', '1', '3') and os.path.exists('%s/vpr/%s.%s.vpr' % (A, n, m)) else 'rc' + rn)
        cb = 'R' if rb == '2' else ('A' if rb in ('0', '1', '3') and os.path.exists('%s/base-vpr/%s.%s.vpr' % (A, n, m)) else 'rc' + rb)
        vp = '-'
        if cn == 'A' and cb == 'A':
            vp = 'same' if filecmp.cmp('%s/vpr/%s.%s.vpr' % (A, n, m), '%s/base-vpr/%s.%s.vpr' % (A, n, m), shallow=False) else 'DIFF'
        dn, db = diags(tn), diags(tb)
        if cn == 'A': dn = [d for d in dn if 'INTERNAL' in d[1]]
        if cb == 'A': db = [d for d in db if 'INTERNAL' in d[1]]
        ok = cn == cb and (cn != 'R' or [x[0] for x in dn] == [x[0] for x in db])
        agree += ok; differ += not ok
        print('%s | %s | %s | %s | %s | %s | %s%s' % (n, m, cb, cn, vp, short(db), short(dn), '' if ok else ' | <<< DIFFERS'))
print('agree', agree, 'differ', differ)
