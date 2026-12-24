#!/usr/bin/env bash
# stack.sh: the remaining commits, one on the other: c834 (834, 835) on <base>, cs2, c836. usage: stack.sh <base rev>
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7; S=$W/build/m4.7/s7
HOOK="cp -r $S/edg-backend-g/tests/memory/. tests/memory/; python3 $S/tools/rec_834.py; python3 $S/tools/pages_834.py" bash $S/tools/sidecut.sh c834 "$1" $S/msg-834 "$S/part-834.patch $S/part-834b.patch" $S/test-mutator/Q834 2>&1 | tail -2
HOOK="python3 $S/tools/st_fix.py .; python3 $S/tools/rec_s2.py; python3 $S/tools/pages_s2.py" bash $S/tools/sidecut.sh cs2 refs/tmp/m4.7-s7-c834 $S/msg-cs2 "$S/part-s2-nost.patch $S/counts-s2.patch" $S/test-mutator/S2 2>&1 | tail -3
HOOK="python3 $S/tools/rec_836.py; python3 $S/tools/pages_836.py" bash $S/tools/sidecut.sh c836 refs/tmp/m4.7-s7-cs2 $S/msg-836 "$S/part-836.patch" - 2>&1 | tail -2
