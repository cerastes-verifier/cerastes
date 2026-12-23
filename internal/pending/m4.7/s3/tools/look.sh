#!/usr/bin/env bash
# look.sh: one look at the box's full check, one line into the state log
S=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s3
O=$(ssh -o ConnectTimeout=20 matt@clang4.cpp.al 'L=~/cerastes-m4.7/base/build/m47s3-check.log; echo "stage: $(grep "^==== " $L | tail -1); PASS $(grep -c "^PASS" $L) FAIL $(grep -c "^FAIL" $L); lines $(wc -l < $L); exit $(cat ~/cerastes-m4.7/base/build/m47s3-check.exit 2>/dev/null || echo running); load $(cut -d" " -f1-3 /proc/loadavg); zombies $(ps -eo stat | grep -c "^Z")"; grep "^FAIL" $L | head -20; docker ps --format "{{.Names}} {{.Status}}" | grep -E "^(m4|s[0-9])" | tr "\n" ";"')
echo "$O"
echo "- $(date -u +%FT%TZ) timer look: $(echo "$O" | tr '\n' ' ')" >> "$S/orchestrator-state.md"
