#!/usr/bin/env bash
# stopours.sh <pid>...            stop the process group of each pid (TERM, then KILL after 5 s)
# stopours.sh --match <string>    the same for every process of this worktree whose command line holds the string
# stopours.sh -n ...              only say what would be stopped
# The one way a session's agents stop a process. A group is signalled only if every member of it is of this user and belongs to the
# worktree that this file lies in (its command line or its working directory names it; from the main checkout: and no worktree under
# .claude/worktrees/), and none is a claude, a systemd or this shell. Copy it to build/<session>/tools/: the worktree is found from there.
# Reason: 2026-12-29 20:40:51Z, `pid=$(pgrep ..); pg=$(ps -o pgid= $pid ..); kill -TERM -$pg` with an empty $pid ended the owner's desktop.
set -u
OURS=$(git -C "$(dirname "$(readlink -f "$0")")" rev-parse --show-toplevel 2>/dev/null)
[ -n "$OURS" ] && [ -f "$OURS/CLAUDE.md" ] || { echo "stopours: not in a cerastes worktree: nothing stopped" >&2; exit 2; }
dry=0; [ "${1:-}" = "-n" ] && { dry=1; shift; }
ours() { local a c; a=$(tr '\0' ' ' < "/proc/$1/cmdline" 2>/dev/null); c=$(readlink "/proc/$1/cwd" 2>/dev/null)/
  case "$a$c" in *"$OURS/.claude/worktrees/"*) return 1;; *"$OURS/"*) return 0;; esac; return 1; }
pids=()
if [ "${1:-}" = "--match" ]; then
  [ $# -eq 2 ] && [ "${#2}" -ge 6 ] || { echo "stopours: --match needs one string of at least 6 characters" >&2; exit 2; }
  for d in /proc/[0-9]*; do p=${d#/proc/}; [ "$p" = "$$" ] || [ "$p" = "$PPID" ] && continue
    [ -O "$d" ] || continue
    tr '\0' ' ' < "$d/cmdline" 2>/dev/null | grep -qF -- "$2" && ours "$p" && pids+=("$p"); done
else pids=("$@"); fi
[ "${#pids[@]}" -gt 0 ] || { echo "stopours: nothing to stop" >&2; exit 1; }
self=$(ps -o pgid= -p $$ | tr -d ' '); groups=()
for p in "${pids[@]}"; do
  [[ "$p" =~ ^[0-9]+$ ]] && [ "$p" -gt 1 ] || { echo "stopours: '$p' is no process id: nothing stopped" >&2; exit 2; }
  g=$(ps -o pgid= -p "$p" | tr -d ' '); [ -n "$g" ] || { echo "stopours: $p is gone"; continue; }
  [ "$g" != "$self" ] && [ "$g" -gt 1 ] || { echo "stopours: $p is in my own group: skipped"; continue; }
  for m in $(pgrep -g "$g"); do
    c=$(ps -o comm= -p "$m"); o=$(ps -o uid= -p "$m" | tr -d ' ')
    case "$c" in claude|systemd|gnome-*) echo "stopours: group $g holds $m ($c): nothing stopped" >&2; exit 3;; esac
    [ -z "$c" ] || { [ "$o" = "$(id -u)" ] && ours "$m"; } || { [ -d "/proc/$m" ] || continue; echo "stopours: group $g holds $m ($c), not of this worktree: nothing stopped" >&2; exit 3; }
  done
  case " ${groups[*]:-} " in *" $g "*) ;; *) groups+=("$g");; esac
done
for g in "${groups[@]:-}"; do [ -n "$g" ] || continue
  echo "stopours: group $g: $(ps -o args= -p "$(pgrep -g "$g" | head -1)" | cut -c1-120)"
  [ $dry = 1 ] && continue
  kill -TERM -- "-$g"
done
[ $dry = 1 ] && exit 0
sleep 5; for g in "${groups[@]:-}"; do [ -n "$g" ] && pgrep -g "$g" >/dev/null && kill -KILL -- "-$g"; done; exit 0
