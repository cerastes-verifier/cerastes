#!/usr/bin/env python3
"""The C++-mode tests of run_tests.py's own discovery, split by what they include.  Writes <out>/*.txt and prints counts."""
import re, sys, collections
from pathlib import Path
W = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library")
sys.path.insert(0, str(W / "scripts"))
import run_tests as rt
OUT = Path(sys.argv[1])
INC_ANY = re.compile(r'^\s*#\s*include\s*(<(?!cerastes\.h>)[^>]+>|")', re.M)
# other ways a library header can be reached or asked about
OTHER = re.compile(r'__has_include|__has_include_next|%:\s*include|#\s*include\s+[A-Za-z_]|^\s*/\*.*?\*/\s*#\s*include|^\s*import\b|#\s*include_next|#\s*embed|#\s*include\s*\\\s*$', re.M)
sel = rt.discover(rt.default_paths())
c = collections.Counter()
rows = []
for f in sorted(sel.tests):
    exp = rt.read_header(f)
    r = rt.rel(f)
    if not isinstance(exp, rt.Expectation):
        c["bad-or-vpr-header"] += 1; rows.append((r, "BADHEADER", "-", "-")); continue
    if f.suffix == ".vpr":
        c["vpr"] += 1; continue
    modes = exp.modes
    if "c++20" not in modes:
        c["no-cxx-mode:" + exp.kind] += 1
        continue
    text = f.read_text(errors="replace")
    inc = bool(INC_ANY.search(text))
    oth = bool(OTHER.search(text))
    plat = exp.platform
    host = plat in (None, rt.HOST_PLATFORM)
    kind = "verify" if rt.is_verify_test(f, exp) else exp.kind
    c[(kind, f.suffix, "inc" if inc else ("other" if oth else "none"), "host" if host else "other-platform", "long" if rt.is_long(f) else "-")] += 1
    rows.append((r, kind, "inc" if inc else ("other" if oth else "none"), "host" if host else plat))
OUT.mkdir(parents=True, exist_ok=True)
(OUT / "cxx-tests.tsv").write_text("".join("\t".join(x) + "\n" for x in rows))
for k, v in sorted(c.items(), key=str):
    print(k, v)
print("total discovered", len(sel.tests), "skipped dirs", [rt.rel(p) for p in sel.skipped], "hidden", len(sel.hidden), "unrecognized", len(sel.unrecognized))
