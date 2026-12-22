import sys, os, json, re, difflib
exec(open(os.path.dirname(os.path.abspath(__file__)) + '/drv.py').read())
tmp = tempfile.mkdtemp(dir=B + '/il-analyst-679b')
def show(p):
    e, g, c = etokens(p, tmp)
    out = []
    for nm, o in (('gcc', g), ('clang', c)):
        if o is None or o == e: continue
        sm = difflib.SequenceMatcher(a=e, b=o, autojunk=False)
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag != 'equal': out.append((nm, ' '.join(e[i1:i2])[:60], ' '.join(o[j1:j2])[:60])); 
            if len(out) > 4: break
    return out
if sys.argv[1] == '--prior':
    r = json.load(open(B + '/il-analyst-679b/prior.json'))
    fs = [x[0] for x in r if x[4] and not x[3] and x[1] in ('THROUGH', 'nothing')]
else:
    fs = sys.argv[1:]
groups = {}
for p in fs:
    d = show(os.path.abspath(p))
    key = tuple(sorted(set((n, re.sub(r'M_\d+|\d+', 'N', a)[:30], re.sub(r'M_\d+|\d+', 'N', b)[:30]) for n, a, b in d[:2])))
    groups.setdefault(key, []).append((p.split('il-analyst-679b/')[-1], d[:3]))
print(len(fs), 'files', len(groups), 'groups')
for k, v in sorted(groups.items(), key=lambda kv: -len(kv[1])):
    print(len(v), v[0])
