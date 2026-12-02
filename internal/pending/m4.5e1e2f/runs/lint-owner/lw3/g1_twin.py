import sys, importlib.util
from pathlib import Path
sp = importlib.util.spec_from_file_location("lvnew", "scripts/lint_viper.py"); lv = importlib.util.module_from_spec(sp); sys.modules["lvnew"] = lv; sys.path.insert(0, "scripts"); sp.loader.exec_module(lv)
D = Path("scripts/testdata/part_w"); rel = "e1e2f_lw2_g1_gp_at_4"
text = (D/f"{rel}.vpr").read_text(); mp = (D/f"{rel}.vpr.map").read_text()
lines = text.split("\n")
st = next(i for i,l in enumerate(lines) if l.startswith("method program_start"))
en = next((i for i in range(st+1,len(lines)) if lines[i].startswith("method ")), len(lines))
fact = "len(member(loc(GB_gp__0(), 0), 1)) == 4"
for label, edit in (("fact alone at 3", lambda l: l.replace(fact, fact.replace("== 4","== 3"))), ("rows alone at 3", lambda l: l.replace("(k < 4)", "(k < 3)") if "GB_gp__0" in l and "forall" in l else l)):
    t = list(lines)
    for i in range(st,en): t[i] = edit(t[i])
    pr = lv.lint_vpr("\n".join(t), mp, "t.vpr", "t.vpr.map")
    print(label, len(pr)); [print("   ", p[:330]) for p in pr[:3]]
