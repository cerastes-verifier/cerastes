#!/usr/bin/env bash
# proof-c1-probe.sh <name> <revision>: the probe build for proof-c1.sh's readings sweep.  A detached worktree of <revision> in
# build/m5b/p1/<name>-probe-wt with the two inert driver switches of Step 0 (apply-switches.py), its `cerastes` frozen as
# build/m5b/p1/frozen/<name>-probe/cerastes.  Never a binary that any other step or test uses.
set -euo pipefail
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1
N=${1:?name}
REV=${2:?revision}
D=$S/$N-probe-wt
F=$S/frozen/$N-probe
"$S/tools/mkwt.sh" "$N-probe-wt" "$REV" "$N-probe"
env -C "$D" python3 "$S/edg-backend-e/lists-final/scripts/apply-switches.py"
# mkwt.sh left a symlink to the frozen (unpatched) binary where the build writes: take it away first
rm "$D/build/cerastes"
flock /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/build.lock nice -n 5 cmake --build "$D/build/cmake" -j "${JOBS:-10}" --target cerastes
cp -L "$D/build/cerastes" "$F/cerastes"
(cd "$F" && sha256sum cerastes > SHA256SUMS)
echo "probe build (readings switch): $F/cerastes"
