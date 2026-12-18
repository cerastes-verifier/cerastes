# M4.6 session 5: details for the status entry

The session's state log was `build/m4.6/s5/orchestrator-state.md` (deleted at the close). This file keeps what the
status entry cannot hold. Reports named here are in this directory unless a path is given.

## Commits

| commit | what | audit |
|---|---|---|
| `5f4c44b5` | the harness self-test on macOS (CI run 50163119973's `check (macos-27)`: `NothingLeftBehindTests` read `/proc`; two of question 628's tests picked the SDK's libc++ directory, nested in another system directory) | none (test harness only; the classes run green locally, 55 OK) |
| `96cf3b3e` | questions 633 and 634 (decision 0011 item 4): `/usr/local/include` given to the front end as an ordinary directory; `line_directive_in_verify` walks the source-file records | Audit FIX PASS (`auditor-fix-report.md`) |
| `e51c70e7` | Commit 5, Part C1: string literals as read-only static storage (record 0075 items 8 to 10) | Audit C1 (2 blocking), re-read C1b (2 blocking), re-read C1c PASS; Audit CL (2 blocking, lint only), re-read CL2 PASS |

## Part C2, parked (question 645)

`refs/tmp/m4.6-s5-c2park` (`a410ebec`, on `e51c70e7`) holds C2 as built: `src` = frozen/c2c (`c4f4b102`), 155
`const_array_*` tests (the Audit C2 pins and the mutation lane's three twins included), the test held back from
Commit 5 (`lit_recursion_own_literal_keeps_alarm.c`, mapped by C2's row), S61 (b)'s four `s61_b_table*` fixtures, the
deletion of `array_reject_const_array.c`, the lifted line of `global_array_reject_qualifiers.c`, the C2 paragraph of
`internal/encoding.md`, `selftest_cases69.inc` (keep its `git add -N`). The same work is uncommitted in the worktree.
Proofs on frozen/c2c (edg-backend-c5): driver self-test 302; VIR self-test 4588 lowering / 1276 rejection cases, every
old case identical; regeneration 11,812 programs, the 11,350 old ones identical; against Commit 5's Viper only
`keeps_alarm` differs, as designed; rejections 4496 runs, 0 mismatches; 29 text-only files. Tests on c2c: 463 runs
passed, 0 failed (test-mutator-c5). Audit C2 PASS (`auditor-c2-report.md`), re-read C2c PASS
(`auditor-c2c-report.md`). C2's mutation lane: 1641 mutants of 66 tests, 18 new unkilled groups, each explained
(`mutation-c2-report.md`). **Owed for Commit 6:** the lint's rules for the read-only rows (RO1 to RO7, the `ro-*`
mutation classes; brief `briefings/lint-owner-c3.md`), their bounded audit, a re-run of the C2 tests (three twins were
added after the run).

## Expectation corrections (question 160; each reason is in the test's header)

- On frozen/c1 (test-mutator-c3, report in `build/`, summarized): `lit_libc_strlen.c` and its twin made C-only;
  `lit_strlen_arg_offset_past`, `lit_subscript_const` (+ twin), `lit_ptr_param_noatom` (+ twin),
  `lit_ptr_param_noatom_read_wrong`, `lit_returned_unread`, `lit_returned_read`: the categories and lines the runs
  report (a returned or no-atom pointer gives `lifetime` at the call, an older behaviour).
- `lit_recursion_own_literal.c`: pre-registered as a false alarm; it verifies (the lend suffices): now a positive.
- On frozen/c1b (test-mutator-c4 report 2): the six `lit_reject_defarg_*` pins at the declaration's default argument
  (five with tag `cerastes-string`); `lit_equal3_consume_repeat.c` a negative (a mapped `permission` at the third
  consuming call: an incompleteness, fail closed), its `_wrong` twin deleted; the two `*"abc" = c` store pins renamed
  `lit_write_star_literal{,_offset}_c.c`, now `error permission`.
- `lit_reject_has_include_next.c` also expects the front end's warning #2525 on its line.
- `reject_primary_pair_last.c` (question 634's pins): L8 to L9.
- S61 (b)'s ten error fixtures: their lines set from the first run.
- Count: C1 has 205 test files and C2 155, against the plan's "about 85" for all of Part C.

## Deviations

- The schedule: Commit 6 moves to session 6 (question 645: closed at the first split point after a compaction).
- Questions 633 and 634 were built before Part C (the owner's "a" answers), with a commit of their own.
- Outside the plan: the macOS harness fix (`5f4c44b5`), from CI.
- C1's tests ran once on frozen/c1 before Audit C1 and again on frozen/c1b, which is the run that counts.
- The lend cap applies to every lend in a holder (go-c1b said only the lends of a literal argument): sound, a smaller
  amount. il-analyst-c5 built the pre-call rows for read-only groups only (the literal analogue verifies already).
- Part A's array initializer reads a macro's `#define` line through its invocation record (question 637).
- A predicate loop in a function that holds a literal is refused (not in the plan's list).
- The mutation lanes ran at Part C's end, after the audits.
- Two test-mutators were asked for the same re-read pins; one exact duplicate was deleted before Commit 5.
- I rewrote four probe paths in `internal/encoding.md` (edg-backend's file) to copies under `c1-evidence/` and
  `c2-evidence/` here.
- A stray directory `./--help` (9162 regenerated `.vpr` files, an agent's regeneration that took `--help` as its
  output directory) was found at the worktree's root and deleted before Commit 5.
- The stop question (645) was asked in text with a 15-minute timer instead of the dialog, so that the owner's 15-minute
  rule could run while the owner was away.
- The full check ran three times. At `e51c70e7` it was red at the lint over the VIR self-test's Viper, which C1's
  targeted checks had never run; the targeted fix is `dc7d606b` (FIX5's re-read PASS). At `dc7d606b` the plan's "one
  more run" was red only on five Silicon timeouts, cause not confirmed (`full-check-2-timeouts.txt`); a rerun of the
  five on the same build (outside the test budget) passed; question 646, asked in text with a 15-minute timer, took its
  recommended answer, a third run with no code change, which was green (`full-check-3-green.txt`). The box's recorded
  load (`sar -q`, 10-minute samples, 172 cores) reached 262 during the second run's tests step and 232 during the third's,
  so load alone does not explain the timeouts; the load 191 and the 27 CI containers that the question named were seen
  five minutes after the second run ended.

## Limits listed (all fail closed unless said)

- A recursive function that holds a literal and lends it to a callee that keeps it: an internal error (exit 3) at
  Commit 5; C2's mapped row (parked) turns it into `permission`.
- A group kept inside a loop body: an internal error (C1's literals and C2's read-only arrays; re-read C2c).
- C2 only (parked): a pointer local tied to a `const` array passed to a function that holds the array (Audit C2's
  `c01`): an internal error; rule (d)'s folded read only at a single integer constant (`K[N - 1]` refused);
  Audit C2's notes 7 to 10 (`typedef const` accepted, no `__wf` tie twin, messages, an invariant read through a tied
  pointer local).
- **Not fail closed, the owner's answer 642:** `__has_include`, `__has_include_next` and `__has_embed` built by token
  pasting in a verified file are evaluated, so a verdict can depend on which files exist on the verifying machine; the
  written forms are refused. The fix is a hook in the EDG fork where it evaluates the operators.
- A long literal held in many functions costs Silicon time per holder (256 bytes in S61's shape: 30 to 41 s).
- The front end hangs on `my_strlen("abc" + 4294967296)` (stock `cpfe` too): an EDG bug candidate, not chased.
- Older: a call that returns a pointer gives `lifetime` at the call; a pointer parameter with no atom gives `lifetime`
  when used.
- The lint (lint-owner-c2 report 2 §4; re-read CL2): `ensures false` in place of a holder's `ensures` group accepted
  (Silicon refuses the program); a void holder that ends in a mapped `assert false` in place of its end-of-body run
  accepted (an `assert`, checked); a run in a loop body before `goto l_brk`; the group's bytes trusted.
- C1's mutation lane: 18 new unkilled groups with stated reasons (`mutation-c1-report.md` §2); the reason given for
  the constant-offset bound row (cannot be killed) did not hold: the seven `lit_offset_past_end_*` pins
  (`past-end-probes-report.md`) show it fires; a small lane over them is owed (handoff §3).
- Not fail closed before this session, on pushed `main`: `#embed` (Audit C1's B2) and the written `__has_include`,
  `__has_embed` (re-read C1b's B2); Commit 5 refuses the written forms.
- Lint of Commit 5's literal tests written after the lint's corpus run: 274 regenerated files (the c2c build, whose
  Viper for C1's programs equals c1c's) lint clean, 05:32Z.
