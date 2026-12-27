#!/usr/bin/env bash
# boxwatch.sh: waits, polling every 5 minutes, until our full check on the box has ended (build/e1f-check.exit exists), or
# our container is gone, or the box rebooted; then prints what boxcheck.sh status says.  Read only.
set -uo pipefail
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1
SSH=(ssh -o BatchMode=yes -o ConnectTimeout=20 -i /home/matt/.ssh/id_rsa matt@clang4.cpp.al)
while true; do
    # the single-quoted text expands on the box, not here
    # shellcheck disable=SC2016
    state=$("${SSH[@]}" 'L=$HOME/cerastes-e1f/base
if [[ -s $L/build/e1f-check.exit && $(wc -l < $L/build/e1f-check.exit) -ge 2 ]]; then echo ended
elif [[ "$(cat $L/build/e1f-boot-id 2>/dev/null)" != "$(cat /proc/sys/kernel/random/boot_id)" ]]; then echo rebooted
elif [[ "$(docker inspect -f "{{.State.Running}}" e1f-check 2>/dev/null)" != true ]]; then echo container-gone
else echo running; fi') || state=unreachable
    case $state in
    running | unreachable) sleep 300 ;;
    *) break ;;
    esac
done
echo "boxwatch: $state at $(date -u +%FT%TZ)"
"$S/tools/boxcheck.sh" status
