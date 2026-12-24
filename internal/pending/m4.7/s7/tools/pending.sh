#!/usr/bin/env bash
# pending.sh: copies what later sessions need of build/m4.7/s7 to internal/pending/m4.7/s7 (reports, briefings, tools, the auditors' and tables' sources; no Viper corpus, no logs, no binaries)
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7; S=$W/build/m4.7/s7; P=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/joined/internal/pending/m4.7/s7
# (after the cleanup of 20:2xZ the sources are gone: add to the copy, never start it anew)
mkdir -p "$P/briefings" "$P/tools"
cp "$S"/*-report-*.md "$S/part-b-rows.md" "$S/interface-notes.md" "$S/orchestrator-state.md" "$P/"
cp "$S"/briefings/*.md "$P/briefings/"; cp "$S"/tools/*.sh "$S"/tools/*.py "$S/tools/memrun" "$P/tools/"
src() { [ -d "$S/$1" ] || { echo "missing: $1"; return; }; (cd "$S" && find "$1" -type f \( -name '*.c' -o -name '*.cpp' -o -name '*.h' -o -name 'native.txt' \) -size -40k ! -path '*/tests/*' ! -path '*/build/*' | cpio -pdmu --quiet "$P"); }
for d in edg-backend/s2 edg-backend/s3 edg-backend/side edg-backend-d/wrong orch audit-b1/p audit-b1r audit-s2/p audit-b2/p audit-s2r/p audit-prag audit-f audit-834b audit-838 audit-839 audit-j edg-backend-h/show il-analyst-e/nat; do src "$d"; done
for d in audit-b1r audit-prag; do (cd "$S" && find "$d" -maxdepth 1 -name '*.py' | cpio -pdmu --quiet "$P"); done
cp "$S/il-analyst/prototype.patch" "$P/survey-prototype.patch" 2>/dev/null || true
du -sh "$P"; find "$P" -type f | wc -l; find "$P" -size +200k | head
