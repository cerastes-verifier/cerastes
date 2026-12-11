# edg-backend (a fresh instance), M4.5f3 session 3: the session's baseline, then Part E (the pin move; Commit 4)

Read first: `build/m4.5f3/s3/briefings/common.md` (rules for every agent; it wins over anything older);
`internal/pending/m4.5f3/s2/state/edg-backend-state.md` (your session 2 predecessor's state: its cautions hold, in
particular **never run `scripts/format.sh`** (it rewrites other owners' files): format your own files with
`. build/env.sh; "$CERASTES_CLANG_FORMAT" -i <files>`; and the frozen binaries read the LIVE `include/cerastes.h`);
`internal/pending/m4.5f3/s1/reports/edg-backend-report-1.md` (how session 1 took its baseline: repeat it).

**Your files:** `src/backend`, `src/driver`, `include/cerastes.h`, `third_party/edg`'s pin (the submodule pointer
only: never edit a file under `third_party/`), the build, `internal/encoding.md`. **Machine share: 1 verifier run**
(the regeneration and the rejection runs use no Silicon: `-j 8` there is fine). Role name `edg-backend`: reports
`build/m4.5f3/s3/edg-backend-report-<k>.md` (k = 1, 2, ...), state file `build/m4.5f3/s3/edg-backend-state.md`
(new; start it now).

## Task 1, now and first: the session's baseline (quick and exact; then hand back)

The tree is `99aa3ed7` (= `main`), clean, and must stay unedited until the baseline is taken. Nobody else edits or
builds before you report.
1. `flock build/m4.5f3/build.lock cmake --build build/cmake` (expected a no-op or a relink: report which);
   `. build/env.sh`.
2. Freeze: copy `build/cerastes`, `build/cerastes-fe`, `build/cerastes-vir-selftest` and whatever session 1's
   `base/bin/` held (its `cerastes-fe.sh` wrapper included) into `build/m4.5f3/s3/frozen/base/`; record the sha256
   (first 12) of each.
3. Into `build/m4.5f3/s3/base/`, with the frozen binaries, as session 1's report 1 did: `regen_vpr.py` (`vpr/`), the
   VIR self-test (`selftest/`), `rejections.py` (`rejections.txt`, `-j 8`), and
   `internal/pending/m4.5f5/s4/tools/rejtexts.py` (`rej-out/`). **And the walker corpus:** the fork lane compared the
   walker listing and diagnostics of every `.c`/`.cpp` under `tests/` between two `cerastes-fe` builds with
   `internal/pending/m4.5f3/s2/tools/fork/cmpfe3.py` (7130 files, 3 min 34 s); copy and adapt it into
   `build/m4.5f3/s3/edg-backend/` so that it can capture the base's outputs now (`base/walk/`) and compare a later
   build's against them. Expected: about the regeneration count of session 2's close, the self-test with 0
   problems, every rejection run exit 2.
