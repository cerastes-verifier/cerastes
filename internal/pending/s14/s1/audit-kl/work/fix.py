# the rule that closes H1 and H2, as a prototype over the emitted texts and the mutants: in each block that holds a leak row of item 6 (or the method's end), from the block's first leak row to its closing brace stand only leak rows
from t3h import *
LR=re.compile(r"\s*(assert forperm |assert perm\(PL?_\w+\([^)]*\)\) <= |assert \(+w_h_\d+ != null|exm_\w+ := )")
def bad(rows):
    code=[r[0].split("//")[0].rstrip() for r in rows]; st=[]; opener={}
    for i,c in enumerate(code):
        opener[i]=st[-1] if st else -1
        for ch in c:
            if ch=="{": st.append(i)
            elif ch=="}" and st: st.pop()
    blocks={opener[i] for i,c in enumerate(code) if re.match(r"\s*"+WROW,c) or re.match(r"\s*"+PROW,c) or re.match(r"\s*"+K1,c)}
    out=[]
    for b in blocks:
        e=block(rows,b)-1; lab=[i for i in range(b+1,e) if code[i].strip()=="label l_end"]  # the method's body: from its end label on
        first=next(i for i in range((lab[0] if lab else b)+1,e) if opener[i]==b and LR.match(code[i]))
        w=[i for i in range(first,e) if code[i].strip() and not LR.match(code[i])]
        if w: out.append((w[0]+1,code[w[0]].strip()[:80]))
    return out
n=0;c=0
for p in h.files():
    f=mut.F(p); n+=1; r=bad(f.rows)
    if r: c+=1; print("EMITTED TEXT REFUSED",p.name,r[:2])
print(n,"emitted texts,",c,"refused by the prototype")
for p in sorted((h.A/"mutants").glob("*.vpr")):
    f=mut.F(p); r=bad(f.rows); print("caught " if r else "missed ",p.name,r[:1])
import pathlib
m=c=0
for p in list((h.S/"il-analyst-l-b/st").rglob("*.vpr"))+list((h.S/"il-analyst-l-b/regen/tests/memory/negative").glob("*.vpr")):
    if "PW_" not in p.read_text(): continue
    try: f=mut.F(p)
    except FileNotFoundError: f=None
    if f is None: continue
    m+=1; r=bad(f.rows)
    if r: c+=1; print("EMITTED TEXT REFUSED",p.name,r[:2])
print(m,"self-test and regeneration files with a wand,",c,"refused by the prototype")
