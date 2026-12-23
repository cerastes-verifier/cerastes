#!/usr/bin/env bash
# The box side of box.sh (S16): run with `ssh host bash -s -- <command> [args] < box_remote.sh`.
# It touches only ~/cerastes-s16 and the container s16-check.
set -euo pipefail

ROOT="$HOME/cerastes-s16"
LANE="$ROOT/base"
NAME=s16-check
IMAGE=cerastes-e1d:26.04
# the owner's rule: a hard memory limit on every container of ours there
MEMORY=170g
BUNDLE="$ROOT/s16-box.bundle"
REF=refs/tmp/s16-s2-box

die()
{
    echo "box: REFUSED: $*" >&2
    exit 3
}

# nothing of ours starts while another session's check container or an EDG suite runs
guard()
{
    local other
    other=$(docker ps --format '{{.Names}}' | grep -E -- '-check|cerastes-edg-' | grep -vx "$NAME" || true)
    [[ -z $other ]] || die "another session's check or EDG container is running: $other"
}

report()
{
    date -u
    uptime
    free -g
    df -h "$HOME" | tail -1
    echo "zombies: $(ps -eo stat,user | awk '$1 ~ /^Z/' | wc -l) (mine: $(ps -eo stat,user | awk -v u="$USER" '$1 ~ /^Z/ && $2 == u' | wc -l))"
    docker ps --format '{{.Names}}  {{.Image}}  {{.Status}}'
}

checkout()
{
    local commit=$1
    cd "$LANE"
    git checkout -q --detach "$commit"
    [[ $(git rev-parse HEAD) == "$commit" ]] || die "HEAD is $(git rev-parse HEAD), not $commit"
    git submodule update --init --recursive
    local dirty
    dirty=$(git status --porcelain)
    [[ -z $dirty ]] || die "the lane is not clean: $dirty"
    git submodule status --recursive
    if git submodule status --recursive | grep -q '^[+U-]'; then
        die "a submodule is not at its pin"
    fi
}

container()
{
    if ! docker inspect "$NAME" > /dev/null 2>&1; then
        docker run -d --init --memory "$MEMORY" --name "$NAME" -v "$LANE":/work/cerastes -e CERASTES_CI_PROFILE=ubuntu-26.04 \
            "$IMAGE" sleep infinity > /dev/null
    fi
    [[ $(docker inspect -f '{{.HostConfig.Init}}' "$NAME") == true ]] || die "$NAME has no init"
    [[ $(docker inspect -f '{{range .Mounts}}{{.Source}}{{end}}' "$NAME") == "$LANE" ]] || die "$NAME mounts another tree"
    docker start "$NAME" > /dev/null
}

# no docker exec of ours is still working in the container
idle()
{
    if docker top "$NAME" -eo pid,args 2>/dev/null | grep -Eq 'check\.sh|bootstrap\.sh|box_pair_times'; then
        die "$NAME is still working"
    fi
}

auto_jobs()
{
    local hour load jobs=24
    hour=$(date -u +%H)
    if ((10#$hour >= 21 || 10#$hour < 5)); then
        jobs=48
    fi
    load=$(cut -d' ' -f1 /proc/loadavg)
    if ((${load%.*} > 100)); then
        jobs=24
    fi
    echo "$jobs"
}

command=$1
shift
case $command in
status)
    report
    ls -d "$LANE" 2>/dev/null || echo "no lane yet"
    ;;
guard)
    # box.sh asks before it copies anything to the box
    guard
    ;;
lane)
    commit=$1
    guard
    report
    if [[ ! -d $LANE ]]; then
        # a repository of our own from the bundle: no other session's tree is read
        rm -rf "$LANE.partial"
        git init -q "$LANE.partial"
        git -C "$LANE.partial" fetch -q "$BUNDLE" "+$REF:$REF"
        git -C "$LANE.partial" checkout -q --detach "$commit"
        mv "$LANE.partial" "$LANE"
    fi
    cd "$LANE"
    git fetch -q "$BUNDLE" "+$REF:$REF"
    checkout "$commit"
    mkdir -p "$LANE/build/s16/tools"
    ;;
