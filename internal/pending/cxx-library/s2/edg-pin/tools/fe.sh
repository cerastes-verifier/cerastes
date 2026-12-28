#!/usr/bin/env bash
# usage: fe.sh <tree root> <--stdlib value> <file> [extra options]: the tree's cerastes-fe with the words that its
# `cerastes verify` gives the front end for C++20, without -D__CERASTES__ and without vlibc's two directories.
set -euo pipefail
T="$1" lib="$2" file="$3"; shift 3
# shellcheck disable=SC1091
. "$T/build/env.sh"
listed="$("$CERASTES_VERIFY" --cerastes_print_edg_command c++20 "--stdlib=$lib")"
words=()
while IFS= read -r w; do
  case "$w" in -D__CERASTES__*|-I*/third_party/vlibc/include*) ;; *) words+=("$w") ;; esac
done <<<"$listed"
exec nice -n 19 "$CERASTES_FE" "${words[@]}" "$@" "$file"
