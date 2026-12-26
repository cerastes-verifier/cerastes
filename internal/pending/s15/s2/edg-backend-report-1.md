# edg-backend report 1: Step A (Step 0) stands

Baseline of the merge commit 9e83b3fe0d is complete; nothing unexpected in it. [R] `S/base/steps.txt`: all rc=0.

- [R] Submodule third_party/edg at 9a224d16f2 (`git submodule update --no-fetch`); silicon, vlibc unchanged. `bootstrap.sh --build-only` under the lock: exit 0; `cerastes-vir-selftest` up to date.
- [R] VIR self-test: 5497 lowering cases written (`S/base/st`), 1717 rejection cases checked, 0 problems.
- [R] Regeneration: 17258 files expected, 17258 written, 0 missing (`S/base/vpr`).
- [R] Rejections: 6483 runs, 9104 lines (`S/base/rejections.txt`); raw texts 6483 runs, all exit 2 (`S/base/rej-out`). The 1700-odd runs of macOS-only tests are not run here (the runner's notes).
- [R] Frozen build `S/frozen/base/` (README, SHA256SUMS), worktree `S/base-wt` (keep it: its include/ is compiled in).
- Tools `S/tools/` (memrun: slice cerastes-s15.slice, 24 GB for the session, 10 GB a run). Not copied: `unfreeze.py`, its test and `unfreeze-real/` (record 0078 item 2's inverse; this session's base has the freeze). `baseline.sh` takes separate job counts for regeneration and verifier runs (`<name> <rev> <regen jobs> [verifier jobs=2]`).
- Watchdog pid 1952426, 50400 s, started 17:52:53Z (`S/tools/watchdog.log`).
- Nothing compared with anything older: the pin move's proofs say what differs from 6be6ba957d.
