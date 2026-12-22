# edg-backend report 12 (S16 session 1; agent edg-backend-4): the final lint over the joined tree

Outcome: 0 refused. S = .claude/worktrees/s16/build/s16/s1. Lint S/audit-l3-wt/scripts/lint_viper.py (sha256 baa871b2...,
the same before and after), CERASTES_JOBS=1, no Silicon. All [R]; logs S/edg-backend-4/lint/{run.out,st.log,vpr.log}.
- abc1 self-test, S/edg-backend-4/abc1/st/*.vpr: 4890 files clean, exit 0 (21:56:51 to 22:01:45Z).
- abc1 regeneration, whole, S/edg-backend-4/abc1/vpr (directory mode, its MANIFEST): 12996 files clean, exit 0 (to
  22:31:30Z).
The inputs are the trees of report 11 (frozen/abc1). A later change to lower.cpp, the self-test or a test needs them again.
