import sys, re
sys.path.insert(0, "/tmp/claude-1000/s/477356763462/scratchpad/ql")
import h
from pathlib import Path
S = Path(h.W) / "build/m4.6/s9"
L = S / "il-analyst-668b/lend/tests/memory"
B = S / "il-analyst-668b/lend_base/tests/memory"

def load(name, root=L):
    p = root / name
    return h.read(p), h.read_map(p)

def run(label, text, mp, show=True):
    rew, probs, src2, p657, src0 = h.lends(text)
    fullp = h.full(text, mp, "x.vpr")
    verdict = "ACCEPTED" if not fullp else "refused"
    print(f"[{verdict}] {label}: lend-rule problems {len(probs)}, full problems {len(fullp)}, rewritten {len(rew)}")
    if show:
        for x in fullp[:3]:
            print("     ", x[:330])
    return rew, probs, fullp

def edit(text, n, fn):
    lines = text.split("\n")
    old = lines[n - 1]
    lines[n - 1] = fn(old)
    assert lines[n - 1] != old, (n, old)
    return "\n".join(lines)

def line(text, n):
    return text.split("\n")[n - 1]
