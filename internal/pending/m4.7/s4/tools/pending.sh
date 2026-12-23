#!/usr/bin/env bash
# pending.sh: copy what later sessions may need from build/m4.7/s4 to internal/pending/m4.7/s4 (reports, briefings, probes, tools, patches); no Viper, no binaries
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7; S=$W/build/m4.7/s4; P=$W/internal/pending/m4.7/s4
mkdir -p "$P"/{briefings,tools,audits,patches,box}
cp "$S"/*-report-*.md "$S"/interface-notes*.md "$S"/orchestrator-state.md "$P/"
cp "$S"/briefings/*.md "$P/briefings/"; cp "$S"/tools/* "$P/tools/"
for a in audit-7 audit-c audit-g audit-m audit-p audit-r audit-r2 audit-s; do [ -d "$S/$a" ] || continue; mkdir -p "$P/audits/$a"; find "$S/$a" -type f \( -name '*.c' -o -name '*.cpp' -o -name '*.h' -o -name '*.sh' -o -name '*.py' \) -size -40k -print0 | while IFS= read -r -d '' f; do d="$P/audits/$a/$(dirname "${f#"$S/$a/"}")"; mkdir -p "$d"; cp "$f" "$d/"; done; done
for f in il-analyst-b/src722.diff il-analyst-c/str.patch edg-backend-c/src722-backend.diff edg-backend-c/notes722.diff edg-backend-c/f1.diff edg-backend-c/grants.diff edg-backend-d/str-enc.patch edg-backend-d/str-encoding.patch lint-owner-b/lint722.diff lint-owner-c/lint-str.patch lint-owner-d/lint-d.patch lint-owner-d/f3-getter-null.patch edg-backend-e/b747.diff edg-backend-e/side722-s3-text.diff; do [ -f "$S/$f" ] && cp "$S/$f" "$P/patches/$(echo "$f" | tr / -)"; done
du -sh "$P" | cut -f1; find "$P" -type f | wc -l
