# rows.py name...: verdict, seconds and each Silicon error of logs/<name>.log mapped through fn/<name>.vpr.map to the C line.
import re, sys
for name in sys.argv[1:]:
    base = "fn/" + name
    m = {}
    for line in open(base + ".vpr.map"):
        f = line.rstrip("\n").split("\t")
        m.setdefault(int(f[0]), []).append(f)
    vpr = open(base + ".vpr").read().split("\n")
    log = open("logs/%s.log" % name).read()
    head = re.search(r"(finished verification successfully|found \d+ errors?)", log)
    wall = re.search(r"rc=(\d+) wall=([\d.]+)", log)
    print("== %s: %s [rc=%s %.1fs]" % (name, head.group(1) if head else "NO VERDICT", wall.group(1), float(wall.group(2))))
    for e in re.finditer(r"\[\d+\] (.*?) \(\S+\.vpr@(\d+)\.", log):
        ln = int(e.group(2))
        rows = m.get(ln, [])
        if rows:
            r = rows[0]
            cl = open(r[3]).read().split("\n")[int(r[4]) - 1].strip()
            print("   vpr %d %-14s %s:%s `%s` | %s" % (ln, r[2], r[3], r[4], cl[:60], r[6][:80]))
        else:
            print("   vpr %d UNMAPPED: %s" % (ln, vpr[ln - 1].strip()[:100]))
        print("      %s" % e.group(1)[:160])
