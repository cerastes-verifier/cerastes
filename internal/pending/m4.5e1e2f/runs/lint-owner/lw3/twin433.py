import sys, importlib.util
from pathlib import Path
def load(root):
    sp = importlib.util.spec_from_file_location("lv_"+root.replace("/","_"), f"{root}/scripts/lint_viper.py")
    m = importlib.util.module_from_spec(sp); sys.modules[sp.name] = m; sys.path.insert(0, f"{root}/scripts"); sp.loader.exec_module(m); sys.path.pop(0); return m
base = load("build/e1e2f-lint-base"); new = load(".")
D = Path("scripts/testdata/part_e")
rel = "real_srange_two_receivers"
text = (D/f"{rel}.vpr").read_text(); mp = (D/f"{rel}.vpr.map").read_text()
lines = text.split("\n")
k = next(i for i,l in enumerate(lines) if l == "  requires p_p__0 != null")
load_ = "len(member(loc(member(p_p__0, 0), 0).v_ptr_struct_1_Q, 1))"
for label, row in (("p+Q load at Q's 2", f"(len(member(p_p__0, 1)) == 3) && ({load_} == 2)"), ("p+Q load at P's 3", f"(len(member(p_p__0, 1)) == 3) && ({load_} == 3)"), ("p at Q's 2, Q at 2", f"(len(member(p_p__0, 1)) == 2) && ({load_} == 2)")):
    t = list(lines); t[k] = f"  requires {row}"; t = "\n".join(t)
    for nm, m in (("base", base), ("new", new)):
        pr = m.lint_vpr(t, mp, "t.vpr", "t.vpr.map")
        pr = [p for p in pr if not any(x in p for x in ("`decreases` clause", "`decreases _`", "without a `decreases`"))]
        print(label, nm, len(pr), [p[:200] for p in pr[:3]])
