# edg-backend (S11 session 1), phase 1: the build, the tools, the baseline

Read first: `$S/briefings/common.md`. Role `edg-backend`: report `$S/edg-backend-report-<k>.md`, state
`$S/edg-backend-state.md`, scratch `$S/edg-backend/`. **Machine share: 1 verifier run (regenerations `-j 2`: no Silicon).**
Builds `-j 6`. You own `$S/tools/`, the frozen binaries, `internal/encoding.md`, and later the box lane and the full
check. You edit nothing under `src/`, `tests/`, `scripts/`, `doc/`. A need to change `src/backend` or `src/driver` is a
stop.

**Why.** Every proof of Part A compares against the branch tip. The il-analyst starts editing `src/vir/lower.cpp` after
Commit R, so the baseline comes from a side worktree of the tip. **Two agents wait for your frozen base binary** (the
il-analyst's probes, the test-mutator's first runs), so freeze it as early as you can (step 2) and only then go on.

1. **Submodules and bootstrap of `$W`.** In `$W`: `git submodule update --init --reference
   /home/mborland/Documents/cerastes/cerastes/.git/modules/third_party/edg -- third_party/edg`, the same for
   `third_party/silicon` and `third_party/vlibc` (their module stores), and inside `third_party/silicon` for `silver`
   (`.../modules/third_party/silicon/modules/silver`). An unpushed pin is fetched via the `fork-local` remote
   (`~/Documents/compiler`; read only). Pins must be EDG `f6ef17b29e`, Silicon `6b540aa45e`, vlibc `3e4d20f`. Then
   `scripts/bootstrap.sh` (idempotent). Record what it built and the time.
2. **The side worktree and the frozen base.** The recipe of `$W/internal/pending/m4.6/s9/briefings/edg-backend-base.md`
   (steps 1 and 2) and its report `$W/internal/pending/m4.6/s9/reports/edg-backend-base-report-1.md`, with this
   worktree's paths: `$S/base-wt` = `git -C $W worktree add --detach $S/base-wt ae534ff6`; symlinks of `third_party/*`,
   `build/edg`, `build/tools` to `$W`'s; its own `build/cmake`. Build `cerastes cerastes-fe cerastes-vir-selftest`; freeze
   into `$S/frozen/base/` with SHA256SUMS; `base-wt/build/env.sh` and `base-wt/build/*` as that report describes. The
   README last: it is the "ready" signal the others poll.
3. **The tools' copies** in `$S/tools/`: `cut.sh`, `cut2.sh`, `land.sh`, `wrap_run_tests.py`, `wrap_selftest.py` from
   `$W/internal/pending/m4.6/s9/tools/`, with `W` set to this worktree, every `build/m4.6/s9` changed to `build/s11/s1`,
   the ref prefix `refs/tmp/m4.6-s9-` to `refs/tmp/s11-s1-`, and `land.sh`'s `refs/heads/m4.6` to `refs/heads/s11`.
   `grep -rn 'm4\.6' $S/tools` must come back empty; do not run `cut*.sh` or `land.sh`. Also copy
   `$W/internal/pending/m4.5f5/s4/tools/rejtexts.py` if it needs a path change (say so either way).
4. **Base outputs** into `$S/base/` (scripts run from `base-wt`, so the lint there is the base lint):
   - the VIR self-test `st/` (4,802 lowering and 1,418 rejection cases, 0 problems at the tip) and its lint;
   - the regeneration `vpr/` (`scripts/regen_vpr.py --cerastes $S/frozen/base/cerastes -j 2`; 12,696 files expected) and
     the corpus lint over it (0 refused);
   - `scripts/rejections.py` (`rejections.txt`) and the raw outputs for `rejtexts.py` (`rej-out/`).
   `$S/base/DONE` with counts and times when all are in.
5. **The lists, cut by rule from the baseline, before any code:**
   - `$S/lists/va-list.txt`: exactly the programs whose base Viper **assigns** a `tk_h<k>` ghost (38 expected: compare
     with `internal/pending/s11/planning/va-list.txt`), and `$S/lists/va-selftest.txt`: the self-test cases that do (30
     expected).
   - `$S/lists/vb-prediction.txt`: V-B's predicted programs (plan §1, V-B: a block disjointness `(block_of(X) !=
     block_of(Y))` in a file that has a token place, not null-tested today, by the narrowest rule you can state from the
     text; at most 134; `vb-prediction-rough.txt` is the loose bound). State the rule.
6. **V-A's base times** (plan §5): each program of `va-list.txt` once through Silicon on the frozen base, in both modes
   its header lists, one run at a time, wall seconds, into `$S/base/va-times.txt`. The four long tests last. If your one
   run at a time would take more than 60 minutes, stop after the 34 short ones and report; the final comparison is made
   back to back later anyway.

Hand back after step 3 with report 1 (short) **only if** you can continue afterwards when resumed; otherwise run through
to step 6 and hand back once. Prefer the latter: the README is the signal the others need.

Phase 2, later (you will be resumed): `$S/tools/classify_va.py` from table T-A's line kinds, the loop-place paragraph of
`internal/encoding.md` (about line 673), the regeneration and rejection proofs, the box lane, the full check.
