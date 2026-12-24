import re,sys,collections,importlib.util
from pathlib import Path
S=Path(sys.argv[1]); 
src=(S/'audit-fl/mut.py').read_text(); H=re.compile(re.search(r'H=re\.compile\(r"(.*)"\)',src).group(1))
def close(ls,i):
    ind=ls[i][:len(ls[i])-len(ls[i].lstrip())]
    return next(k for k in range(i+1,len(ls)) if ls[k]==ind+'}')
def kind(t):
    t=t.strip()
    if not t.startswith('assert '): return None
    if '(perm(PL_' in t: return 'held'
    if '!= block_of(' in t: return 'paysep' if t.count('==>')>1 else 'sep'
    m=re.match(r"assert \((.+?) != null\) ==> (.*)$",t); a,b=m.group(1),m.group(2)
    if re.match(r"\(\(.+ != null\) ==> \(perm\(lvloc\(",b): return 'live'
    if '.tok) != write' in b: return 'pay-tok' if b.count('==>') else 'tok'
    if b.count('==>') and re.match(r"\(\(.+ != null\) ==> ",b): return 'pay-other'
    if re.match(r"\(offset_of\(.+\) == 0\)$",b): return 'offset0'
    if 'lvloc(' in b: return 'lvplace'
    if b.startswith('((len(') or b.startswith('(len('): return 'lens'
    if re.match(r"\(!\(\(perm\(",b): return 'cell'
    if re.match(r"\S+\.d_\w+$",b): return 'flag'
    if re.match(r"\(\S+\.d_\w+ ==>",b): return 'range'
    if re.match(r"\(loc\(member\(.*\.d_\w+ ==>",b): return 'range'
    if re.match(r"loc\(member\(.*\.d_\w+$",b): return 'flag'
    if '|| (' in b and ' != loc(' in b: return 'sibling'
    if b.startswith('(('): return 'wf'
    return 'other'
def nested_rows(f):
    ls=Path(f).read_text().split('\n'); ents=collections.defaultdict(list)
    for l in open(f+'.map'):
        p=l.rstrip('\n').split('\t')
        if p[0].isdigit(): ents[int(p[0])].append(p[1:])
    out={}
    for i in [i for i,l in enumerate(ls) if H.match(l)]:
        for x in range(i+1,close(ls,i)):
            k=kind(ls[x])
            if k: out[x]=k
    return ls,ents,out
if __name__=='__main__':
    tot=collections.Counter(); T=collections.defaultdict(set)
    for l in open(S/'audit-fl/files.txt'):
        f=l.split('\t')[2].strip()
        if '.c.c23.' not in f: continue
        cf=S/'fl1-wt'/f.split('/f1/vpr/')[1].replace('.c23.vpr','')
        exp=re.findall(r"// expect: error (\S+) @ L([0-9]+)",cf.read_text())
        ls,ents,out=nested_rows(f)
        for x,k in out.items():
            tot[k]+=1
            for e in ents[x+1]:
                if (e[1],e[3]) in exp or (e[1],e[2]) in exp or (e[1],e[4]) in exp: T[k].add(cf.name)
    for k,n in tot.most_common(): print(k,n,len(T[k]),sorted(T[k])[:14])
