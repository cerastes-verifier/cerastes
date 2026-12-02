import sys, collections
from pathlib import Path
sys.path.insert(0, "scripts")
import lint_mutate as lm
tot = collections.Counter(); shown = 0
for root in sys.argv[1:]:
    for f in sorted(Path(root).rglob("*.vpr")):
        lines = f.read_text(errors="replace").split("\n")
        a, b = lm.row_coverage(lines)
        if a != b:
            tot[f.name] += a - b
            if shown < 4:
                shown += 1
                attributed = {n for m in lm.methods_of(lines) for n in m.rows}
                miss = [i + 1 for i, l in enumerate(lines) if l.strip().startswith(("requires ", "ensures ")) and lm.CLAUSE_RE.match(l) and i + 1 not in attributed]
                print(f.name, a, b, miss[:3])
                i = miss[0] - 1
                for j in range(max(0, i - 3), i + 1): print("   ", j + 1, lines[j][:150])
print(len(tot), sum(tot.values()))
