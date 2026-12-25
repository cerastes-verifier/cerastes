#!/usr/bin/env bash
# run.sh <dir with cerastes and cerastes-fe> [classes]: the Part F mutation lane (briefing test-mutator-2, item 2), 6 jobs, under memrun.
# Prepared, NOT started.  Start it from anywhere; it freezes the binaries into lane/bin first.  Default classes: the five walk classes of session 1.
# Before it: `pgrep -c java` and `free -g`; no other viper_mutate or verifier batch of this agent's share beside it.
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; S=$W/build/s14/s2; D=$S/test-mutator-b/lane
src=$1; classes=${2:-walk-giveback-dropped,walk-giveback-moved,walk-step-dropped,walk-linkrow-dropped,walk-wc-dropped}
mkdir -p "$D/bin"; cp "$src/cerastes" "$src/cerastes-fe" "$D/bin/"; (cd "$D/bin" && sha256sum cerastes cerastes-fe > SHA256SUMS)
python3 "$D/list.py"
"$D/regen.sh" "$D/bin/cerastes" | tail -2
cd "$W"; . build/env.sh
export TMPDIR="$D/tmp"; mkdir -p "$TMPDIR"
date -u > "$D/started"
MEM_ONE=34G "$S/tools/memrun" nice -n 10 python3 scripts/viper_mutate.py --vpr-dir "$D/vpr" --classes "$classes" \
  --jobs 6 --summary --out "$D/walk-mutants.jsonl" $(cat "$D/list.txt") 2> "$D/walk-mutants.err" | tee "$D/walk-mutants.summary"
MEM_ONE=34G "$S/tools/memrun" nice -n 10 python3 "$D/failing_rows.py"
nice -n 10 python3 "$D/analyze.py" > "$D/analysis.txt"
nice -n 10 python3 "$D/classify.py" > "$D/classify.txt"
MEM_ONE=34G "$S/tools/memrun" nice -n 10 python3 "$D/rowdrop.py" > "$D/rowdrop.txt"
MEM_ONE=34G "$S/tools/memrun" nice -n 10 python3 "$D/k2drop.py" > "$D/k2drop.log"
date -u > "$D/finished"
