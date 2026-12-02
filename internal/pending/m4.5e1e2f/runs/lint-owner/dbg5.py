import sys
sys.path.insert(0,"scripts")
import lint_viper as lv
from pathlib import Path
rel="scripts/testdata/part_e/real_srange_two_receivers"
text=Path(rel+".vpr").read_text(); mp=Path(rel+".vpr.map").read_text()
lines=text.split("\n")
i=next(n for n,l in enumerate(lines) if l.startswith("method f_two__0("))
for n in range(i, i+12): print(n+1, lines[n][:150])
for cand,newline in (("  requires p_p__0 != null", "  requires (len(member(p_p__0, 1)) == 3) && (len(member(loc(member(p_p__0, 0), 0).v_ptr_struct_1_Q, 1)) == 2)"),
                     ("  requires p_p__0 != null", "  requires len(member(loc(member(p_p__0, 0), 0).v_ptr_struct_1_Q, 1)) == 3"),
                     ("  requires p_p__0 != null", "  requires len(member(loc(member(p_p__0, 0), 0).v_ptr_struct_1_Q, 1)) == 2"),
                     ("  requires p_p__0 != null", "  requires len(member(loc(member(p_p__0, 0), 0).v_ptr_struct_0_P, 1)) == 3")):
    for k in range(i, i+60):
        if lines[k]==cand:
            t=list(lines); t[k]=newline
            probs=lv.lint_vpr("\n".join(t),mp,"t.vpr","t.vpr.map")
            print(k+1, len(probs)); [print("   ", x[:260]) for x in probs[:4]]
            break
    else: print("not found", cand)
