import re,sys
from pathlib import Path
S=Path(sys.argv[1]); V=S/'f1/vpr'
H=re.compile(r"^\s*if \(\(\(\(\((.+?) != null\) && \(perm\((loc\(member\(.+, [0-9]+\), 0\)\.v_ptr_struct_\w+)\) > none\)\) && (.+?)\) && \(\2 != null\)\) && \(perm\((PL_\w+__[0-9]+)\(\2\)\) < write\)\) \{$")
names=[l.strip() for f in ('part-f-changed.txt','part-f-new.txt') for l in open(S/f) if l.strip()]
out=[]
for n in dict.fromkeys(names):
    fs=sorted(V.glob(n+'.*.vpr'))
    for f in fs:
        t=f.read_text().split('\n')
        h=sum(1 for l in t if H.match(l))
        out.append((h,len(t),str(f)))
print(len(names),len(set(names)),len(out),sum(1 for x in out if x[0]))
with open(S/'audit-fl/files.txt','w') as g:
    for h,l,f in sorted(out,key=lambda x:x[1]):
        if h: g.write(f"{h}\t{l}\t{f}\n")
missing=[n for n in dict.fromkeys(names) if not list(V.glob(n+'.*.vpr'))]
print('missing',missing)
allh=[str(f) for f in V.rglob('*.vpr') if any(H.match(l) for l in open(f))]
print('all with nested',len(allh)); rest=sorted(set(allh)-{x[2] for x in out}); print('not in lists',len(rest),rest[:10])
