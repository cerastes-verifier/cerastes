#!/usr/bin/env bash
# cmprej.sh <base name> <new name>: waits for <new>'s rejtexts, then compares the raw rejection outputs with the checkouts' and frozen binaries' paths normalized
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1; A=$1; B=$2
until grep -q '^rejtexts rc=' "$S/$B/steps.txt" 2>/dev/null; do sleep 10; done
python3 - "$S" "$A" "$B" <<'PY'
import os, sys
S, A, B = sys.argv[1:]
# the first line is the command (the binary's and wrapper's paths differ by construction): compared as its arguments only
def norm(t, n):
    head, _, rest = t.partition("\n")
    head = " ".join(a.rsplit("/", 1)[-1] if a.endswith(("/cerastes", "cerastes-fe.sh")) else a for a in head.split(" "))
    return (head + "\n" + rest).replace(f"{S}/{n}-wt", "@WT@").replace(f"{S}/frozen/{n}", "@BIN@").replace("@WT@/build/", "@BIN@/")
a, b = set(os.listdir(f"{S}/{A}/rej-out")), set(os.listdir(f"{S}/{B}/rej-out"))
diff = [f for f in sorted(a & b) if norm(open(f"{S}/{A}/rej-out/{f}").read(), A) != norm(open(f"{S}/{B}/rej-out/{f}").read(), B)]
print(f"{len(a & b)} compared, {len(diff)} differ, only {A}: {len(a - b)}, only {B}: {len(b - a)}"); print("\n".join(diff[:20] + sorted(a ^ b)[:20]))
PY
