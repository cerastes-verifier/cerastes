#!/usr/bin/env bash
# The walk mutation lane (record 0077 item 13): every walk test's kept-walk mutants, 4 jobs, through memrun.  Run after Commit 1, on a build/ of it.
# Silicon stops at 300 s a run: the slow tree walks show as `invalid` (timed out), not as survivors.  Do not run beside another runner.
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; S=$W/build/s14/s1; D=$S/test-mutator-c/lane
cd "$W"
. build/env.sh
ls tests/memory/own_walk_*.c tests/memory/negative/own_walk_*.c > "$D/list.txt"
rm -rf "$D/vpr"
python3 scripts/regen_vpr.py --out "$D/vpr" -j 4 --only $(cat "$D/list.txt")
export TMPDIR="$D/tmp"; mkdir -p "$TMPDIR"
MEM_ONE=20G "$S/tools/memrun" nice -n 10 python3 scripts/viper_mutate.py --vpr-dir "$D/vpr" \
  --classes walk-giveback-dropped,walk-giveback-moved,walk-step-dropped,walk-linkrow-dropped,walk-wc-dropped \
  --jobs 4 --summary --out "$D/walk-mutants.jsonl" $(cat "$D/list.txt") 2> "$D/walk-mutants.err" | tee "$D/walk-mutants.summary"
