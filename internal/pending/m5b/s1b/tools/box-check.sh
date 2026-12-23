#!/usr/bin/env bash
# run HERE: ships the commit $1 of m5b (and the pin) to the box lane ~/cerastes-m5b/base and starts the full check
# usage: box-check.sh <commit> <jobs>
set -eu
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b; S=$W/build/m5b/s1b; H=matt@clang4.cpp.al
c=$(git -C $W rev-parse "$1"); j=$2; pin=$(git -C $W ls-tree "$c" third_party/edg | awk '{print $3}')
git -C $W update-ref refs/tmp/m5b-check "$c"
git -C $W bundle create -q $S/m5b-check.bundle 6444c041..refs/tmp/m5b-check
git -C $W/third_party/edg update-ref refs/tmp/m5b-pin "$pin"
git -C $W/third_party/edg bundle create -q $S/m5b-pin.bundle f6ef17b29e..refs/tmp/m5b-pin
scp -q $S/m5b-check.bundle $S/m5b-pin.bundle $H:cerastes-m5b/
ssh $H "set -e; cd ~/cerastes-m5b/base
git fetch -q --no-recurse-submodules ~/cerastes-m5b/m5b-check.bundle refs/tmp/m5b-check:refs/tmp/m5b-check
git -C third_party/edg fetch -q --no-recurse-submodules ~/cerastes-m5b/m5b-pin.bundle refs/tmp/m5b-pin:refs/tmp/m5b-pin
git checkout -q --detach $c; git -C third_party/edg checkout -q $pin
git -C third_party/edg update-ref refs/remotes/fork-local/cerastes $pin
git rev-parse HEAD; git status --short | head; git submodule status
echo zombies \$(ps -eo stat,ppid,user,args | awk '\$1 ~ /^Z/' | wc -l), ours \$(ps -eo stat,user | awk '\$1 ~ /^Z/ && \$2==\"matt\"' | wc -l); uptime; free -g | sed -n 2p; df -h ~ | tail -1
docker rm -f m5b-check >/dev/null 2>&1 || true; rm -f build/m5b-check.log build/m5b-check.exit build/m5b-boot.log
docker run -d --init --name m5b-check --memory 215g -v ~/cerastes-m5b/base:/work/cerastes -e CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=$j cerastes-e1d:26.04 sleep infinity
docker inspect -f '{{.HostConfig.Init}}' m5b-check
docker exec -d m5b-check bash -c 'cd /work/cerastes && scripts/bootstrap.sh --build-only > build/m5b-boot.log 2>&1 && CERASTES_LONG=1 scripts/check.sh > build/m5b-check.log 2>&1; echo \$? > build/m5b-check.exit'
date -u"
