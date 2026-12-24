import json,glob,collections,sys
S='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r2/mut/'
rows=[json.loads(l) for f in glob.glob(S+sys.argv[1]) for l in open(f) if l.endswith('\n')]
c=collections.defaultdict(lambda:[0,0]); 
for r in rows: c[r['cls']][0]+=1; c[r['cls']][1]+=r['acc']
for k,v in sorted(c.items()): print(k,v)
exc=[r for r in rows if 'EXC' in r['first']]; print('exceptions',len(exc),exc[:3])
for r in rows:
    if r['acc'] and r['cls']!='move': print(r['f'],r['cls'],r['desc'])
