import sys, pathlib, re, collections, difflib
W, O, A = sys.argv[1], pathlib.Path(sys.argv[2]), pathlib.Path(sys.argv[3])
lane = "/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/lane-c"
def norm(t):
    head, _, rest = t.partition("\n")
    head = re.sub(r"^# \S+", "# PROG", head)
    t = head + "\n" + rest
    return t.replace(lane, W).replace("/home/mborland/", "/home/matt/")
a = {p.name: p for p in (A / "rej-out").iterdir()}
b = {p.name: p for p in (O / "rej-out").iterdir()}
both = sorted(a.keys() & b.keys())
diff = [(n, x, y) for n in both for x, y in [(norm(a[n].read_text()), norm(b[n].read_text()))] if x != y]
print("runs base", len(a), "new", len(b), "both", len(both), "only base", len(a.keys() - b.keys()), "only new", len(b.keys() - a.keys()), "differ", len(diff))
for n, x, y in diff[:10]:
    print("==", n)
    print("\n".join(list(difflib.unified_diff(x.split("\n"), y.split("\n"), lineterm="", n=0))[:14]))
(O / "rejtexts-differ.txt").write_text("".join(n + "\n" for n, _, _ in diff))
