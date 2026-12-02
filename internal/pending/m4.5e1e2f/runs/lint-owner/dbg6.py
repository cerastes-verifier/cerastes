import sys, re
from pathlib import Path
sys.path.insert(0, "scripts")
import lint_mutate as lm
seen = 0
for row in Path("build/e1e2f-lint-ref/bat2.tsv").read_text().splitlines():
    f = row.split("\t")
    if f[0] == "CLEAN" and f[1] == "loaded-restated" and "counts 0 restated as 4" in f[4]:
        text = Path(f[2]).read_text().split("\n")[int(f[3]) - 1]
        for s, e, v in lm.count_positions(text):
            if v == 0:
                print(Path(f[2]).name, f[3], repr(text[max(0, s - 60):e + 12]))
        seen += 1
        if seen >= 2: break
