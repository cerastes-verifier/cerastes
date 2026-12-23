#!/usr/bin/env bash
# pending.sh: copies what later sessions need of build/m4.7/s5 to internal/pending/m4.7/s5 (reports, briefings, tools, the auditors' sources; no Viper, no logs)
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7; S=$W/build/m4.7/s5; P=$W/internal/pending/m4.7/s5
mkdir -p "$P/briefings" "$P/tools" "$P/audits" "$P/slow" "$P/merge-tests-limit"
cp "$S"/*-report-*.md "$S"/interface-notes*.md "$S/orchestrator-state.md" "$P/"
cp "$S"/briefings/*.md "$P/briefings/"; cp "$S"/tools/*.sh "$S"/tools/*.py "$S/tools/memrun" "$P/tools/"
for d in "$S"/audit-*; do [ -d "$d" ] || continue; n=$(basename "$d"); (cd "$d" && find . -type f \( -name '*.c' -o -name '*.cpp' \) -size -40k | grep -v selftest | cpio -pdmu --quiet "$P/audits/$n"); done
[ ! -d "$S/test-mutator-g/slow" ] || find "$S/test-mutator-g/slow" -name '*.c' -exec cp {} "$P/slow/" \;
find "$S/merge-tests-limit" -name '*.c' -exec cp {} "$P/merge-tests-limit/" \;
[ -f "$S/run-c9.log" ] && cp "$S/run-c9.out" "$P/run-c9.txt"
du -sh "$P"
