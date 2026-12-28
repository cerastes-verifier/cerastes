#!/usr/bin/env python3
"""check.py <dir>: expected vs seen for each <dir>/*.vpr with <file>.out; prints a table, exit 1 if any differs"""
import glob, os, re, sys
bad = 0
for f in sorted(glob.glob(sys.argv[1] + "/*.vpr")):
    src = open(f).read().split("\n")
    exp = src[0].replace("// expect: ", "")
    if not os.path.exists(f + ".out"):
        continue
    out = open(f + ".out").read()
    t = open(f + ".time").read().split() if os.path.exists(f + ".time") else ["?", "?", "?"]
    if "finished verification successfully" in out:
        seen, tags = "verified", []
    else:
        lines = [int(x) for x in re.findall(r"@(\d+)\.\d+(?:--\d+\.\d+)?\)", out)]
        tags = []
        for ln in lines:
            m = re.search(r"//([A-Z0-9]+)\s*$", src[ln - 1])
            tags.append(m.group(1) if m else "L%d" % ln)
        seen = "errors %d @ %s" % (len(lines), " ".join(tags)) if lines else "NO-VERDICT(%s)" % out.strip().split("\n")[-1][:90]
    ok = seen == exp or (exp == "errors %d" % len(tags) and tags)
    bad += not ok
    print("%-28s %-6s exp[%s] seen[%s] %ss%s" % (os.path.basename(f)[:-4], "ok" if ok else "DIFF", exp, seen, t[2][:5] if len(t) > 2 else "?", "" if t[1] in ("0", "1") else " exit=" + t[1]))
sys.exit(1 if bad else 0)
