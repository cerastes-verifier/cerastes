import sys, time
sys.path.insert(0, "/tmp/claude-1000/s/477356763462/scratchpad/ql")
import h
import lint_mutate as lm
from pathlib import Path
lv = h.lv
D = Path(h.W) / "scripts/testdata/q668_lends"
t0 = time.time()
tot = surv = notmine = 0
per = {}
for p in sorted(D.glob("lend_*.vpr")):
    lines = h.read(p).split("\n")
    mp = h.read_map(p)
    for m in lm.generate(lines, lm.LEND_CLASSES, "contracts"):
        mt, mm = lm.apply(lines, mp, m)
        probs = lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")
        tot += 1
        per[m.cls] = per.get(m.cls, 0) + 1
        if not probs:
            surv += 1
            print("SURVIVOR", p.name, m.cls, m.line, m.desc)
        elif not [x for x in probs if int(x.split(":")[1]) == m.line and "Amended in session 9" in x]:
            notmine += 1
            print("REFUSED BUT NOT BY THE RULE AT ITS LINE", p.name, m.cls, m.line, m.desc, probs[0][:160])
print(f"mutants {tot} in {len(per)} classes; accepted by the full lint {surv}; refused but with no message of the rule at the mutated line {notmine}; {time.time() - t0:.0f}s")
print(sorted(per.items()))
