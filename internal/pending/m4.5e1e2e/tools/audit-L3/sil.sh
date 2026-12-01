#!/usr/bin/env bash
# sil.sh <vpr under build/audit-L3>: run the pinned Silicon on a Viper file as the driver does (round A2's script, for this round's directory)
f="$1"
case "$f" in build/audit-L3/*) ;; *) echo "refusing $f"; exit 9;; esac
. build/env.sh
timeout 600 "$CERASTES_JAVA" -Xss128m -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 --numberOfParallelVerifiers 4 "$f" > "$f.sil" 2>&1
echo "$f: silicon exit=$? ; $(grep -c "^  \[" "$f.sil") error rows ; $(tail -n 2 "$f.sil" | tr '\n' ' ' | cut -c1-160)"
