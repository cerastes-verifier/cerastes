#!/usr/bin/env bash
# pending.sh: copies what later sessions need of build/m4.7/s6 to internal/pending/m4.7/s6 (reports, briefings, tools, the auditors' and spikes' sources; no Viper corpus, no logs)
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7; S=$W/build/m4.7/s6; P=$W/internal/pending/m4.7/s6
rm -rf "$P"; mkdir -p "$P/briefings" "$P/tools" "$P/limits" "$P/orch"
cp "$S"/*-report-*.md "$S/part-l-rows.md" "$S/interface-notes.md" "$S/orchestrator-state.md" "$P/"; rm -f "$P/auditor-a-report-1.md" "$P/auditor-a2-report-1.md"
cp "$S"/briefings/*.md "$P/briefings/"; cp "$S"/tools/*.sh "$S"/tools/*.py "$S/tools/memrun" "$P/tools/"
src() { (cd "$S" && find "$1" -type f \( -name '*.c' -o -name '*.cpp' \) -size -40k | grep -v -e selftest -e '/wt/' -e '/c827/' | cpio -pdmu --quiet "$P"); }
for d in audit-s audit-a audit-a2 audit-t audit-l audit-s2 audit-s3 orch il-analyst-c/at il-analyst-2; do [ -d "$S/$d" ] && src "$d"; done
(cd "$S" && find audit-l/lint/cell2 audit-l/lint/loop audit-l/lint/loop2 audit-l2/hand -name '*.vpr' -size -60k | cpio -pdmu --quiet "$P")
cp -r --parents "$S/audit-l3/keep" /dev/null 2>/dev/null || true; mkdir -p "$P/audit-l3/keep"; cp "$S"/audit-l3/keep/* "$P/audit-l3/keep/"; (cd "$S" && find audit-l3/hand -name "*.vpr" -size -60k | cpio -pdmu --quiet "$P")
(cd "$S" && find il-analyst-2 -name '*.py' -size -60k | cpio -pdmu --quiet "$P"); cp "$S/test-mutator-b/T.v1/tests/memory/fnptr_tab_param_static.c" "$P/limits/"; cp "$S/test-mutator-d/lane.py" "$P/tools/viper_lane_count.py" 2>/dev/null || true; cp "$S/il-analyst-b/rowdiff.py" "$P/tools/"
du -sh "$P"; find "$P" -type f | wc -l; find "$P" -size +200k | head
