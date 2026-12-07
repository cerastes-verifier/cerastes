#!/bin/bash
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4 && . build/env.sh
for k in loop_entry call_held fold_nested; do for m in "" "--exhaleMode=2"; do build/m4.5f4/s1/s58/si.sh $m build/m4.5f4/s1/s58/out/s58_e_$k.vpr; done; done 2>&1 | cut -c1-300
