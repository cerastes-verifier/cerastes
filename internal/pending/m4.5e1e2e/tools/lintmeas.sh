#!/usr/bin/env bash
# lintmeas.sh <name> <vir-ref> <scripts-ref>
#   composes refs/tmp/e1e2e-lm-<name> = j1's tree with src/vir + src/viper of <vir-ref> and scripts/ of <scripts-ref>
#   (src/backend stays j1's = edg3 with the gate open), ships it to lane edg, builds, writes the VIR self-test output,
#   copies it back to lintmeas/<name>/vir, lints it (glob form, the composed ref's lint from a git archive scratch tree)
#   and classifies the problem lines.  Measurement only; leaves lane edg on the composed build (re-ship edg3 afterwards).
set -euo pipefail
W=/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2e
cd "$W"
name="$1"; vref="$2"; sref="$3"
export GIT_INDEX_FILE="$W/build/m4.5e1e2e/lintmeas/lm-$name.index"
rm -f "$GIT_INDEX_FILE"
git read-tree refs/tmp/e1e2e-j1
git rm -q -f --cached -r src/vir src/viper scripts
git ls-tree -r "$vref" src/vir src/viper | git update-index --index-info
git ls-tree -r "$sref" scripts | git update-index --index-info
T=$(git write-tree)
C=$(git commit-tree "$T" -p refs/tmp/e1e2e-j1 -m "lintmeas $name: j1 + src/vir src/viper of $vref + scripts of $sref (throwaway)")
unset GIT_INDEX_FILE
rm -f "$W/build/m4.5e1e2e/lintmeas/lm-$name.index"
ref=refs/tmp/e1e2e-lm-$name
git update-ref "$ref" "$C"
echo "composed $ref = $C"
git diff --stat "$ref" "$vref" -- src/vir src/viper | tail -n 1 || true
. build/m4.5e1e2e/box.env
scripts/box_lane.sh ship edg "$ref" 2>&1 | tail -n 1
scripts/box_lane.sh build edg > "build/m4.5e1e2e/lintmeas/$name-build.log" 2>&1 || { echo "BUILD FAILED"; tail -n 30 "build/m4.5e1e2e/lintmeas/$name-build.log"; exit 1; }
scripts/box_lane.sh run edg bash -c "git status --short | head -3; rm -rf build/e1e2e-lm-$name; mkdir -p build/e1e2e-lm-$name; build/cerastes-vir-selftest build/e1e2e-lm-$name/vir 2>&1 | tail -n 2"
mkdir -p "build/m4.5e1e2e/lintmeas/$name"
rm -rf "build/m4.5e1e2e/lintmeas/$name/vir" "build/m4.5e1e2e/lintmeas/$name/lintroot"
ssh -i ~/.ssh/id_rsa matt@clang4.cpp.al "cd cerastes-e1e2/edg/build/e1e2e-lm-$name && tar -cf - vir" 2>/dev/null | tar -C "build/m4.5e1e2e/lintmeas/$name" -xf - 2>/dev/null
mkdir -p "build/m4.5e1e2e/lintmeas/$name/lintroot"
git archive "$ref" scripts internal/decisions | tar -C "build/m4.5e1e2e/lintmeas/$name/lintroot" -xf - 2>/dev/null
cd "build/m4.5e1e2e/lintmeas/$name"
set +e
python3 -I lintroot/scripts/lint_viper.py vir/*.vpr > "../$name-vir.txt" 2>&1
echo "lint rc=$?: $(tail -n 1 ../$name-vir.txt | cut -c1-120)"
python3 ../classify.py "../$name-vir.txt" vir
