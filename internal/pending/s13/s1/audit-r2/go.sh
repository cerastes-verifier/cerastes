#!/usr/bin/env bash
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1; . /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/env.sh
printf '%s\n' "m2.py 0 2" "m2.py 1 2" "m1.py 0 2 small" "m1.py 1 2 small" "m1.py 0 2 full" "m1.py 1 2 full" | nice -n 5 xargs -P 4 -I{} sh -c 'timeout 1500 python3 '$S'/audit-r2/{} > "'$S'/audit-r2/mut/$(echo {} | tr " " _).log" 2>&1'
