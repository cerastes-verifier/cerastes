#!/bin/sh
# raw.sh <file.vpr>...: Silicon as the driver runs it (4 provers), raw output tail
for v in "$@"; do
  echo "--- raw silicon on $v"
  timeout 300 "$CERASTES_JAVA" -Xss128m -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 --numberOfParallelVerifiers 4 "$v" 2>&1 | cut -c1-300 | tail -6
done
