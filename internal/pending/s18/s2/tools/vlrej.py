"""vlrej.py <S> <new frozen name> <new checkout>: the vlibc fixture refusals (tests__vlibc*, vlibc_source_fixture) of S/base rerun
with the frozen binary S/frozen/<name> over <new checkout> (those tests read only their binary's own checkout), compared raw with paths normalized.
Generalized from session 2's vlrej.py."""
import os, subprocess, sys
S, name, G = sys.argv[1], sys.argv[2], sys.argv[3]
os.chdir(G)


def norm(t):
    t = t.replace(f"{S}/base-wt", "@W").replace(G, "@W")
    for x in ("base", name):
        t = t.replace(f"{S}/frozen/{x}", "@B")
    return t.replace("@W/build/", "@B/")


tot = dif = 0
for f in sorted(os.listdir(S + "/base/rej-out")):
    if not f.startswith("tests__vlibc"):
        continue
    t = open(f"{S}/base/rej-out/{f}", errors="replace").read()
    cmd = t.split("\n", 1)[0][2:].split(" ")
    if "vlibc_source_fixture" not in " ".join(cmd):
        continue
    c = [x.replace(S + "/base-wt", G) for x in cmd]
    assert c[0] == "build/cerastes", c[0]
    c[0] = S + "/frozen/" + name + "/cerastes"
    p = subprocess.run(c, capture_output=True, text=True)
    new = f"# {' '.join(c)}\n# exit {p.returncode}\n{p.stdout}\n---stderr---\n{p.stderr}"
    tot += 1
    a, b = norm(t).split("\n", 1)[1], norm(new).split("\n", 1)[1]
    if a != b:
        dif += 1
        print("DIFF", f)
        print(a[:300])
        print(b[:300])
print("vlibc fixture refusals:", tot, "differ", dif)
