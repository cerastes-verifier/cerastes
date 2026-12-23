#!/usr/bin/env bash
# compare-m.sh <base> <new> [allow-file]: regeneration, self-test and rejections of two baseline directories under s4
set -u
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7; S=$W/build/m4.7/s4; A=$S/$1; B=$S/$2; AL=${3:-/dev/null}
cd "$W" || exit 1
echo "== regeneration (allowed: $(wc -l < "$AL"))"; python3 scripts/vprdiff.py --allow "$AL" "$A/vpr" "$B/vpr" | tail -40
echo "== self-test"; (cd "$A/st" && sha256sum -- * | sort -k2) > "$S/st-a.sum"; (cd "$B/st" && sha256sum -- * | sort -k2) > "$S/st-b.sum"
join -1 2 -2 2 -v1 "$S/st-a.sum" "$S/st-b.sum" | awk '{print $1}' > "$S/st-gone.txt"; join -1 2 -2 2 -v2 "$S/st-a.sum" "$S/st-b.sum" | awk '{print $1}' > "$S/st-new.txt"
join -1 2 -2 2 "$S/st-a.sum" "$S/st-b.sum" | awk '$2!=$3{print $1}' > "$S/st-diff.txt"; wc -l "$S"/st-gone.txt "$S"/st-new.txt "$S"/st-diff.txt | head -3
echo "== rejections"; diff "$A/rejections.txt" "$B/rejections.txt" > "$S/rej.diff"; grep -c '^<' "$S/rej.diff"; grep '^<' "$S/rej.diff" | head -20; echo "new lines: $(grep -c '^>' "$S/rej.diff")"
