import sys,re
from pathlib import Path
V=Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r2/vpr')
def meths(p):
    out={};cur=None;mark=''
    for l in p.read_text().split('\n'):
        if l.startswith('// C/C++'): mark=l
        m=re.match(r'method (\w+)\(',l)
        if m: cur=re.sub(r'__\d+','',m[1]); out[cur]=[mark]
        if cur: out[cur].append(l)
    return out
for f in sys.argv[1:]:
    a,b=V/(f+'.base.vpr'),V/(f+'.v3.vpr')
    if not a.exists() or not b.exists(): print(f,'missing',a.exists(),b.exists()); continue
    A,B=meths(a),meths(b)
    for k in B:
        if 'wf' in k: continue
        ch=sum(1 for l in B[k] if re.match(r'\s*unfold acc\(PL_\w+\(loc\(',l)); un=sum(1 for l in B[k] if re.match(r'\s*unfold acc\(PL_',l)); ua=sum(1 for l in A.get(k,[]) if re.match(r'\s*unfold acc\(PL_',l))
        if B[k][0].find('malloc')<0 and k.startswith('f_'): print(f,k,'LEMMA' if 'lemma' in B[k][0] else 'fn','same as base' if A.get(k)==B[k] else 'differs','chain unfolds',ch,'unfolds base/v3',ua,un)
