#!/usr/bin/env bash
# local.sh prep|update|boot|smoke|sample|queue|status|clean: this workstation's checkout for the full check, check-wt, with its
# own build.  After S18 session 2's local.sh.  Every run is in cerastes-cxxlib.slice (34 GB while parts run), at most 10 jobs.
#   prep   [rev]           the checkout (submodules by --reference; tools, silicon.jar and doc modules copied from $W)
#   update [rev]           the checkout at <rev> (detached), no unit of ours running; a vlibc pin not on GitHub comes from
#                          the remote `local`, ~/Documents/cerastes/vlibc
#   boot                   scripts/bootstrap.sh --build-only, detached; returns at once
#   smoke                  one small test file in both modes, through tools/memrun
#   sample <jobs>          the harness over the files of slice 1 of 64, for the rate (not a part of the check)
#   queue  <jobs> part...  the parts, one after another, detached (runner.sh); stops at the first red part
#   status                 read only
#   clean                  removes the checkout (no unit of ours running)
set -euo pipefail

W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library
S=$W/build/cxx-library/s1
D=$S/edg-backend-check
C=$D/check-wt
L=$D/logs/local
VLIBC=/home/matt/Documents/cerastes/vlibc
REF=refs/heads/cxx-library

die() { printf 'local.sh: %s\n' "$*" >&2; exit 1; }
idle() {
    local busy
    busy=$(systemctl --user list-units --no-legend --state=active,activating,deactivating 'cerastes-cxxlib-check-*' | awk '{print $1}')
    [[ -z "$busy" ]] || die "a unit of ours is still running: $busy"
}
at_pins() {
    [[ -z "$(git -C "$C" status --porcelain)" ]] || { git -C "$C" status --short | head; die "$C is not clean"; }
    if git -C "$C" submodule status --recursive | grep -q '^[-+U]'; then die "$C: a submodule is not at its pin"; fi
}
submodules() {
    local pin
    git -C "$C" submodule sync -q --recursive
    git -C "$C" submodule update -q --init --reference "$(git -C "$W/third_party/edg" rev-parse --absolute-git-dir)" -- third_party/edg
    git -C "$C" submodule update -q --init --reference "$(git -C "$W/third_party/silicon" rev-parse --absolute-git-dir)" -- third_party/silicon
    git -C "$C/third_party/silicon" submodule sync -q
    git -C "$C/third_party/silicon" submodule update -q --init --reference "$(git -C "$W/third_party/silicon/silver" rev-parse --absolute-git-dir)" -- silver
    pin=$(git -C "$C" ls-tree HEAD third_party/vlibc | awk '{print $3}')
    if ! git -C "$VLIBC" merge-base --is-ancestor "$pin" refs/remotes/origin/main; then
        [[ -e $C/third_party/vlibc/.git ]] || die "the vlibc submodule is not checked out yet: prep at a pushed pin first"
        git -C "$C/third_party/vlibc" fetch -q "$VLIBC" '+refs/heads/main:refs/remotes/local/main'
    fi
    git -C "$C" submodule update -q --init --reference "$(git -C "$W/third_party/vlibc" rev-parse --absolute-git-dir)" -- third_party/vlibc
}
unit() {
    local name=$1
    shift
    systemd-run --user -q --collect --unit="$name" --slice=cerastes-cxxlib.slice -p OOMPolicy=continue -p CPUWeight=80 \
        --working-directory="$C" --setenv=PATH="$PATH" "$@"
}
built() { [[ "$(head -1 "$L/boot.exit" 2>/dev/null)" == 0 ]] || die "the build has not ended with 0"; }
others() {
    if pgrep -af 'run_tests\.py' | grep -F "$W/" | grep -vF "$C/" >&2; then die "a run_tests.py of this session is running"; fi
    echo "java on the machine: $(pgrep -c java || true)"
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
update)
    idle
    rev=$(git -C "$W" rev-parse --verify "${2:-$REF}^{commit}")
    git -C "$C" checkout -q --detach "$rev"
    submodules
    at_pins
    git -C "$C" log -1 --oneline
    git -C "$C" submodule status --recursive
    ;;
