#!/usr/bin/env python3
# audit C-e: table.py [prefix ...] : file, mode, rc before (C-d on e2-j43; for b-probes also C-c on e2-j42) and now, the diagnostics now, and whether the whole output is
# identical to C-d's after the probe directory prefix is normalised.
import os, re, sys
W = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2'
E, D = W + '/audit-C-e', W + '/audit-C-d'
C = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/build/audit-C-c'
def norm(text):
    text = re.sub(r'/home/[^ "\n:]*/audit-C-[a-z]/(?:[a-z]+/)?', '<A>/', text)
    text = re.sub(r'/home/[^ "\n:]*/build/audit-C-c/(?:[a-z]+/)?', '<A>/', text)
    return text
def read(path):
    try:
        with open(path, errors='replace') as fh:
            return fh.read()
    except OSError:
        return None
def rc_of(text):
    if text is None:
        return '-'
    m = re.search(r'rc=(\d+)\s*$', text)
    return m.group(1) if m else '?'
def diags(text):
    out = []
    for line in text.splitlines():
        m = re.match(r'"[^"]*", line (\d+): (?:error|catastrophic error|internal error)[^:]*: (.*)', line)
        if m:
            t = m.group(2)
            tag = 'NEW' if 'cannot be applied to a pointer at an offset' in t else ('GUARD' if 'instantiated at an application' in t else t[:70])
            out.append('L%s %s' % (m.group(1), tag))
            continue
        m = re.match(r'[^ ]*:(\d+): error: ([a-z-]+):', line)
        if m:
            out.append('L%s %s' % (m.group(1), m.group(2)))
            continue
        if 'internal error' in line or 'Internal error' in line:
            out.append('INTERNAL ' + norm(line)[:110])
        if re.match(r'.*verified \(', line) or line.startswith('verified'):
            out.append('verified')
    return '; '.join(out)
names = sorted(set(f[:-len(m) - 5] for f in os.listdir(E + '/out') for m in ('c23', 'c++20') if f.endswith('.' + m + '.txt')))
pre = sys.argv[1:]
print('file | mode | C-c (j42) | C-d (j43) | now (j44) | same output as C-d | diagnostics now')
for n in names:
    if pre and not any(n.startswith(p) for p in pre):
        continue
    for m in ('c23', 'c++20'):
        now = read('%s/out/%s.%s.txt' % (E, n, m))
        if now is None:
            continue
        d = read('%s/out/%s.%s.txt' % (D, n, m))
        c = read('%s/out/%s.%s.txt' % (C, n, m))
        same = '-' if d is None else ('same' if norm(d) == norm(now) else 'DIFF')
        print('%s | %s | %s | %s | %s | %s | %s' % (n, m, rc_of(c), rc_of(d), rc_of(now), same, diags(now)))
