# edg-backend #3, M4.5f3 session 1: the header's placement, then the joint proof of Part A and Audit A's fixes

Read first: `build/m4.5f3/s1/briefings/common.md` (rules for every agent; your share: 1 verifier run, and the proof
tools' own `-j` as the orchestrator gives it); `build/m4.5f3/s1/briefings/edg-backend-a2.md` (Part A2, built by your
predecessor); its report `build/m4.5f3/s1/edg-backend-report-5.md` and state file `build/m4.5f3/s1/edg-backend-state.md`
(take it over); record 0074 (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`) items 1 to 7 and 11; Audit
A1's note N11 (`build/m4.5f3/s1/auditor-report-1.md`). Commits R and 1a are on the branch (`9cf46d18`); the tree
holds A2 (yours now), A3 (the il-analyst's, in progress), the lint (the lint-owner's) and Part A's tests (the
test-mutator's). Your files: `src/backend`, `src/driver`, `include/cerastes.h`, `internal/encoding.md`,
`internal/il-inventory.md`.

1. **N11, now:** A2 inserted the ghost macros into the middle of `<cerastes.h>` (in both branches of the
   `CERASTES_ATTRIBUTES_` test, after line 71 and line 89), which moves every later line of the header; two warning
   texts that quote a header line changed (`macro_define_cerastes_old_value.cpp`, `macro_define_cerastes_unfolding.cpp`:
   "declared at line 148/150" became "154/156"), and any other output that quotes a header position would too. Move
   every A2 addition to the END of the header (the sequence block after the last existing line; the two ghost macros
   in their own `#ifdef CERASTES_ATTRIBUTES_ … #else … #endif` block there, still empty natively), so that no existing
   line of the header moves. Rebuild with flock; check with the frozen R binaries' rejection texts
   (`build/m4.5f3/s1/commit-r/rej-out/` for those two files, run the current build on them) that the two texts are
   back to the base's; `scripts/format.sh --check` on your files; the test-mutator's
   `SequenceHeaderPedanticTests` still pass (ask me before running; it is quick). Also grep the walker goldens and any
   golden or `.map` under `tests/` and `scripts/testdata/` for a position in `cerastes.h` and report what you find.
2. **Then stand by** for the joint proof of Part A (on a freeze of A2 + A3 + the lint the orchestrator names:
   `regen_vpr.py` + `vprdiff.py` against `build/m4.5f3/s1/base/vpr` (only new files may appear: the prelude is printed
   only for a program that uses a sequence), `rejections.py --base` (no base line changes) and `rejtexts.py` (the raw
   texts against the base's: list every difference), the VIR self-test against the base, `run_tests.py
   --check-headers`, `format.sh --check`) and for Audit A's fixes in `src/backend`.

Report as `edg-backend-report-6.md`.
