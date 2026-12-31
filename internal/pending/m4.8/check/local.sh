#!/usr/bin/env bash
# local.sh: this workstation's lane of M4.8's full check of the joined tree: a detached checkout, check/wt, with its own build,
# every run in cerastes-m48check.slice.  After M4.5e1f session 2's local.sh.
#   start  <commit> [jobs] [parts...]  the checkout at <commit> (update), then the queue: default 12 jobs and this lane's parts
#   status                             read only
#   clean                              removes the checkout (no unit of ours running)
#   prep   [rev]                       the checkout (submodules by --reference; tools, silicon.jar, doc modules from $W)
#   update [rev]                       the checkout at <rev> (detached), no unit of ours running
#   boot                               scripts/bootstrap.sh --build-only, detached; returns at once
#   smoke | smoke-look                 the smoke (smoke.sh: the stage `edg configuration` and five tests through tools/memrun), detached
#   queue  <jobs> part...              the parts, one after another, detached (runner.sh); stops at the first red part
#   add    <part>... | drop <part>...  moves work: appends to (restarting an ended runner) or takes from the queue
# The commands that fetch logs are box.sh's; this lane's logs are already here, in check/logs/local.
set -euo pipefail

W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8
S=$W/build/m4.8/s3
D=$S/check
C=$D/wt
L=$D/logs/local
VLIBC=/home/matt/Documents/cerastes/vlibc
REF=${REF:-refs/heads/m4.8}
SLICE=cerastes-m48check.slice
JOBS=12
BUILD_JOBS=6
PARTS=(tests-3-of-7 tests-6-of-7 tests-7-of-7)

