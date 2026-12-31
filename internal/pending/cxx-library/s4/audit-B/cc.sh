#!/bin/bash
# cc.sh "<compiler+flags>" file major label
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s4
sed "s/MAJOR/$3/g" $2 > $S/audit-B/b/tmp_$$.cpp
out=$(LC_ALL=C $1 -I$S/b1-wt/include -c -o /dev/null $S/audit-B/b/tmp_$$.cpp 2>&1); rc=$?; rm $S/audit-B/b/tmp_$$.cpp
echo "$(basename $2 .cpp) major=$3 | $1 | $([ $rc = 0 ] && echo ACCEPTED || echo "refused: $(echo "$out" | grep -m1 'error' | sed 's/.*error: //' | cut -c1-110)")"
