#!/usr/bin/env bash
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; D=$W/build/s14/s2/test-mutator-b/lane
cd "$W"; . build/env.sh
python3 scripts/viper_mutate.py --vpr-dir "$D/vpr" --classes "$1" --count-only --out "$D/count.jsonl" $(cat "$D/list.txt") 2>"$D/count.err" | tail -30
echo "--- stderr:"; head -40 "$D/count.err"
