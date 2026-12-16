# edg-backend, M4.6 session 2: the baseline, then Part A (record 0075 items 1 and 2)

Read first: `build/m4.6/s2/briefings/common.md` (the rules for every agent; session 1's inputs are under
`internal/pending/m4.6/s1/`); your predecessor's state file `internal/pending/m4.6/s1/edg-backend-state.md` (read
only: start your own `build/m4.6/s2/edg-backend-state.md`); **record 0075** (`internal/decisions/0075-chars-and-strings.md`:
items 1 and 2 closely, "Not built", and the P93 row of "Facts"); the P93 report
`internal/pending/m4.6/s1/edg-backend-report-3.md` §1 (F1) and §2 (the literal sites and IL fields); the saved
briefing of this same work `internal/pending/m4.6/s1/briefings/edg-backend-3.md` (its §1 and §2 stand as written;
its paths and report numbers are replaced by this file). Record 0075 wins over the plan. **Your files:**
`src/backend`, `src/driver`, `include/cerastes.h`, the build, `internal/encoding.md`, `internal/il-inventory.md`.
The il-analyst (`src/vir`, `src/viper`) does `check.cpp`'s twin of F1 and the self-test cases in parallel; the
test-mutator writes Part A's tests. Role name for report and state files: `edg-backend`.

## 0. The baseline (first; nothing in `src/` changes before it is cut)

The worktree's build is session 1's (`build/cmake`, `build/edg`, `build/tools`, `build/env.sh`; pins unchanged, no
bootstrap needed). At the branch tip `7246a705`, with no edit of yours yet:
1. `flock build/m4.6/build.lock cmake --build build/cmake` (Commit R's messages must be in the binary).
2. The baseline into `build/m4.6/s2/base/`, exactly the five parts of session 1's report
   `internal/pending/m4.6/s1/edg-backend-report-2.md` (its table has every command): `bin/` (the three binaries, the
   fixed `cerastes-fe.sh`, a README with the sha256 sums, **written last**), `vpr/` (`regen_vpr.py`), `selftest/`,
   `rejections.txt` (`rejections.py`), `rej-out/` (`internal/pending/m4.5f5/s4/tools/rejtexts.py`), with logs.
   **Machine share for the baseline only: `-j 8`** (no Silicon runs; nothing else runs verifiers yet); then 1.
3. Write `build/m4.6/s2/edg-backend-report-1.md` (the table as session 1's report 2 has it: command, exit, counts,
   time) and compare each count with session 1's (10738 .vpr; 4441 + 1162 self-test cases; 3937 rejection runs,
   6048 lines): a difference is reported, with its reason if you can find it (Commit R changed only texts, so the
   rejection texts in `rej-out/` differ from session 1's in exactly Commit R's files, and the counts do not).
   The il-analyst waits for `base/bin/README` before its first build.

## 1. Part A

Then do the saved briefing's §1 (item 2 at `encode.cpp`'s string-initializer sites; `--diag_error=1828` in C mode in
`src/driver/verify_main.cpp` beside `1162`, with a comment in #1162's style; messages naming homes; the paragraph in
`internal/encoding.md`) and §2 (F1 in `forall_later_class_arithmetic`, using the predicate that decides that a
conversion needs no `conversion` row). **Write into your report the exact predicate (function name, file:line) and the
shapes it accepts,** so the orchestrator can check that `check.cpp`'s twin accepts the same ones. On `u8` in C23 (type
`char [N]`, P93 (a)): say what you do and why; the record says C++ `u8` (`char8_t`) is refused naming M8.
Positive identification throughout: every other shape at those sites keeps its refusal.

When both your change and the il-analyst's are in (tell the orchestrator when yours is; it answers when both are),
build once and **freeze** to `build/m4.6/s2/frozen/a/` (as `base/bin/`). Then the proofs, each on the frozen binaries,
**`-j 4`** (the test-mutator runs tests on the same binaries at the same time):
- `regen_vpr.py --out build/m4.6/s2/a/vpr` and `scripts/vprdiff.py` (or the tool session 1 used; say which) against
  `base/vpr`: no existing program's Viper or map changes (a change is a STOP: report it, change nothing). The new
  tests are not in the tree yet when you start: run the regeneration again only if the orchestrator asks.
- `rejections.py build/m4.6/s2/a/rejections.txt --base build/m4.6/s2/base/rejections.txt --bin-dir <frozen a>`: the
  lines that go are F2's `array_reject_string_array.c` only (record 0075 item 2's flip; it is deleted with the
  commit, by the test-mutator); and `rejtexts.py` into `build/m4.6/s2/a/rej-out` with a diff against `base/rej-out`
  (every changed text listed with its reason).
- The VIR self-test into `build/m4.6/s2/a/selftest`: the old outputs identical, the new cases listed.
- `scripts/format.sh --check`.
Report as `build/m4.6/s2/edg-backend-report-2.md`: outcome first; each command, exit, counts. Do not run
`run_tests.py` (the test-mutator holds the runner). Stop every process you start before each hand-back.
