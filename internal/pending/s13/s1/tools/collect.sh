#!/usr/bin/env bash
# collect.sh <dest>: what stays of the session: reports, briefings, the state log, the tools, the auditors' programs and scripts (no Viper, no outputs, no builds)
set -euo pipefail
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1; D=$1
mkdir -p "$D"/{briefings,tools,rec}
cp "$S"/*-report-*.md "$S"/part-f-rows.md "$S"/part-v-rows.md "$S"/part-v-shape.md "$S"/part-f-changed.txt "$D/"; rm -f "$D/soundness-auditor-report-f.md"
cp "$S"/orchestrator-state.md "$D/"; cp "$S"/briefings/*.md "$D/briefings/"
cp "$S"/tools/*.sh "$S"/tools/*.py "$S"/tools/memrun "$D/tools/"
for a in audit-f audit-fl audit-u audit-r1 audit-r2; do
  (cd "$S/$a" && find . -type f \( -name '*.c' -o -name '*.cpp' -o -name '*.py' -o -name '*.diff' -o -name '*.sh' \) -size -60k -not -path './tmp/*' -not -path './fix/scripts/*' -not -path './__pycache__/*' -print0 | tar --null -T - -cf -) | (mkdir -p "$D/$a" && tar -C "$D/$a" -xf -)
done
mkdir -p "$D/lane" "$D/probes"; cp "$S"/test-mutator-c/*.py "$S"/test-mutator-c/owed.md "$D/lane/" 2>/dev/null || true; cp "$S"/test-mutator-c/v/*.py "$S"/test-mutator-c/v/*.sh "$D/lane/" 2>/dev/null || true
cp -r "$S/il-analyst/probes" "$D/probes/il-analyst"; cp -r "$S/edg-backend-c/probe" "$D/probes/lemma"; cp -r "$S/edg-backend-c/probe2" "$D/probes/contexts"
find "$D" -type f \( -name '*.vpr' -o -name '*.map' -o -name '*.log' -o -name '*.out' -o -name '*.pyc' \) -delete; find "$D" -type d -empty -delete
cp "$S/orch/end-to-end.txt" "$S/orch/countroot.py" "$D/"; du -sh "$D"; find "$D" -type f | wc -l; find "$D" -type f -size +100k | head
