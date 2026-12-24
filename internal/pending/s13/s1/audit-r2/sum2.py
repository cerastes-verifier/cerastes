import json,glob,collections,re
S='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r2/mut/'
rows=[json.loads(l) for f in glob.glob(S+'m2.*.jsonl') for l in open(f) if l.endswith('\n')]
print(len(rows),'places; new accepts',sum(r['new']==0 for r in rows),'; of these base refuses',sum(r['new']==0 and r.get('base',0)>0 for r in rows))
for r in rows:
    if r['new']==0 and r.get('base',0)>0: print(r['f'],r['h'],r['at'],r['withown'],'|',r['ctx'][:60],'|',r['nxt'][:60],'|',r['bfirst'][:170])
c=collections.Counter(re.sub(r'.*?F:\d+: ','',r['first'])[:110] for r in rows if r['new'])
print(c.most_common(25))
