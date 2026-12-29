#!/usr/bin/env bash
# cleanup.sh: M4.5e1f session 2, this workstation; explicit paths; run after the full check and after box.sh fetch/clean
set -u
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f; S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s2; R=/home/matt/Documents/cerastes/cerastes
echo "before: $(du -sh $S | cut -f1); zombies $(ps -eo stat | grep -c '^Z')"
ps -eo pid,comm,args | grep 'worktrees/m4\.5e1f/' | awk '$2 ~ /^(java|z3|cerastes.*|python3?)$/' | grep . && { echo "processes of ours run: stop them first"; exit 1; }
for d in base-wt p1-wt p2-wt p4-wt p3-wt l1-wt l2-wt q-wt check/wt; do [ -e "$S/$d" ] && git -C "$R" worktree remove --force "$S/$d"; done
git -C "$R" worktree prune
for r in $(git -C "$W" for-each-ref --format='%(refname)' refs/tmp/ | grep '^refs/tmp/e1f-s2-'); do git -C "$W" update-ref -d "$r"; done
for d in base base-logs p1reg p1reg-logs p4reg p4reg-logs frozen mut test-mutator test-mutator-2 test-mutator-3 test-mutator-o test-mutator-5 il-analyst il-analyst3 il-analyst-4 il-analyst-2 auditor-p auditor-pl auditor-rr lint-owner lint-owner-2 lint-owner-3 edg-backend check tools; do rm -rf -- "$S/$d"; done
rm -rf -- "$S/orch/suites" "$S/orch/pp" "$S/orch/kl" "$S/orch/smoke-el" "$S/orch/st-p2" "$S/orch/st-p3" "$S/orch/st-p4"
rm -f -- "$S"/idx-snap-* "$S/h2.md" "$S/handoff-main.md"
systemctl --user stop cerastes-e1f.slice cerastes-e1fcheck.slice 2>/dev/null
echo "after: $(du -sh $S | cut -f1); zombies $(ps -eo stat | grep -c '^Z')"
git -C "$R" worktree list | grep "m4.5e1f"; git -C "$W" for-each-ref refs/tmp/ | grep -c e1f
