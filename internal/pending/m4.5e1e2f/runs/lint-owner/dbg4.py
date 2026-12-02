import sys
sys.path.insert(0,"scripts")
import lint_viper as lv
from pathlib import Path
rel="scripts/testdata/part_w/e1e2w_declared_ranges"
text=Path(rel+".vpr").read_text(); mp=Path(rel+".vpr.map").read_text()
for variant in ("drop", "keep"):
    t=text.replace("method f_fb__1__wf(","method pf_fb__1__wf(")
    if variant=="drop":
        t=t.replace("method pf_fb__1__wf(p_p__0: Ref, p_n__1: Int, amt_0: Perm) // cerastes:struct-types p_p__0=struct_1_B","method pf_fb__1__wf(p_p__0: Ref, p_n__1: Int, amt_0: Perm)")
    probs=lv.lint_vpr(t,mp,"t.vpr","t.vpr.map")
    print(variant, len(probs)); [print("   ", x[:230]) for x in probs[:6]]
