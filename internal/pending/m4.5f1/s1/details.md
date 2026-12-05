# M4.5f1 session 1 (2026-12-05): details behind the status entry

The orchestrator's state log (`build/m4.5f1/s1/orchestrator-state.md`, scratch) is the source of every line here.

## Commits (branch `m4.5f1`, local; not pushed)
| Commit | What | Proof | Audit |
|---|---|---|---|
| 0 `004a95e4` | F3: the merge sort's three twins to `tests/long/memory/negative/`, `// timeout: 900` | the three run once with `--long`: pass, both modes (156, 159, 136 s for both modes, a loaded workstation) | none (tests only) |
| R `3b0482f2` | record 0069 filed; P87 and S56 in `internal/il-inventory.md`; S56's 32 fixtures `tests/viper-smoke/memory/s56_*.vpr`; F2: 23 message literals and 4 comments in `encode.cpp`, 5 in `check.cpp`, the self-test fragments, 24 tests' `Pins:` | regeneration 8318/8318 identical; `rejections.py --base` no base line differs; messages: home text only (45 runs, 26 tests); VIR self-test 4166 + 751, 0 problems | AR: clean (texts only, two lexers); should-fix 3a taken |
| L1 `66370e11` | the token-level check (record 0067 item 17), its wiring (`bootstrap.sh` 4b, `ci.sh`, `check.sh`, the CI guard), record 0001's JDK pin | test_viper_tokens 87 (+ corpus), test_lint_viper 1,696, lint_mutate 59, lintcmp 12; CiGuardTests + WiringCheckTests 37; both lint commands over the baseline clean | AL1: clean, 5 should-fix taken; AL1r: clean, its items taken in Commit 1 |
| 1a `9b1477e1` | A1: VIR nodes, the checker's position rules, lowered nodes and emitter, every trap site loud | on exactly that tree (a separate worktree): regeneration 8318/8318 identical (after normalizing the worktree root in `.map` paths), VIR self-test 4167 + 778, 0 problems | A1: no blocking item; 6 should-fix taken in A2 |
| 1 `fb95bd4f` | A2 to A4, the encoder (reader, item 4's refusals, the statements), item 12's lint rules, the token check's AL1r items and rules (d), (g), records 0069 (As built) and 0067 item 17, 71 tests | on exactly that tree: regeneration 8390 written, 8318/8318 identical; VIR self-test 4179 + 800, 0 problems, 4166/4166 identical; test_lint_viper 1,741; test_viper_tokens 109 + corpus; lint_mutate 59; lintcmp 12; both lint commands 0 refused (8390, 4179 files); format clean; `rejections.py --base` (encoder of this tree) baseline unchanged | A, Ar, Ar2 (encoder and lowering: clean); A12, A12r (lint: blocking, fixed), A12r2 (clean under the stop rule) |

## Deviations
- D1, D2, D3: homes chosen for forms the plan's §1 does not place (all fail closed): `pure_function`'s structure
  text and `check.cpp:6727`'s atom forms to M8; the edg-backend's (M4.5f2: a pointer-to-pointer parameter, a block
  atom on anything but the parameter, an instance over a loaded pointer or an offset; M8: a `const` pointee, no
  parameter, a weak or variadic predicate; fold/unfold over a marked, address-taken or loaded pointer: one text).
- D4: `test_run_tests.py`'s guard tests (CiGuardTests, WiringCheckTests) run for L1's script lines (not in the plan's
  test budget; the harness pins those scripts' text).
- D5: A2, A3 and A4 built in one pass and proved together (the plan: proved steps).
- D6: two extra small `run_tests.py` runs (a confirming run of two corrected files; a rerun of two twins whose kept
  Viper a run had overwritten).
- D7: four written forms of an instance-holding call beyond record 0069 item 4's letter refused, M8 (a comma operand,
  a `void` `?:` arm, a `for` step, an explicit `(void)` cast).
- D8: the assignment in a `for` loop's first clause admitted (re-read Ar2: sound; a test pair).
- Not a deviation but outside the plan's tables: audit A12 (the lint's item-12 rules had no audit in the plan; they
  widen a soundness gate) and its two re-reads; the third round under the advisor's stop rule.

## Expectation corrections (question 160: a new test's `expect:` line corrected after its first run)
- `pred_create_no_fold.c`, `pred_dispose_without_unfold.c`, `pred_set_missing_fold.c`: the pre-registered second error
  (`leak`) does not appear: a failed `perm(P(a)) >= write` row is assumed afterwards and ends the path; one error each;
  the `expect: error leak` line became a comment (no line moved).
- `pred_reject_fold_forms.c`: the second cast form (`CERASTES_UNFOLD(icell((int *)c))`) is refused too: its line added.
- `pred_reject_instance_restrict.c`: record 0064 item 19's own `restrict` refusal at the function head stands beside
  the instance refusal: its line added.

## Audits (all Fable at `xhigh`, fresh instances)
AR (texts), AL1 (token check), AL1r, A1 (plumbing), A (Part A, 90 minutes, 123 probes), Ar (fix batch), Ar2
(encoder follow-up), A12 (item 12's lint rules: BLOCKING), A12r (BLOCKING), A12r2 (clean under the stop rule).
Every report's findings are in record 0069's As built, `internal/notes/s9.md` or `internal/notes/m4.5f1.md`.

## Test runs (the plan's budget; all on this workstation except the full check)
baseline (Step 0); F3's three files; S56 and P87; lane L's four test files at L1, after AL1, after item 12, after
A12, after A12r; regen + vprdiff + `rejections.py --base` at R, A1, Part A, each fix batch; the VIR self-test at each
lowering step; both lint commands at L1, item 12 and Commit 1; the pred_* tests once each (56, then 11, 1, 2, 2 new
or changed files); `viper_mutate.py` on the must-fail tests (152 mutants over 20 tests: 17 killed, the rest shadowed
by a first failing row, shown by dropping each group by hand; two liveness twins: their rows killed); the full check
on the box.

## Measured
- The start-up reading: about 100 KB (the plan 40 KB, the handoff 12 KB, `traps.md` 15 KB, the record items ~35 KB).
- The token check: about one minute per lint command at 8 jobs (8,318 files: 6m12s without, 7m11s with).
- The bootstrap of a fresh worktree: 2 min 6 s (this workstation, 16 threads).

## The full check (the plan's §9; once, after the last code change)
`CERASTES_LONG=1 scripts/check.sh` on `fb95bd4f`, on the box (`matt@clang4.cpp.al`, lane `~/cerastes-e1e2/base`, the
container `cerastes-f1-s1-fullcheck` from `cerastes-e1d:26.04` with `--init`), 24 jobs, 2026-12-05 19:22:01 to 21:05:20
UTC: "check.sh: all green", long tier ran. Tests 20,182 passed, 0 failed, 12 skipped (native-ok runs: clang 3,767, GCC
3,767); harness self-test 1,302 OK (1 skipped); test_lint_viper 1,741; test_viper_tokens 109 (1 skipped: the corpus test,
run by its own step "token table": OK); lint_mutate 59; lintcmp 12; the viper lint 8,390 files clean; the VIR self-test
4,179 passed, 0 failed; the walker oracle 136 goldens, 1,924 facts, 0 failed; the docs 27 html files, 0 problems. The
log is `build/m4.5f1/s1/proof-logs/f1s1-check.log.gz` (scratch).
