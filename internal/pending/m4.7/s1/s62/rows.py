# rows.py <dir/name>...: each Silicon error of logs/<name>.log mapped through <dir/name>.vpr.map to the C line.
import re, sys, os
for base in sys.argv[1:]:
    name = os.path.basename(base)
    m = {}
    for line in open(base + ".vpr.map"):
        f = line.rstrip("\n").split("\t")
        m.setdefault(int(f[0]), []).append(f)
    src = {}
    log = open("logs/%s.log" % name).read()
    head = re.search(r"(finished verification successfully|found \d+ errors?)", log)
    wall = re.search(r"rc=(\d+) wall=([\d.]+)", log)
    print("== %s: %s [rc=%s %.1fs]" % (name, head.group(1) if head else "NO VERDICT", wall.group(1), float(wall.group(2))))
    for e in re.finditer(r"\[\d+\] (.*?) \(\S+\.vpr@(\d+)\.", log):
        ln = int(e.group(2))
        rows = m.get(ln, [])
        vpr = open(base + ".vpr").read().split("\n")[ln - 1].strip()
        for r in rows[:1]:
            path = r[3] if os.path.exists(r[3]) else os.path.join(os.path.dirname(base), r[3])
            cl = open(path).read().split("\n")[int(r[4]) - 1].strip()
            print("   vpr %d %-12s %s:%s  `%s`  | %s" % (ln, r[2], r[3], r[4], cl[:60], r[6][:90]))
        if not rows:
            print("   vpr %d UNMAPPED: %s" % (ln, vpr[:100]))
        print("      %s" % e.group(1)[:140])
