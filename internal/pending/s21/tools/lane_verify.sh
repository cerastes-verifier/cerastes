#!/usr/bin/env bash
# lane_verify.sh <file.c|.cpp> [cerastes verify options]: verify a file on our clang4 lane with a frozen binary (default: the base).
#   F=<name>   the frozen build S/frozen/<name> with S/<name>-wt (default base; push another first: lane_push.sh <name>)
#   LIMIT=<s>  time limit (default 300)      OUT=<local dir>  fetch out.vpr, out.vpr.map and out.log there
#   EXTRA="a.h b.h"  further files to put beside the source
# Prints the tool's output, then one line: outcome=... exit=... seconds=... run=<box directory>.  A timeout or a kill is "not-measured".
. "$(dirname "$0")/lane_common.sh"
[ $# -ge 1 ] && [ -f "$1" ] || { echo "usage: lane_verify.sh <file> [verify options]" >&2; exit 2; }
file=$1; shift
F=${F:-base}; LIMIT=${LIMIT:-300}
new_run; base=$(basename "$file")
lssh "mkdir -p $LANE/runs/$ID" || exit 2
# shellcheck disable=SC2086
put "$file" ${EXTRA:-} || exit 2
keep=--keep-vpr=/lane/runs/$ID/out.vpr
for a in "$@"; do case "$a" in --keep-vpr*) keep=;; esac; done
q=$(printf '%q ' "$base" ${keep:+"$keep"} "$@")
lssh "docker exec -w /lane/runs/$ID $CTR bash -c '. $S/$F-wt/build/env.sh; export TMPDIR=/lane/tmp; s=\$(date +%s.%N); timeout -k 10 $LIMIT \"\$CERASTES_VERIFY\" verify \"\$@\" > out.log 2>&1; rc=\$?; e=\$(date +%s.%N); cat out.log; case \$rc in 0) o=verified;; 1) o=error;; 2) o=rejected;; 3) o=tool-failure;; 124|137) o=not-measured;; *) o=other;; esac; echo \"outcome=\$o exit=\$rc seconds=\$(echo \"\$e - \$s\" | awk \"{printf \\\"%.1f\\\", \\\$1 - \\\$3}\") run=$LANE/runs/$ID\"' _ $q"
rc=$?
if [ -n "${OUT:-}" ]; then
  mkdir -p "$OUT"
  for f in out.log out.vpr out.vpr.map; do scp -q "${MUX[@]}" "$BOX:$LANE/runs/$ID/$f" "$OUT/" 2>/dev/null; done
fi
exit $rc
