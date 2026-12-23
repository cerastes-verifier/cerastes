#!/usr/bin/env bash
# boxcheck.sh prep|run <commit> [jobs] [memory]: M4.7 session 5's full check of <commit> on the box, detached, in our lane ~/cerastes-m4.7/base.
# prep: brings the lane to <commit> (a bundle against what the lane has) and its EDG checkout to the commit's pin (from the organization's fork on GitHub). run: starts container m4.7-s5-check and the check.
# First look there: docker ps (another session's check: ask it), uptime, free -g. The end: build/m47s5-check.exit (check.sh's own exit code and the time); the log build/m47s5-check.log.
# Afterwards remove the container, build/m47s5-* and the ref m47s5.
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7; B=matt@clang4.cpp.al; C=$(git -C $W rev-parse "$2^{commit}")
case $1 in
prep)
  have=$(ssh $B "git -C ~/cerastes-m4.7/base rev-parse HEAD"); pin=$(git -C $W ls-tree "$C" third_party/edg | awk '{print $3}')
  F=$(mktemp -d)/b.bundle; git -C $W update-ref refs/tmp/m4.7-s5-box "$C"; git -C $W bundle create -q "$F" "$have..refs/tmp/m4.7-s5-box"; scp -q "$F" $B:cerastes-m4.7/m47s5.bundle; rm "$F"
  ssh $B "set -e; cd ~/cerastes-m4.7/base; git fetch -q ~/cerastes-m4.7/m47s5.bundle refs/tmp/m4.7-s5-box:refs/heads/m47s5; git checkout -q --detach m47s5; rm ~/cerastes-m4.7/m47s5.bundle
git submodule sync -q third_party/edg; git -C third_party/edg fetch -q origin; git -C third_party/edg checkout -q --detach $pin; git submodule status; git status --short | head -5; git log --oneline -1" ;;
run)
  J=${3:-48}; M=${4:-75g}
  ssh $B "set -e; cd ~/cerastes-m4.7/base; test \$(git rev-parse HEAD) = $C; rm -f build/m47s5-*
docker run -d --init --memory $M --name m4.7-s5-check -v ~/cerastes-m4.7/base:/work/cerastes -e CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=$J cerastes-e1d:26.04 sleep infinity
docker exec -d m4.7-s5-check bash -c 'cd /work/cerastes && scripts/bootstrap.sh --build-only > build/m47s5-boot.log 2>&1 && CERASTES_LONG=1 scripts/check.sh > build/m47s5-check.log 2>&1; echo \$? > build/m47s5-check.exit; date -u +%FT%TZ >> build/m47s5-check.exit'" ;;
esac
