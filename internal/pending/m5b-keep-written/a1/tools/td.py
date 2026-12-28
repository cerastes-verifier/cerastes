#!/usr/bin/env python3
# usage: td.py <edg tree> <out.md>  -- T-D: the recordings of the six suites that display a constant (il_display), and among
# them those with a constant that could get a field that is not 0 (no `expr:` line, a literal-like kind).
import sys, os, re, collections
tree, out = sys.argv[1:3]
SUITES = ['changes', 'regressions', 'imported', 'edg', 'cwg', 'stdlib']
HEAD = re.compile(r'^(?:[\w-]+ )?constant(?:@(?:X+|[0-9a-fx]+)|#[0-9]+)')
LIT = re.compile(r'^kind:\s+(ck_integer|ck_float|ck_string|ck_address|ck_complex|ck_imaginary|ck_fixed_point)\b')
res = {}
for s in SUITES:
    for root, dirs, files in os.walk(os.path.join(tree, 'tests/tests', s)):
        dirs.sort()
        for f in sorted(files):
            if '.rto' not in root and not f.endswith(('.rto', '.txt', '.out')):
                continue
            p = os.path.join(root, f)
            text = open(p, encoding='latin-1').read().replace('\r\n', '\n')
            if '\nkind:' not in text:
                continue
            blocks = [b for b in text.split('\n\n') if re.search(HEAD.pattern, b, re.M)]
            nconst = sum(1 for b in blocks if re.search(r'^kind:\s+ck_', b, re.M))
            if not nconst:
                continue
            ncand = sum(1 for b in blocks if any(LIT.match(l) for l in b.split('\n')) and not re.search(r'^expr:', b, re.M))
            rel = os.path.relpath(p, tree)
            m = re.match(r'(.*?)/\.([^/]+)\.rto/', rel)
            test = (m[1] + '/' + m[2]) if m else rel
            res[rel] = (s, test, nconst, ncand)
c = collections.Counter(v[0] for v in res.values())
cand = {k: v for k, v in res.items() if v[3]}
with open(out, 'w') as o:
    o.write('# T-D: recordings of the six suites that show an il_display of a constant (pin 9a224d16f2)\n\n')
    o.write('Method: `S/tools/td.py` over the recording files (`.NAME.rto/*.txt`) of the six suites: a display block headed\n'
            '`... constant@ADDR` or `constant#N` with `kind: ck_...`.  "could change" = the file holds such a block with no `expr:` line and a kind that a\n'
            'literal, a zero of the front end\'s own or an address can have (an upper bound: not every such constant will get\n'
            'a field, e.g. a front-end-made size or index).  Not run: no suite was run with the field; `match_regex` tests on\n'
            'il_display output were not looked at (an added line changes them only if the regex spans it).\n\n')
    o.write('| suite | recording files with a constant | of those, could change | tests (.rto) with a constant | tests that could change |\n|---|---|---|---|---|\n')
    tot = [0, 0, 0, 0]
    for s in SUITES:
        a = [v for v in res.values() if v[0] == s]; b = [v for v in cand.values() if v[0] == s]
        row = [len(a), len(b), len({v[1] for v in a}), len({v[1] for v in b})]
        tot = [x + y for x, y in zip(tot, row)]
        o.write('| %s | %d | %d | %d | %d |\n' % (s, *row))
    o.write('| **total** | %d | %d | %d | %d |\n' % tuple(tot))
    o.write('\n## The files\n\n| recording | constants | could change |\n|---|---|---|\n')
    for k in sorted(res):
        o.write('| %s | %d | %s |\n' % (k, res[k][2], 'yes (%d)' % res[k][3] if res[k][3] else 'no'))
    print(tot)
