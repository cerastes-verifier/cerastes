#!/usr/bin/env python3
# usage: tc_sites.py <pin tree (F)> <tc diff copy of files: dir with patched sources> <log> [<log> ...]  -> TSV of the sites
# (file, pin line, col, tag, function, statement, builds).  Line numbers are mapped back to the pin's lines.
import sys, re, difflib, os
pin, tc, logs = sys.argv[1], sys.argv[2], sys.argv[3:]
W = re.compile(r'^(?:/home/\S*?/tc/src/)([\w.]+):(\d+):(\d+): warning: .*deprecated: (KW\w+)')
sites = {}
for log in logs:
    build = 'cerastes-fe' if 'cerastes' in os.path.basename(log) else 'cpfe/cpfe-cp'
    for line in open(log, encoding='latin-1'):
        m = W.match(line)
        if m:
            sites.setdefault((m[1], int(m[2]), int(m[3]), m[4]), set()).add(build)
cache = {}
def load(f):
    if f not in cache:
        a = open(os.path.join(pin, 'src', f), encoding='latin-1').read().split('\n')
        tcf = os.path.join(tc, f)
        b = open(tcf, encoding='latin-1').read().split('\n') if os.path.exists(tcf) else a
        mp = {}
        for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
            if tag in ('equal', 'replace'):
                for k in range(j2 - j1):
                    mp[j1 + k + 1] = i1 + min(k, max(i2 - i1 - 1, 0)) + 1
        cache[f] = (a, mp)
    return cache[f]
CLOSE = re.compile(r'^\}\s*[\w]*;?\s*/\*\s*([\w:~]+(?:operator\S+)?)\s*\*/|^\}\s+/\*\s*([^*]+?)\s*\*/')
INNER = re.compile(r'^  \}\s+/\*\s*([\w:~]+)\s*\*/')
KW = {'if', 'for', 'while', 'switch', 'else', 'do', 'case'}
def function_of(a, n):
    for i in range(n - 1, len(a)):
        m = CLOSE.match(a[i])
        if m:
            return (m[1] or m[2]).strip()
        m = INNER.match(a[i])
        if m and m[1] not in KW:
            return m[1]
    return '?'
def statement(a, n):
    i = n - 1
    s = i
    while s > 0:
        prev = a[s - 1].rstrip()
        cur = a[s].lstrip()
        if (not prev or prev.endswith((';', '{', '}', ':')) or prev.endswith('*/') or prev.lstrip().startswith('#')
                or cur.startswith(('if ', 'if(', '{'))):
            break
        s -= 1
    e = s
    depth = 0
    while e < len(a) - 1:
        code = re.sub(r'/\*.*?\*/', '', a[e])
        depth += code.count('(') - code.count(')')
        t = code.rstrip()
        if depth <= 0 and t.endswith((';', '{', '}')) and e >= i:
            break
        e += 1
    text = ' '.join(x.strip() for x in a[s:e + 1])
    text = re.sub(r'\s+', ' ', re.sub(r'/\*.*?\*/', '', text)).strip()
    return text[:220]
rows = {}
for (f, l, c, tag), builds in sites.items():
    a, mp = load(f)
    pl = mp.get(l, l)
    rows[(f, pl, c, tag)] = (function_of(a, pl), statement(a, pl), builds)
for k in sorted(rows):
    fn, st, builds = rows[k]
    print('\t'.join([k[0], str(k[1]), str(k[2]), k[3], fn, st, '+'.join(sorted(builds))]))
