#!/usr/bin/env bash
# The box lane of S11 session 1.  Nothing here runs without the orchestrator naming the commit.
#
#   box.sh status                          uptime, containers (allowed at any time)
#   box.sh lane <commit>                   bundle, ~/cerastes-s11/base (cp -a of the e1e2 lane), checkout, pins
#   box.sh build <commit> <label> [jobs]   container, bootstrap --build-only, freeze build/s11/frozen/<label>
#   box.sh times <base-label> <new-label> [jobs]
#                                          Part B's set and the 15 changed self-test cases, both binaries (detached)
#   box.sh check <commit> [jobs]           CERASTES_LONG=1 scripts/check.sh (detached)
#   box.sh poll                            exit files and log tails
#   box.sh fetch                           logs and times.txt into S/b1/box/
#   box.sh cleanup [step|row]              container and bundle (row: the lane too), both machines
#
# Order for Part B's set: lane <Commit 2>; build <Commit 1> A; build <Commit 2> B; times A B.
set -euo pipefail

W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11
S=$W/build/s11/s1
HOST=matt@clang4.cpp.al
SSH_OPTS=(-o BatchMode=yes -o ConnectTimeout=30 -i "$HOME/.ssh/id_rsa")
LANE=cerastes-s11/base
REF=refs/tmp/s11-s1-box
BUNDLE=$S/edg-backend-b/s11-box.bundle

die()
{
    echo "box.sh: $*" >&2
    exit 2
}

remote()
{
    # the arguments are hashes, labels and numbers (checked below): the remote shell parses them as they are
    ssh "${SSH_OPTS[@]}" "$HOST" bash -s -- "$@" < "$S/tools/box_remote.sh"
}

commit_of()
{
    git -C "$W" rev-parse --verify -q "$1^{commit}" || die "no such commit: $1"
}

label_of()
{
    [[ $1 =~ ^[A-Za-z0-9_-]+$ ]] || die "bad label: $1"
    echo "$1"
}

number_of()
{
    [[ $1 =~ ^[0-9]+$ ]] || die "not a number: $1"
    echo "$1"
}

send_commit()
{
    local commit=$1
    git -C "$W" update-ref "$REF" "$commit"
    git -C "$W" bundle create "$BUNDLE" "$REF"
    ssh "${SSH_OPTS[@]}" "$HOST" mkdir -p cerastes-s11
    scp "${SSH_OPTS[@]}" "$BUNDLE" "$HOST:cerastes-s11/s11-box.bundle"
}

command=${1:-}
shift || true
case $command in
status)
    remote status
    ;;
lane)
    commit=$(commit_of "${1:?commit}")
    remote guard
    send_commit "$commit"
    remote lane "$commit"
    ;;
build)
    commit=$(commit_of "${1:?commit}")
    label=$(label_of "${2:?label}")
    jobs=
    if [[ -n ${3:-} ]]; then
        jobs=$(number_of "$3")
    fi
    remote guard
    send_commit "$commit"
    # shellcheck disable=SC2029 # LANE and REF are constants of this script: expanded here
    ssh "${SSH_OPTS[@]}" "$HOST" \
        "git -C $LANE fetch -q ~/cerastes-s11/s11-box.bundle +$REF:$REF"
    remote build "$commit" "$label" ${jobs:+"$jobs"}
    ;;
times)
    base=$(label_of "${1:?base label}")
    new=$(label_of "${2:?new label}")
    jobs=$(number_of "${3:-8}")
    cat "$S/lists/vb-selftest-2.txt" "$S/lists/vb-selftest-2-new-cases.txt" > "$S/edg-backend-b/cases.txt"
    remote guard
    scp "${SSH_OPTS[@]}" "$S/tools/box_pair_times.py" "$HOST:$LANE/build/s11/tools/box_pair_times.py"
    scp "${SSH_OPTS[@]}" "$S/lists/vb-prediction-2.txt" "$HOST:$LANE/build/s11/tools/programs.txt"
    scp "${SSH_OPTS[@]}" "$S/edg-backend-b/cases.txt" "$HOST:$LANE/build/s11/tools/cases.txt"
    remote times "$base" "$new" "$jobs"
    ;;
check)
    commit=$(commit_of "${1:?commit}")
    jobs=
    if [[ -n ${2:-} ]]; then
        jobs=$(number_of "$2")
    fi
    remote guard
    send_commit "$commit"
    # shellcheck disable=SC2029 # LANE and REF are constants of this script: expanded here
    ssh "${SSH_OPTS[@]}" "$HOST" \
        "git -C $LANE fetch -q ~/cerastes-s11/s11-box.bundle +$REF:$REF"
    remote check "$commit" ${jobs:+"$jobs"}
    ;;
poll)
    remote poll
    ;;
fetch)
    mkdir -p "$S/b1/box"
    scp "${SSH_OPTS[@]}" "$HOST:$LANE/build/s11/*.log" "$S/b1/box/"
    scp "${SSH_OPTS[@]}" "$HOST:$LANE/build/s11/*.exit" "$S/b1/box/"
    scp "${SSH_OPTS[@]}" "$HOST:$LANE/build/s11/times.txt" "$S/b1/box/" || echo "no times.txt"
    ;;
cleanup)
    what=${1:-step}
    [[ $what == step || $what == row ]] || die "cleanup takes step or row"
    remote cleanup "$what"
    rm -f "$BUNDLE"
    if git -C "$W" rev-parse --verify -q "$REF" > /dev/null; then
        git -C "$W" update-ref -d "$REF"
    fi
    ;;
*)
    die "usage: box.sh status|lane|build|times|check|poll|fetch|cleanup"
    ;;
esac
