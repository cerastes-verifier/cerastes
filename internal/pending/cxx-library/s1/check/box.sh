#!/usr/bin/env bash
# box.sh look|prep|update|boot|smoke|sample|queue|status|fetch|clean: the C++ library row session 1's full check on clang4, in
# our lane ~/cerastes-cxxlib/base and our container cxxlib-check, never another.  After S18 session 2's box.sh.
#   look                 read only: load, memory, disk, containers, zombies, lanes
#   prep   [rev]         the lane (a clone from GitHub) at <rev> of branch cxx-library, brought over in a bundle; no container yet
#   update [rev]         the lane at <rev>, the container idle (a vlibc pin not on GitHub comes in a bundle of vlibc's main)
#   boot   [jobs] [mem]  starts cxxlib-check (--init) and the full scripts/bootstrap.sh in it (24 build jobs, 160g); returns at once
#   smoke                one small test file in both modes
#   sample <jobs>        the harness over the files of slice 1 of 64, for the rate (not a part of the check)
#   queue  <jobs> part...  the parts, one after another, detached (runner.sh); stops at the first red part
#   status               read only
#   fetch                copies the logs to logs/box/
#   clean                removes the container, the lane and the bundles
set -euo pipefail

W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library
D=$W/build/cxx-library/s1/edg-backend-check
VLIBC=/home/matt/Documents/cerastes/vlibc
REF=${REF:-refs/heads/cxx-library}
[[ $REF == refs/heads/* ]] || { echo "box.sh: REF must be refs/heads/<branch>" >&2; exit 1; }
B=matt@clang4.cpp.al
SSH=(ssh -o BatchMode=yes -o ConnectTimeout=30 -i /home/matt/.ssh/id_rsa)
SCP=(scp -q -o BatchMode=yes -o ConnectTimeout=30 -i /home/matt/.ssh/id_rsa)
NAME=cxxlib-check
IMAGE=cerastes-e1d:26.04

die() { printf 'box.sh: %s\n' "$*" >&2; exit 1; }
box() { "${SSH[@]}" "$B" bash -s -- "$@"; }

# every step that starts work or changes the lane: the container is ours and does nothing but sleep
# shellcheck disable=SC2016
IDLE='
ours_and_idle() {
    local src others
    src=$(docker inspect -f "{{range .Mounts}}{{.Source}}{{end}}" cxxlib-check)
    [[ "$src" == "$HOME/cerastes-cxxlib/base" ]] || { echo "cxxlib-check mounts $src, not our lane" >&2; return 1; }
    [[ "$(docker inspect -f "{{.State.Running}} {{.HostConfig.Init}}" cxxlib-check)" == "true true" ]] || { echo "cxxlib-check is not running with an init" >&2; return 1; }
    others=$(docker top cxxlib-check -eo pid,args | tail -n +2 | grep -Ev "^ *[0-9]+ +(/sbin/docker-init -- sleep infinity|sleep infinity)\$" || true)
    [[ -z "$others" ]] || { echo "cxxlib-check is busy:" >&2; head -10 <<<"$others" >&2; return 1; }
}
'

# prep or update: $1 rev, $2 "prep" or "update"
send() {
    local C pin sub vlibc_pin
    C=$(git -C "$W" rev-parse --verify "${1}^{commit}")
    git -C "$W" merge-base --is-ancestor "$C" "$REF" || die "$C is not on $REF"
    for sub in third_party/edg third_party/silicon; do
        pin=$(git -C "$W" ls-tree "$C" "$sub" | awk '{print $3}')
        [[ -n "$(git -C "$W/$sub" branch -r --contains "$pin")" ]] || die "$sub: the pin $pin is on no remote branch"
    done
    vlibc_pin=$(git -C "$W" ls-tree "$C" third_party/vlibc | awk '{print $3}')
    "${SSH[@]}" "$B" 'mkdir -p ~/cerastes-cxxlib && rm -f ~/cerastes-cxxlib/cerastes.bundle ~/cerastes-cxxlib/vlibc.bundle'
    rm -f "$D/cerastes.bundle" "$D/vlibc.bundle"
    git -C "$W" bundle create -q "$D/cerastes.bundle" '^refs/remotes/origin/main' "$REF"
    "${SCP[@]}" "$D/cerastes.bundle" "$B:cerastes-cxxlib/cerastes.bundle"
    if ! git -C "$VLIBC" merge-base --is-ancestor "$vlibc_pin" refs/remotes/origin/main; then
        git -C "$VLIBC" merge-base --is-ancestor "$vlibc_pin" refs/heads/main || die "the vlibc pin $vlibc_pin is not on main of $VLIBC"
        git -C "$VLIBC" bundle create -q "$D/vlibc.bundle" '^refs/remotes/origin/main' refs/heads/main
        "${SCP[@]}" "$D/vlibc.bundle" "$B:cerastes-cxxlib/vlibc.bundle"
    fi
    box "$C" "$2" <<REMOTE
set -euo pipefail
C=\$1 step=\$2 T=\$HOME/cerastes-cxxlib L=\$HOME/cerastes-cxxlib/base
$IDLE
if [[ \$step == update && -n "\$(docker ps -aq --filter name='^cxxlib-check\$')" ]]; then ours_and_idle; fi
if [[ \$step == prep ]]; then
    [[ -z "\$(docker ps -aq --filter name='^cxxlib-check\$')" ]] || { echo "cxxlib-check exists: use update" >&2; exit 1; }
fi
[[ -d \$L/.git ]] || git clone -q https://github.com/cerastes-verifier/cerastes "\$L"
git -C "\$L" fetch -q origin
git -C "\$L" fetch -q "\$T/cerastes.bundle" '+$REF:refs/heads/cxxlib-check'
git -C "\$L" checkout -q --detach "\$C"
if [[ -e \$T/vlibc.bundle ]]; then
    git -C "\$L/third_party/vlibc" fetch -q "\$T/vlibc.bundle" '+refs/heads/main:refs/remotes/local/main'
fi
git -C "\$L" submodule sync -q --recursive
git -C "\$L" submodule update -q --init --recursive
rm -f "\$T/cerastes.bundle" "\$T/vlibc.bundle"
git -C "\$L" log -1 --oneline
git -C "\$L" submodule status --recursive
[[ "\$(git -C "\$L" rev-parse HEAD)" == "\$C" ]] || { echo "HEAD is not \$C" >&2; exit 1; }
[[ -z "\$(git -C "\$L" status --porcelain)" ]] || { git -C "\$L" status --short | head; echo "the lane is not clean" >&2; exit 1; }
if git -C "\$L" submodule status --recursive | grep -q "^[-+U]"; then echo "a submodule is not at its pin" >&2; exit 1; fi
echo "lane ready at \$C"
REMOTE
}

cmd=${1:-}
case $cmd in
look)
    box <<'REMOTE'
set -u
date -u; cat /proc/sys/kernel/random/boot_id; uptime; free -g; df -h ~ | tail -1
docker ps --format '{{.Names}}\t{{.Image}}\t{{.Status}}'
printf 'zombies %s\n' "$(ps -eo stat= | grep -c '^Z')"
ls -d ~/cerastes*
REMOTE
    ;;
prep) send "${2:-$REF}" prep ;;
update) send "${2:-$REF}" update ;;
boot)
    box "${2:-24}" "${3:-160g}" "$NAME" "$IMAGE" <<'REMOTE'
set -euo pipefail
J=$1 M=$2 NAME=$3 IMAGE=$4 L=$HOME/cerastes-cxxlib/base
[[ -d $L/.git ]] || { echo "no lane: run prep" >&2; exit 1; }
[[ -z "$(git -C "$L" status --porcelain)" ]] || { echo "the lane is not clean" >&2; exit 1; }
[[ -z "$(docker ps -aq --filter name="^$NAME\$")" ]] || { echo "a container $NAME exists already" >&2; exit 1; }
date -u; uptime; free -g; df -h ~ | tail -1
mkdir -p "$L/build"
cat /proc/sys/kernel/random/boot_id > "$L/build/cxxlib-boot-id"
docker run -d --init --memory "$M" --memory-swap "$M" --name "$NAME" -v "$L:/work/cerastes" -e CERASTES_CI_PROFILE=ubuntu-26.04 "$IMAGE" sleep infinity
[[ "$(docker inspect -f '{{.HostConfig.Init}}' "$NAME")" == true ]] || { echo "$NAME has no init" >&2; exit 1; }
docker exec -d -e CERASTES_BUILD_JOBS="$J" "$NAME" bash -c 'cd /work/cerastes && { date -u +%FT%TZ > build/cxxlib-boot.start; scripts/bootstrap.sh > build/cxxlib-boot.log 2>&1; }; echo $? > build/cxxlib-boot.exit; date -u +%FT%TZ >> build/cxxlib-boot.exit'
echo "started $NAME: full bootstrap, $J build jobs, $M"
REMOTE
    ;;
build)
    box <<REMOTE
set -euo pipefail
$IDLE
ours_and_idle
L=\$HOME/cerastes-cxxlib/base
docker exec cxxlib-check bash -c 'cd /work/cerastes && scripts/bootstrap.sh --build-only > build/cxxlib-build.log 2>&1; s=\$?; tail -n 6 build/cxxlib-build.log; grep -c "NOT YET PUSHED" build/cxxlib-build.log; echo "build status \$s"; exit \$s'
git -C "\$L" rev-parse HEAD
git -C "\$L" status --porcelain | wc -l
git -C "\$L" submodule status --recursive
REMOTE
    ;;
smoke | sample)
    J=${2:-2}
    box "$cmd" "$J" <<REMOTE
set -euo pipefail
what=\$1 J=\$2
$IDLE
ours_and_idle
L=\$HOME/cerastes-cxxlib/base
[[ "\$(head -1 "\$L/build/cxxlib-boot.exit" 2>/dev/null)" == 0 ]] || { echo "the bootstrap has not ended with 0" >&2; exit 1; }
if [[ \$what == smoke ]]; then
    docker exec cxxlib-check bash -c 'cd /work/cerastes && timeout 1200 python3 scripts/run_tests.py -j 2 tests/scalar/abs_value.c' | tail -5
else
    docker exec -e J="\$J" -e PYTHONUNBUFFERED=1 cxxlib-check bash -c 'cd /work/cerastes && mapfile -t files < <(python3 scripts/check_parts.py tests tests-1-of-64) && echo "files \${#files[@]}" && date -u +%T && timeout 1800 python3 scripts/run_tests.py -j "\$J" "\${files[@]}" > build/cxxlib-sample.log 2>&1; s=\$?; date -u +%T; grep -E "^FAIL|passed, [0-9]+ failed" build/cxxlib-sample.log; echo "status \$s"'
fi
git -C "\$L" log -1 --oneline
git -C "\$L" status --porcelain | head -3
REMOTE
    ;;
queue)
    J=${2:?jobs}
    shift 2
    [[ "$J" =~ ^[1-9][0-9]*$ ]] || die "not a job count: $J"
    ((J <= 24)) || die "at most 24 jobs (the box rule by day, and part long at any time)"
    (($# > 0)) || die "no parts"
    for p in "$@"; do
        [[ $p == long || $p == static || $p =~ ^tests-[1-7]-of-7$ ]] || die "not a part: $p"
    done
    C=$(git -C "$W" rev-parse --verify "${REV:-$REF}^{commit}")
    "${SCP[@]}" "$D/runner.sh" "$D/stamp.py" "$D/report.sh" "$B:cerastes-cxxlib/"
    box "$C" "$J" "$(IFS=,; echo "$*")" <<REMOTE
set -euo pipefail
C=\$1 J=\$2 parts=\${3//,/ } T=\$HOME/cerastes-cxxlib L=\$HOME/cerastes-cxxlib/base
$IDLE
[[ "\$(git -C "\$L" rev-parse HEAD)" == "\$C" ]] || { echo "the lane is not at \$C: run update" >&2; exit 1; }
[[ -z "\$(git -C "\$L" status --porcelain)" ]] || { echo "the lane is not clean" >&2; exit 1; }
[[ "\$(head -1 "\$L/build/cxxlib-boot.exit" 2>/dev/null)" == 0 ]] || { echo "the bootstrap has not ended with 0" >&2; exit 1; }
ours_and_idle
date -u; uptime; free -g | head -2
P=\$L/build/cxxlib-parts
mkdir -p "\$P"
rm -f "\$P/stop" "\$P/runner.end"
for p in \$parts; do [[ ! -e \$P/\$p.log ]] || { echo "part \$p ran already" >&2; exit 1; }; done
printf '%s\n' \$parts > "\$P/queue"
cp "\$T/runner.sh" "\$T/stamp.py" "\$L/build/"
docker exec -d cxxlib-check bash /work/cerastes/build/runner.sh /work/cerastes /work/cerastes/build/cxxlib-parts "\$J"
echo "queued at \$C with \$J jobs: \$parts"
REMOTE
    ;;
status)
    "${SCP[@]}" "$D/report.sh" "$B:cerastes-cxxlib/"
    box <<'REMOTE'
set -u
T=$HOME/cerastes-cxxlib L=$HOME/cerastes-cxxlib/base
date -u; uptime; free -g | head -2
[[ -d $L ]] || { echo "no lane"; exit 0; }
git -C "$L" log -1 --oneline
printf 'boot id at start %s, now %s\n' "$(cat "$L/build/cxxlib-boot-id" 2>/dev/null)" "$(cat /proc/sys/kernel/random/boot_id)"
if [[ -n "$(docker ps -aq --filter name='^cxxlib-check$')" ]]; then
    docker stats --no-stream --format '{{.Name}} cpu {{.CPUPerc}} mem {{.MemUsage}} pids {{.PIDs}}' cxxlib-check
    docker exec cxxlib-check sh -c 'grep -E "^oom" /sys/fs/cgroup/memory.events; printf "memory peak "; cat /sys/fs/cgroup/memory.peak' | tr '\n' ' '; echo
else
    echo "no container cxxlib-check"
fi
if [[ -e $L/build/cxxlib-boot.exit ]]; then
    printf 'boot: started %s, exit and end %s\n' "$(cat "$L/build/cxxlib-boot.start")" "$(tr '\n' ' ' < "$L/build/cxxlib-boot.exit")"
elif [[ -e $L/build/cxxlib-boot.log ]]; then
    echo '--- boot log tail'; tail -n 8 "$L/build/cxxlib-boot.log"
fi
[[ ! -d $L/build/cxxlib-parts ]] || bash "$T/report.sh" "$L/build/cxxlib-parts"
REMOTE
    ;;
fetch)
    mkdir -p "$D/logs/box"
    "${SCP[@]}" "$B:cerastes-cxxlib/base/build/cxxlib-boot.log" "$D/logs/box/"
    "${SCP[@]}" -r "$B:cerastes-cxxlib/base/build/cxxlib-parts/." "$D/logs/box/"
    ls -l "$D/logs/box"
    ;;
clean)
    box <<'REMOTE'
set -euo pipefail
T=$HOME/cerastes-cxxlib
if [[ -n "$(docker ps -aq --filter name='^cxxlib-check$')" ]]; then
    src=$(docker inspect -f '{{range .Mounts}}{{.Source}}{{end}}' cxxlib-check)
    [[ "$src" == "$T/base" ]] || { echo "cxxlib-check mounts $src, not our lane: not removed" >&2; exit 1; }
    docker rm -f cxxlib-check
fi
rm -rf "$T"
docker ps -a --filter name='^cxxlib-check$' --format 'left: {{.Names}}'
ls -d ~/cerastes*
printf 'zombies %s\n' "$(ps -eo stat= | grep -c '^Z')"
df -h ~ | tail -1
REMOTE
    rm -f "$D/cerastes.bundle" "$D/vlibc.bundle"
    ;;
*) die "usage: box.sh look|prep|update|boot|smoke|sample|queue|status|fetch|clean" ;;
esac
