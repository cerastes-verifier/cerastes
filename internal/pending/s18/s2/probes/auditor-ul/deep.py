import sys
from pathlib import Path
S=Path(sys.argv[1]); sys.path.insert(0,str(S/"audit-u-wt/scripts"))
import lint_viper as lv
f=S/"audit-u-wt/scripts/testdata/predicates/chain_cond.vpr"; t=f.read_text(); mp=Path(str(f)+".map").read_text()
c="(v_have__1 != 0)"; ls=t.split("\n"); i=next(k for k,l in enumerate(ls) if f"({c} && (v_n__0 != null))" in l)
for op in ("&&","||"):
  for d in (100,400,900,1500):
    x=c
    for _ in range(d): x=f"({x} {op} v_flag__2)"
    m=list(ls); m[i]=m[i].replace(c,x,1)
    try: r=len(lv.lint_vpr("\n".join(m),mp,"t.vpr","t.vpr.map"))
    except RecursionError as e: r="RecursionError"
    print(op,d,r,flush=True)