build)
    commit=$1
    label=$2
    guard
    report
    container
    idle
    checkout "$commit"
    mkdir -p "$LANE/build/s16"
    jobs=${3:-$(auto_jobs)}
    boot=--build-only
    [[ -f $LANE/build/env.sh ]] || boot=
    echo "bootstrap $boot with CERASTES_JOBS=$jobs"
    docker exec -e CERASTES_JOBS="$jobs" "$NAME" bash -c "cd /work/cerastes \
        && rm -f build/cerastes build/cerastes-fe build/cerastes-vir-selftest \
        && scripts/bootstrap.sh $boot > build/s16/boot-$label.log 2>&1 \
        && mkdir -p build/s16/frozen/$label \
        && cp build/cerastes build/cerastes-fe build/cerastes-vir-selftest build/s16/frozen/$label/ \
        && git rev-parse HEAD > build/s16/frozen/$label/COMMIT"
    cat "$LANE/build/s16/frozen/$label/COMMIT"
    ;;
times)
    base=$1
    new=$2
    jobs=$3
    guard
    report
    container
    idle
    cd "$LANE"
    base_commit=$(cat "build/s16/frozen/$base/COMMIT")
    new_commit=$(cat "build/s16/frozen/$new/COMMIT")
    [[ $(git rev-parse HEAD) == "$new_commit" ]] || die "the lane is not at the new binary's commit"
    git diff --quiet "$base_commit" "$new_commit" -- include || die "include/ differs between the two commits"
    rm -f build/s16/times.exit
    docker exec -d "$NAME" bash -c "cd /work/cerastes \
        && { rm -rf build/s16/st-base build/s16/st-new && mkdir -p build/s16/st-base build/s16/st-new \
        && build/s16/frozen/$base/cerastes-vir-selftest build/s16/st-base \
        && build/s16/frozen/$new/cerastes-vir-selftest build/s16/st-new \
        && python3 build/s16/tools/box_pair_times.py --root /work/cerastes \
            --base build/s16/frozen/$base --new build/s16/frozen/$new \
            --programs build/s16/tools/programs.txt --cases build/s16/tools/cases.txt \
            --base-st build/s16/st-base --new-st build/s16/st-new \
            --out build/s16/times.txt --scratch build/s16/times-scratch -j $jobs; } > build/s16/times-run.log 2>&1; \
        echo \$? > build/s16/times.exit"
    echo "times started: base $base_commit, new $new_commit, -j $jobs"
    ;;
check)
    commit=$1
    jobs=${2:-$(auto_jobs)}
    guard
    report
    container
    idle
    checkout "$commit"
    mkdir -p "$LANE/build/s16"
    rm -f "$LANE/build/s16/full.exit"
    docker exec -d -e CERASTES_JOBS="$jobs" "$NAME" bash -c "cd /work/cerastes \
        && { scripts/bootstrap.sh --build-only > build/s16/full-boot.log 2>&1 \
        && CERASTES_LONG=1 scripts/check.sh > build/s16/full-check.log 2>&1; }; echo \$? > build/s16/full.exit"
    echo "full check started: $commit, CERASTES_JOBS=$jobs"
    ;;
poll)
    report
    cd "$LANE/build/s16"
    for f in times.exit full.exit; do
        [[ ! -f $f ]] || echo "$f: $(cat "$f")"
    done
    for f in times-run.log full-check.log; do
        [[ ! -f $f ]] || { echo "== $f"; tail -15 "$f"; }
    done
    [[ ! -f times.txt ]] || echo "times.txt: $(wc -l < times.txt) lines"
    ;;
cleanup)
    # "row": the lane goes too
    what=${1:-step}
    if docker inspect "$NAME" > /dev/null 2>&1; then
        docker rm -f "$NAME"
    fi
    rm -f "$BUNDLE"
    if [[ -d $LANE ]]; then
        git -C "$LANE" update-ref -d "$REF" || true
    fi
    if [[ $what == row ]]; then
        rm -rf "$ROOT"
    fi
    report
    ;;
*)
    die "unknown command $command"
    ;;
esac
