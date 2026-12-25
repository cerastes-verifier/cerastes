#!/usr/bin/env bash
# collect.sh <dest>: what stays of the session: reports, briefings, the state log, the tools, the auditors' programs and scripts (no Viper but cut/, no outputs, no builds)
set -euo pipefail
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1; D=$1
mkdir -p "$D"/{briefings,tools}
cp "$S"/*-report-*.md "$S"/interface-notes.md "$S"/part-c-rows.md "$D/"; cut -c1-400 "$S"/part-k-rows.md > "$D"/part-k-rows.md
cp "$S"/orchestrator-state.md "$D/"; cp "$S"/briefings/*.md "$D/briefings/"
cp "$S"/tools/*.sh "$S"/tools/*.py "$S"/tools/memrun "$D/tools/"
for a in audit-q audit-k audit-kl audit-c audit-cb audit-r1 audit-r2; do
  [ -d "$S/$a" ] || continue
  (cd "$S/$a" && find . -type f \( -name '*.c' -o -name '*.cpp' -o -name '*.py' -o -name '*.diff' -o -name '*.sh' -o -name '*.md' \) -size -60k -not -path '*/scripts/*' -not -path '*/__pycache__/*' -not -path '*/regen/*' -not -path '*/src/*' -print0 | tar --null -T - -cf -) | (mkdir -p "$D/$a" && tar -C "$D/$a" -xf -)
done
mkdir -p "$D/lane" "$D/keeps"; cp "$S"/test-mutator-c/lane/*.sh "$S"/test-mutator-d/*.py "$D/lane/" 2>/dev/null || true
cp "$S"/edg-backend-b/keeps-forms.md "$S"/test-mutator/KEEPS/tests/memory/negative/pred_keeps_reject_not_built.c "$D/keeps/" 2>/dev/null || true
find "$D" -type d -empty -delete
du -sh "$D"; find "$D" -type f | wc -l; find "$D" -type f -size +100k | head
