#!/usr/bin/env bash
# lintmut.sh: test_lint_mutate.py whole, one process a class, 5 at a time, from a checkout of c4's scripts
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; S=$W/build/s14/s1; O=$S/lm; cd "$W" || exit 1
. build/env.sh; export CERASTES_JOBS=1
rm -f "$O"/*.log; grep -oE '^class [A-Za-z0-9_]+\(unittest.TestCase\)|^class [A-Za-z0-9_]+\([A-Za-z]+\)' scripts/test_lint_mutate.py | sed -E 's/class ([A-Za-z0-9_]+).*/\1/' > "$O/classes.txt"
xargs -P 5 -I{} sh -c 'nice -n 5 python3 scripts/test_lint_mutate.py {} > '"$O"'/{}.log 2>&1; echo "{} rc=$?" >> '"$O"'/rc.txt' < "$O/classes.txt"
echo ALL >> "$O/rc.txt"
