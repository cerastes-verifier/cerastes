import json,sys,collections,re
from pathlib import Path
D=Path(__file__).parent
res=[json.loads(l) for f in sys.argv[1:] for l in Path(f).read_text().split('\n') if l]
by={}
for r in res: by[(r['test'],r['cls'],r['line'])]=r
res=list(by.values())
short=lambda t:t.split('/')[-1].rsplit('.',1)[0].replace('loop_atom_read_','LAR_').replace('owning_field_loop_taken_','OF_')
i7=collections.defaultdict(list)
for r in res:
    if r['cls'].startswith('i7'): i7[short(r['test'])].append(r)
for t,v in sorted(i7.items()):
    print(t, '|', '; '.join(f"{r['cls'][3:]}@{r['line']}:{r['kind']}" + (f"[{r['detail'][:40]}]" if r['kind'] not in('same','invalid','verified') else '') for r in sorted(v,key=lambda r:(r['cls'],r['line']))))
print()
for cls in ('ghost-conjunct','ghost-assign'):
    g=collections.defaultdict(list)
    for r in res:
        if r['cls']==cls: g[r['desc']].append(r)
    for k,v in sorted(g.items()):
        c=collections.Counter(r['kind'] for r in v)
        print(cls,k,dict(c),'killed:',', '.join(sorted(short(r['test']) for r in v if r['kind'] not in('same','invalid','not-measured'))[:6]))
g=collections.defaultdict(list)
for r in res:
    if r['cls']=='site-drop': g[r['desc']].append(r)
for k,v in sorted(g.items()):
    print('site',dict(collections.Counter(r['kind'] for r in v)),k[:100],'|',', '.join(sorted(short(r['test'])+':'+r['kind'] for r in v))[:160])
