#!/usr/bin/env bash
# stopours.sh <pid>...            stop the process group of each pid (TERM, then KILL after 5 s)
# stopours.sh --match <string>    the same for every process of this worktree whose command line holds the string
# stopours.sh -n ...              only say what would be stopped
# The one way a session's agents stop a process.  A group is signalled only if every member of it is of this user and
# belongs to the worktree that this file lies in (its command line or its working directory names it; from the main
# checkout: and no worktree under .claude/worktrees/), and none is claude, node, launchd, a shell of the session, an
# app, or an ancestor of this script.
# A background Bash call's own shell is a shell of the session: end such a call with TaskStop.  A run started by memrun
# has a group of its own and can be stopped here (memrun then exits).  With --match, a group that holds a session shell
# (memrun itself is in one) is skipped and reported; any other refusal, and any refusal for a pid, stops nothing.
# Exit status: 0 done (or said, -n); 1 nothing to stop; 2 bad call; 3 refused.
# The macOS port (S10 s1) of internal/pending/cxx-library/s3/tools/stopours.sh: ps and lsof instead of /proc.
# Reason: 2026-12-29, `pid=$(pgrep ..); pg=$(ps -o pgid= $pid ..); kill -TERM -$pg` with an empty $pid ended the
# owner's desktop.
set -u
OURS=$(git -C "$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd -P)" rev-parse --show-toplevel 2>/dev/null)
{ [ -n "$OURS" ] && [ -f "$OURS/CLAUDE.md" ]; } || { echo "stopours: not in a cerastes worktree: nothing stopped" >&2; exit 2; }
dry=0
[ "${1:-}" = "-n" ] && { dry=1; shift; }

field() { ps -ww -o "$2=" -p "$1" 2>/dev/null | sed 's/^ *//; s/ *$//'; }
base() { local n=${1##*/}; printf '%s' "${n#-}"; }
cwd_of() { lsof -a -p "$1" -d cwd -Fn 2>/dev/null | sed -n 's/^n//p' | head -1; }
ours() {
    local a c s
    a=$(field "$1" command)
    c="$(cwd_of "$1")/"
    for s in "$a" "$c"; do
        case "$s" in *"$OURS/.claude/worktrees/"*) return 1 ;; esac
    done
    case "$a" in *"$OURS/"*) return 0 ;; esac
    case "$c" in "$OURS/"*) return 0 ;; esac
    return 1
}
# the chain of this script's parents: none of their groups is ever signalled
ancestors=" $$ "
p=$$
while p=$(field "$p" ppid) && [ -n "$p" ] && [ "$p" -gt 1 ]; do ancestors="$ancestors$p "; done

# why_not <pid>: sets `why` and `shell_only` when the group of which <pid> is a member must not be signalled
why_not() {
    local m=$1 c a name uid parent
    why=""
    shell_only=0
    c=$(field "$m" comm)
    [ -n "$c" ] || return 0 # gone
    a=$(field "$m" command)
    name=$(base "$c")
    uid=$(field "$m" uid)
    case "$ancestors" in *" $m "*) why="an ancestor of this script ($name)"; return 1 ;; esac
    case "$name" in claude* | node | launchd | loginwindow | WindowServer) why="$name"; return 1 ;; esac
    case "$(base "${a%% *}")" in claude | node) why="$(base "${a%% *}")"; return 1 ;; esac
    case "$c" in
        */Python.framework/*) ;; # Homebrew's python3 is a Python.app
        *.app/* | /Applications/* | /System/* | /Users/*/Applications/*) why="an app or a system program ($name)"; return 1 ;;
    esac
    [ "$uid" = "$(id -u)" ] || { why="a process of another user ($name)"; return 1; }
    case "$name" in
        zsh | bash | sh | dash | fish | login)
            parent=$(base "$(field "$(field "$m" ppid)" comm)")
            case "$c:$parent:$a" in
                -* | *:claude* | *:node:* | *.claude/shell-snapshots/*)
                    why="a shell of the session ($name)"
                    shell_only=1
                    return 1
                    ;;
            esac
            ;;
    esac
    ours "$m" || { [ -z "$(field "$m" pid)" ] && return 0; why="$name, not of this worktree"; return 1; }
    return 0
}
# zombies hold nothing and cannot be signalled
members() { ps -axo pid=,pgid=,stat= | awk -v g="$1" '$2 == g && $3 !~ /^Z/ { print $1 }'; }

match=0
pids=()
if [ "${1:-}" = "--match" ]; then
    { [ $# -eq 2 ] && [ "${#2}" -ge 6 ]; } || { echo "stopours: --match needs one string of at least 6 characters" >&2; exit 2; }
    match=1
    self=$(field $$ pgid)
    while read -r p g; do
        [ "$g" = "$self" ] && continue
        case "$ancestors" in *" $p "*) continue ;; esac
        a=$(field "$p" command)
        case "$a" in *"$2"*) ours "$p" && pids+=("$p") ;; esac
    done < <(ps -u "$(id -u)" -o pid=,pgid=,stat= | awk '$3 !~ /^Z/ { print $1, $2 }')
else
    for p in "$@"; do pids+=("$p"); done
fi
[ "${#pids[@]}" -gt 0 ] || { echo "stopours: nothing to stop" >&2; exit 1; }
self=$(field $$ pgid)
for p in "${pids[@]}"; do
    { [[ "$p" =~ ^[0-9]+$ ]] && [ "$p" -gt 1 ]; } || { echo "stopours: '$p' is no process id: nothing stopped" >&2; exit 2; }
done
groups=()
seen=" "
for p in "${pids[@]}"; do
    g=$(field "$p" pgid)
    [ -n "$g" ] || { echo "stopours: $p is gone"; continue; }
    { [ "$g" != "$self" ] && [ "$g" -gt 1 ]; } || { echo "stopours: $p is in my own group: skipped"; continue; }
    case "$seen" in *" $g "*) continue ;; esac
    seen="$seen$g "
    skip=0
    for m in $(members "$g"); do
        why_not "$m" && continue
        if [ $match = 1 ] && [ $shell_only = 1 ]; then
            echo "stopours: group $g holds $m, $why: group skipped"
            skip=1
            break
        fi
        echo "stopours: group $g holds $m, $why: nothing stopped" >&2
        exit 3
    done
    [ $skip = 1 ] || groups+=("$g")
done
[ "${#groups[@]}" -gt 0 ] || { echo "stopours: nothing to stop" >&2; exit 1; }
for g in "${groups[@]}"; do
    for m in $(members "$g"); do
        echo "stopours: group $g: $m $(field "$m" command | cut -c1-120)"
    done
    { [ $dry = 1 ] || [ -z "$(members "$g")" ]; } && continue
    kill -TERM -- "-$g"
done
[ $dry = 1 ] && exit 0
sleep 5
for g in "${groups[@]}"; do
    left=$(members "$g")
    [ -n "$left" ] || continue
    for m in $left; do # looked at again: the number may be another group's by now
        why_not "$m" || { echo "stopours: group $g holds $m, $why: not killed" >&2; continue 2; }
    done
    kill -KILL -- "-$g"
done
exit 0
