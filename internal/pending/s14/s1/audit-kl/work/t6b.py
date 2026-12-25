# over every walk program: each line of the walk's own machinery (rows, ghosts, w_c, entry, invariant, script, wrapper), each step, each give-back dropped, one at a time; accepted ones listed by kind
from t3h import *
import collections
def kind(c,i,code):
    c=c.strip()
    if c.startswith("var w_"): return "ghost decl"
    if re.fullmatch(r"w_[hpc]_\d+ := null",c): return "ghost reset"
    if re.fullmatch(r"w_h_\d+ := .*",c): return "w_h := v"
    if re.fullmatch(r"w_p_\d+ := .*",c): return "w_p := v"
    if re.fullmatch(r"w_c_\d+ := .*",c): return "w_c := v"
    if re.match(WROW,c): return "wand row"
    if re.match(PROW,c): return "wrapper row"
    if re.match(K1,c): return "K1 row"
    if c.startswith("invariant acc(PW_"): return "wand invariant"
    if re.fullmatch(r"package .*[^{]",c): return "entry package"
    if re.match(r"assert \(w_p_\d+ != null\) && ",c): return "link row"
    if re.match(r"assert \(w_p_\d+ != null\) ==> \(perm\(lvloc\(block_of\(w_p_\d+\)\)\.lv\) == write\)$",c): return "step liveness row"
    if re.match(r"assert \(w_p_\d+ != null\) ==> \(perm\(PL_",c): return "step held row"
    if re.match(r"(unfold|fold|apply) acc\(PW_",c) or re.match(r"fold acc\(PL_\w+\(w_p_\d+\), write\)$",c): return "script or give-back statement"
    if re.match(r"assert perm\(PL_\w+\(w_c_\d+\)\) >= write$",c): return "give-back held row"
    return None
WANT=("own_walk_in_walk_other_subtree","own_walk_limit_same_list")
files=[p for p in h.files() if p.parent.name=="kfinal"]
tot=collections.Counter(); acc=collections.Counter(); ex=collections.defaultdict(list); nf=0
seen=0
for p in files:
    f=mut.F(p); code=[r[0].split("//")[0].rstrip() for r in f.rows]
    if not any("PW_" in c for c in code) or p.stem not in WANT: continue
    nf+=1
    for i,c in enumerate(code):
        s=c.strip(); cut=None; k=kind(c,i,code)
        if k: cut=(i,i+1)
        elif re.match(STEP,c): k="step (whole)"; cut=(i,block(f.rows,i))
        elif re.match(BACK,c): k="give-back (whole)"; cut=(i,block(f.rows,i))
        if not k: continue
        tot[k]+=1
        if not mut.run(L,f.rows[:cut[0]]+f.rows[cut[1]:],f.head):
            acc[k]+=1
            if len(ex[k])<6: ex[k].append(f"{p.name}:{i+1}")
print(nf,"programs")
for k in tot: print(f"{k}: {tot[k]} dropped, {acc[k]} accepted", ex[k])
