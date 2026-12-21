# M4.6 session 9 (2026-12-20/21): details behind the status entry

## Commits (branch `m4.6`)
- `d73ea998` question 663, rule P (decision 0037 item 12, amended): `TrustedPointerEq` in `src/vir/check.cpp`;
  `src/viper/selftest_cases73.inc`; 122 tests `tests/memory/{,negative/}{,reject_}trusted_ptr_cmp_*`; the two
  `old_loop_entry` tests rewritten (question 669 (a)); pages `annotations.adoc`, `error-messages.adoc`, `memory.adoc`.
  Builds: p (first), p2 (ties, same-root, orderings), p3/p4 (Audit P's fixes, the global tie root), p5 (Audit P2's).
- `3ed5d389` question 668 (+ 670): `src/vir/lower.cpp` (own amount), `selftest_cases74.inc` (47 cases), the self-test
  harness's `Kit::fail_reason`, `lint_held_lends` (scripts, 19 mutation classes, fixtures `scripts/testdata/q668_lends/`),
  100 tests `tests/memory/{,negative/}heldgroup_lend_*`, record 0075 item 9, decision 0038 item 9, `memory.adoc`.
  Built in its own worktree on 663's first snapshot (`q0`), then from its own cut on HEAD (`q`), then ported onto 663
  and built together (`q2`).
- `47cc9a23` the page fix the first full check found (a bare C++ in `memory.adoc`).
- The close (status, handoff, plan.md's rows, notes, questions, record 0075's As built, these files).

## Proofs, each as pre-registered
- 663 (p5): regeneration without Silicon vs the base (12,380 files): 12,376 identical, the 4 the two rewritten tests;
  vs p4: 0 differences; rejections 4,731 runs, 129 added (all `trusted_ptr_cmp`), 0 removed or changed; raw texts 0
  differ; self-test 4,755 lowering / 1,418 rejection cases, 0 problems; base lint clean; 178 C files + 7 new cases
  through `run_tests.py`: 519 passed, 0 failed; the 47 accepted self-test cases pass; mutation lanes: 659 + 156
  mutants, the unkilled groups all base rows.
- 668 (q): regeneration: all 12,380 existing files identical; rejections identical to base; 100 tests pass both modes;
  47 cases (44 + 3 after the reason override) pass; lint of the real emitted Viper clean; whole `test_lint_viper.py`
  (2,551) and `test_lint_mutate.py` (103) OK.
- Composition at HEAD (q2): p5 vs q2 differ only in `heldgroup_lend_*`; q2's `heldgroup_lend_*` Viper equals q's;
  self-test only `mc_*` new; HEAD's lint over 419 new files clean.

## Audits (reports in `audits/`)
- P (663, full round): BLOCKING B1 (the frame tie: another spelling, an alias root, a re-pointed link), B2 (orderings
  with null pointers). P2 (re-read): BLOCKING B3 (one cell under two place keys through a loaded pointer the contract
  re-points; a tie spelled with `!=`). P3 (third read): PASS WITH SHOULD-FIX (the record's alias sentence: taken).
- Q (668, full round): PASS WITH SHOULD-FIX (S1 byte identity outside the suite: question 671; S2, S3 listed limits;
  S4 a test; S5 wording). QL (lint): B1 and three should-fix, fixed; QL2 (re-read): nothing unsound; D1, D2, N1 carried.

## Deviations from the plan
- The session paused about 22 hours on the weekly API limit (all agents stopped at about 14:55Z on 12-20; resumed by
  the owner's "Resume" at 12:44Z on 12-21); the orphan watchdog's 16-hour timer ended at 05:20Z and it was not
  restarted until 15:36Z (it had killed nothing).
- Question 668 built in its own worktree (`build/m4.6/s9/wt-668`) while 663 was audited, then ported.
- Question 667: a design-only agent (no code); its decisions are question 672.
- Two new tests parked (`trusted_ptr_cmp_ni_guard*`: an older lint gap); copies in `663/parked/`.
- The self-test harness gained `Kit::fail_reason` (three new cases' Silicon reason).
- Five builds of 663's rule and their runs (the audits' fixes), beyond the plan's single proof per item.
- The full check ran twice: the first stopped at the doc check (a bare C++), fixed in `47cc9a23`.

## Expectation corrections (question 160: new tests and cases, after their first run)
- `negative/trusted_ptr_cmp_ord_null_string.c`: `rejected cerastes-string` (a null variable has no declared root), not
  `permission`. `negative/reject_trusted_ptr_cmp_order_bridge.c`: a second `expect:` line (two refusals on one line).
  `negative/reject_trusted_ptr_cmp_old_cpp.cpp`: the front end's `unsupported_annotation_expression`.
- `mc_lend_local_{assigned,two_level,addr_taken}_lit`: Silicon's reason `insufficient.permission`, not
  `assertion.false`. Question 668's tests: test-source fixes only (a C++ unused-variable warning, a generator bug).

## Should-fix items not taken (to the handoff)
- Audit QL2's D1, D2, N1 (lint layer); the parked tests' lint gap; rule P's `seen_` hardening; Audit Q's S1 narrowing
  (question 671); session 8's carried items (Audit B's guard test, the pages' finer limits, `object_identity.py`'s
  constants); Audit A1's macOS S4 pins (with question 667).

## Listed limits found this session (all fail closed): `internal/notes/m8.md` "From M4.6 session 9".
