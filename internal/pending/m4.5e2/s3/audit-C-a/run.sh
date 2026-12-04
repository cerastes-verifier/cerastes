#!/usr/bin/env bash
# audit round C-a probe runner: run.sh <outdir> <files...>; each file in c23 and c++20, timeout 600 s, results in <outdir>/<name>.<mode>.out
# usage inside the lane container, cwd /work/cerastes
out="$1"; shift
mkdir -p "$out"
one() {
  f="$1"; mode="$2"; out="$3"
  b="$(basename "$f")"
  case "$b" in *.cpp) [ "$mode" = c23 ] && exit 0;; esac
  case "$b" in *_c.c) [ "$mode" = c++20 ] && exit 0;; esac
  o="$out/$b.$mode.out"
  start=$(date +%s)
  timeout 600 build/cerastes verify "$f" --std="$mode" --keep-vpr="$out/$b.$mode.vpr" >"$o" 2>&1
  rc=$?
  end=$(date +%s)
  echo "exit=$rc time=$((end-start))s" >>"$o"
}
export -f one
for f in "$@"; do for m in c23 c++20; do echo "$f $m"; done; done | xargs -P "${CERASTES_JOBS:-4}" -L 1 bash -c 'one "$0" "$1" "'"$out"'"'
for f in "$@"; do for m in c23 c++20; do b="$(basename "$f")"; o="$out/$b.$m.out"; [ -f "$o" ] || continue; echo "=== $b [$m] $(tail -1 "$o")"; grep -E "^build/|error #|catastrophic|[Ii]nternal|Segmentation|terminate|Assertion" "$o" | sed "s#build/audit-C-a/##g" | head -${HEADN:-80}; done; done
