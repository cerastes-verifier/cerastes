import re,sys,difflib
from pathlib import Path
root=Path(sys.argv[1])
STRIP=re.compile(r' // cerastes:struct-types [^\n]*')
HEAD=re.compile(r'^(?:method|function) ([A-Za-z0-9_$]+)')
def heads(text):
    d={}
    for line in text.split('\n'):
        m=HEAD.match(line)
        if not m: continue
        w=None
        if ' // cerastes:struct-types ' in line:
            w=line.split(' // cerastes:struct-types ',1)[1].strip().split()
        d[m.group(1)]=w
    return d
rows=[]
for l in open(root/'srcmap.txt'):
    n,p,mode=l.split()
    d=next(x for x in ('lint_step','part_d','part_e') if (root/'fix'/x/f'{n}.vpr').exists())
    fx=(root/'fix'/d/f'{n}.vpr').read_text(); em=(root/'out'/f'{n}.vpr').read_text()
    hf,he=heads(fx),heads(em)
    onlyf=sorted(set(hf)-set(he)); onlye=sorted(set(he)-set(hf))
    common=sorted(set(hf)&set(he))
    bad=[]
    for m in common:
        a=sorted(hf[m]) if hf[m] is not None else None
        b=sorted(he[m]) if he[m] is not None else None
        if a!=b: bad.append((m,hf[m],he[m]))
    sf,se=STRIP.sub('',fx),STRIP.sub('',em)
    nd=sum(1 for x in difflib.unified_diff(sf.split('\n'),se.split('\n'),lineterm='',n=0) if x[:1] in '+-' and x[:3] not in ('+++','---'))
    wit_f=sum(1 for v in hf.values() if v); wit_e=sum(1 for v in he.values() if v)
    rows.append((d,n,mode,len(common),bad,onlyf,onlye,sf==se,nd,wit_f,wit_e))
for r in rows:
    d,n,mode,nc,bad,onlyf,onlye,se,nd,wf,we=r
    print(f'{d}/{n} | mode {mode} | methods compared {nc} (witnessed: fixture {wf}, emission {we}) | entries equal: {"yes" if not bad else "NO"} | only-in-fixture {onlyf} only-in-emission {onlye} | strip-equal: {"yes" if se else "no ("+str(nd)+" differing lines)"}')
    for m,a,b in bad: print(f'    METHOD {m}: fixture {a} | emission {b}')
