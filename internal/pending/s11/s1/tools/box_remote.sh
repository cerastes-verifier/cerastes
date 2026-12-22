#!/usr/bin/env bash
# The box side of box.sh (S11 session 1): run with `ssh host bash -s -- <command> [args] < box_remote.sh`.
# It touches only ~/cerastes-s11 and the container s11-check.
set -euo pipefail

ROOT="$HOME/cerastes-s11"
LANE="$ROOT/base"
SRC="$HOME/cerastes-e1e2/base"
NAME=s11-check
IMAGE=cerastes-e1d:26.04
BUNDLE="$ROOT/s11-box.bundle"
REF=refs/tmp/s11-s1-box

die()
{
    echo "box: REFUSED: $*" >&2
    exit 3
}

# nothing of ours starts while another session's check container runs
guard()
{
    local other
    other=$(docker ps --format '{{.Names}}' | grep -- '-check' | grep -vx "$NAME" || true)
    [[ -z $other ]] || die "another session's check container is running: $other"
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
        docker run -d --init --name "$NAME" -v "$LANE":/work/cerastes -e CERASTES_CI_PROFILE=ubuntu-26.04 \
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
        for id in $(docker ps -q); do
            if docker inspect -f '{{range .Mounts}}{{.Source}} {{end}}' "$id" | grep -qw "$SRC"; then
                die "a running container is on $SRC"
            fi
        done
        [[ -d $SRC/.git ]] || die "$SRC is not a repository of its own (.git is not a directory)"
        while IFS= read -r link; do
            grep -q '^gitdir: \.\./' "$link" || die "$link does not point inside the lane"
        done < <(find "$SRC/third_party" -maxdepth 3 -name .git -type f)
        cp -a "$SRC" "$LANE.partial"
        mv "$LANE.partial" "$LANE"
        # nothing of the other session's build may pass for ours
        rm -rf "$LANE/build/cmake" "$LANE/build/s11"
        rm -f "$LANE/build/cerastes" "$LANE/build/cerastes-fe" "$LANE/build/cerastes-vir-selftest"
        rm -f "$LANE"/build/*.log "$LANE"/build/*.exit
    fi
    cd "$LANE"
    git fetch -q "$BUNDLE" "+$REF:$REF"
    checkout "$commit"
    mkdir -p "$LANE/build/s11/tools"
    ;;
build)
    commit=$1
    label=$2
    guard
    report
    container
    idle
    checkout "$commit"
    mkdir -p "$LANE/build/s11"
    jobs=${3:-$(auto_jobs)}
    echo "bootstrap with CERASTES_JOBS=$jobs"
    docker exec -e CERASTES_JOBS="$jobs" "$NAME" bash -c "cd /work/cerastes \
        && rm -f build/cerastes build/cerastes-fe build/cerastes-vir-selftest \
        && scripts/bootstrap.sh --build-only > build/s11/boot-$label.log 2>&1 \
        && mkdir -p build/s11/frozen/$label \
        && cp build/cerastes build/cerastes-fe build/cerastes-vir-selftest build/s11/frozen/$label/ \
        && git rev-parse HEAD > build/s11/frozen/$label/COMMIT"
    cat "$LANE/build/s11/frozen/$label/COMMIT"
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
    base_commit=$(cat "build/s11/frozen/$base/COMMIT")
    new_commit=$(cat "build/s11/frozen/$new/COMMIT")
    [[ $(git rev-parse HEAD) == "$new_commit" ]] || die "the lane is not at the new binary's commit"
    git diff --quiet "$base_commit" "$new_commit" -- include || die "include/ differs between the two commits"
    rm -f build/s11/times.exit
    docker exec -d "$NAME" bash -c "cd /work/cerastes \
        && { rm -rf build/s11/st-base build/s11/st-new && mkdir -p build/s11/st-base build/s11/st-new \
        && build/s11/frozen/$base/cerastes-vir-selftest build/s11/st-base \
        && build/s11/frozen/$new/cerastes-vir-selftest build/s11/st-new \
        && python3 build/s11/tools/box_pair_times.py --root /work/cerastes \
            --base build/s11/frozen/$base --new build/s11/frozen/$new \
            --programs build/s11/tools/programs.txt --cases build/s11/tools/cases.txt \
            --base-st build/s11/st-base --new-st build/s11/st-new \
            --out build/s11/times.txt --scratch build/s11/times-scratch -j $jobs; } > build/s11/times-run.log 2>&1; \
        echo \$? > build/s11/times.exit"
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
    mkdir -p "$LANE/build/s11"
    rm -f "$LANE/build/s11/full.exit"
    docker exec -d -e CERASTES_JOBS="$jobs" "$NAME" bash -c "cd /work/cerastes \
        && { scripts/bootstrap.sh --build-only > build/s11/full-boot.log 2>&1 \
        && CERASTES_LONG=1 scripts/check.sh > build/s11/full-check.log 2>&1; }; echo \$? > build/s11/full.exit"
    echo "full check started: $commit, CERASTES_JOBS=$jobs"
    ;;
poll)
    report
    cd "$LANE/build/s11"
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
