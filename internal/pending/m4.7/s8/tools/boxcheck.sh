#!/usr/bin/env bash
# boxcheck.sh prep|run <commit> [jobs] [memory]: M4.7 session 7's full check of <commit> on the box, detached, in our lane ~/cerastes-m4.7/base.
# prep: brings the lane to <commit> (a bundle against what the lane has) and its EDG checkout to the commit's pin (from the organization's fork on GitHub). run: starts container m4.7-s8-check and the check.
# First look there: docker ps (another session's check: ask it), uptime, free -g. The end: build/m47s8-check.exit (check.sh's own exit code and the time); the log build/m47s8-check.log.
# Afterwards remove the container, build/m47s8-* and the ref m47s8.
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7; B=matt@clang4.cpp.al; C=$(git -C $W rev-parse "$2^{commit}")
case $1 in
prep)
  have=$(ssh $B "git -C ~/cerastes-m4.7/base rev-parse HEAD"); pin=$(git -C $W ls-tree "$C" third_party/edg | awk '{print $3}')
  F=$(mktemp -d)/b.bundle; git -C $W update-ref refs/tmp/m4.7-s8-box "$C"; git -C $W bundle create -q "$F" "$have..refs/tmp/m4.7-s8-box"; scp -q "$F" $B:cerastes-m4.7/m47s8.bundle; rm "$F"
  ssh $B "set -e; cd ~/cerastes-m4.7/base; git fetch -q ~/cerastes-m4.7/m47s8.bundle +refs/tmp/m4.7-s8-box:refs/heads/m47s8; git checkout -q --detach m47s8; rm ~/cerastes-m4.7/m47s8.bundle
git submodule sync -q third_party/edg; git -C third_party/edg fetch -q origin; git -C third_party/edg checkout -q --detach $pin; git submodule status; git status --short | head -5; git log --oneline -1" ;;
run)
  J=${3:-24}; M=${4:-100g}
  ssh $B "set -e; cd ~/cerastes-m4.7/base; test \$(git rev-parse HEAD) = $C; rm -f build/m47s8-*
cat > build/m47s8-stamp.py
docker run -d --init --memory $M --name m4.7-s8-check -v ~/cerastes-m4.7/base:/work/cerastes -e CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=$J cerastes-e1d:26.04 sleep infinity
docker exec -d m4.7-s8-check bash -c 'cd /work/cerastes && scripts/bootstrap.sh --build-only > build/m47s8-boot.log 2>&1 && { set -o pipefail; CERASTES_LONG=1 scripts/check.sh 2>&1 | python3 -u build/m47s8-stamp.py > build/m47s8-check.log; }; echo \$? > build/m47s8-check.exit; date -u +%FT%TZ >> build/m47s8-check.exit'" < $W/build/m4.7/s8/tools/stamp.py ;;
esac
