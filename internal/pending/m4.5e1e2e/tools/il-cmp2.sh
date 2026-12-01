#!/usr/bin/env bash
# usage: il-cmp2.sh <name>   (run in lane il, /work/cerastes): selftest -> build/e1e2e-il-<name> (FULL output in build/e1e2e-il-<name>.out), byte-compare with the base output
set -u
n="$1"
d=build/e1e2e-il-$n
rm -rf "$d" && mkdir -p "$d"
build/cerastes-vir-selftest "$d" > "$d.out" 2>&1
tail -n 1 "$d.out"
echo "FAIL lines: $(grep -c '^FAIL' $d.out)"
(cd "$d" && find . -type f | sort | xargs sha256sum) > "$d.sha"
echo "files: $(wc -l < $d.sha)"
diff <(awk '{print $2" "$1}' build/e1e2e-il-base.sha) <(awk '{print $2" "$1}' "$d.sha") | grep '^<' | awk '{print $2}' | sort > "$d.base-only"
echo "differing or missing vs base: $(wc -l < $d.base-only)"
head -20 "$d.base-only"
echo "new files: $(diff <(awk '{print $2}' build/e1e2e-il-base.sha) <(awk '{print $2}' "$d.sha") | grep -c '^>')"
