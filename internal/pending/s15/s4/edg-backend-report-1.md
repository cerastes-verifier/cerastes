# edg-backend report 1 (S15 session 4, Step 0): complete
- Tools: S/tools/ (README there), slice cerastes-s15.slice (24 GB, 10 GB a run); watchdog pid 495534 (50400 s). [R]
- EDG submodule at pin 27b2162025 (all three lines of `submodule status` start with a space); bootstrap --build-only rc 0 (04:38:45Z); S/BUILD-READY. [R]
- Baseline of 5ce420dd50 (tools/baseline.sh base 5ce420dd50 10 2; S/base, frozen S/frozen/base, worktree S/base-wt; steps.txt ends ALL at 05:05:51Z). [R]
  - VIR self-test: 5,938 lowering / 1,895 rejection cases, 0 problems (as the joined tree's).
  - Regeneration: 18,713 expected, 18,713 written, 0 missing (the vlibc fixture tests included, run from base-wt).
  - Rejections: 7,054 runs, 10,270 lines (S/base/rejections.txt); raw texts of 7,054 runs in S/base/rej-out.
- Smoke: tests/memory/const_stat_struct_global.c with the frozen build through memrun: verified c23 (2.1 s) and c++20 (2.0 s). [R]
