#!/usr/bin/env bash
# usage (in /work/pin): tools/sweepcmp.sh: old against new, and new against session 1's recorded rows.
cd /work/pin || exit 1
cmp sweep-old/results.tsv sweep-new/results.tsv && echo "results.tsv: old = new ($(wc -l < sweep-new/results.tsv) rows)"
n=0
for f in sweep-old/log/*.log; do
  b=${f##*/}
  cmp -s <(sed 's#/work/pin/old#T#g; s#sweep-old#sweep-X#g' "$f") <(sed 's#/work/pin/new#T#g; s#sweep-new#sweep-X#g' "sweep-new/log/$b") || { echo "log differs: $b"; n=$((n+1)); }
done
echo "logs that differ old/new: $n of $(ls sweep-old/log/*.log | wc -l)"
echo "== not clean in new (first error line of each, grouped)"
awk -F'\t' '!($3==0 && $4==0 && $5==0)' sweep-new/results.tsv | while IFS=$'\t' read -r cfg h rc e w; do
  printf '%s rc=%s e=%s w=%s %s :: %s\n' "$cfg" "$rc" "$e" "$w" "$h" "$(grep -m1 'error' sweep-new/log/$cfg.$h.log | sed 's/.*error/error/' | cut -c1-90)"
done
echo "== against session 1 (base-v1=libc++, x-s16=libstdc++, x-s15=libstdc++-15)"
diff <(sed 's/^base-v1\t/libc++\t/; s/^x-s16\t/libstdc++\t/; s/^x-s15\t/libstdc++-15\t/' sweep-results.s1.tsv | grep -v '^DONE' | LC_ALL=C sort) <(grep -v '^libstdc++-16\t' sweep-new/results.tsv | LC_ALL=C sort) && echo same
grep -c . sweep-new/log/*.log | awk -F: '$2>0' | head
