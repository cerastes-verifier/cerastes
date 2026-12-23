#!/usr/bin/env bash
# cut2.sh <ref-name> <message-file> <spec>...  : as cut.sh, but a spec may be <path>=<file> to stage <file>'s content at
# <path> (a partial version of a working-tree file). Builds a commit object on HEAD via a temporary index; prints it.
set -euo pipefail
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7
cd "$W"
ref="$1"; msg="$2"; shift 2
export GIT_INDEX_FILE="$W/build/m4.7/s3/idx-$ref"
rm -f "$GIT_INDEX_FILE"
git read-tree "${BASE:-HEAD}"
for spec in "$@"; do
  if [[ "$spec" == *@* ]]; then
    git update-index --add --cacheinfo 160000,"${spec#*@}","${spec%%@*}"
  elif [[ "$spec" == *=* ]]; then
    p="${spec%%=*}"; f="${spec#*=}"
    h=$(git hash-object -w -- "$f")
    git update-index --add --cacheinfo 100644,"$h","$p"
  elif [ -e "$spec" ]; then git update-index --add -- "$spec"
  else git update-index --remove -- "$spec"; fi
done
t=$(git write-tree)
c=$(git commit-tree "$t" -p "$(git rev-parse "${BASE:-HEAD}")" -F "$msg")
unset GIT_INDEX_FILE
git update-ref "refs/tmp/m4.7-s3-$ref" "$c"
echo "$c"
git diff --stat "${BASE:-HEAD}" "$c" | tail -5
