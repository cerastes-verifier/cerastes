import sys, os
sys.path.insert(0, "scripts")
import run_tests as rt
bad = 0
n = 0
for line in open("build/m4.6/s5/test-mutator-c2t/manifest.tsv"):
    p = line.split("\t")[0]
    text = open(p).read()
    suffix = os.path.splitext(p)[1]
    exp = rt.parse_header(text, suffix)
    n += 1
    if isinstance(exp, rt.HeaderError):
        bad += 1
        print(p, exp)
    tw = [l for l in text.splitlines() if l.startswith("// twin:")]
    for t in tw:
        tp = t.split(":", 1)[1].strip()
        if not os.path.exists(tp):
            bad += 1
            print(p, "twin missing", tp)
print(n, "headers,", bad, "bad")
