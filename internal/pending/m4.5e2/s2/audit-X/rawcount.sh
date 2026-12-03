#!/bin/sh
# rawcount.sh <file.vpr>...: Silicon as the driver runs it; count prover warnings and print the verdict line
for v in "$@"; do
  timeout 300 "$CERASTES_JAVA" -Xss128m -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 --numberOfParallelVerifiers 1 "$v" > "$v.raw" 2>&1
  echo "--- $v: prover warnings $(grep -c 'Prover warning' "$v.raw"); $(grep -E 'Silicon (finished|found)' "$v.raw" | head -1)"
done
