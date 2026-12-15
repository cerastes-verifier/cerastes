# edg-backend (a fresh instance, "edg-backend-l3"), M4.5f3 session 4: Part L's front-end side in `annotation_checks.cpp`, the build, the proofs

Read first: `build/m4.5f3/s4/briefings/common.md` (rules for every agent; **your share: 1 verifier run**); your
predecessors' briefings `build/m4.5f3/s4/briefings/edg-backend-l.md` and `edg-backend-l2.md` (the answers to Q1 to Q5
are there), **the state file `build/m4.5f3/s4/edg-backend-l2-state.md` and reports
`build/m4.5f3/s4/edg-backend-l2-report-1.md` and `-2.md`** (what is built in `encode.cpp`, what is left for
`annotation_checks.cpp`, the risks for the first run), and the design note `build/m4.5f3/s4/edg-backend-l/l-reader.md`
(§2, §3: R1 to R14, B1 to B10, the sweep's steps); the VIR note `build/m4.5f3/s4/il-analyst/l-vir-form.md`; **record 0074
items 16 to 18 as amended today** (item 16 (a) to (g)). Cautions: **never run `scripts/format.sh`** (format your files
with `. build/env.sh; "$CERASTES_CLANG_FORMAT" -i <files>`); frozen binaries read the LIVE `include/cerastes.h`.

**Your files:** `src/backend` (round 7 is committed: `annotation_checks.cpp` is yours now; do not touch round 7's
preprocessor code beyond what Part L needs), `src/driver`, `include/cerastes.h`, `internal/encoding.md`,
`internal/il-inventory.md`. Reports `build/m4.5f3/s4/edg-backend-l3-report-<k>.md`, state
`build/m4.5f3/s4/edg-backend-l3-state.md`. The il-analyst-l2 builds `src/vir` and `src/viper` beside you; builds go
through `flock build/m4.5f3/build.lock cmake --build build/cmake` (the ninja log of `build/cmake` is damaged: each build
recompiles about 19 objects; harmless).

**Answers settled since your predecessor's report 1:** Q-A yes (R3: every routine and every variable outside a
function; a local or parameter of the lemma's name is not refused); Q-B yes (`extern "C"` found through the
linkage-specification block; **if that block is not reachable from the IL walk, STOP and report** before building that
rule); Q-C yes (a trailing GNU attribute on a lemma refused). Record 0074 item 16 (b) and (f) say so.

## Task: finish, build, prove

1. `annotation_checks.cpp` as report 2's "Not done" list says: the routine rules R1 to R9 with the unnamed-parameter
   rule and `extern "C"` through one shared `lemma_shape_refusal`; step 1 accepts a placed marked call statement by its
   shape (replacing `kGhostLemmaCallText`) and drops `kGhostLemmaText`; B5 (a `CERASTES_GHOST` statement or local inside a
   lemma is reported, never skipped); **net 2** in `check_ghost_references` and its sibling loops (any `enk_routine` or
   address naming a spec-only routine that is not the callee of an accepted lemma call is refused, no `g_exempt_nodes`
   excuse; a node under a statement step 1 already refused is skipped, so one cause stays one error); the scan roots for
   lemma bodies; the sweep's `ghost_routines_read_`.
2. When the il-analyst says its VIR is in (the orchestrator relays it), build once; probe the drafts
   (`build/m4.5f3/s4/test-mutator-l/drafts/`, file list `build/m4.5f3/s4/test-mutator-l/filelist.md`, 141 files) with
   `build/cerastes verify` one at a time (your share: 1), and send the orchestrator every line that differs from a
   draft's pre-registered tag or line, with the cause (a reader defect is fixed; a draft's guess is the test-mutator's
   correction).
3. When both halves are done, cut the frozen build `build/m4.5f3/s4/frozen/l1/` (sha256 beside) and tell the
   orchestrator; nobody builds after that until the orchestrator says. Proofs into `build/m4.5f3/s4/l1/`, against
   `build/m4.5f3/s4/base/` (and `build/m4.5f3/s4/r7/` where round 7 changed the base: round 7's 20 test files): the walker
   listings (`internal/pending/m4.5f3/s3/tools/cmpwalk.py`; no existing listing changes), `scripts/rejections.py --base`
   and `internal/pending/m4.5f5/s4/tools/rejtexts.py` (changed rows only the two retired pins `ghost_e_lemma.c`,
   `ghost_e_lemma_call.c` and the new `lemma_*` tests; a changed message on any other test is a STOP), `python3
   scripts/run_tests.py --check-headers`, the format check over your files, the GCC 15 compile of every file you changed
   (`build/m4.5f3/s4/gcc15/cmds.txt`). Report 3 with every count.
