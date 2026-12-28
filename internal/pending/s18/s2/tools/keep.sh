#!/usr/bin/env bash
# keep.sh: copies what of the session's scratch is kept into internal/pending/s18/s2 (reports, briefings, state logs, tools, probe SOURCES; no Viper, no output but small logs)
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18; S=$W/build/s18/s2; K=$W/internal/pending/s18/s2
rm -rf "$K"; mkdir -p "$K"/{briefings,tools,orch,probes}
cp "$S"/*-report-*.md "$S"/orchestrator-state.md "$K"/; cp "$S"/briefings/*.md "$K"/briefings/
for f in "$S"/tools/*; do case "$f" in *.log|*unnest.py) ;; *) cp "$f" "$K"/tools/;; esac; done
cp "$S"/orch/{counsel-brief-*.md,decisions-U.md,join-plan.md,proof-*.sh,boot-join.sh,lint-join2.sh,regen-b2.sh,commit3.msg} "$K"/orch/
for d in foldprobe looprun; do mkdir -p "$K/probes/$d"; cp "$S"/orch/$d/*.c "$K/probes/$d"/; done
mkdir -p "$K/e2e" "$K/joinproof"; cp -r "$S"/orch/e2e/. "$K/e2e/"; cp "$S"/orch/joinproof/*.txt "$S"/orch/joinproof/*.sh "$K/joinproof/"; cp "$S"/pjoin2/compare.void.txt "$K/joinproof/"
copy() { # <from> <to>: sources only, at most 60 KB each
  [ -d "$1" ] || return 0; (cd "$1" && find . -type f \( -name '*.c' -o -name '*.cpp' -o -name '*.h' -o -name '*.py' -o -name '*.sh' -o -name '*.hpp' \) -size -60k -print0) | while IFS= read -r -d '' f; do mkdir -p "$2/$(dirname "$f")"; cp "$1/$f" "$2/$f"; done; }
copy "$S"/auditor-u/probes/man "$K"/probes/auditor-u/man; copy "$S"/auditor-ur/probes "$K"/probes/auditor-ur; copy "$S"/auditor-ul "$K"/probes/auditor-ul
mkdir -p "$K"/probes/auditor-j; (cd "$S/auditor-j/probes" && find . -maxdepth 3 -type f \( -name "*.py" -o -name "*.sh" \) -print0 | xargs -0 -I{} cp --parents {} "$K/probes/auditor-j"); copy "$S"/auditor-j2 "$K"/probes/auditor-j2
for f in "$S"/auditor-j/*.py "$S"/auditor-j/*.sh; do [ -e "$f" ] && cp "$f" "$K"/probes/auditor-j/; done
P=/tmp/claude-1000/s/969051992920/scratchpad/au; mkdir -p "$K"/probes/auditor-u; for f in gen.py gen2.py gen3.py run.sh errs.py; do [ -e "$P/$f" ] && cp "$P/$f" "$K"/probes/auditor-u/; done
copy "$S"/drafts-u/probes "$K"/probes/test-mutator; mkdir -p "$K"/probes/test-mutator; for f in test-mutator/gen.py test-mutator/chains.py test-mutator/silicon.py test-mutator-b/condcheck.py test-mutator-b/silicon_two.py; do [ -e "$S/$f" ] && cp "$S/$f" "$K"/probes/test-mutator/; done
[ -e "$S"/test-mutator-b/mutants-u.jsonl ] && cp "$S"/test-mutator-b/mutants-u.jsonl "$K"/
cp "$S"/orch/check-record/full-check.txt "$K"/full-check.txt
for f in "$S"/edg-backend-check/*.sh "$S"/edg-backend-check/*.py; do [ -e "$f" ] && mkdir -p "$K"/check && cp "$f" "$K"/check/; done
find "$K" -name '__pycache__' -prune -exec rm -rf {} +; du -sh "$K"; find "$K" -type f | wc -l