4. Write `edg-backend-report-1.md` (commands, counts, times, the sha's) and hand back a short note saying the
   baseline is in. **Then stop and hand back**: the orchestrator resumes you for Task 2 (the test-mutator starts
   adding files under `tests/` the moment the base is in).

## Task 2 (when the orchestrator says): Part E, the pin move (the plan's §5, "Part E"; record 0074 items 13, 14, 18, 21)

**Read:** record 0074 (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`) items 13 to 18 and 21 closely
(14 (iii): the spec-only mark is a copy of the registered attribute on the declared routine or variable, or on the
expression statement; a ghost local's declaration statement itself carries none); `internal/upstream/attribute-
registration.md` §5.15 (the series S1 to S31: what the fork accepts, refuses and records);
`internal/pending/m4.5f3/s2/tools/fork/probe-edits.patch` (the registration row the fork lane used: never committed);
`internal/pending/m4.5f3/s2/reports/edg-fork-report-3.md` §5 and `edg-fork-report-6.md` (how F4 was measured
against the series).

1. **The pin.** `third_party/edg` (submodule, remote `origin` = `cerastes-verifier/edg-compiler`) to the series' tip
   **`f6ef17b29e`** (branch `cerastes-ghost`), NOT the fork's `cerastes` merge `f60b5cabed` (it carries an upstream
   merge that is M5b's: question 579). The owner has pushed the fork's `cerastes`, which contains the tip:
   `git -C third_party/edg fetch origin cerastes`, check `git -C third_party/edg merge-base --is-ancestor f6ef17b29e
   origin/cerastes`, then `git -C third_party/edg checkout --detach f6ef17b29e`. The pin guard
   (`scripts/edg_tree.py`) must pass. Then `scripts/bootstrap.sh` (it rebuilds the stock EDG in `build/edg` and the
   cerastes configuration in `build/cerastes-fe`; serialize with the build lock as it allows). Report the time and
   anything bootstrap says about the fork. Never build inside `third_party/edg`. Do not touch the worktrees
   `.claude/worktrees/m4.5f3-fork` and `m4.5f3-edg` (the fork lane's, removed at the row's close).
2. **The registration.** `src/backend/register_attributes.cpp`: the row `{"ghost", "(D)", "r|v|s", RAF_NO_FLAGS}`
   (record 0074 item 14: a registered attribute whose argument is a declaration or a statement). The probe's
   `#ifdef EDG_SPEC_ONLY_ATTRIBUTES` guard: find out whether the pinned fork needs any configuration macro for the
   `(D)` signature; if it needs one, **stop and report before adding it** (that is an EDG configuration change,
   records 0002 and 0007). The macros `CERASTES_GHOST` and `CERASTES_LEMMA` are in `include/cerastes.h` already
   (Part A); check that they expand as item 13 says in both branches of the header.
3. **The interim refusal (record 0074 item 18's sweep, Part E's form):** every spec-only entity and statement in the
   translation unit is refused with the **new tag `ghost`** (its `diagnostics.def` line, beside `sequence`), at its
   own C line, before anything is encoded, whether or not anything uses it: a spec-only routine (a lemma, file or
   namespace scope), a spec-only variable (a ghost local, and a file-scope one), and a marked expression statement
   (a ghost assignment or call). Find them by **positive identification** of the mark (the copy of the
   `cerastes::ghost` registered attribute; a ghost local's declaration statement is unmarked: key on the declared
   variable) in an IL sweep that cannot miss a scope: every routine and its statements, every variable, file scope
   and namespace scope included. The message names the parts that build each form, e.g. for a lemma "lemma
   functions (`CERASTES_LEMMA`, `[[cerastes::ghost(...)]]` at file scope) are built with M4.5f3 Part L; until then
   ghost code is refused" and for a ghost local or statement the same with Part G; a ghost variable at file scope
   names M8 (record 0074 §1, "Not built": a ghost global). Wording is yours; send it to the orchestrator in your
   report. If something spec-only can reach the back end that your sweep cannot identify, say so: that is a
   finding, not a gap to paper over.
4. `internal/encoding.md`: a short Part E note (where the sweep stands, what it keys on).
5. **Proof F4** (the plan's §1: the pin move changes NO Viper, verdict, golden file or `expect:` line), on a frozen
   build `build/m4.5f3/s3/frozen/e/` that you cut once items 1 to 3 are done and say so: `regen_vpr.py` against
   `base/vpr` (byte-identical: 0 files differ, the same count), the walker corpus against `base/walk/` (0 differ),
   `rejections.py --base` (identical) and `rejtexts.py` against `base/rej-out` (identical bodies), the VIR self-test
   against `base/selftest` (identical), `python3 scripts/run_tests.py --check-headers`, your files' format. Then the
   walker golden tests and the edg-smoke tests through `run_tests.py` (ask the orchestrator before you start a
   runner: one at a time). Any difference is a STOP: report it with the files, change nothing to make it go away.
6. **Tell the orchestrator** the tag, each message text and the exact `expect:` form a pin needs (the test-mutator
   writes the pins: a ghost local, a ghost assignment, a ghost call, a lemma, a file-scope ghost variable, the raw
   attribute and each macro, C23 and C++20).

Hand back after item 6 with `edg-backend-report-2.md`. Part G (the ghost locals' reader) follows in the same files;
the orchestrator says whether you or a fresh instance takes it.
