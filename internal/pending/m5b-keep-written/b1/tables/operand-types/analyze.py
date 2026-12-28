# analyze.py <outdir> <lang>: group the differences out of the cache files (works on a partial run too)
import os, sys, re, json, collections, glob
src = open(os.path.dirname(os.path.abspath(__file__)) + '/gen.py').read()
src = src.split('# ------------------------------------------------------------------ main')[0]
src = src.replace('OUT, FE, W = sys.argv[1], sys.argv[2], sys.argv[3]', 'OUT = FE = None; W = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written"')
OUTDIR, LANG = sys.argv[1], sys.argv[2]
sys.argv = ['x', 'a', 'b', 'c']
exec(src)
cands = candidates(LANG)
ops = operands(LANG)
res = collections.defaultdict(dict)
for f in glob.glob('%s/cache/*-%s[0-9]*.json' % (OUTDIR, LANG)):
    comp = os.path.basename(f).split('-')[0]
    for i, v in json.load(open(f)).items():
        res[int(i)][comp] = tuple(v) if isinstance(v, list) else v
rows = []
for i, (s, e) in enumerate(ops):
    r = res.get(i, {})
    if len(r) < 3:
        continue
    d = [describe(LANG, cands, r[c]) for c in ('fe', 'gcc', 'clang')]
    rows.append((i, s, e, d))
if os.path.exists('%s/realtype-%s.json' % (OUTDIR, LANG)):
    real = {int(k): v for k, v in json.load(open('%s/realtype-%s.json' % (OUTDIR, LANG))).items()}
    rows = [(i, s, e, ([re.sub(r'\{.*\}', '{%s}' % real[i], d[0], count=1)] + d[1:]) if i in real else d) for i, s, e, d in rows]
BITFIELDS = re.compile(r'\bg_(s|u|cs|vs|ps)(\.|->)(b1|ub1|b3|ub3|b16|b31|ub31|b32|ub32|l33|ul40|ll63|ull64|bc|bsc|buc|bsh|bush|bb|be|bes|bl8|ub)\b')
def parse(x):
    if x.startswith('REJECT'):
        return ('rej',)
    if x.startswith(('CRASH', 'HANG', 'NOVALUE', 'MISSING')):
        return (x.split(':')[0],)
    m = re.match(r'\{(.*)\} size=(\d+) align=(\d+) ?(.*)', x)
    return ('ok', m.group(1), int(m.group(2)), int(m.group(3)), m.group(4))
def unq(t):
    return re.sub(r'\b(const|volatile) ?', '', t).strip()
def relation(a, b):
    """how the front end's answer a differs from a compiler's b (both 'ok')"""
    if a[1:] == b[1:]:
        return 'same'
    if a[2] != b[2]:
        return 'SIZE'
    if a[3] != b[3]:
        return 'ALIGN'
    if a[1] == b[1]:
        return 'category'
    if unq(a[1]) == unq(b[1]):
        return 'qualifiers'
    return 'TYPE'
buckets = collections.defaultdict(list)
for i, s, e, d in rows:
    fe, g, c = (parse(x) for x in d)
    ok = [x for x in (fe, g, c) if x[0] == 'ok']
    if fe[0] == 'ok' and g[0] == 'ok' and c[0] == 'ok':
        if fe == g == c:
            continue
        key = ('all accept', 'fe/gcc ' + relation(fe, g), 'fe/clang ' + relation(fe, c), 'gcc/clang ' + relation(g, c))
    elif fe[0] == g[0] == c[0] == 'rej':
        continue
    else:
        acc = ['fe' if fe[0] == 'ok' else 'fe:' + fe[0], 'gcc' if g[0] == 'ok' else 'gcc:' + g[0], 'clang' if c[0] == 'ok' else 'clang:' + c[0]]
        rel = []
        if fe[0] == 'ok' and g[0] == 'ok':
            rel.append('fe/gcc ' + relation(fe, g))
        if fe[0] == 'ok' and c[0] == 'ok':
            rel.append('fe/clang ' + relation(fe, c))
        if g[0] == 'ok' and c[0] == 'ok' and fe[0] != 'ok':
            rel.append('gcc/clang ' + relation(g, c))
        key = (' '.join(acc),) + tuple(rel)
    cause = []
    if BITFIELDS.search(e):
        cause.append('bit-field')
    elif s.startswith('null'):
        cause.append('null-arm')
    elif re.search(r'\b(E[A-Z]\d|EBX|EWX|EMX|E_[a-z0-9]+|g_E_|g_EC|EC\d?::)', e):
        cause.append('enum')
    buckets[key + tuple(cause)].append((len(e), e, s, d))
