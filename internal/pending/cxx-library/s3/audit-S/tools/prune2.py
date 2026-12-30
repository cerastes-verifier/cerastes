#!/usr/bin/env python3
# prune2.py <spec>: drop, round after round, the rows that some compiler rejects (an error in a header goes to the row named after it).
import subprocess, sys, os, re, concurrent.futures as cf
spec = sys.argv[1]; out = os.path.splitext(spec)[0] + ".d"; os.makedirs(out, exist_ok=True); f = out + "/prune.cpp"
comps = {"g++-16": ["g++-16", "-fmax-errors=0"], "g++-15": ["g++-15", "-fmax-errors=0"], "clang": ["clang++-21", "-ferror-limit=0"],
         "clang-lib15": ["clang++-21", "--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/15", "-ferror-limit=0"], "clang-libc++": ["clang++-21", "-stdlib=libc++", "-ferror-limit=0"]}
for rnd in range(6):
    pre, rows = open(spec).read().split("\n---\n", 1)
    rl = [r for r in rows.splitlines() if r.strip()]
    npre = pre.count("\n") + 1
    open(f, "w").write(pre.replace("#include <cerastes.h>", "") + "\n" + "".join("static_assert(sizeof(%s) > 0);\n" % r for r in rl))
    def run(name):
        p = subprocess.run(comps[name] + ["-std=c++20", "-w", "-fsyntax-only", f], capture_output=True, text=True)
        bad = set(); pending = False
        for l in p.stderr.splitlines():
            m = re.search(re.escape(f) + r":(\d+):\d+:", l)
            if re.search(r"\berror\b", l):
                if m and int(m.group(1)) > npre: bad.add(int(m.group(1)) - npre - 1); pending = False
                else: pending = True
            elif m and pending and int(m.group(1)) > npre:
                last = int(m.group(1)) - npre - 1; bad.add(last)
        return name, bad, p.returncode
    bad = {}; rc = {}
    with cf.ThreadPoolExecutor(5) as ex:
        for name, b, r in ex.map(run, comps):
            rc[name] = r
            for i in b: bad.setdefault(i, set()).add(name)
    print("round", rnd, "rows", len(rl), "dropped", len(bad), "status", rc, flush=True)
    if not bad: break
    open(spec, "w").write(pre + "\n---\n" + "\n".join(r for i, r in enumerate(rl) if i not in bad) + "\n")
    only = [(rl[i], sorted(bad[i])) for i in sorted(bad) if len(bad[i]) < len(comps)]
    open(out + "/dropped-by-some.txt", "a").write("".join("%s <- %s\n" % x for x in only))
