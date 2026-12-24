# edg-backend report 6 (S12 session 1): box prepared, 19:24Z. No test, no check.sh. (S = W/build/s12/s1)
- Looked first: no `m4.7-s5-check`, no `m5b` container; 227 GB free; load 174 (others' CI; 190 at 19:23Z).
- `~/cerastes-s12/base` at `5dc01bb0`, clean, submodules at pins; `s12-check` Init=true, 170 GB, idle. Full bootstrap (a new lane needs it; 24 jobs) rc 0, then `--build-only` rc 0 [R].
- Update to Commit 1 [R measured]: bundle + scp 45 s; rebuild 126 s after touching `lower.cpp` and `selftest.cpp` (24 jobs); so check.sh starts about 3 min after the command [I].
- Start (from anywhere): `bash /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s12/build/s12/s1/tools/box.sh check <Commit 1 hash> 64`
  (runs `CERASTES_JOBS=64`, `CERASTES_LONG=1 scripts/check.sh` detached; `box.sh poll` for progress). Write M4.7 first.
- Fixed in my box tools: the guard used `docker top -eo args`, which errors (any other `-check` container counted as busy); `build` now passes `CERASTES_BUILD_JOBS`.
