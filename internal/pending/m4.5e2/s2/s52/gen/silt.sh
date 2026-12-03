#!/usr/bin/env bash
# Silicon's own reported time for one .vpr (java command line of scripts/run_tests.py silicon_command); usage: silt.sh <rounds> <files...>
cd /work/cerastes
. build/env.sh
rounds=$1; shift
P=${SILPROV:-1}
for r in $(seq 1 $rounds); do
  for f in "$@"; do
    out=$("$CERASTES_JAVA" -Xss128m -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 --numberOfParallelVerifiers $P "$f" 2>&1)
    t=$(echo "$out" | grep -o 'in [0-9.]*s\|in [0-9.]* seconds' | head -1)
    echo "$(basename $f) $t load=$(cut -d' ' -f1 /proc/loadavg)"
  done
done
