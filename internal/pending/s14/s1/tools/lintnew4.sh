#!/usr/bin/env bash
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; S=$W/build/s14/s1; cd "$W" || exit 1
. build/env.sh
git diff --name-only --diff-filter=AM refs/tmp/s14-s1-k3 refs/tmp/s14-s1-k4 -- 'tests/*.c' > "$S/k4new/list.txt"
while read -r f; do for m in c23 c++20; do n=$(basename "$f").$m.vpr; $S/wbin/cerastes verify "$f" --std=$m --keep-vpr="$S/k4new/$n" --cerastes_verify_selftest=silicon_timeout > /dev/null 2>&1; done; done < "$S/k4new/list.txt"
ls "$S"/k4new/*.vpr | wc -l; CERASTES_JOBS=4 python3 scripts/lint_viper.py "$S"/k4new/*.vpr 2>&1 | tail -4
