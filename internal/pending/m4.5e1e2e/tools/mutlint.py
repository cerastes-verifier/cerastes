#!/usr/bin/env python3
"""mutlint.py <base scripts dir> <new scripts dir> <vpr> <name> <spec>...
Applies a mutation to the Viper text in memory and lints the result with the BASE and the NEW lint (nothing is written).
spec forms:  drop:<regex>            every line matching the regex becomes a comment line (its map entries are dropped)
             sub:<regex>=><repl>     re.sub on every line
             subin:<lo>-<hi>:<regex>=><repl>   re.sub on the lines lo..hi only
             dropin:<lo>-<hi>:<regex>          drop on the lines lo..hi only
"""
import importlib.util, sys, re, os
def load(d, name):
    sys.path.insert(0, d)
    spec = importlib.util.spec_from_file_location(name, os.path.join(d, 'lint_viper.py'))
    m = importlib.util.module_from_spec(spec); sys.modules[name] = m; spec.loader.exec_module(m); sys.path.pop(0); return m
base = load(sys.argv[1], 'lint_base'); new = load(sys.argv[2], 'lint_new')
path, name = sys.argv[3], sys.argv[4]
lines = open(path).read().split('\n')
mp = open(path + '.map').read().split('\n')
dropped = set(); changed = 0
for spec in sys.argv[5:]:
    kind, rest = spec.split(':', 1)
    lo, hi = 1, len(lines)
    if kind.endswith('in'):
        rng, rest = rest.split(':', 1)
        lo, hi = (int(x) for x in rng.split('-'))
    for i in range(lo, hi + 1):
        l = lines[i - 1]
        if kind.startswith('drop'):
            if re.search(rest, l):
                lines[i - 1] = '  // dropped by mutlint'; dropped.add(i); changed += 1
        else:
            rx, repl = rest.split('=>', 1)
            n = re.sub(rx, repl, l)
            if n != l:
                lines[i - 1] = n; changed += 1
mp2 = [e for e in mp if not (re.match(r'(\d+)\b', e) and int(re.match(r'(\d+)\b', e).group(1)) in dropped)]
text = '\n'.join(lines); mtext = '\n'.join(mp2)
pb = base.lint_vpr(text, mtext, name, name + '.map')
pn = new.lint_vpr(text, mtext, name, name + '.map')
src = new.split_source(text)
nv = len(new._allocation_variants(src, new.declarations(src)))
print(f'[{name}] changed {changed} lines (dropped {len(dropped)}); variants {nv}; BASE {len(pb)} problems; NEW {len(pn)} problems')
if os.environ.get('ML_SHOW'):
    for x in pb[:int(os.environ['ML_SHOW'])]: print('    base: ' + x[:330])
    for x in pn[:int(os.environ['ML_SHOW'])]: print('    new:  ' + x[:330])
