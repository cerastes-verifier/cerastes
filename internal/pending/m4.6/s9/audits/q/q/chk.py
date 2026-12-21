import re, sys, os
std = sys.argv[1]
W = "/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6"
bad = 0; n = 0; ver = 0; err = 0
for line in open("tests.lst"):
    f = line.strip(); b = os.path.basename(f)
    out = "t/%s.%s.out" % (b, std)
    if not os.path.exists(out):
        print("MISSING", b); bad += 1; continue
    n += 1
    src = open(f).read().splitlines()
    exp = []
    verified = False
    modes = None
    for l in src:
        m = re.match(r"// expect: error (\S+) @ L(\d+)", l)
        if m: exp.append((m.group(1), int(m.group(2))))
        if l.startswith("// expect: verified"): verified = True
        m = re.match(r"// mode: (.*)", l)
        if m: modes = [x.strip() for x in m.group(1).split(",")]
    o = open(out).read().splitlines()
    ex = [l for l in o if l.startswith("exit ")][-1]
    got = []
    for l in o:
        m = re.match(r".*?%s:(\d+): error: ([\w-]+):" % re.escape(b), l)
        if m and not l.startswith("cerastes: error"): got.append((m.group(2), int(m.group(1))))
    internal = any("internal check" in l or "cerastes bug" in l for l in o)
    if verified:
        ok = (ex == "exit 0") and any("verified" in l for l in o)
        ver += ok
    else:
        ok = (ex == "exit 1") and sorted(got) == sorted(exp) and not internal
        err += ok
    if not ok:
        bad += 1
        print("MISMATCH", b, "expect", "verified" if verified else exp, "got", got, ex, "internal" if internal else "")
        for l in o[:4]: print("    ", l[:300])
print("%s: %d run, %d verified-ok, %d error-ok, %d bad" % (std, n, ver, err, bad))
