#!/usr/bin/env python3
"""later_right.py <binary dir> <out dir>: RIGHT contracts written twice in the same words, which must stay accepted (a full
verification, not the hook), under both libraries."""
import os
import subprocess
import sys
from pathlib import Path

B, D = Path(sys.argv[1]), Path(sys.argv[2])
D.mkdir(parents=True, exist_ok=True)
env = dict(os.environ, CERASTES_FE=str(B / "cerastes-fe"), TMPDIR=str(D))
forms = [("sizeof(char[sizeof(int)])", 4), ("sizeof(int (*)(int))", 8), ("sizeof(int[3])", 12),
         ("sizeof(int (*)(int, char*))", 8), ("sizeof(char[sizeof(int[3])])", 12), ("sizeof(int*)", 8), ("sizeof(int (*[2])(int))", 16)]
rows = []
for i, (e, v) in enumerate(forms):
    p = D / f"r{i}.cpp"
    c = f"CERASTES_ENSURES(r, r == (int){e})"
    p.write_text(f"#include <cerastes.h>\nint f(int n) {c};\nint f(int n) {c} {{ return {v}; }}\n")
    out = []
    for lib in ("libstdc++", "libc++"):
        r = subprocess.run([str(B / "cerastes"), "verify", p.name, "--std=c++20", f"--stdlib={lib}"], cwd=D, env=env,
                           capture_output=True, text=True, timeout=600)
        out.append("verified" if r.returncode == 0 else (r.stdout + r.stderr).strip().splitlines()[0][:200])
    rows.append((e, *out))
for r in rows:
    print("\t".join(r))
(D / "result.tsv").write_text("\n".join("\t".join(r) for r in rows) + "\n")
