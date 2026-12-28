#!/usr/bin/env python3
"""Step 9: keep of scan.tsv the hits where the name is a macro of the file's own translation unit (cerastes-fe --list_macros with
verify's arguments), or stands in a directive.  -> work/scan-macro.tsv; selftest/python hits are copied as they are."""
import concurrent.futures, re, sys, collections
from common import *

rows = [l.rstrip("\n").split("\t") for l in open(WORK / "scan.tsv")]
fe = {"c": readers()["fe.c"], "cpp": readers()["fe.s16"]}
feL = readers()["fe.libcxx"]
files = sorted({r[0] for r in rows if r[0].endswith((".c", ".cpp", ".h", ".hpp")) and not r[0].startswith("src/")})


def macros(f):
    lang = "c" if f.endswith((".c", ".h")) else "cpp"
    out, ok = set(), False
    for spec in ([fe["c"]] if lang == "c" else [fe["cpp"], feL]):
        r = run([*spec[2], "--list_macros", str(B / f)])
        if r.returncode == 0:
            ok = True
            out |= {m.group(1) for m in re.finditer(r"^#define ([A-Za-z_$][A-Za-z0-9_$]*)", r.stdout, re.M)}
    return f, out if ok else None


with concurrent.futures.ThreadPoolExecutor(max_workers=3) as pool:
    M = dict(pool.map(macros, files))
with open(WORK / "scan-macro.tsv", "w") as f:
    for r in rows:
        name = r[2].split(">")[0]
        if r[0] in M:
            m = M[r[0]]
            if m is not None and name not in m and r[4] != "directive":
                continue
            flag = "" if m is not None else "unread"
        else:
            flag = "embedded"
        f.write("\t".join(r + [flag]) + "\n")
print(len(files), "files;", sum(1 for v in M.values() if v is None), "not listable")
