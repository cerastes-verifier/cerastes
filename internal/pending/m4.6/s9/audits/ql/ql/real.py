import sys, time
sys.path.insert(0, "/tmp/claude-1000/s/477356763462/scratchpad/ql")
import h
from pathlib import Path
S = Path(h.W) / "build/m4.6/s9"
new_root = S / "il-analyst-668b/lend"
base_root = S / "il-analyst-668b/lend_base"
t0 = time.time()
nfiles = nrew = nfileswith = nprob = nfullprob = nmis = 0
frames = {}
import re
for p in sorted(new_root.rglob("*.vpr")):
    rel = p.relative_to(new_root)
    text = h.read(p)
    rew, probs, src2, p657, src0 = h.lends(text)
    nfiles += 1
    nrew += len(rew)
    nfileswith += bool(rew)
    nprob += len(probs)
    for n, w in probs:
        print("LEND PROBLEM", rel, n, w[:200])
    b = base_root / rel
    if b.is_file():
        _r, bp, bsrc, _p, _s0 = h.lends(h.read(b))
        if _r or bp:
            print("BASE REWRITES/PROBLEMS", rel, len(_r), bp[:1])
        if bsrc.code != src2.code:
            nmis += 1
            for i, (x, y) in enumerate(zip(bsrc.code, src2.code), start=1):
                if x != y:
                    print("MISMATCH", rel, i, "\n  base:", x[:300], "\n  new :", y[:300]); break
            if len(bsrc.code) != len(src2.code):
                print("LEN MISMATCH", rel, len(bsrc.code), len(src2.code))
    else:
        print("NO BASE", rel)
    for n in rew:
        c = src0.code[n - 1]
        m = re.match(r"^\s*(t__[0-9]+ := f_|[\w$']+(?:, [\w$']+)* := f_|f_|t__[0-9]+ := |assert none < |assert perm\(.*?\) >= |assert .* < write$|\S+)", c)
        k = m.group(1) if m else "?"
        k = re.sub(r"[0-9]+", "N", k)[:40]
        frames[k] = frames.get(k, 0) + 1
    if len(sys.argv) > 1:
        fp = h.full(text, h.read_map(p), str(rel))
        nfullprob += len(fp)
        for x in fp:
            print("FULL", x[:300])
print(f"files {nfiles}, with rewritten lines {nfileswith}, rewritten lines {nrew}, lend problems {nprob}, files whose rewritten code != base code {nmis}, full-lint problems {nfullprob if len(sys.argv) > 1 else 'not run'}; {time.time() - t0:.0f}s")
print("frames of rewritten lines:", frames)