die() { printf 'local.sh: %s\n' "$*" >&2; exit 1; }
idle() {
    local busy
    busy=$(systemctl --user list-units --no-legend --state=active,activating,deactivating 'cerastes-m48check-*.service' | awk '{print $1}')
    [[ -z "$busy" ]] || die "a unit of ours is still running: $busy"
}
running() { systemctl --user -q is-active cerastes-m48check-run.service; }
valid_parts() {
    local p
    for p in "$@"; do
        [[ $p == static || $p == libcxx || $p =~ ^tests-[1-7]-of-7$ ]] || die "not a part of this machine: $p (long is clang4's)"
    done
}
at_pins() {
    [[ -z "$(git -C "$C" status --porcelain)" ]] || { git -C "$C" status --short | head; die "$C is not clean"; }
    if git -C "$C" submodule status --recursive | grep -q '^[-+U]'; then die "$C: a submodule is not at its pin"; fi
}
reference() { git -C "$W/$1" rev-parse --absolute-git-dir; }
submodules() {
    local pin
    git -C "$C" submodule sync -q --recursive
    git -C "$C" submodule update -q --init --reference "$(reference third_party/edg)" -- third_party/edg
    git -C "$C" submodule update -q --init --reference "$(reference third_party/silicon)" -- third_party/silicon
    git -C "$C/third_party/silicon" submodule sync -q
    git -C "$C/third_party/silicon" submodule update -q --init --reference "$(reference third_party/silicon/silver)" -- silver
    # vlibc's pin may be on no remote branch: take vlibc's main from the local clone first
    pin=$(git -C "$C" ls-tree HEAD third_party/vlibc | awk '{print $3}')
    if [[ -e $C/third_party/vlibc/.git ]] && ! git -C "$C/third_party/vlibc" cat-file -e "$pin^{commit}" 2>/dev/null; then
        git -C "$C/third_party/vlibc" fetch -q "$VLIBC" '+refs/heads/main:refs/remotes/local/main'
    fi
    git -C "$C" submodule update -q --init --reference "$(reference third_party/vlibc)" -- third_party/vlibc
}
unit() {
    local name=$1
    shift
    systemd-run --user -q --collect --unit="$name" --slice="$SLICE" -p OOMPolicy=continue -p CPUWeight=80 \
        --working-directory="$C" --setenv=PATH="$PATH" "$@"
}
built() { [[ "$(head -1 "$L/boot.exit" 2>/dev/null)" == 0 ]] || die "the build has not ended with 0"; }
others() {
    if pgrep -af 'run_tests\.py' | grep -F "$W/" | grep -vF "$C/" >&2; then die "a run_tests.py of this session is running"; fi
    echo "java on the machine: $(pgrep -c java || true)"
}
start_runner() {
    local J=$1 mem=36
    ((J > 10)) || mem=34
    (($(pgrep -c java || true) + J <= 20)) || die "more than 20 verifier runs on the machine with $J more"
    (($(free -g | awk '/^Mem:/ {print $7}') >= mem)) || die "under $mem GB available"
    (($(df --output=used -BG /tmp | tail -1 | tr -dc '0-9') < 12)) || die "/tmp (a small memory disk) is more than 12 GB full"
    systemctl --user set-property --runtime "$SLICE" MemoryMax="${mem}G" MemorySwapMax=0
    rm -f "$L/runner.end"
    unit cerastes-m48check-run bash "$D/runner.sh" "$C" "$L" "$J" "$BUILD_JOBS"
}
# queue: $1 jobs, the rest parts.  Logs of an earlier queue of this lane are moved aside.
queue() {
    local J=$1 p
    shift
    [[ "$J" =~ ^[1-9][0-9]*$ ]] || die "not a job count: $J"
    ((J <= 16)) || die "at most 16 jobs"
    (($# > 0)) || die "no parts"
    valid_parts "$@"
    idle
    built
    at_pins
    others
    if compgen -G "$L/*.start" >/dev/null; then
        mkdir -p "$D/logs/earlier"
        mv "$L" "$D/logs/earlier/local-$(date -u +%m%d-%H%M%S)"
        mkdir -p "$L"
        # the build stays built: only its note moved
        printf '0\n' > "$L/boot.exit"
    fi
    rm -f "$L/stop"
    printf '%s\n' "$@" > "$L/queue"
    echo "$J" > "$D/local-jobs"
    start_runner "$J"
    echo "queued at $(git -C "$C" rev-parse --short HEAD) with $J jobs: $*"
}
update() {
    idle
    local rev
    rev=$(git -C "$W" rev-parse --verify "${1:-$REF}^{commit}")
    git -C "$C" checkout -q --detach "$rev"
    submodules
    at_pins
    git -C "$C" log -1 --oneline
    git -C "$C" submodule status --recursive
}

mkdir -p "$L"
cmd=${1:-}
case $cmd in
prep)
    rev=$(git -C "$W" rev-parse --verify "${2:-$REF}^{commit}")
    [[ -e $C ]] || git -C "$W" worktree add -q --detach "$C" "$rev"
    submodules
    mkdir -p "$C/build"
    [[ -e $C/build/tools ]] || cp -a "$W/build/tools" "$C/build/tools"
    cp -a "$W/build/toolchain.env" "$W/build/silicon.stamp" "$W/build/doc-npm.stamp" "$C/build/"
    [[ -e $C/build/antora-cache ]] || cp -a "$W/build/antora-cache" "$C/build/antora-cache"
    [[ -e $C/third_party/silicon/target ]] || cp -a "$W/third_party/silicon/target" "$C/third_party/silicon/target"
    [[ -e $C/doc/node_modules ]] || cp -a "$W/doc/node_modules" "$C/doc/node_modules"
    at_pins
    echo "$C ready at $rev"
    ;;
update) update "${2:-}" ;;
start)
    rev=$(git -C "$W" rev-parse --verify "${2:?the commit}^{commit}")
    git -C "$W" merge-base --is-ancestor "$rev" "$REF" || die "$rev is not on $REF"
    J=${3:-$JOBS}
    if (($# > 3)); then PARTS=("${@:4}"); fi
    valid_parts "${PARTS[@]}"
    if [[ -e $D/commit && "$(cat "$D/commit")" != "$rev" ]]; then
        die "the other lane was started at $(cat "$D/commit"); remove $D/commit to start at another commit"
    fi
    update "$rev"
    queue "$J" "${PARTS[@]}"
    echo "$rev" > "$D/commit"
    rm -f "$D/seen"
    ;;
boot)
    idle
    rm -f "$L/boot.exit"
    systemctl --user set-property --runtime "$SLICE" MemoryMax=24G MemorySwapMax=0
    unit cerastes-m48check-boot --setenv=CERASTES_BUILD_JOBS="$BUILD_JOBS" bash -c "date -u +%FT%TZ > '$L/boot.start'; nice -n 10 flock build/build.lock scripts/bootstrap.sh --build-only > '$L/boot.log' 2>&1; echo \$? > '$L/boot.exit'; date -u +%FT%TZ >> '$L/boot.exit'"
    echo "started the build"
    ;;
smoke)
    built
    others
    idle
    rm -f "$L/smoke.exit"
    # the stage's commands run in the check's slice (6 jobs: other agents work here), the five tests through memrun
    systemctl --user set-property --runtime "$SLICE" MemoryMax=24G MemorySwapMax=0
    unit cerastes-m48check-smoke --setenv=CERASTES_JOBS=6 bash "$D/smoke.sh" "$C" "$L" env MEM_ONE=12G "$S/tools/memrun"
    echo "smoke started (smoke-look)"
    ;;
