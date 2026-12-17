# edg-backend-v1b, M4.6 session 3: build V1's encoder half (record 0075 items 12 and 13)

Read first: `build/m4.6/s3/briefings/common.md`; `build/m4.6/s3/GO-V1`; the design you build,
`build/m4.6/s3/part-v1-encoder.md` (all of it); your predecessor's state file `build/m4.6/s3/edg-backend-v1-state.md`
and report `build/m4.6/s3/edg-backend-v1-report-1.md` (read only; start your own
`build/m4.6/s3/edg-backend-v1b-state.md`), its probes `build/m4.6/s3/edg-backend-v1/p/`; record 0075 items 12 to 14;
the vlibc-owner's reports `build/m4.6/s3/vlibc-owner-report-1.md` and `-2.md`. **Your files:** `src/backend`,
`src/driver`, `include/cerastes.h`, the build, `internal/encoding.md`, `internal/il-inventory.md`. You hold
`encode.cpp` until V1 is frozen. Role name: `edg-backend-v1b`. Machine share: 1 verifier run; builds `-j 8`.

**The tree.** The 597 lift's edits are in the working tree, uncommitted (`encode.cpp`'s `forall_negated_` and
`negated_forall_*`, `check.cpp`, `lower.cpp`, `vir.h`/`vir.cpp`): leave them as they are; Audit Q is reading their
snapshot. The lint-owner and the vlibc-owner have uncommitted edits under `scripts/`: not yours.

**Two builds.**
1. In this worktree: `flock build/m4.6/build.lock cmake --build build/cmake`. Its vlibc is the pinned
   `third_party/vlibc` (`1636715`, no `<string.h>`), so the shape (B) paths are not reached here; use it for
   regressions (the 597 probes `build/m4.6/s3/edg-backend/runprobes.sh` against `out-q/`, a user `restrict` and the
   other refusals your design keeps).
2. In `.claude/worktrees/m4.6-vlibc` (branch `m4.6-vlibc`, its own `build/cmake`, vlibc = the clone
   `/home/mborland/Documents/cerastes/vlibc` at `m4.6-v` `fd179cd`): `rsync -a --delete` this worktree's `src/`,
   `include/` and `scripts/` into it (the vlibc-owner's `scripts/vlibc_contracts.py` generates the names table from
   the clone's header), then `flock /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/build.lock
   cmake --build build/cmake` there. Probe the six through `<string.h>` (C23) and `<cstring>` (C++20) with that
   binary (the vlibc-owner's probes `build/m4.6/s3/vlibc-owner/p4/` and your predecessor's `p/`), regeneration hook
   only (no Silicon): every header-level refusal of the vlibc-owner's report 1 §4 gone, the call-site refusals your
   design adds (`byte_range` for an `int *` argument, a `void *` variable, `signed char *`, `unsigned char *`, a
   discarded qualifier; a misused `void *` result) present, and nothing else.
Then `scripts/format.sh --check`, and **freeze the m4.6-vlibc build** to `build/m4.6/s3/frozen/v1-vlibc/` (the three
binaries, a README with sha256 sums written last, noting that it reads the clone as vlibc) and this worktree's build
to `build/m4.6/s3/frozen/v1/`. Report `build/m4.6/s3/edg-backend-v1b-report-1.md` (files and line ranges; the probe
tables; anything you did differently from the design and why) and hand back. Do not run `run_tests.py`. Stop every
process before you hand back.
