import sys, time
sys.path.insert(0, "/tmp/claude-1000/s/477356763462/scratchpad/ql")
import h
from pathlib import Path
S = Path(h.W) / "build/m4.6/s9"
for root in (S / "base/vpr", S / "base/st"):
    t0 = time.time()
    n = rew = prob = heads = chains = remn = 0
    for p in sorted(root.rglob("*.vpr")):
        text = h.read(p)
        r, pr, src2, p657, src0 = h.lends(text)
        n += 1
        if r or pr:
            print("NOT A NO-OP", p, len(r), pr[:1])
        rew += len(r); prob += len(pr)
        if "? (write" in text:
            remn += 1
    print(f"{root}: files {n}, rewritten lines {rew}, lend problems {prob}, files with the text '? (write' {remn}; {time.time() - t0:.0f}s", flush=True)
