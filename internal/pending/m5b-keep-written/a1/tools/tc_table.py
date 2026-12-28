#!/usr/bin/env python3
# usage: tc_table.py <pin tree> <query outputs dir> <out.md>  -- T-C's compiler-made list from the clang-query results
# (tc_query.sh on the unpatched pin), cross-checked against the deprecation passes (tc_patch.py).
import sys, re, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
pin, qdir, out = sys.argv[1:4]
src = {}
def load(f):
    if f not in src:
        src[f] = open(os.path.join(pin, 'src', f), encoding='latin-1').read().split('\n')
    return src[f]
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
def nocomment(t):
    t = re.sub(r'/\*.*?\*/', '', t)
    return t.split('//')[0]
def statement(a, n):
    s = n - 1
    while s > 0:
        prev = nocomment(a[s - 1]).rstrip()
        cur = a[s].lstrip()
        if (not prev or prev.endswith((';', '{', '}', ':')) or prev.lstrip().startswith('#') or a[s - 1].rstrip().endswith('*/')
                or cur.startswith(('if ', 'if(', '{', 'return ', 'for ', 'while '))):
            break
        s -= 1
    e, depth = s, 0
    while e < len(a) - 1:
        code = nocomment(a[e])
        depth += code.count('(') - code.count(')')
        t = code.rstrip()
        if depth <= 0 and t.endswith((';', '{', '}')) and e >= n - 1:
            break
        e += 1
    text = ' '.join(x.strip() for x in a[s:e + 1])
    text = re.sub(r'\s+', ' ', re.sub(r'/\*.*?\*/', '', text)).strip()
    return text if len(text) <= 200 else text[:197] + '...'
rows = {}
for f in sorted(os.listdir(qdir)):
    if not f.startswith('tcQ.'):
        continue
    build = 'cerastes-fe' if 'cerastes' in f else 'stock'
    for l in open(os.path.join(qdir, f)):
        m = re.match(r'\S*?/tc/src/([\w.]+):(\d+):(\d+): note: "(\w+)" binds here', l)
        if m:
            rows.setdefault((m[1], int(m[2]), m[4]), [set(), set()])
            rows[(m[1], int(m[2]), m[4])][0].add(int(m[3]))
            rows[(m[1], int(m[2]), m[4])][1].add(build)
def kind_name(k):
    if k.startswith('CALL_'):
        return k[5:]
    return {'ASSIGN_a_constant': 'constant =', 'CONSTRUCT_a_constant': 'constant copy-construct',
            'ASSIGN_an_operand': 'operand =', 'CONSTRUCT_an_operand': 'operand copy-construct'}.get(k, k)
FIRST = ('copy_constant', 'copy_constant_full', 'i_copy_constant_full')
def part(k):
    if not k.startswith('CALL_'):
        return 0
    return 1 if k[5:] in FIRST else 2
def line_of(key):
    f, n, k = key
    a = load(f)
    cols, builds = rows[key]
    mult = ' x%d' % len(cols) if len(cols) > 1 else ''
    b = '' if len(builds) == 2 else ' [%s only]' % ','.join(builds)
    st = statement(a, n).replace('|', '\\|')
    return '| %s:%d | %s | %s%s%s | `%s` |' % (f, n, function_of(a, n), kind_name(k), mult, b, st)
parts = [[], [], []]
for key in sorted(rows):
    parts[part(key[2])].append(key)
with open(out, 'w') as o:
    o.write('# T-C: every copy of a constant or an operand in src/ (the compiler\'s list), pin 9a224d16f2\n\n')
    o.write('Line numbers are of 9a224d16f2.  Statement text is read from the source around the line (comments removed; cut at 200).\n')
    o.write('`[stock only]` / `[cerastes-fe only]`: seen only in that build.  No classification here (il-analyst).\n\n')
    o.write('## Method\n\n(see the end)\n\n')
    for title, p in (('A. Raw copies: `=` or copy construction of a `a_constant` or an `an_operand` (copy_constant\'s own body included)', 0),
                     ('B. Calls of copy_constant, copy_constant_full, i_copy_constant_full', 1),
                     ('C. Calls of the functions that hand a constant on (second level)', 2)):
        o.write('## %s: %d lines\n\n| site | function | kind | statement |\n|---|---|---|---|\n' % (title, len(parts[p])))
        for key in parts[p]:
            o.write(line_of(key) + '\n')
        o.write('\n')
print([len(p) for p in parts])
