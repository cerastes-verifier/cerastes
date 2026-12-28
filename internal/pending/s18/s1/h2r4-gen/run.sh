#!/usr/bin/env bash
# run.sh [-b bin] files...: accepted / refused through the no-prover hook
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1
B=h2g; while getopts b: o; do case $o in b) B=$OPTARG;; esac; done; shift $((OPTIND-1))
one() { f=$1; B=$2; S=$3; m=c23; case $f in *.cpp) m=c++20;; esac
 o=$("$S/tools/memrun" timeout 120 "$S/frozen/$B/cerastes" verify "$f" --std=$m --cerastes_verify_selftest=silicon_timeout 2>&1 </dev/null); c=$?
 n=${f#$S/auditor-h2r4/p8/}
 if [ $c = 3 ] && grep -q "Silicon did not finish within 0 seconds" <<<"$o"; then echo "ACCEPTED  $n $B"; else echo "exit $c   $n $B: $(grep -E 'error|internal|Error' <<<"$o" | head -2 | cut -c1-520 | sed "s#$S/auditor-h2r4/p8/##g")"; fi; }
export -f one
for f in "$@"; do echo "$f $B $S"; done | xargs -P 8 -L1 bash -c 'one "$@"' _ | sort
