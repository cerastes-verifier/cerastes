import sys,re
exec(open('lost.py').read().split("jobs = []")[0].replace('WORK, FE, W = sys.argv[1], sys.argv[2], sys.argv[3]','WORK,FE,W="/tmp",None,"/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written"'))
ents=parse(open(sys.argv[1]).read()); rev=reverse(ents)
for a,e in ents.items():
    if e['kind']=='expr-node' and get(e,'kind') in ('enk_sizeof','enk_alignof'):
        print(a, e['region'], get(e,'kind'), 'is_type', get(e,'is_type'), 'pos', get(e,'position.seq'), get(e,'position.column'))
        up=[a]; seen=set()
        while up:
            x=up.pop()
            for r,f in rev.get(x,[]):
                if (r,f) in seen or f=='next': continue
                seen.add((r,f))
                y=ents[r]
                print('     <-', y['region'], label(ents,r), f, [ (n,v[:70]) for n,v in y['fields'] if 'referrer' in n or n in ('name','source_corresp.name','type')][:3])
                if y['kind'] in ('constant','expr-node'): up.append(r)
