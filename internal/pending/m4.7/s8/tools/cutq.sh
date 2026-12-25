#!/usr/bin/env bash
# cutq.sh <base rev>: Part Q's commits, one on the other: q0 (seal, move), q1, q2, q3 with their tests, pages, examples and record text
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7; S=$W/build/m4.7/s8
bash $S/tools/sidecut.sh fq0 "$1" $S/msg-q0 "$S/part-q0.patch $S/part-q0b.patch" - 2>&1 | tail -2
HOOK="cp -r $S/test-mutator/Q1/doc/. doc/; python3 $S/pages/pages_q1.py" bash $S/tools/sidecut.sh fq1 refs/tmp/m4.7-s8-fq0 $S/msg-q1 "$S/part-q1.patch $S/part-q1b.patch $S/part-q1l.patch" $S/test-mutator/Q1 2>&1 | tail -2
HOOK="python3 $S/pages/pages_q2.py" bash $S/tools/sidecut.sh fq2 refs/tmp/m4.7-s8-fq1 $S/msg-q2 "$S/part-q2.patch $S/part-q2b.patch $S/part-q2l.patch" $S/test-mutator/Q2 2>&1 | tail -2
HOOK="cp -r $S/test-mutator/Q3/doc/. doc/; python3 $S/pages/pages_q3.py; python3 $S/rec/rec_q3.py; cp $W/internal/encoding.md $W/internal/il-inventory.md internal/" bash $S/tools/sidecut.sh fq3 refs/tmp/m4.7-s8-fq2 $S/msg-q3 "$S/part-q3.patch $S/part-q3b.patch $S/part-q3l.patch" $S/test-mutator/Q3 2>&1 | tail -2
