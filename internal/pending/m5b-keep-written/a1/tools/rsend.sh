#!/usr/bin/env bash
# usage (by rfe.sh / rcpfe.sh): rsend.sh <label> <tool> <mode> <local file> [options]
# Sends the file (and, recursively, the headers it includes in quotes from its own directory) to a fresh directory in the lane,
# runs the tool there on the basename, streams stdout+stderr back, removes the directory, exits with the tool's status.
set -euo pipefail
label=$1; tool=$2; mode=$3; file=$4; shift 4
host=mborland@192.168.1.167
dir=$(cd "$(dirname "$file")" && pwd); base=$(basename "$file")
declare -A seen=(); todo=("$base"); seen[$base]=1; i=0
while [ $i -lt ${#todo[@]} ]; do
  f=${todo[$i]}; i=$((i+1))
  while IFS= read -r h; do
    if [ -n "$h" ] && [ -f "$dir/$h" ] && [ -z "${seen[$h]:-}" ]; then seen[$h]=1; todo+=("$h"); fi
  done < <(sed -n 's/^[[:space:]]*#[[:space:]]*include[[:space:]]*"\([^"]*\)".*/\1/p' "$dir/$f")
done
opts=""; for o in "$@"; do opts+=" $(printf '%q' "$o")"; done
tar -C "$dir" -cf - "${todo[@]}" | ssh -o BatchMode=yes "$host" "d=\$(mktemp -d ~/cerastes-lanes/keep-written/tmp.XXXXXX) || exit 90; trap 'rm -rf \"\$d\"' EXIT; cd \"\$d\" && tar -xf - && GEN=${GEN:-0} ~/cerastes-lanes/keep-written/rrun-remote.sh $(printf '%q %q %q %q' "$label" "$tool" "$mode" "$base")$opts 2>&1"
