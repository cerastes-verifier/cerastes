#!/usr/bin/env bash
# sides.sh <name:revision>...: side.sh for each, two trees at a time; S/sides.log says which started and ended.
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s3
# shellcheck disable=SC2016
printf '%s\n' "$@" | xargs -P 2 -I{} bash -c 'a=$1; n=${a%%:*}; r=${a#*:}; echo "start $n $r $(date -u +%FT%TZ)" >> "$2/sides.log"; "$2/join-tools/side.sh" "$n" "$r"; echo "end $n rc=$? $(date -u +%FT%TZ)" >> "$2/sides.log"' bash {} "$S"
echo "DONE $(date -u +%FT%TZ)" >> "$S/sides.log"
