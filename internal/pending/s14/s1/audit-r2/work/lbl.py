import re, sys, pathlib
n = bad = files = 0
for root in sys.argv[1:]:
    for p in pathlib.Path(root).rglob("*.vpr"):
        files += 1
        for meth in re.split(r"(?m)^(?=method )", p.read_text()):
            gs = set(re.findall(r"(?m)^\s*goto (l_brk__\d+)\s*$", meth))
            for l in re.findall(r"(?m)^\s*label (l_brk__\d+)\s*$", meth):
                n += 1
                if l not in gs: bad += 1; print(p.name, l) if bad < 5 else None
print(files, "files,", n, "labels l_brk,", bad, "without a goto")
