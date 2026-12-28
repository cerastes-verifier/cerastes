#!/usr/bin/env python3
"""compare each fixture's Silicon output with its header; print the error rows"""
import re, sys, glob, os
for f in sorted(glob.glob(os.path.join(sys.argv[1], "*.vpr"))):
    src = open(f).read().split("\n")
    out = open(f + ".out").read()
    exp = src[0].replace("// expect: ", "")
    errs = re.findall(r"^\s+\[\d+\] (.*?)\s*\(.*?@(\d+)\.\d+", out, re.M)
    if "successfully" in out:
        got = "verified"
    elif errs:
        got = f"errors {len(errs)}"
    else:
        got = "??? " + out[-300:]
    mark = "ok " if got == exp else "DIFF"
    tags = []
    for msg, ln in errs:
        line = src[int(ln) - 1]
        t = re.findall(r"//([^/]*)$", line)
        tags.append((t[0].strip() if t else "L" + ln) + " [" + msg.split(".")[0][:28] + " / " + (msg.split(". ")[1][:60] if ". " in msg else "") + "]")
    print(f"{mark} {os.path.basename(f)[:-4]:26} exp {exp:9} got {got:9} {'; '.join(tags)}")
