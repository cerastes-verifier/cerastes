#!/usr/bin/env bash
# lane_silicon.sh <file.vpr> [seconds]: Silicon on a (hand-edited) .vpr on our clang4 lane, with the driver's own options
# (src/driver/silicon.cpp: -Xss128m, --numberOfErrorsToReport 0, 16 provers, --exhaleMode=2 when the file declares a predicate).
# Prints Silicon's output, then one line: outcome=... exit=... seconds=... run=<box directory>.  Default limit 300 s.
. "$(dirname "$0")/lane_common.sh"
[ $# -ge 1 ] && [ -f "$1" ] || { echo "usage: lane_silicon.sh <file.vpr> [seconds]" >&2; exit 2; }
file=$1; LIMIT=${2:-300}
[[ "$LIMIT" =~ ^[0-9]+$ ]] || { echo "lane_silicon: '$LIMIT' is no number of seconds" >&2; exit 2; }
extra=; grep -q '^predicate ' "$file" && extra=--exhaleMode=2
new_run
lssh "mkdir -p $LANE/runs/$ID" || exit 2
scp -q "${MUX[@]}" "$file" "$BOX:$LANE/runs/$ID/program.vpr" || exit 2
lssh "docker exec -w /lane/runs/$ID $CTR bash -c '. $S/base-wt/build/env.sh; export TMPDIR=/lane/tmp; s=\$(date +%s.%N); timeout -k 10 $LIMIT \"\$CERASTES_JAVA\" -Xss128m -jar \"\$SILICON_JAR\" --z3Exe \"\$Z3_EXE\" --numberOfErrorsToReport 0 --numberOfParallelVerifiers 16 $extra program.vpr > out.log 2>&1; rc=\$?; e=\$(date +%s.%N); cat out.log; if [ \$rc = 124 ] || [ \$rc = 137 ]; then o=not-measured; elif grep -q \"finished verification successfully\" out.log; then o=verified; elif grep -qE \"Silicon found [0-9]+ error\" out.log; then o=error; else o=tool-failure; fi; echo \"outcome=\$o exit=\$rc seconds=\$(echo \"\$e - \$s\" | awk \"{printf \\\"%.1f\\\", \\\$1 - \\\$3}\") run=$LANE/runs/$ID\"'"
