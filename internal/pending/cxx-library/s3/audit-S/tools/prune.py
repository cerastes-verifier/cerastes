#!/usr/bin/env python3
# prune.py <spec>: drop the rows that some compiler rejects (run after probe.py wrote print.cpp); says which compilers reject each.
import subprocess, sys, os, re
spec = sys.argv[1]; out = os.path.splitext(spec)[0] + ".d"; f = out + "/print.cpp"
pre, rows = open(spec).read().split("\n---\n", 1)
rl = rows.splitlines()
live = [i for i, r in enumerate(rl) if r.strip() and not r.strip().startswith("//")]
src = open(f).read().splitlines()
first = next(i for i, l in enumerate(src) if l.startswith("int main(){")) + 2  # 1-based line of the first item
linemap = {}
ln = first
for i in live:
    n = 1 if rl[i].strip().startswith("v:") else 2
    for k in range(n): linemap[ln + k] = i
    ln += n
bad = {}
for name, cmd in {"g++-16": ["g++-16", "-fmax-errors=0"], "g++-15": ["g++-15", "-fmax-errors=0"], "clang": ["clang++-21", "-ferror-limit=0"], "clang-libc++": ["clang++-21", "-stdlib=libc++", "-ferror-limit=0"]}.items():
    p = subprocess.run(cmd + ["-std=c++20", "-w", "-fsyntax-only", f], capture_output=True, text=True)
    cur = None
    for l in p.stderr.splitlines():
        m = re.match(re.escape(f) + r":(\d+):\d+: (error|note|required from|   required from)", l) or re.search(re.escape(f) + r":(\d+):\d+:", l)
        if m and int(m.group(1)) in linemap: cur = linemap[int(m.group(1))]
        if "error" in l and cur is not None: bad.setdefault(cur, set()).add(name)
for i in sorted(bad): print("drop:", rl[i], "<-", sorted(bad[i]))
open(spec, "w").write(pre + "\n---\n" + "\n".join(r for i, r in enumerate(rl) if i not in bad) + "\n")
