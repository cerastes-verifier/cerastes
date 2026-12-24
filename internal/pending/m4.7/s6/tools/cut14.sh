#!/usr/bin/env bash
# cut14.sh: Part L's commit object on HEAD, with the lint's files taken from W
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7; S=$W/build/m4.7/s6
HOOK="for f in lint_viper lint_mutate test_lint_viper test_lint_mutate; do cp $W/scripts/\$f.py scripts/\$f.py; done; mkdir -p scripts/testdata/q76_pairs; cp $W/scripts/testdata/q76_pairs/* scripts/testdata/q76_pairs/; sed -i 's/^VIR_CASES_MIN=5179\$/VIR_CASES_MIN=5200/; s/^VIR_REJECTIONS_MIN=1593\$/VIR_REJECTIONS_MIN=1597/' scripts/check.sh && grep '^VIR_.*MIN' scripts/check.sh && python3 $S/tools/pages_l.py" $S/tools/sidecut.sh c14 HEAD $S/msg-c14.txt "$S/part-l-vir.patch $S/part-l-encoder.patch $S/part-l-selftest-flips.patch" $S/test-mutator/L 2>&1 | grep -v 'Applied\|Falling' | tail -5
