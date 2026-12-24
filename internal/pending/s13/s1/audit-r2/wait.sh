#!/usr/bin/env bash
# starts m4 and m3 part 1 when two of my lint processes are left
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1; . /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/env.sh
while [ "$(pgrep -fc "^python3 $S/audit-r2/m")" -ge 3 ]; do sleep 5; done
printf '%s\n' "m4.py" "m3.py 1 2 v3" | nice -n 5 xargs -P 2 -I{} sh -c 'timeout 1500 python3 '$S'/audit-r2/{} > "'$S'/audit-r2/mut/$(echo {} | tr " " _).log" 2>&1'
