import sys
sys.path.insert(0,"scripts")
import lint_viper as lv
from pathlib import Path
rel="scripts/testdata/part_w/e1e2w_declared_ranges"
text=Path(rel+".vpr").read_text(); mp=Path(rel+".vpr.map").read_text()
lines=text.split("\n")
i=next(n for n,l in enumerate(lines) if l.startswith("// cerastes:trusted-contract a declaration"))
for body in ("len(member(p_x, 1)) == 3", "len(member(p_x, 1)) == 2", "true"):
    ins=["function pf_probe__9(p_x: Ref): Bool","{","  "+body,"}",""]
    t="\n".join(lines[:i]+ins+lines[i:])
    # shift the map: lines after i move by len(ins)
    m=[]
    for e in mp.strip().split("\n"):
        f=e.split("\t"); n=int(f[0]); 
        if n>i: f[0]=str(n+len(ins))
        m.append("\t".join(f))
    probs=lv.lint_vpr(t,"\n".join(m)+"\n","t.vpr","t.vpr.map")
    print(body, len(probs), [x[:200] for x in probs[:3]])
