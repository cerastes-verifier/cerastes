"""The weakening sample (bound-widened, guard-true) of the briefing's item 3: by kind of row (map category, message folded), at least ten each
where the kind has them, weakening ones first (bound-widened in a consequent: the row checks less), spread over the files.  Writes sample.json."""
import collections, glob, json, os, pathlib, re, sys

M = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(M))
import driver as d  # noqa: E402

N = 10
files = sorted(os.path.basename(p).rsplit('.', 2)[0] for p in glob.glob(str(M / 'vpr/tests/memory/negative/*.vpr')))
files = sorted(set(files))
OUT = 'sample'
if '--c5' in sys.argv:
    OUT = 'sample_c5'
    files = [f for f in files if re.match(r'(forall|pure)_(global_contract|global_quantified|list_steps)', f) and f.endswith(('wrong.c', 'main.c'))]
    N = 30
if '--c6' in sys.argv:
    OUT = 'sample_c6'
    files = [f for f in files if re.match(r'(forall|pure)_(member|range_beside)', f) and f.endswith(('wrong.c', 'limit.c', 'loop.c'))]
    N = 10


def direction(case, mut):
    """'weaker' when the changed operand stands in the consequent (or in a row with no `==>`); else 'stronger' (antecedent, or guard-true)."""
    if mut.cls == 'guard-true':
        return 'stronger'
    old = case.lines[mut.line - 1]
    new = mut.edits[mut.line]
    i = next(k for k in range(min(len(old), len(new))) if old[k] != new[k])
    ind, kw, body = d.vm.CHECK_LINE_RE.match(old).groups()
    start = len(old) - len(body)
    qh = d.vm.quantifier_header(body)
    arrows = [a for a in d.vm.top_level(body, '==>') if a >= qh]
    return 'stronger' if arrows and i - start <= arrows[-1] else 'weaker'


groups = collections.defaultdict(list)
for name in files:
    case = d.load(name)
    if case is None:
        continue
    for _n, _i, mut in d.mutants(name, d.WEAK):
        cat, msg, _c = d.message(case, mut.line)
        groups[(cat, msg)].append((name, mut, direction(case, mut)))

picked = []
for k, ms in sorted(groups.items()):
    byfile = collections.Counter()
    keyed = []
    for i, (name, mut, dr) in enumerate(ms):
        byfile[(name, dr)] += 1
        keyed.append((dr != 'weaker', byfile[(name, dr)], i, name, mut, dr))
    keyed.sort(key=lambda x: x[:3])
    take = keyed[:N]
    picked += [(name, mut.cls, mut.line, mut.desc, dr, list(k)) for _a, _b, _i, name, mut, dr in take]
    print(f'{len(ms):4d} total, {sum(x[2] == "weaker" for x in ms):4d} weaker, {len(take):2d} taken | {k[0]} | {k[1][:100]}')
print('kinds', len(groups), 'sample', len(picked), 'weaker', sum(p[4] == 'weaker' for p in picked))
# one kind after the other in turns, the weaker ones first, so that a cut run holds every kind
turn = collections.Counter()
order = []
for p in picked:
    turn[tuple(p[5])] += 1
    order.append((p[4] != 'weaker', turn[tuple(p[5])], p))
order.sort(key=lambda x: x[:2])
(M / f'{OUT}.json').write_text(json.dumps([p[:4] for _a, _b, p in order]))
(M / f'{OUT}_dir.json').write_text(json.dumps([p for _a, _b, p in order]))
