#!/usr/bin/env bash
# file-evidence.sh: copy what later sessions need of the session's scratch into internal/pending/m5b-keep-written/b2 (reports, state log, briefings, the orchestrator's programs, tools; the auditors' programs packed)
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written; S=$W/build/m5b-keep-written/b2; D=$W/internal/pending/m5b-keep-written/b2
mkdir -p "$D"/{briefings,orch,tools,drafts,probes}
cp "$S"/*-report-*.md "$S"/orchestrator-state.md "$S"/COMMITS.md "$S"/msg-*.txt "$D"/
cp "$S"/briefings/*.md "$D"/briefings/
cp "$S"/tools/*.{py,sh} "$S"/tools/memrun "$S"/tools/README "$D"/tools/
cp "$S"/drafts/pages.py "$D"/drafts/
( cd "$S/orch" && find . -type f \( -name '*.c' -o -name '*.cpp' -o -name '*.h' -o -name '*.sh' -o -name '*.py' \) -size -20k -not -path './applycheck/*' -print0 | tar --null -T - -cf - ) | tar -C "$D/orch" -xf -
for a in "$S"/auditor-*/ "$S"/il-analyst-*/ "$S"/test-mutator-F/dropped/; do
    n=$(basename "$a"); [ "$n" = dropped ] && n=test-mutator-F-dropped
    ( cd "$a" && find . \( -name '*.c' -o -name '*.cpp' -o -name '*.h' -o -name '*.sh' -o -name '*.py' -o -name '*.md' \) -size -20k -not -path '*/fork/*' -not -path '*/src/*' -not -path '*/.git/*' -print0 | tar --null -T - -cJf "$D/probes/$n.tar.xz" )
done
# cited by path in questions.md, the notes or by another session
for f in auditor-B/v/e_lib_*.cpp auditor-T2/lf/l02f.cpp ; do for p in "$S"/$f; do r=${p#"$S"/}; mkdir -p "$D/$(dirname "$r")"; cp "$p" "$D/$r"; done; done
du -sh "$D"; du -a "$D" | sort -rn | sed -n 2,12p
