#!/usr/bin/env python3
"""classify.py KIND(vpr|st) CMP.all : for each residue file of cmpall, which tree the joined text is once the OTHER rows'
inverse tools have taken their changes out.  Writes one line a file: why, owners, verdict, refusals."""
import sys, importlib.util
from pathlib import Path
W = Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8'); S = W / 'build/m4.8/s3'
src = (W / 'internal/pending/s18/s2/tools/cmpjoin.py').read_text(); ns = {}
exec(src[:src.index('J, B = Path')], ns)
def load(n):
    sp = importlib.util.spec_from_file_location(n, S / 'join-tools/inv' / f'{n}.py')
    m = importlib.util.module_from_spec(sp); sys.modules[n] = m; sp.loader.exec_module(m); return m
# the tool of each row; applied in the reverse of the layering
TOOLS = [('m48', load('unorder')), ('s21', load('unlive')), ('s20', load('unkeep')), ('s19', load('unname')), ('s15', load('unowned'))]
KIND = sys.argv[1]
JD = S / 'side-join1' / KIND; BD = W / 'build/m4.8/s1/base' / KIND
SIDES = {n: S / f'side-{n}' / KIND for n in ('m48', 's15', 's19', 's20', 's21')}
SIDES['cxx'] = S / 'proof/cxxown' / KIND
def get(d, f):
    p = d / f
    return ns['text'](p).decode() if p.exists() else None
def pair(d, f):
    base = f[:-4] if f.endswith('.map') else f
    return get(d, base), get(d, base + '.map')
def chain(t, m, skip, basetext):
    ref = []
    for row, tool in TOOLS:
        if row in skip:
            continue
        try:
            if row == 's20':
                t2, m2, _ = tool.apply(t, m, basetext)
            else:
                t2, m2 = tool.apply(t, m)
        except tool.Refused as e:
            ref.append(f'{row}: {str(e)[:150]}'); continue
        except Exception as e:
            ref.append(f'{row}: EXC {type(e).__name__} {str(e)[:100]}'); continue
        t, m = t2, (m2 if m2 is not None else m)
    return t, m, ref
def owners(f):
    b = get(BD, f); own = {}
    for n, d in SIDES.items():
        t = get(d, f)
        if t is None:
            continue
        if t != b:
            own[n] = t
    return b, own
def main():
    rows = [l.split('\t') for l in Path(sys.argv[2]).read_text().splitlines()[1:]]
    files = sorted({f[:-4] if f.endswith('.map') else f: why for why, f in rows}.items())
    for f, why in files:
        b, own = owners(f)
        if f.endswith('.vpr') and (JD / (f + '.map')).exists():
            for n, t in owners(f + '.map')[1].items():
                own.setdefault(n, get(SIDES[n], f) or t)
        j, jm = pair(JD, f)
        if j is None:
            print(f'{why}\t{f}\t{",".join(own)}\tABSENT-IN-JOIN\t'); continue
        refs = [n for n in own] + (['base'] if b is not None else [])
        verdict, allref = [], []
        for r in refs:
            d = BD if r == 'base' else SIDES[r]
            t, tm = pair(d, f)
            if t is None:
                continue
            basetext = b if b is not None else t
            # all the other rows' changes out of the joined text
            jt, jtm, ref = chain(j, jm, {r}, basetext)
            if jt == t and jtm == tm:
                verdict.append(f'J-others={r}')
                continue
            # the same tools over the reference as well (a shape that both hold, or a part a tool can take out of both)
            t2, tm2, _ = chain(t, tm, {r}, basetext)
            if jt == t2 and jtm == tm2:
                verdict.append(f'J-others={r}-others')
                continue
            if jt == t:
                verdict.append(f'J-others={r}:vpr-only')
            allref += [f'[{r}] {x}' for x in ref]
        print(f'{why}\t{f}\t{",".join(own)}\t{";".join(verdict) or "RESIDUE"}\t{" | ".join(allref) if not verdict else ""}')
main()
