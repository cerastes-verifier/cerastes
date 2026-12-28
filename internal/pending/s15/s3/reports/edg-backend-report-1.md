# edg-backend report 1: the baseline of fceea164a0 stands

Outcome: every step of `S/base/steps.txt` rc=0, nothing unexpected. [R]
- Base moved mid-step from 1d95a36f9e to fceea164a0 (your message): the old run stopped (no process left), its dirs and worktree removed, restarted. W built after the fast-forward.
- Submodules at pins (edg 9a224d16f2, silicon 6b540aa45e, vlibc 3d992b46b0); `git diff ce3b20c69d HEAD -- src scripts include third_party tests` was empty at 1d95a36f9e; incremental build: "no work to do".
- VIR self-test 5691 lowering / 1796 rejection cases, 0 problems. Regeneration: 17909 of 17909 files (`S/base/vpr`; status says 17908). Rejections: 6720 runs, 9534 lines; raw texts 6720 runs (`S/base/rej-out`).
- Frozen `S/frozen/base/` (README), worktree `S/base-wt` (keep). Tools `S/tools/` (READY; slice cerastes-s15.slice, 24 GB session, 10 GB a run). Watchdog pid 1266631, 50400 s from 14:07Z.
- Smoke (`const_stat_struct_global.c`, c23 and c++20): verified, 2.9 s and 2.3 s.
