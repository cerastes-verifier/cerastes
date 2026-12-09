# Audit BL, second pass (M4.5f5 session 2): Silicon verdicts and re-read of the fixes in snapshot B3
(saved by the orchestrator from the auditor's hand-back, in substance; auditor a2cd45709ce9035d1, Fable; files under
/tmp/claude-1000/s/480463328446/scratchpad/bl/)

Round 04:54-05:02 UTC; read-only; audit worktree clean; no advisor call; every java gated; no process left.

## Outcome
(A) Silicon refuses all five Question 2 mutants: a fold on demand over literal `null` does not let a non-descending
call verify; the Question 6 files behave as the lane reported. (B) Each fix closes its finding; nothing the base lint
refuses is now passed; `measure-dropped` cannot select a loop's row, and "killed" requires the mutant to verify or to
lose the expected `termination` error. Four residual notes, none blocking.

## (A) Silicon verdicts (`--exhaleMode=2` where a predicate is declared)
- m/m3/q2_null_call.vpr (real tree_insert, fold on demand and call over `null`): termination at the call (182) + the
  end leak row (298).
- m/m3/q2_self_null_call.vpr: termination at the call (87) + the token leak row (90).
- m/m4/q2_stray_null_fod_rows.vpr, q2_stray_null_block_held.vpr, q2_stray_null_fod_before_call.vpr: termination at
  the self call only (119, 116, 118).
- sil/self_base.vpr: termination at the call (87); sil/self_drop_40.vpr (measure dropped): verifies (killed).
- sil/mutual_base.vpr: termination at 199 (`odd` calls `even`, C L33); mutual_drop_caller_161.vpr: the error at 199
  gone, a new one at 91 (`lost termination@L33`, killed); mutual_drop_callee_40.vpr: the error stays at 199 with
  another reason (a survivor; the class does not generate it).
- sil/q6_bare.vpr, m/m3/m_bare.vpr (bare `decreases` on a recursive method): the whole file refused (consistency
  error: `decreasing` and `bounded` not declared). Correction to the first report: not a failure per call; fail
  closed either way.
- m/m1/q3_formal_named_res.vpr: refused (type errors at the assignments to `res` and the calls).

## (B) The fixes (git diff 058d5985 346b281a -- scripts)
- Issue 1 (tautology): closed: replacement test (test_lint_viper.py:26592) asserts the lint's verdict at the measure
  line on two real fixtures, two twins on real list text; load-bearing (dropping `held` or the entry check fails it).
- Issue 2 and note 5 (call search): closed: `loop_calls_holder` (lint_viper.py:6777, search :6784) searches
  `name\s*\(` anywhere, as the base's `lint_loop_row_presence`; new tests (:26610, :26625) on a real loop whose only
  list statement is `t__0 := f_create_stack__3()`; five weakenings each fail a test; `f(x);` and `f (x)` now make
  the loop a predicate loop.
- Note 3 (real positives): closed: list_rec_dispose.vpr, list_loop_create.vpr, tree_rec_insert.vpr,
  tree_loop_descend.vpr byte-identical (.vpr and .map) with the b2 regeneration; the hand-written D5 positive gone.
- Note 4 (`measure-dropped`): a, b, c closed; d unchanged as stated: `measure_rows` (viper_mutate.py:370,
  `CALL_LINE_RE` :353) takes only call-line rows (a loop row selects nothing); `judge_measure` (:541, used :617):
  keeping the expected termination error is a survivor whatever else changes; an unselected termination at a call is
  named on stderr. Recount on mut-b/vpr2 (36 tests): 15 tests expect `termination`, each selects exactly the caller's
  head clause, none unselected; the lane's file: 12 `verified`, 3 `lost termination`.
- Note 7: closed: each removed condition is still refused by the rule its comment names.
- Note 8: closed for the new evidence: the 36 tests of files2.txt identical in B3 and the working tree.
- Note 9 corrected; note 6 open (residual 3).

## The three questions
- Nothing the base lint refuses is now passed: 121 mutants over six sets on the base, the first snapshot and B3: B3
  passes exactly the set the first snapshot passed (but the two call spellings, now read as a predicate loop); the
  base refuses those only for the Part B forms themselves; B3 text-level clean on 712 real files (584 base
  node-predicate files, the 108, lint-b2's 8, the 12 st8/partb_*). The token-level check on real output: not run (the
  whole-regeneration lint follows).
- `measure-dropped` cannot report "killed" without the clause gone, nor select a loop's row (if a loop and a call
  share one C line and the expected error is the loop's, the mutant is a survivor, not a false kill).

## Residual notes (none blocking)
1. scripts/testdata/predicates/tree_rec.vpr:1 says the fixture stays for the broad twin sets but still ends "Replace it
   with the encoder's own Viper once Part B builds": contradictory.
2. `unselected_terminations` (viper_mutate.py:397) silent cases: once any clause is selected it names nothing more (a
   second expected call in a method with only a bare head; no encoder output has this shape); a stale Viper is silent
   in `--count-only` (the lane's base run reports it); twins whose termination error is an explicit `assert` row
   (54 rows in the base regeneration: integer measures, record 0021 item 4) are neither selected nor named: right, but
   the class text does not say so.
3. The Part B lint admissions are not yet in internal/notes/s9.md: a fold on demand over literal `null` beside a
   recursive call (check: Silicon's `termination` at the call, five files above); a measure on a method outside any
   recursion; a bare `decreases` on a recursive method passes the lint (check: Silicon's consistency error); the calls'
   own `termination` entries not read.
4. `CALL_LINE_RE` identifies a call by the `f_` prefix (every called method holding a termination row has it in the
   base regeneration); a new prefix would be skipped without a message.

## Reproduced / not
Reproduced: test_viper_mutate 72 OK (12.2 s, Silicon-gated included); lint classes TreeRecursion*, ListLoopTests,
ListPredicateTests 48 OK; the 21 Part B lint tests pass unmodified, each of nine weakenings fails at least one; the
lane's 15 selections; the four fixture identities. Not reproduced: the full test_lint_viper.py, test_lint_mutate.py,
test_viper_tokens.py; the token-level lint on real output; the lane's 15 Silicon runs (two mutants and two bases run).
