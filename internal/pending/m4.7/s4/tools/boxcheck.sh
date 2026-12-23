#!/usr/bin/env bash
# boxcheck.sh <known commit in the lane> <branch>: the full check of <branch>'s tip on the box, detached, in our lane ~/cerastes-m4.7/base (M4.7 session 4: 24 jobs). First look there: docker ps (no other session's check), uptime, free -g.
# Its end: build/m47s4-check.exit (check.sh's own exit code and the time); its log build/m47s4-check.log; read it with boxwatch.sh. Afterwards remove the container, build/m47s4-* and the ref m47s4.
set -euo pipefail
B=matt@clang4.cpp.al; F=$(mktemp -d)/b.bundle
git bundle create "$F" "$1..$2"; scp -q "$F" $B:cerastes-m4.7/m47s4.bundle
ssh $B "set -e; cd ~/cerastes-m4.7/base; git fetch -q ~/cerastes-m4.7/m47s4.bundle $2:refs/heads/m47s4; git checkout -q --detach m47s4; git submodule status; rm ~/cerastes-m4.7/m47s4.bundle
docker run -d --init --memory 200g --name m4.7-s4-check -v ~/cerastes-m4.7/base:/work/cerastes -e CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=24 cerastes-e1d:26.04 sleep infinity
docker exec -d m4.7-s4-check bash -c 'cd /work/cerastes && scripts/bootstrap.sh --build-only > build/m47s4-boot.log 2>&1 && CERASTES_LONG=1 scripts/check.sh > build/m47s4-check.log 2>&1; echo \$? > build/m47s4-check.exit; date -u +%FT%TZ >> build/m47s4-check.exit'"