smoke-look)
    if [[ -e $L/smoke.exit ]]; then echo "exit and end: $(tr '\n' ' ' < "$L/smoke.exit")"; else echo "not ended"; fi
    grep -E '^====|^smoke|passed, [0-9]+ failed|^FAIL' "$L/smoke.log" 2>/dev/null
    echo '--- tail'
    tail -n 8 "$L/smoke.log" 2>/dev/null
    at_pins
    ;;
queue)
    J=${2:?jobs}
    shift 2
    queue "$J" "$@"
    ;;
add)
    shift
    (($# > 0)) || die "no parts"
    valid_parts "$@"
    [[ -e $L/queue ]] || die "no queue yet: start"
    for p in "$@"; do
        [[ ! -e $L/$p.log ]] || die "part $p ran already"
        echo "$p" >> "$L/queue"
    done
    if ! running; then
        rm -f "$L/stop"
        start_runner "$(cat "$D/local-jobs")"
        echo "runner restarted"
    fi
    echo "queue: $(tr '\n' ' ' < "$L/queue")"
    ;;
drop)
    shift
    (($# > 0)) || die "no parts"
    for p in "$@"; do
        grep -qx -- "$p" "$L/queue" 2>/dev/null || die "$p is not waiting in the queue"
        sed -i "/^$p\$/d" "$L/queue"
    done
    echo "queue: $(tr '\n' ' ' < "$L/queue")"
    ;;
status)
    date -u; uptime; free -g | head -2
    df -h /tmp | tail -1
    echo "java on the machine: $(pgrep -c java || true)"
    systemctl --user list-units --no-legend 'cerastes-m48check-*'
    systemctl --user show "$SLICE" -p MemoryMax -p MemoryCurrent -p MemoryPeak | tr '\n' ' '; echo
    cg=$(systemctl --user show "$SLICE" -p ControlGroup --value)
    [[ -z "$cg" || ! -e /sys/fs/cgroup$cg/memory.events ]] || { grep -E '^oom' "/sys/fs/cgroup$cg/memory.events" | tr '\n' ' '; echo; }
    [[ ! -e $L/boot.start ]] || echo "build: started $(cat "$L/boot.start"), exit and end $(tr '\n' ' ' 2>/dev/null < "$L/boot.exit")"
    bash "$D/report.sh" "$L"
    ;;
clean)
    idle
    [[ ! -e $C ]] || git -C "$W" worktree remove --force "$C"
    if git -C "$W" worktree list | grep -F "$C "; then die "the checkout is still there"; fi
    systemctl --user stop "$SLICE" 2>/dev/null || true
    echo "the checkout is gone"
    ;;
*) die "usage: local.sh start <commit> [jobs] [parts...]|status|clean|prep|update|boot|smoke|smoke-look|queue|add|drop" ;;
esac
