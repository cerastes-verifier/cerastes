#!/usr/bin/env bash
# usage: il-cmp.sh <name>   (run in lane il, /work/cerastes): selftest -> build/e1e2e-il-<name>, byte-compare with the base output; lists differing/new/missing files
set -u
n="$1"
d=build/e1e2e-il-$n
rm -rf "$d" && mkdir -p "$d"
build/cerastes-vir-selftest "$d" | tail -3
(cd "$d" && find . -type f | sort | xargs sha256sum) > "$d.sha"
echo "files: $(wc -l < $d.sha)"
echo "--- differing or missing vs base:"
diff <(awk '{print $2" "$1}' build/e1e2e-il-base.sha) <(awk '{print $2" "$1}' "$d.sha") | grep '^<' | awk '{print $2}' | sort > "$d.base-only"
wc -l < "$d.base-only"
echo "--- new files:"
diff <(awk '{print $2}' build/e1e2e-il-base.sha) <(awk '{print $2}' "$d.sha") | grep '^>' | wc -l
head -20 "$d.base-only"
