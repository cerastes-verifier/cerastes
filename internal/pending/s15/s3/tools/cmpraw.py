"""cmpraw.py <base rej-out> <new rej-out> <frozen name>: the raw refusal texts (all but the '# cmd' line), paths normalized."""
import os, sys, re
S = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3"
W = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15"
a, b, name = sys.argv[1], sys.argv[2], sys.argv[3]


def body(p):
    t = open(p, errors="replace").read().split("\n", 1)[1]
    for x in (f"{S}/frozen/base", f"{S}/frozen/{name}"):
        t = t.replace(x, "@BIN")
    t = t.replace(f"{S}/base-wt", "@W").replace(W, "@W")
    return re.sub(r"/tmp/[A-Za-z0-9_.-]+", "/tmp/X", t)


na, nb = set(os.listdir(a)), set(os.listdir(b))
diff = [n for n in sorted(na & nb) if body(f"{a}/{n}") != body(f"{b}/{n}")]
print(f"both {len(na & nb)}, only base {len(na - nb)}, only new {len(nb - na)}, texts differ {len(diff)}")
for n in sorted(na ^ nb)[:20]:
    print("  only one side", n)
for n in diff:
    ea = body(f"{a}/{n}").split("\n", 1)[0]
    eb = body(f"{b}/{n}").split("\n", 1)[0]
    print("  differs", n, "|", ea, "->", eb)
