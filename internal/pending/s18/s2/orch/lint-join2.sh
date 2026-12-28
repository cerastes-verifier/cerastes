#!/usr/bin/env bash
# the merged lint: both whole suites in shards, from the frozen checkout join2-wt
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2; W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18
until [ -e "$S/frozen/join2/README" ]; do sleep 5; done
cd "$S/join2-wt" || exit 1; . build/env.sh
for t in test_lint_viper test_lint_mutate; do n=8; [ $t = test_lint_mutate ] && n=6
  CERASTES_JOBS=1 nice -n 10 python3 -B "$W/internal/pending/m4.5e3/s2/tools/lint_shards.py" "$S/join2-wt/scripts" $t $n "$S/lint-join2/$t" > "$S/orch/lint-join2-$t.log" 2>&1; echo "$t rc=$? $(date -u +%H:%M:%SZ)" >> "$S/orch/lint-join2.done"; done
