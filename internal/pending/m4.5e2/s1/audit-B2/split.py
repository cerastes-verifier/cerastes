#!/usr/bin/env python3
# audit B2: split a probe file into one file per probe function (<stem>__<fn>.c); the prelude (includes, types, globals,
# helpers named in KEEP) is copied into each. A probe function's leading comment lines go with it.
import re, sys, os
KEEP = {"buf_destroy"}
for path in sys.argv[1:]:
    lines = open(path).read().split("\n")
    stem = os.path.splitext(os.path.basename(path))[0]
    # find top-level function starts: a line matching ^(int|void) name(
    starts = [i for i, l in enumerate(lines) if re.match(r"^(int|void) (\w+)\(", l)]
    blocks = []
    for s in starts:
        name = re.match(r"^(int|void) (\w+)\(", lines[s]).group(2)
        b = s
        while b > 0 and lines[b - 1].startswith("//"):
            b -= 1
        e = s
        while lines[e] != "}":
            e += 1
        blocks.append((name, b, e))
    first = blocks[0][1]
    prelude = lines[:first]
    for name, b, e in blocks:
        if name in KEEP:
            prelude += lines[b:e + 1] + [""]
    for name, b, e in blocks:
        if name in KEEP:
            continue
        out = prelude + lines[b:e + 1] + [""]
        out[0] = out[0] + f" [split: {name}]"
        open(f"{stem}__{name}.c", "w").write("\n".join(out))
        print(f"{stem}__{name}.c")
