import tempfile, shutil
from pathlib import Path
import exec as ex
CASES = {
 "requires": "#include <cerastes.h>\nstatic int f(int n) CERASTES_REQUIRES(n > 0) { return n; }\nint main(void) { return f(0); }\n",
 "ensures": "#include <cerastes.h>\nstatic int f(int n) CERASTES_ENSURES(r, r > n) { return n; }\nint main(void) { return f(0); }\n",
 "check": "#include <cerastes.h>\nint main(void) { int x = 0; CERASTES_CHECK(x == 1); return x; }\n",
 "invariant": "#include <cerastes.h>\nint main(void) { int i = 0; while (i < 3) CERASTES_INVARIANT(i < 2) { i = i + 1; } return 0; }\n",
 "uninit": "int main(int c, char **v) { int x[2]; x[0] = 0; return x[c] > 3 ? 1 : 0; }\n",
 "uwrap": "int main(void) { volatile unsigned a = 0; unsigned b = a - 1u; return b > 0 ? 0 : 1; }\n",
 "oob": "#include <stdlib.h>\nint main(void) { int *p = malloc(sizeof *p); if (!p) return 1; p[1] = 0; free(p); return 0; }\n",
 "leak": "#include <stdlib.h>\nint main(void) { int *p = malloc(sizeof *p); if (!p) return 1; *p = 0; return 0; }\n",
}
class S:
    pass
for name, src in CASES.items():
    d = Path(tempfile.mkdtemp(dir=ex.TMP))
    s = S(); s.path = d / "p.c"; s.source = src; s.path.write_text(src)
    got, nobuild = ex.base_of(s, [], d)
    print(name, {k: (v["level"], v["class"]) for k, v in got.items()}, {k: w[-150:] for k, w in nobuild.items()})
    shutil.rmtree(d, ignore_errors=True)
