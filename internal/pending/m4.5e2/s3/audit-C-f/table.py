#!/usr/bin/env python3
# audit C-f item 2: for every rerun probe of round C-e (x, b, h, d, w, n, p): file, mode, class (Q/N from C-e's classifier, for x and b), C-e's exit status (e2-j44), now (e2-j45),
# whether the WHOLE output is identical after the probe directory name is normalised, and the diagnostics now
import os, re, sys
W = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2'
E, F = W + '/audit-C-e', W + '/audit-C-f'
src = open(E + '/classify.py').read().split("rows, exc = [], []")[0]
src = src.replace("import os, re, sys", "import os, re")
exec(src)   # quantified_offset() of round C-e (read-only use of its source)
def norm(text):
    return re.sub(r'/home/[^ "\n:]*/audit-C-[a-z]/(?:[a-z0-9]+/)?', '<A>/', text)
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
            tag = 'NEW' if 'cannot be applied to a pointer at an offset' in t else ('GUARD' if 'instantiated at an application' in t else t[:60])
            out.append('L%s %s' % (m.group(1), tag))
            continue
        m = re.match(r'[^ ]*:(\d+): error: ([a-z-]+):', line)
        if m:
            out.append('L%s %s' % (m.group(1), m.group(2)))
            continue
        if 'internal error' in line or 'Internal error' in line or 'did not finish' in line:
            out.append('INTERNAL ' + norm(line)[:100])
        if re.match(r'.*verified \(', line) or line.startswith('verified'):
            out.append('verified')
    return '; '.join(out)
subs = sys.argv[1:] or ['x', 'b', 'h', 'd', 'w', 'n', 'p']
print('file | mode | class | C-e (j44) | now (j45) | whole output | diagnostics now')
tot = same = 0
cnt = {}
for sub in subs:
    for f in sorted(os.listdir(F + '/' + sub)):
        cls = '-'
        if sub in ('x', 'b'):
            cls = 'Q' if quantified_offset(open('%s/%s/%s' % (F, sub, f)).read())[1] else 'N'
        for m in ('c23', 'c++20'):
            now = read('%s/out/%s.%s.txt' % (F, f, m))
            old = read('%s/out/%s.%s.txt' % (E, f, m))
            if now is None and old is None:
                continue
            if now is None:
                print('%s | %s | %s | %s | NOT RERUN | - |' % (f, m, cls, rc_of(old)))
                continue
            s = '-' if old is None else ('same' if norm(old) == norm(now) else 'DIFF')
            tot += 1; same += s == 'same'
            key = (sub, cls, rc_of(old), rc_of(now), s)
            cnt[key] = cnt.get(key, 0) + 1
            print('%s | %s | %s | %s | %s | %s | %s' % (f, m, cls, rc_of(old), rc_of(now), s, diags(now)))
print('runs', tot, 'whole output identical', same)
for k in sorted(cnt):
    print('  dir %s class %s: C-e rc %s -> now rc %s, output %s: %d runs' % (k + (cnt[k],)))
