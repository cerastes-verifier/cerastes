#!/usr/bin/env bash
# usage: open_gate.sh <base-ref> <new-ref>: a commit on <base-ref> whose encode.cpp has kPointerArithmeticAnnotations {true}; the working tree is not touched
set -euo pipefail
base="$1"; new="$2"
idx="$(mktemp -p "$TMPDIR" idx.XXXXXX)"; rm -f "$idx"
export GIT_INDEX_FILE="$idx"
git read-tree "$base"
git show "$base:src/backend/encode.cpp" | sed 's/static constexpr bool kPointerArithmeticAnnotations {false};/static constexpr bool kPointerArithmeticAnnotations {true};/' > "$TMPDIR/encode.open.cpp"
grep -c 'kPointerArithmeticAnnotations {true}' "$TMPDIR/encode.open.cpp"
blob="$(git hash-object -w "$TMPDIR/encode.open.cpp")"
git update-index --cacheinfo "100644,$blob,src/backend/encode.cpp"
tree="$(git write-tree)"
c="$(git commit-tree "$tree" -p "$base" -m "gate-open probe of $base (not a session commit)")"
git update-ref "$new" "$c"
rm -f "$idx" "$TMPDIR/encode.open.cpp"
echo "$new $c"
