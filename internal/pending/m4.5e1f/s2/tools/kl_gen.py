import sys
from pathlib import Path
G=Path(sys.argv[1])
def prog(kind,K,L):
    st = kind=="s2"
    acc = (lambda i: f"p[{i}].x") if st else (lambda i: f"p[{i}]")
    T = "struct q" if st else "int"
    o = ["#include <cerastes.h>"]
    if st: o.append("struct q { int x; int y; };")
    o.append("void keep_slot(const int *x) CERASTES_REQUIRES(cerastes_reads(*x)) CERASTES_ENSURES(cerastes_live(x)) { (void)x; }")
    o += [f"int fz(const {T} *p, int n)", "    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 5 && n < 1000)", "{", f"  int a = {acc(2)};", "  int s = 0;"]
    for k in range(K): o.append(f"  keep_slot(&{acc((k+1)%6)});")
    for l in range(L):
        v=f"i{l}"; body = f"{acc(v)} == {7+l}" + (f" && p[{v}].y == 1" if st else "")
        o += [f"  int {v} = 0;", f"  CERASTES_INVARIANT(0 <= {v} && {v} <= n && a == {acc(2)}) CERASTES_DECREASES(n - {v}) while ({v} < n) {{", f"    if ({body}) {{ s = 1; }}", f"    {v}++;", "  }"]
    o += [f"  CERASTES_CHECK(a != {acc(2)}); // <- false", "  return s;", "}"]
    (G/f"{kind}_k{K}_l{L}.c").write_text("\n".join(o)+"\n")
for L in (1,2,3,4): prog("c",0,L)
for K,L in ((1,4),(2,2),(2,3),(2,4),(3,1),(3,2),(4,1),(5,1),(1,5)): prog("c",K,L)
for L in (1,2,3): prog("s2",0,L)
for K,L in ((1,2),(1,3),(2,1),(2,2),(3,1)): prog("s2",K,L)
