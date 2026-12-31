#!/usr/bin/env bash
# box.sh: M4.8's one full check of the joined tree on clang4, in our lane ~/cerastes-lanes/m4.8-check/base and our container
# cerastes-m4.8-check, never another.  After M4.5e1f session 2's box.sh (internal/pending/m4.5e1f/s2/check/).
#   start  <commit> [jobs] [parts...]  the lane at <commit> (update), then the queue: default 24 jobs and this lane's parts
#   fetch                              copies the logs to logs/box/
#   clean                              removes the container, the lane and the bundles
#   status | look                      read only
#   prep   [rev]                       the lane (a clone from GitHub) at <rev>; no container yet
#   update [rev]                       the lane at <rev>, the container idle
#   boot   [build jobs] [mem]          starts cerastes-m4.8-check (--init) and the full scripts/bootstrap.sh in it; returns at once
#   smoke | smoke-look                 the smoke (smoke.sh: the stage `edg configuration` and five tests), detached
#   queue  <jobs> part...              the parts, one after another, detached (runner.sh); stops at the first red part
#   add    <part>... | drop <part>...  moves work: appends to (restarting an ended runner) or takes from the queue
set -euo pipefail

W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8
D=$W/build/m4.8/s3/check
VLIBC=/home/matt/Documents/cerastes/vlibc
REF=${REF:-refs/heads/m4.8}
[[ $REF == refs/heads/* ]] || { echo "box.sh: REF must be refs/heads/<branch>" >&2; exit 1; }
B=matt@clang4.cpp.al
SSH=(ssh -o BatchMode=yes -o ConnectTimeout=30 -i /home/matt/.ssh/id_rsa)
SCP=(scp -q -o BatchMode=yes -o ConnectTimeout=30 -i /home/matt/.ssh/id_rsa)
IMAGE=cerastes-e1d:26.04
# the box rule: at most 24 jobs outside 21:00-05:00 UTC, and `long` does not fit more in 160 GB at any time
JOBS=24
PARTS=(static long libcxx tests-1-of-7 tests-2-of-7 tests-4-of-7 tests-5-of-7)

die() { printf 'box.sh: %s\n' "$*" >&2; exit 1; }
box() { "${SSH[@]}" "$B" bash -s -- "$@"; }
valid_parts() {
    local p
    for p in "$@"; do
        [[ $p == long || $p == static || $p == libcxx || $p =~ ^tests-[1-7]-of-7$ ]] || die "not a part: $p"
    done
}

# every step that starts work or changes the lane: the container is ours and does nothing but sleep
# shellcheck disable=SC2016
IDLE='
ours_and_idle() {
    local src others
    src=$(docker inspect -f "{{range .Mounts}}{{.Source}}{{end}}" cerastes-m4.8-check)
    [[ "$src" == "$HOME/cerastes-lanes/m4.8-check/base" ]] || { echo "cerastes-m4.8-check mounts $src, not our lane" >&2; return 1; }
    [[ "$(docker inspect -f "{{.State.Running}} {{.HostConfig.Init}}" cerastes-m4.8-check)" == "true true" ]] || { echo "cerastes-m4.8-check is not running with an init" >&2; return 1; }
    others=$(docker top cerastes-m4.8-check -eo pid,args | tail -n +2 | grep -Ev "^ *[0-9]+ +(/sbin/docker-init -- sleep infinity|sleep infinity)\$" || true)
    [[ -z "$others" ]] || { echo "cerastes-m4.8-check is busy:" >&2; head -10 <<<"$others" >&2; return 1; }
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
    "${SSH[@]}" "$B" 'mkdir -p ~/cerastes-lanes/m4.8-check && rm -f ~/cerastes-lanes/m4.8-check/cerastes.bundle ~/cerastes-lanes/m4.8-check/vlibc.bundle'
    rm -f "$D/cerastes.bundle" "$D/vlibc.bundle"
    git -C "$W" bundle create -q "$D/cerastes.bundle" '^refs/remotes/origin/main' "$REF"
    "${SCP[@]}" "$D/cerastes.bundle" "$B:cerastes-lanes/m4.8-check/cerastes.bundle"
    # the vlibc pin that GitHub does not have goes over in a bundle of its own
    if ! git -C "$VLIBC" merge-base --is-ancestor "$vlibc_pin" refs/remotes/origin/main; then
        git -C "$VLIBC" merge-base --is-ancestor "$vlibc_pin" refs/heads/main || die "the vlibc pin $vlibc_pin is not on main of $VLIBC"
        git -C "$VLIBC" bundle create -q "$D/vlibc.bundle" '^refs/remotes/origin/main' refs/heads/main
        "${SCP[@]}" "$D/vlibc.bundle" "$B:cerastes-lanes/m4.8-check/vlibc.bundle"
    fi
    box "$C" "$2" <<REMOTE
set -euo pipefail
C=\$1 step=\$2 T=\$HOME/cerastes-lanes/m4.8-check L=\$HOME/cerastes-lanes/m4.8-check/base
$IDLE
if [[ \$step == update && -n "\$(docker ps -aq --filter name='^cerastes-m4.8-check\$')" ]]; then ours_and_idle; fi
if [[ \$step == prep ]]; then
    [[ -z "\$(docker ps -aq --filter name='^cerastes-m4.8-check\$')" ]] || { echo "cerastes-m4.8-check exists: use update" >&2; exit 1; }
fi
[[ -d \$L/.git ]] || git clone -q https://github.com/cerastes-verifier/cerastes "\$L"
# a fresh lane: the vlibc checkout must exist before its bundle can be fetched into it (main's pin is on GitHub)
[[ -e \$L/third_party/vlibc/.git ]] || git -C "\$L" submodule update -q --init third_party/vlibc
git -C "\$L" fetch -q --no-recurse-submodules origin
git -C "\$L" fetch -q --no-recurse-submodules "\$T/cerastes.bundle" '+$REF:refs/heads/m48-check'
git -C "\$L" checkout -q --detach "\$C"
if [[ -e \$T/vlibc.bundle ]]; then
    [[ -e \$L/third_party/vlibc/.git ]] || { echo "no vlibc checkout" >&2; exit 1; }
    git -C "\$L/third_party/vlibc" fetch -q --no-recurse-submodules "\$T/vlibc.bundle" '+refs/heads/main:refs/remotes/local/main'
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

# queue: $1 commit, $2 jobs, the rest parts.  Logs of an earlier queue of this lane are moved aside.
queue() {
    local C=$1 J=$2
    shift 2
    [[ "$J" =~ ^[1-9][0-9]*$ ]] || die "not a job count: $J"
    ((J <= 24)) || die "at most 24 jobs (the box rule by day, and part long at any time)"
    (($# > 0)) || die "no parts"
    valid_parts "$@"
    "${SCP[@]}" "$D/runner.sh" "$D/stamp.py" "$D/report.sh" "$B:cerastes-lanes/m4.8-check/"
    box "$C" "$J" "$(IFS=,; echo "$*")" <<REMOTE
set -euo pipefail
C=\$1 J=\$2 parts=\${3//,/ } T=\$HOME/cerastes-lanes/m4.8-check L=\$HOME/cerastes-lanes/m4.8-check/base
$IDLE
[[ "\$(git -C "\$L" rev-parse HEAD)" == "\$C" ]] || { echo "the lane is not at \$C: run update" >&2; exit 1; }
[[ -z "\$(git -C "\$L" status --porcelain)" ]] || { echo "the lane is not clean" >&2; exit 1; }
[[ "\$(head -1 "\$L/build/m48-boot.exit" 2>/dev/null)" == 0 ]] || { echo "the bootstrap has not ended with 0" >&2; exit 1; }
ours_and_idle
date -u; uptime; free -g | head -2
P=\$L/build/m48-parts
[[ ! -d \$P ]] || mv "\$P" "\$P-\$(date -u +%m%d-%H%M%S)"
mkdir -p "\$P"
printf '%s\n' \$parts > "\$P/queue"
cp "\$T/runner.sh" "\$T/stamp.py" "\$L/build/"
docker exec -d cerastes-m4.8-check bash /work/cerastes/build/runner.sh /work/cerastes /work/cerastes/build/m48-parts "\$J"
echo "queued at \$C with \$J jobs: \$parts"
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
start)
    C=$(git -C "$W" rev-parse --verify "${2:?the commit}^{commit}")
    J=${3:-$JOBS}
    if (($# > 3)); then PARTS=("${@:4}"); fi
    valid_parts "${PARTS[@]}"
    if [[ -e $D/commit && "$(cat "$D/commit")" != "$C" ]]; then
        die "the other lane was started at $(cat "$D/commit"); remove $D/commit to start at another commit"
    fi
    send "$C" update
    queue "$C" "$J" "${PARTS[@]}"
    echo "$C" > "$D/commit"
    rm -f "$D/seen"
    ;;
boot)
    box "${2:-24}" "${3:-160g}" cerastes-m4.8-check "$IMAGE" <<'REMOTE'
set -euo pipefail
J=$1 M=$2 NAME=$3 IMAGE=$4 L=$HOME/cerastes-lanes/m4.8-check/base
[[ -d $L/.git ]] || { echo "no lane: run prep" >&2; exit 1; }
[[ -z "$(git -C "$L" status --porcelain)" ]] || { echo "the lane is not clean" >&2; exit 1; }
[[ -z "$(docker ps -aq --filter name="^$NAME\$")" ]] || { echo "a container $NAME exists already" >&2; exit 1; }
date -u; uptime; free -g; df -h ~ | tail -1
mkdir -p "$L/build"
cat /proc/sys/kernel/random/boot_id > "$L/build/m48-boot-id"
docker run -d --init --memory "$M" --memory-swap "$M" --name "$NAME" -v "$L:/work/cerastes" -e CERASTES_CI_PROFILE=ubuntu-26.04 "$IMAGE" sleep infinity
[[ "$(docker inspect -f '{{.HostConfig.Init}}' "$NAME")" == true ]] || { echo "$NAME has no init" >&2; exit 1; }
docker exec -u 0 -e DEBIAN_FRONTEND=noninteractive "$NAME" bash -c '
    set -e
    apt-get update -q >/dev/null
    sim=$(apt-get -s install --no-install-recommends g++-15)
    grep "^Inst " <<<"$sim"
    if grep -qE "^Inst [^ ]+ \[" <<<"$sim"; then echo "g++-15 would upgrade what the image has: not installed" >&2; exit 1; fi
    apt-get install -y -q --no-install-recommends g++-15 >/dev/null
    g++-15 --version | head -1'
docker exec -d -e CERASTES_BUILD_JOBS="$J" "$NAME" bash -c 'cd /work/cerastes && { date -u +%FT%TZ > build/m48-boot.start; scripts/bootstrap.sh > build/m48-boot.log 2>&1; }; echo $? > build/m48-boot.exit; date -u +%FT%TZ >> build/m48-boot.exit'
echo "started $NAME: full bootstrap, $J build jobs, $M"
REMOTE
    ;;
smoke)
    "${SCP[@]}" "$D/smoke.sh" "$D/stamp.py" "$B:cerastes-lanes/m4.8-check/"
    box <<REMOTE
set -euo pipefail
$IDLE
ours_and_idle
L=\$HOME/cerastes-lanes/m4.8-check/base
[[ "\$(head -1 "\$L/build/m48-boot.exit" 2>/dev/null)" == 0 ]] || { echo "the bootstrap has not ended with 0" >&2; exit 1; }
cp "\$HOME/cerastes-lanes/m4.8-check/smoke.sh" "\$HOME/cerastes-lanes/m4.8-check/stamp.py" "\$L/build/"
docker exec -d -e CERASTES_JOBS=$JOBS cerastes-m4.8-check bash /work/cerastes/build/smoke.sh /work/cerastes /work/cerastes/build/m48-smoke
echo "smoke started (smoke-look)"
REMOTE
    ;;
smoke-look)
    box <<'REMOTE'
set -u
L=$HOME/cerastes-lanes/m4.8-check/base
P=$L/build/m48-smoke
if [[ -e $P/smoke.exit ]]; then echo "exit and end: $(tr '\n' ' ' < "$P/smoke.exit")"; else echo "not ended"; fi
grep -E '^====|^smoke|passed, [0-9]+ failed|^FAIL' "$P/smoke.log" 2>/dev/null
echo '--- tail'
tail -n 8 "$P/smoke.log" 2>/dev/null
git -C "$L" status --porcelain | head -3
REMOTE
    ;;
queue)
    J=${2:?jobs}
    shift 2
    queue "$(git -C "$W" rev-parse --verify "${REV:-$(cat "$D/commit" 2>/dev/null || echo "$REF")}^{commit}")" "$J" "$@"
    ;;
add | drop)
    shift
    (($# > 0)) || die "no parts"
    valid_parts "$@"
    box "$cmd" "$JOBS" "$(IFS=,; echo "$*")" <<REMOTE
set -euo pipefail
what=\$1 J=\$2 parts=\${3//,/ } L=\$HOME/cerastes-lanes/m4.8-check/base
P=\$L/build/m48-parts
[[ -d \$P ]] || { echo "no queue yet: start" >&2; exit 1; }
for p in \$parts; do
    if [[ \$what == drop ]]; then
        grep -qx "\$p" "\$P/queue" || { echo "\$p is not waiting in the queue" >&2; exit 1; }
        sed -i "/^\$p\\\$/d" "\$P/queue"
    else
        [[ ! -e \$P/\$p.log ]] || { echo "part \$p ran already" >&2; exit 1; }
        echo "\$p" >> "\$P/queue"
    fi
done
if [[ \$what == add ]] && ! docker top cerastes-m4.8-check -eo pid,args | grep -q 'runner.sh'; then
    rm -f "\$P/runner.end"
    docker exec -d cerastes-m4.8-check bash /work/cerastes/build/runner.sh /work/cerastes /work/cerastes/build/m48-parts "\$J"
    echo "runner restarted"
fi
echo "queue: \$(tr '\\n' ' ' < "\$P/queue")"
REMOTE
    ;;
status)
    "${SCP[@]}" "$D/report.sh" "$B:cerastes-lanes/m4.8-check/"
    box <<'REMOTE'
set -u
T=$HOME/cerastes-lanes/m4.8-check L=$HOME/cerastes-lanes/m4.8-check/base
date -u; uptime; free -g | head -2
[[ -d $L ]] || { echo "no lane"; exit 0; }
git -C "$L" log -1 --oneline
printf 'boot id at start %s, now %s\n' "$(cat "$L/build/m48-boot-id" 2>/dev/null)" "$(cat /proc/sys/kernel/random/boot_id)"
if [[ -n "$(docker ps -aq --filter name='^cerastes-m4.8-check$')" ]]; then
    docker stats --no-stream --format '{{.Name}} cpu {{.CPUPerc}} mem {{.MemUsage}} pids {{.PIDs}}' cerastes-m4.8-check
    docker exec cerastes-m4.8-check sh -c 'grep -E "^oom" /sys/fs/cgroup/memory.events; printf "memory peak "; cat /sys/fs/cgroup/memory.peak' | tr '\n' ' '; echo
else
    echo "no container cerastes-m4.8-check"
fi
if [[ -e $L/build/m48-boot.exit ]]; then
    printf 'boot: started %s, exit and end %s\n' "$(cat "$L/build/m48-boot.start")" "$(tr '\n' ' ' < "$L/build/m48-boot.exit")"
elif [[ -e $L/build/m48-boot.log ]]; then
    echo '--- boot log tail'; tail -n 8 "$L/build/m48-boot.log"
fi
[[ ! -d $L/build/m48-parts ]] || bash "$T/report.sh" "$L/build/m48-parts"
REMOTE
    ;;
fetch)
    mkdir -p "$D/logs/box"
    "${SCP[@]}" "$B:cerastes-lanes/m4.8-check/base/build/m48-boot.log" "$D/logs/box/"
    "${SSH[@]}" "$B" "test ! -d cerastes-lanes/m4.8-check/base/build/m48-parts" || "${SCP[@]}" -r "$B:cerastes-lanes/m4.8-check/base/build/m48-parts/." "$D/logs/box/"
    ls -l "$D/logs/box"
    ;;
clean)
    box <<'REMOTE'
set -euo pipefail
T=$HOME/cerastes-lanes/m4.8-check
if [[ -n "$(docker ps -aq --filter name='^cerastes-m4.8-check$')" ]]; then
    src=$(docker inspect -f '{{range .Mounts}}{{.Source}}{{end}}' cerastes-m4.8-check)
    [[ "$src" == "$T/base" ]] || { echo "cerastes-m4.8-check mounts $src, not our lane: not removed" >&2; exit 1; }
    # what the container wrote in the lane belongs to root: give it back before the container goes
    docker exec cerastes-m4.8-check chown -R "$(id -u):$(id -g)" /work/cerastes
    docker rm -f cerastes-m4.8-check
fi
rm -rf "$T"
docker ps -a --filter name='^cerastes-m4.8-check$' --format 'left: {{.Names}}'
ls -d ~/cerastes*
printf 'zombies %s\n' "$(ps -eo stat= | grep -c '^Z')"
df -h ~ | tail -1
REMOTE
    rm -f "$D/cerastes.bundle" "$D/vlibc.bundle"
    ;;
*) die "usage: box.sh start <commit> [jobs] [parts...]|fetch|clean|status|look|prep|update|boot|smoke|smoke-look|queue|add|drop" ;;
esac
