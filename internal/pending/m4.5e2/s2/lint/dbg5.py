import importlib.util, sys, re
from pathlib import Path
spec = importlib.util.spec_from_file_location("lv", "scripts/lint_viper.py")
sys.path.insert(0,"scripts")
lv = importlib.util.module_from_spec(spec); sys.modules["lv"]=lv; spec.loader.exec_module(lv)
f=sys.argv[1]; ln=int(sys.argv[2])
line=Path(f).read_text().splitlines()[ln-1]
m=lv.QUANT_STMT_RE.match(line)
print("kind",m.group("kw"))
guard, body = lv.split_guard(m.group("rest"))
print("guard",guard); print("body",body[:200])
q=lv.parse_range_quantifier_full(body)
print("q",q)
if q:
    print(lv.range_atom_row_problem(m.group("kw"),guard,q,{"amt_0"},None))
