#!/usr/bin/env bash
# fullcheck.sh <ref> <tag> <jobs>: the orchestrator's one full check of the session (plan section 4's last row).
# Ships <ref> as a bundle into the check lane ~/cerastes-s8/p-ubuntu-26.04 (container cerastes-s8-ubuntu-26.04),
# checks it out detached, builds it (bootstrap.sh --build-only), and starts
# `CERASTES_LONG=1 CERASTES_JOBS=<jobs> scripts/check.sh` in the background in the container, with its log, start time
# and exit status under the lane as check-<tag>.{log,start,exit}.  Prints the tree check.
set -euo pipefail
cd /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2f
ref="$1"; tag="$2"; jobs="$3"
host=matt@clang4.cpp.al
commit="$(git rev-parse "$ref^{commit}")"
tree="$(git rev-parse "$ref^{tree}")"
bundle="build/m4.5e1e2f/$tag.bundle"
git bundle create "$bundle" "$ref" >/dev/null 2>&1
scp -q "$bundle" "$host:cerastes-s8/$tag.bundle"
ssh -o BatchMode=yes "$host" bash -s -- "$tag" "$commit" "$tree" "$jobs" <<'REMOTE'
set -euo pipefail
tag="$1"; commit="$2"; tree="$3"; jobs="$4"
cd ~/cerastes-s8/p-ubuntu-26.04
git fetch -q "../$tag.bundle" "+$(git bundle list-heads "../$tag.bundle" | awk '{print $2}' | head -1):refs/tmp/$tag"
git checkout -q -f --detach "$commit"
[[ "$(git rev-parse HEAD^{tree})" == "$tree" ]] || { echo "tree mismatch"; exit 2; }
echo "check lane at $(git log --oneline -1 | cut -c1-80)"
echo "status: $(git status --short | wc -l) entries"
rc=0
docker exec cerastes-s8-ubuntu-26.04 bash -lc "cd /work/cerastes && CERASTES_BUILD_JOBS=$jobs scripts/bootstrap.sh --build-only > build/bootstrap-$tag.log 2>&1" || rc=$?
echo "bootstrap rc $rc"
if [[ "$rc" != 0 ]]; then
    echo "bootstrap failed: check.sh NOT started (log build/bootstrap-$tag.log in the lane)"
    tail -20 "build/bootstrap-$tag.log" || true
    exit 3
fi
date -u '+%Y-%m-%d %H:%M:%S UTC' > "check-$tag.start"
docker exec -d cerastes-s8-ubuntu-26.04 bash -lc "cd /work/cerastes && CERASTES_LONG=1 CERASTES_JOBS=$jobs scripts/check.sh > check-$tag.log 2>&1; echo \$? > check-$tag.exit"
echo "check started $(cat "check-$tag.start")"
REMOTE
