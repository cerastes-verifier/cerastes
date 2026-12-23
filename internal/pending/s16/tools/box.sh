#!/usr/bin/env bash
# The box lane of S16 (session 2 copy of session 1's tool).  Nothing here runs without the orchestrator naming the commit.
#
#   box.sh status                          uptime, containers (allowed at any time)
#   box.sh lane <commit>                   bundle, ~/cerastes-s16/base (a repository of its own, from the bundle), checkout, pins
#   box.sh build <commit> <label> [jobs]   container, bootstrap --build-only, freeze build/s16/frozen/<label>
#   box.sh times <base-label> <new-label> <programs list> [cases list] [jobs]
#                                          box_pair_times.py on both binaries (detached)
#   box.sh check <commit> [jobs]           CERASTES_LONG=1 scripts/check.sh (detached)
#   box.sh poll                            exit files and log tails
#   box.sh fetch                           logs and times.txt into S/box/
#   box.sh cleanup [step|row]              container and bundle (row: the lane too), both machines
#
# Order for a paired timing: lane <new commit>; build <base commit> A; build <new commit> B; times A B <list>.
set -euo pipefail

W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s16
S=$W/build/s16/s2
HOST=matt@clang4.cpp.al
SSH_OPTS=(-o BatchMode=yes -o ConnectTimeout=30 -i "$HOME/.ssh/id_rsa")
LANE=cerastes-s16/base
REF=refs/tmp/s16-s2-box
BUNDLE=$S/edg-backend-6/s16-box.bundle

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
    ssh "${SSH_OPTS[@]}" "$HOST" mkdir -p cerastes-s16
    scp "${SSH_OPTS[@]}" "$BUNDLE" "$HOST:cerastes-s16/s16-box.bundle"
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
        "git -C $LANE fetch -q ~/cerastes-s16/s16-box.bundle +$REF:$REF"
    remote build "$commit" "$label" ${jobs:+"$jobs"}
    ;;
times)
    base=$(label_of "${1:?base label}")
    new=$(label_of "${2:?new label}")
    programs=${3:?programs list}
    cases=${4:-}
    jobs=$(number_of "${5:-8}")
    [[ -f $programs ]] || die "no such list: $programs"
    if [[ -n $cases ]]; then
        [[ -f $cases ]] || die "no such list: $cases"
    else
        cases=/dev/null
    fi
    remote guard
    ssh "${SSH_OPTS[@]}" "$HOST" mkdir -p "$LANE/build/s16/tools"
    scp "${SSH_OPTS[@]}" "$S/tools/box_pair_times.py" "$HOST:$LANE/build/s16/tools/box_pair_times.py"
    scp "${SSH_OPTS[@]}" "$programs" "$HOST:$LANE/build/s16/tools/programs.txt"
    scp "${SSH_OPTS[@]}" "$cases" "$HOST:$LANE/build/s16/tools/cases.txt"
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
        "git -C $LANE fetch -q ~/cerastes-s16/s16-box.bundle +$REF:$REF"
    remote check "$commit" ${jobs:+"$jobs"}
    ;;
poll)
    remote poll
    ;;
fetch)
    mkdir -p "$S/box"
    scp "${SSH_OPTS[@]}" "$HOST:$LANE/build/s16/*.log" "$S/box/"
    scp "${SSH_OPTS[@]}" "$HOST:$LANE/build/s16/*.exit" "$S/box/"
    scp "${SSH_OPTS[@]}" "$HOST:$LANE/build/s16/times.txt" "$S/box/" || echo "no times.txt"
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
