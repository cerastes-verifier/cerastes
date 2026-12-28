#!/usr/bin/env bash
# local.sh prep|boot|update|smoke|part|status|clean: this workstation's two checkouts for the joint full check,
# s2/check-wt (the parts tests-K-of-7) and s2/check-st (the part static), each with its own build.
#   prep  [rev]           makes both checkouts (submodules by --reference; tools, silicon.jar and doc modules copied from $W)
#   boot  [wt|st|both]    scripts/bootstrap.sh --build-only in the unit cerastes-s18-boot-<which> (24 GB, 8 build jobs); returns at once
#   update <rev>          both checkouts to <rev> (detached), no unit of ours running
#   smoke <wt|st>         one small test file in both its modes, through tools/memrun
#   part  <part> <jobs>   tests-K-of-7 (in check-wt) or static (in check-st, CPU weight 20), detached, in cerastes-s18.slice,
#                         which this command raises to 36 GB: nobody calls tools/memrun while a part runs (memrun sets 20 GB)
#   status                read only
#   clean                 removes the two checkouts (no unit of ours running)
set -euo pipefail

W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18
S=$W/build/s18/s2
L=$S/edg-backend-check/local-logs

die() { printf 'local.sh: %s\n' "$*" >&2; exit 1; }
dir_of() { case $1 in wt) echo "$S/check-wt" ;; st) echo "$S/check-st" ;; *) die "wt or st, not $1" ;; esac; }
idle() {
    local busy
    busy=$(systemctl --user list-units --no-legend --state=active,activating,deactivating 'cerastes-s18-check-*' 'cerastes-s18-boot-*' | awk '{print $1}')
    [[ -z "$busy" ]] || die "a unit of ours is still running: $busy"
}
at_pins() {
    local D=$1
    [[ -z "$(git -C "$D" status --porcelain)" ]] || { git -C "$D" status --short | head; die "$D is not clean"; }
    if git -C "$D" submodule status --recursive | grep -q '^[-+U]'; then die "$D: a submodule is not at its pin"; fi
}
submodules() {
    local D=$1
    git -C "$D" submodule sync -q --recursive
    git -C "$D" submodule update -q --init --reference "$(git -C "$W/third_party/edg" rev-parse --absolute-git-dir)" -- third_party/edg
    git -C "$D" submodule update -q --init --reference "$(git -C "$W/third_party/silicon" rev-parse --absolute-git-dir)" -- third_party/silicon
    git -C "$D/third_party/silicon" submodule sync -q
    git -C "$D/third_party/silicon" submodule update -q --init --reference "$(git -C "$W/third_party/silicon/silver" rev-parse --absolute-git-dir)" -- silver
    git -C "$D" submodule update -q --init --reference "$(git -C "$W/third_party/vlibc" rev-parse --absolute-git-dir)" -- third_party/vlibc
}

mkdir -p "$L"
cmd=${1:-}
case $cmd in
prep)
    rev=$(git -C "$W" rev-parse --verify "${2:-refs/heads/s18}^{commit}")
    for which in wt st; do
        D=$(dir_of "$which")
        [[ -e $D ]] || git -C "$W" worktree add -q --detach "$D" "$rev"
        submodules "$D"
        mkdir -p "$D/build"
        [[ -e $D/build/tools ]] || cp -a "$W/build/tools" "$D/build/tools"
        cp -a "$W/build/toolchain.env" "$W/build/silicon.stamp" "$W/build/doc-npm.stamp" "$D/build/"
        [[ -e $D/build/antora-cache ]] || cp -a "$W/build/antora-cache" "$D/build/antora-cache"
        [[ -e $D/third_party/silicon/target ]] || cp -a "$W/third_party/silicon/target" "$D/third_party/silicon/target"
        [[ -e $D/doc/node_modules ]] || cp -a "$W/doc/node_modules" "$D/doc/node_modules"
        at_pins "$D"
        echo "$D ready at $rev"
    done
    ;;
boot)
    idle
    for which in wt st; do
        [[ ${2:-both} == both || ${2:-both} == "$which" ]] || continue
        D=$(dir_of "$which")
        rm -f "$L/boot-$which.exit"
        systemd-run --user -q --collect --unit="cerastes-s18-boot-$which" -p MemoryMax=24G -p MemorySwapMax=0 --working-directory="$D" \
            --setenv=PATH="$PATH" --setenv=CERASTES_BUILD_JOBS=8 \
            bash -c "date -u +%FT%TZ > '$L/boot-$which.start'; nice -n 10 scripts/bootstrap.sh --build-only > '$L/boot-$which.log' 2>&1; echo \$? > '$L/boot-$which.exit'; date -u +%FT%TZ >> '$L/boot-$which.exit'"
        echo "started cerastes-s18-boot-$which"
    done
    ;;
update)
    idle
    rev=$(git -C "$W" rev-parse --verify "${2:?rev}^{commit}")
    for which in wt st; do
        D=$(dir_of "$which")
        git -C "$D" checkout -q --detach "$rev"
        submodules "$D"
        at_pins "$D"
        git -C "$D" log -1 --oneline
    done
    ;;