boot)
    idle
    rm -f "$L/boot.exit"
    systemctl --user set-property --runtime cerastes-cxxlib.slice MemoryMax=24G MemorySwapMax=0
    unit cerastes-cxxlib-check-boot --setenv=CERASTES_BUILD_JOBS=8 bash -c "date -u +%FT%TZ > '$L/boot.start'; flock '$W/build/cxx-library/build.lock' nice -n 10 scripts/bootstrap.sh --build-only > '$L/boot.log' 2>&1; echo \$? > '$L/boot.exit'; date -u +%FT%TZ >> '$L/boot.exit'"
    echo "started the build"
    ;;
smoke)
    built
    others
    MEM_ONE=16G "$S/tools/memrun" timeout 1200 python3 "$C/scripts/run_tests.py" -j 2 "$C/tests/scalar/abs_value.c" | tail -5
    at_pins
    ;;
sample)
    built
    others
    J=${2:?jobs}
    ((J <= 8)) || die "at most 8 jobs"
    mapfile -t files < <(python3 "$C/scripts/check_parts.py" tests tests-1-of-64)
    echo "files ${#files[@]}"
    date -u +%T
    s=0
    (cd "$C" && PYTHONUNBUFFERED=1 MEM_ONE=20G "$S/tools/memrun" timeout 1800 nice -n 10 python3 scripts/run_tests.py -j "$J" "${files[@]}" > "$L/sample.log" 2>&1) || s=$?
    date -u +%T
    grep -E '^FAIL|passed, [0-9]+ failed' "$L/sample.log"
    echo "status $s"
    at_pins
    ;;
queue)
    idle
    built
    at_pins
    J=${2:?jobs}
    shift 2
    [[ "$J" =~ ^[1-9][0-9]*$ ]] || die "not a job count: $J"
    ((J <= 10)) || die "at most 10 jobs"
    (($# > 0)) || die "no parts"
    for p in "$@"; do
        [[ $p == static || $p =~ ^tests-[1-7]-of-7$ ]] || die "not a part of this machine: $p"
        [[ ! -e $L/$p.log ]] || die "part $p ran already"
    done
    others
    (($(pgrep -c java || true) + J <= 20)) || die "more than 20 verifier runs on the machine with $J more"
    (($(free -g | awk '/^Mem:/ {print $7}') >= 34)) || die "under 34 GB available"
    # 34 GB while parts run ("give a run its memory"); tools/memrun would set 24 GB again
    systemctl --user set-property --runtime cerastes-cxxlib.slice MemoryMax=34G MemorySwapMax=0
    rm -f "$L/stop" "$L/runner.end"
    printf '%s\n' "$@" > "$L/queue"
    unit cerastes-cxxlib-check-run bash "$D/runner.sh" "$C" "$L" "$J"
    echo "queued at $(git -C "$C" rev-parse --short HEAD) with $J jobs: $*"
    ;;
status)
    date -u; uptime; free -g | head -2
    echo "java on the machine: $(pgrep -c java || true)"
    systemctl --user list-units --no-legend 'cerastes-cxxlib-check-*'
    systemctl --user show cerastes-cxxlib.slice -p MemoryMax -p MemoryCurrent -p MemoryPeak | tr '\n' ' '; echo
    cg=$(systemctl --user show cerastes-cxxlib.slice -p ControlGroup --value)
    [[ -z "$cg" ]] || { grep -E '^oom' "/sys/fs/cgroup$cg/memory.events" | tr '\n' ' '; echo; }
    [[ ! -e $L/boot.exit ]] || echo "build: started $(cat "$L/boot.start"), exit and end $(tr '\n' ' ' < "$L/boot.exit")"
    bash "$D/report.sh" "$L"
    ;;
clean)
    idle
    [[ ! -e $C ]] || git -C "$W" worktree remove --force "$C"
    git -C "$W" worktree list | grep -F "$C" || echo "the checkout is gone"
    ;;
*) die "usage: local.sh prep|update|boot|smoke|sample|queue|status|clean" ;;
esac
