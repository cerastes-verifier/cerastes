#!/usr/bin/env bash
# stage-pending.sh: copy what Part W's session leaves beside the tree from build/m4.5e1e2f/ into
# internal/pending/m4.5e1e2f/ (the plan's section 2: reports, briefings as sent, state files, the state log),
# leaving out what a ref reproduces (bundles, kept copies of sources) and data files over 300 KB.
set -euo pipefail
cd /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2f
src=build/m4.5e1e2f
dst=internal/pending/m4.5e1e2f
rm -rf "$dst"
mkdir -p "$dst"/{reports,briefings,tools,audit-probes,runs}
cp "$src"/pending-README.md "$dst"/README.md
cp "$src"/*-report-*.md "$src"/*-state.md "$src"/orchestrator-state.md "$src"/repoint-table.md \
   "$src"/commit1-msg.txt "$src"/commit2-msg.txt "$src"/status-draft.md "$src"/handoff-head-draft.md \
   "$src"/handoff-q-draft.md "$src"/box-quota.log "$dst"/reports/
[[ -f "$src"/check-summary.txt ]] && cp "$src"/check-summary.txt "$dst"/reports/
cp "$src"/briefings/* "$dst"/briefings/
cp "$src"/compose.sh "$src"/fullcheck.sh "$src"/stage-pending.sh "$src"/apply_repoint.py "$src"/mk_repoint_table.py \
   "$src"/prove_repoint.py "$src"/stripcmp.py "$src"/il-cmp.sh "$src"/il-run.sh "$src"/pf.sh "$src"/box_lane.il.sh \
   "$src"/e2_funcs.txt "$dst"/tools/
copy_small()
{
    # copy_small <from-dir> <to-dir>: every file under 300 KB, keeping the tree, without __pycache__, without
    # position maps, and without the Viper a probe's run emitted into an out/ directory (its source regenerates it)
    local from="$1" to="$2"
    (cd "$from" && find . -type f -size -300k ! -path '*/__pycache__/*' ! -name '*.files' ! -name '*.map' \
        ! -path '*/out/*.vpr' ! -path './data/il02sel/*' -print0) |
        while IFS= read -r -d '' f; do
            mkdir -p "$to/$(dirname "$f")"
            cp "$from/$f" "$to/$f"
        done
}
for r in LW LW2 LW3; do
    [[ -d "$src/audit-$r" ]] && copy_small "$src/audit-$r" "$dst/audit-probes/$r"
done
copy_small "$src/lw-shapes" "$dst/audit-probes/lw-shapes"
copy_small "$src/withdrawn" "$dst/withdrawn"
copy_small "$src/lint-owner" "$dst/runs/lint-owner"
for d in t5 w3 pre; do
    copy_small "$src/$d" "$dst/runs/$d"
done
du -sh "$dst"
find "$dst" -type f | wc -l
