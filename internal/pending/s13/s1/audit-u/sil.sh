#!/usr/bin/env bash
# sil.sh <vpr>: direct Silicon, in one of this audit's two slots
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1; A=$S/audit-u; . $S/v1-wt/build/env.sh; f=$1
while :; do for k in 1 2; do exec 9>$A/slots/$k; if flock -n 9; then break 2; fi; done; sleep 0.5; done
$S/tools/memrun env TMPDIR=$A/tmp timeout -k 10 280 $CERASTES_JAVA -Xss128m -jar $SILICON_JAR --z3Exe $Z3_EXE --numberOfErrorsToReport 0 --exhaleMode=2 $f > $f.out 2>&1 9>&-; echo "exit $?" >> $f.out
