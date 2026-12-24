"""root-* mutants that the audited lint accepts: the same text with its nested blocks cut (depth 1, single-link nodes) under the BASE lint; a refusal there is a regression."""
import sys,collections,random,re
from pathlib import Path
import mut
def strip(ls,ents):
    out=[];ne=collections.defaultdict(list);i=0
    while i<len(ls):
        if mut.H.match(ls[i]): i=mut.close(ls,i)+1; continue
        out.append(ls[i])
        for e in ents.get(i+1,[]): ne[len(out)].append(e)
        i+=1
    return '\n'.join(out),''.join('\t'.join([str(k)]+e)+'\n' for k in sorted(ne) for e in ne[k])
def rd(mt):
    e=collections.defaultdict(list)
    for l in mt.split('\n'):
        p=l.split('\t')
        if p[0].isdigit(): e[int(p[0])].append(p[1:])
    return e
def one(f):
    t=Path(f).read_text(); mt=Path(f+'.map').read_text(); ls=t.split('\n'); ents=rd(mt); res=[]
    a,b=strip(ls,ents); own=mut.BASE.lint_vpr(a,b,'F','F.map')
    res.append(('own',len(own),own[:1]))
    ms=[m for m in mut.gen(ls,ents) if m.cls.startswith('root-')]
    by=collections.defaultdict(list)
    for m in ms: by[m.cls].append(m)
    for c,x in by.items():
        x=x if len(x)<=14 else random.Random('7'+f+c).sample(x,14)
        for m in x:
            a,b=mut.build(ls,ents,m); 
            if mut.NEW.lint_vpr(a,b,'F','F.map'): continue
            a1,b1=strip(a.split('\n'),rd(b)); q=mut.BASE.lint_vpr(a1,b1,'F','F.map'); res.append((c,m.desc,len(q),q[:1]))
    return f,res
if __name__=='__main__':
    import multiprocessing as mp
    with mp.get_context('fork').Pool(3) as p:
        for f,r in p.imap_unordered(one,sys.argv[2:]):
            print(f.split('/')[-1],r[0],'accepted',len(r)-1,'; base refuses the depth-1 form of',[x for x in r[1:] if x[2]][:4])