smoke)
    D=$(dir_of "${2:?wt or st}")
    [[ "$(head -1 "$L/boot-$2.exit" 2>/dev/null)" == 0 ]] || die "the build of $D has not ended with 0"
    if pgrep -af 'run_tests\.py' | grep -qF "$W/"; then die "a run_tests.py of this session is running"; fi
    echo "java on the machine: $(pgrep -c java || true)"
    MEM_ONE=16G "$S/tools/memrun" timeout 1200 python3 "$D/scripts/run_tests.py" -j 2 "$D/tests/scalar/abs_value.c"
    at_pins "$D"
    ;;
part)
    P=${2:?part}; J=${3:?jobs}
    [[ "$J" =~ ^[1-9][0-9]*$ ]] || die "not a job count: $J"
    case $P in
        static) which=st; weight=20; (( J <= 2 )) || die "static: at most 2 jobs" ;;
        tests-[1-7]-of-7) which=wt; weight=100; (( J <= 16 )) || die "at most 16 jobs" ;;
        *) die "not a part of this machine: $P" ;;
    esac
    D=$(dir_of "$which")
    at_pins "$D"
    [[ "$(head -1 "$L/boot-$which.exit" 2>/dev/null)" == 0 ]] || die "the build of $D has not ended with 0"
    [[ ! -e "$L/$P.log" ]] || die "part $P ran already ($L/$P.log)"
    busy=$(systemctl --user list-units --no-legend --state=active,activating "cerastes-s18-check-$which-*" | awk '{print $1}')
    [[ -z "$busy" ]] || die "$D is in use: $busy"
    date -u; uptime; free -g | head -2
    echo "java on the machine: $(pgrep -c java || true)"
    (( $(pgrep -c java || true) + J <= 20 )) || die "more than 20 verifier runs on the machine with $J more"
    (( $(free -g | awk '/^Mem:/ {print $7}') >= 10 )) || die "under 10 GB available"
    systemctl --user set-property --runtime cerastes-s18.slice MemoryMax=36G MemorySwapMax=0
    printf '%s\n' "$(git -C "$D" rev-parse HEAD)" > "$L/$P.commit"
    systemd-run --user -q --collect --unit="cerastes-s18-check-$which-$P" --slice=cerastes-s18.slice -p CPUWeight="$weight" -p OOMPolicy=continue \
        --working-directory="$D" --setenv=PATH="$PATH" --setenv=CERASTES_CHECK_KEEP_GOING=1 --setenv=CERASTES_JOBS="$J" \
        --setenv=CERASTES_CHECK_PART="$P" --setenv=PYTHONUNBUFFERED=1 \
        bash -c "date -u +%FT%TZ > '$L/$P.start'; nice -n 10 scripts/check.sh > '$L/$P.log' 2>&1; echo \$? > '$L/$P.exit'; date -u +%FT%TZ >> '$L/$P.exit'"
    echo "started part $P in $D with $J jobs"
    ;;
status)
    date -u; uptime; free -g | head -2
    echo "java on the machine: $(pgrep -c java || true)"
    systemctl --user list-units --no-legend 'cerastes-s18-*'
    systemctl --user show cerastes-s18.slice -p MemoryMax -p MemoryCurrent -p MemoryPeak | tr '\n' ' '; echo
    cg=$(systemctl --user show cerastes-s18.slice -p ControlGroup --value)
    [[ -z "$cg" ]] || { grep -E '^oom' "/sys/fs/cgroup$cg/memory.events" | tr '\n' ' '; echo; }
    for which in wt st; do
        [[ -e $L/boot-$which.exit ]] && echo "boot $which: exit and end $(tr '\n' ' ' < "$L/boot-$which.exit")"
    done
    for log in "$L"/static.log "$L"/tests-*.log; do
        [[ -e $log ]] || continue
        p=${log##*/}; p=${p%.log}
        echo "=== part $p: started $(cat "$L/$p.start" 2>/dev/null), exit and end $(tr '\n' ' ' 2>/dev/null < "$L/$p.exit")"
        grep '^==== ' "$log" || true
        printf 'PASS lines %s, FAIL lines %s\n' "$(grep -c '^PASS' "$log")" "$(grep -c '^FAIL' "$log")"
        awk '/^FAIL/ { on = 1; print; next } on && /^      / { print; next } { on = 0 }' "$log"
        grep -E 'passed, [0-9]+ failed|check\.sh:' "$log" | tail -20 || true
        echo '--- tail'; tail -5 "$log"
    done
    ;;
clean)
    idle
    for which in wt st; do
        D=$(dir_of "$which")
        [[ ! -e $D ]] || git -C "$W" worktree remove --force "$D"
    done
    git -C "$W" worktree list | grep -F "$S/check-" || echo "the two checkouts are gone"
    ;;
*)
    die "usage: local.sh prep|boot|update|smoke|part|status|clean"
    ;;
esac
