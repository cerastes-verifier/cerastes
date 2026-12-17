# edg-backend-v2p, M4.6 session 3: the m4.6 worktree's build with the new vlibc pin, frozen for the test runs

Read first: `build/m4.6/s3/briefings/common.md`; the V2 build report `build/m4.6/s3/edg-backend-v2b-report-1.md`; the
V1 exact build's report `build/m4.6/s3/edg-backend-v1d-report-1.md` when it exists. Role name: `edg-backend-v2p`.
Machine share: builds `-j 8`, then 4 verifier runs (no Silicon).

**Why.** The orchestrator has moved this worktree's `third_party/vlibc` checkout from `1636715` to `3e4d20f` (the
clone's `m4.6-v`: vlibc's `<string.h>` with record 0075's contracts and `src/string.c` with its loop annotations; the
gitlink is not staged yet). The tree's source is V1, V1's fixes and V2 (frozen/v2's source). vlibc's names table is
generated at configure time from the pinned header, so the build must be reconfigured. This build is the one the test
runs of V1 and V2 use from now on (its compiled-in vlibc source fixture directory is this worktree's
`tests/vlibc/negative`).

1. Reconfigure (`cmake -S . -B build/cmake` with the existing cache; confirm `CERASTES_VLIBC_DIR` is this worktree's
   `third_party/vlibc` and that the generated names table now has the 21 names) and build under the flock; freeze to
   `build/m4.6/s3/frozen/v2p/` (README written last: the source = the working tree at the time, which you also save as
   a tree object: `GIT_INDEX_FILE=build/m4.6/s3/v2p.index git read-tree HEAD && git add -A src include scripts &&
   git write-tree`, the tree id in the README).
2. On frozen/v2p: the VIR self-test (identical to frozen/v2's); `regen_vpr.py` over the tests into
   `build/m4.6/s3/v2p/vpr` and `vprdiff.py` against `build/m4.6/s3/q2/vpr` (identical; the `tests/vlibc/string_*` now
   written; list every difference) and against frozen/v2-vlibc's regeneration of `tests/vlibc` if one exists; `scripts/vlibc_tree.py check` (expect a
   warning NOT YET PUSHED, or an error until the clone's `main` is fast-forwarded: report it exactly);
   `scripts/vlibc_contracts.py check`; `python3 scripts/test_vlibc_contracts.py`; `scripts/check_vlibc_headers.sh`
   (now with `src/string.c`); `scripts/format.sh --check`.
3. Report `build/m4.6/s3/edg-backend-v2p-report-1.md` and hand back. Do not run `run_tests.py`. Never pass `--help` to
   `cerastes-vir-selftest`.
