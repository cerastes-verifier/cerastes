#!/usr/bin/env bash
# cut-j1.sh <C2 commit> <M5b commit> <name> [message file]: the joined commit (both parents): the documents by git's merge (verifying.adoc by orch/pagejoin.py), src/ scripts/ tests/ from S/join-wt
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library; S=$W/build/cxx-library/s2; J=$S/join-wt
A=$(git -C "$W" rev-parse "$1"); B=$(git -C "$W" rev-parse "$2"); N=$3; M=${4:-}
git -C "$W" merge-tree --write-tree --name-only "$A" "$B" > "$S/orch/mt-$N.txt" 2>&1 || true
T=$(head -1 "$S/orch/mt-$N.txt")
bad=$(grep CONFLICT "$S/orch/mt-$N.txt" | sed 's/.* in //' | grep -vE '^(src|scripts|tests)/|^doc/modules/ROOT/pages/verifying.adoc$' || true)
[[ -z "$bad" ]] || { echo "unexpected conflicts: $bad"; exit 1; }
export GIT_INDEX_FILE="$S/idx-$N"; rm -f "$GIT_INDEX_FILE"
git -C "$W" read-tree "$T"
git -C "$W" show "$T:doc/modules/ROOT/pages/verifying.adoc" > "$S/orch/page-$N.adoc"; python3 "$S/orch/pagejoin.py" "$S/orch/page-$N.adoc"
h=$(git -C "$W" hash-object -w "$S/orch/page-$N.adoc"); git -C "$W" update-index --cacheinfo "100644,$h,doc/modules/ROOT/pages/verifying.adoc"
git -C "$W" update-index --force-remove -- internal/pending/m5b-keep-written/b2/orch/devnull/dn3/limits.h
# src, scripts, tests as the joining agent's tree has them
git -C "$W" ls-files -z -- src scripts tests | git -C "$W" update-index --force-remove -z --stdin
( unset GIT_INDEX_FILE; cp "$(git -C "$J" rev-parse --absolute-git-dir)/index" "$S/idx-j-$N"; GIT_INDEX_FILE="$S/idx-j-$N" git -C "$J" add -A -- src scripts tests; GIT_INDEX_FILE="$S/idx-j-$N" git -C "$J" ls-files -s -- src scripts tests > "$S/orch/jfiles-$N.txt" )
git -C "$W" update-index --index-info < "$S/orch/jfiles-$N.txt"
t=$(git -C "$W" write-tree); unset GIT_INDEX_FILE
if [[ -n "$M" ]]; then c=$(git -C "$W" commit-tree "$t" -p "$A" -p "$B" -F "$M"); else c=$(echo "joined tree $N (rehearsal, not to be landed)" | git -C "$W" commit-tree "$t" -p "$A" -p "$B"); fi
git -C "$W" update-ref "refs/tmp/cxxlib-s2-$N" "$c"; echo "$c"
