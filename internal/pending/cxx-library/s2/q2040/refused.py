import pickle,re,collections
from common import *
CFG=set(re.findall(r'^\s*\{"([A-Za-z_0-9]+)", [A-Z]\},', Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/src/backend/config_macros.cpp").read_text(), re.M))
via=collections.defaultdict(set)
for pair in PAIRS:
    for n,fc,cc,us in pickle.loads((WORK/f'reps-{pair[0]}-{pair[1]}.pickle').read_bytes()):
        if any(m!=n and m in CFG for m,_ in fc): via[n]|={m for m,_ in fc if m!=n and m in CFG}
for key in ('C','cpp','ordinary'):
    ls=[l.rstrip('\n').split('\t') for l in open(ME/f'names-{key}.tsv')]
    r=[l for l in ls if l[0] in via]
    print(key,len(ls),'already refused through a listed name:',len(r),[l[0] for l in r if l[1]!='intrinsic-internal'][:30])
rows=[l.rstrip('\n').split('\t') for l in open(ME/'table.tsv')][1:]
txt=[r for r in rows if 'text[' in r[1] and '1a[' not in r[1] and not r[1].startswith(('2[',)) and ' 2[' not in r[1] and r[3]!='intrinsic-internal' and not r[2] and r[3]!='item10']
print('text-only names (not intrinsic):',len(txt),'of which reach a listed name:',sum(r[0] in via for r in txt))
pub=[r[0] for r in txt if r[3]=='public']
print('public text-only:',len(pub),collections.Counter('tgmath' if 'tgmath' in r[4] else 'stdatomic' if r[0].startswith(('atomic_','kill_')) else 'stdbit' if r[0].startswith('stdc_') else 'other' for r in txt if r[3]=='public'))
print(sorted(n for n in pub if not n.startswith(('atomic_','stdc_')) and not any(r[0]==n and 'tgmath' in r[4] for r in txt))[:80])
