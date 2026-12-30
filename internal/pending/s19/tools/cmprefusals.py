"""cmprefusals.py <base name> <new name>: the refusal records (rejections.txt: tag and line per test and mode) and the raw outputs
of $S/<name>, paths of the checkout, the frozen binary and temporary files normalized."""
import os, re, sys
S = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2"
W = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19"
S1 = S[:-1] + "1"
a, b = sys.argv[1], sys.argv[2]


def root(name):
    # session 1's records and frozen builds are read where they stand
    return S if os.path.isdir(f"{S}/{name}") else S1


def body(name, f):
    r = root(name)
    t = open(f"{r}/{name}/rej-out/{f}", errors="replace").read().split("\n", 1)[1]
    # a record may be named apart from its frozen binary and its checkout (eb6: frozen/b3, b3-wt), so any of them is normalized
    t = re.sub(re.escape(W) + r"/build/s19/s[0-9]+/frozen/[A-Za-z0-9_.-]+", "@BIN", t)
    t = re.sub(re.escape(W) + r"/build/s19/s[0-9]+/[A-Za-z0-9_.-]+-wt", "@W", t).replace(W, "@WT")
    t = re.sub(r"/tmp/[A-Za-z0-9_.-]+", "/tmp/X", t)
    return re.sub(r"\b\d+\.\d+ ?s\b", "T", t)


def record(name):
    d = {}
    for line in open(f"{root(name)}/{name}/rejections.txt"):
        test, mode, tag, where = line.rstrip("\n").split("\t")
        d.setdefault((test, mode), []).append((tag, where))
    return d


A, B = record(a), record(b)
both = set(A) & set(B)
changed = sorted(k for k in both if A[k] != B[k])
print(f"RECORD (tags, lines): {len(A)} vs {len(B)} runs; in both {len(both)}, changed {len(changed)}; only {a} {len(set(A) - set(B))}; only {b} {len(set(B) - set(A))}")
for k in changed:
    print("  changed", k, A[k], "->", B[k])
for k in sorted(set(A) - set(B)):
    print(f"  only {a}", k, A[k])
for k in sorted(set(B) - set(A)):
    print(f"  only {b}", k, B[k])
na, nb = set(os.listdir(f"{root(a)}/{a}/rej-out")), set(os.listdir(f"{root(b)}/{b}/rej-out"))
diff = [f for f in sorted(na & nb) if body(a, f) != body(b, f)]
print(f"TEXTS: both {len(na & nb)}, differ {len(diff)}; only {a} {len(na - nb)}; only {b} {len(nb - na)}")
for f in diff[:40]:
    print("  differs", f)
for f in sorted(na - nb)[:20]:
    print(f"  only {a}", f)
