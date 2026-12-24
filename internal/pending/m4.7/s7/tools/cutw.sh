#!/usr/bin/env bash
# cutw.sh <ref> <parent ref> <message file> [exclude regex]: a commit object from every change of the working tree against <parent> (tests, src, scripts, doc, internal but internal/pending)
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7; S=$W/build/m4.7/s7; R=$1; P=$2; M=$3; X=${4:-^$}
export GIT_INDEX_FILE=$S/idx-cutw-$R; rm -f "$GIT_INDEX_FILE"; git -C "$W" read-tree "$P"
cd "$W"; while IFS= read -r f; do [[ "$f" =~ $X ]] && continue; if [ -e "$f" ]; then git update-index --add -- "$f"; else git update-index --remove -- "$f"; fi; done < <({ git diff --name-only; git ls-files -o --exclude-standard; } | sort -u | grep -v '^internal/pending/\|^internal/handoff.md$')
c=$(git commit-tree "$(git write-tree)" -p "$(git rev-parse "$P")" -F "$M"); unset GIT_INDEX_FILE
git update-ref "refs/tmp/m4.7-s7-$R" "$c"; echo "$c"; git diff --stat "$P" "$c" | tail -1
