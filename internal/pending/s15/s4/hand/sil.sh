#!/usr/bin/env bash
# sil.sh <file.vpr>...: the pinned Silicon on Viper files in the session's memory slice; <file>.out; exit code and seconds appended
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s4
. /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/env.sh
one() {
  f="$1"
  extra=""; grep -q "^predicate " "$f" && extra="--exhaleMode=2"
  t0=$(date +%s)
  setsid --wait "$S/tools/memrun" timeout -k 5 300 "$CERASTES_JAVA" -Xss128m -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" \
    --numberOfErrorsToReport 0 --numberOfParallelVerifiers 2 $extra "$f" > "$f.out" 2>&1
  e=$?
  echo "exit $e $(( $(date +%s) - t0 ))s" >> "$f.out"
  echo "$(basename $f): exit $e $(( $(date +%s) - t0 ))s $(grep -c '\[0\]\|^ *\[' $f.out) lines"
}
export -f one; export S CERASTES_JAVA SILICON_JAR Z3_EXE
printf '%s\n' "$@" | xargs -P 3 -I{} bash -c 'one {}'
