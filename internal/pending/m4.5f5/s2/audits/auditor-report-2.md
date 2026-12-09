# Audit BL report (M4.5f5 session 2): the lint's Part B rules and the `measure-dropped` class
(saved by the orchestrator from the auditor's hand-back, in substance; auditor a2cd45709ce9035d1, Fable; scratch in
/tmp/claude-1000/s/480463328446/scratchpad/bl: mutant sets m1.py-m5.py, run.py, results m*.snap.txt/m*.base.txt,
weakenings weak/out3.txt, base-regeneration lint flip.snap.tsv/flip.base.tsv, Silicon files sil/, runner sil.sh)

SNAP 058d5985, round 03:48-04:30 UTC. Read-only; no advisor call.

## Outcome
**No blocking issue and no regression.** Q2 under Silicon on real output NOT RUN: the `viper_mutate.py` lane ran from
about 04:00 to the round's end and the machine rule forbade java (mutants written and lint-checked, listed below).
Regression check: the 584 node-predicate files of `build/m4.5f5/s2/base/vpr` give 0 text-level problems under both
the base and the snapshot lint; every mutant on real text the base refuses outside the Part B lines, the snapshot
refuses too. Two should-fix items (test infrastructure), notes 3 to 9.

## Answers
- **Q1 (`decreases PL(p)`): no gap.** 33 one-edit mutants of the real `tree_rec_insert.vpr` all refused (over a
  local, a field read, `null`, `res`, an Int formal, `old(p)`, parenthesized, in `acc`, odd spacing; `if <cond>`, a
  tuple, beside `decreases *`/`_`, two on one line; the `requires` unit under `==>`, ternary, `||`, `[a, b]`, a guard,
  `1/2`, `wildcard`, `none`, commented out; held by the `ensures` only, after the measure line, the measure before the
  clauses; a bodiless method; a `__wf` method; a second map entry on the measure line).
- **Q2 (null fold beside a recursive call): lint clean at text level (confirmed), Silicon NOT determined.** Lint clean
  on real output: q2_null_call (tree_rec_insert.vpr 150-182), q2_self_null_call (the real dispose_self twin),
  q2_stray_null_fod_rows, q2_stray_null_block_held, q2_stray_null_fod_before_call; refused: the bare block with no row,
  a bare `fold acc(PL(null), write)`. Expected by reasoning: Silicon still reports `termination` at each call. A
  related run (sil/pi_spin.vpr): a method under `decreases T(t)` restructuring `t -> l` into `l -> t` and calling
  itself on `l`: termination error at the call; `assert false` after the second `unfold` fails; a plain self call
  fails: the nested facts do not survive heap changes and are not inconsistent in that shape.
- **Q3 (the result's unit): no gap.** 19 mutants, 14 refused (in a `requires`; twice; under `old`; under a condition;
  `1/2`; `__wf`; bodiless; the exemption without the unit, without `res`, over a local, `true`, `|| true`). Pass (5):
  two with a formal spelled `res` (the base accepts the same: pre-existing, S9); two changing the
  `// cerastes:struct-types` witness of `res` (a comment Silicon does not read); the control with no comparison. The
  lint does not require the comparison (real output has both: 12 files the unit alone, 40 joined).
- **Q4 (the call trigger): no way found to read a hand-over loop as ordinary.** 19 spellings: 17 refused at text
  level; `f(x);` and `f (x)` evade `_CALL_STMT_RE` at text level but the token check refuses both (on in check.sh).
  An evasion would have no verifiable consequence (an instance comes from a unit, a fold or a granting call; the first
  two already make a predicate loop; the third needs the base's back-edge rows). 8 variants: the snapshot is never
  weaker than the base. The encoder's trigger (vir.cpp:2432, :2718) and `holder_methods` read the same set.
- **Q5 (D5 and A1's replacements): twins hold; two positives are not real encoder output** (issue 3).
- **Q6 (`measure-dropped`): exact on the current corpus; no false "killed".** Recomputed: 9 tests expect
  `termination`, each selects exactly the head clause of the method holding the expected call; the 21 others select
  nothing; the 9 kills are 6 `verified` and 3 `lost termination`. Silicon on a two-method cycle (sil/q6_*.vpr):
  dropping the caller's clause removes the error at its call (and adds errors at other callers); dropping the callee's
  keeps a `Method might not terminate` error at the same call: the caller's clause is the only one whose drop loses the
  expected error.

## Issues
1. **Should fix (test infrastructure):** `scripts/test_lint_viper.py:26396` is a tautology
   (`assertEqual(X, [...] if False else X)`): `test_a_method_measure_over_a_formal_whose_unit_the_requires_holds_is_the_one_clean_shape`
   (:26391) asserts nothing about the lint; its other assertion (:26399) counts the fixture's `decreases` lines.
2. **Should fix (a rule half without a twin):** `scripts/lint_viper.py:6757` `_CALL_STMT_RE`: with `(?:IDENT := )?`
   removed all 20 Part B lint tests pass (W18). The assigned call `v := f(...)` is how every function returning an
   instance is called and the form of the four real loops the trigger alone classifies (note 5). Fixture:
   `own_list_loop_create_free_leak.c.c23.vpr` (`t__0 := f_create_stack__3()`, loop at line 440).
3. Note (Q5): D5's replacement (test_lint_viper.py:25527) hand-writes `decreases PL_node__0(p_n__0)` + a map entry on
   `f_nodes_dispose__6` of `list_loop.vpr`, a loop-based method in no recursion (the encoder writes a bare `decreases`
   there; in the 108 real files all 120 instance measures sit on recursive methods, the 38 holders outside a recursion
   have the bare clause). A1's replacement `tree_rec.vpr` is hand-assembled, never run through Silicon (its header:
   "Replace it with the encoder's own Viper once Part B builds"). The real-form fixtures exist (`tree_rec_insert.vpr`,
   `tree_loop_descend.vpr`, byte-identical to the c23 regeneration) but the broad twin sets (M1-M13, R1-R10) edit the
   hand-assembled text; only 7 twins and 2 map twins edit real text.
4. Note (Q6, `scripts/viper_mutate.py`): (a) `measure_rows` (:366) takes any `termination` row not on a `decreases`
   line: a loop's row on its `while` line in a method with a head measure selects the head clause though the expected
   error is the loop's (false survivor, or "killed" through `new`); none among the 30 files. (b) the class text says
   the mutant must lose the expected error, but `judge` (:498) counts `new` as killed. (c) a termination twin whose head
   is a bare `decreases`, or whose Viper is stale, selects nothing silently in `--count-only`; nothing checks that each
   test expecting `termination` at a call gets a mutant (the 9 of 9 is a hand count). (d) the head ends at a column-0
   `{`; an indented `{` would take a loop's `decreases` (the encoder never writes that).
5. Note (Q4): over the base regeneration plus the 108 (692 files, 386 loops, 36 calling a holder) 4 loops are
   classified by the trigger alone (own_list_loop_create_free_leak.c, own_list_loop_create_take_leak.c, both modes),
   all clean. `_CALL_STMT_RE` is anchored where the base's `lint_loop_row_presence` searches `name\s*\(` anywhere:
   the latter is sturdier.
6. Note: admissions not yet written to `internal/notes/s9.md` (record 0073 item 16): a fold on demand over literal
   `null` beside a recursive call; `decreases PL(p)` on a method outside any recursion (`m_nonrec_measure` passes); a
   bare `decreases` on a recursive method passes the lint (`m_bare`; Silicon expected to fail every recursive call,
   not run); the calls' own `termination` entries are not read. The lint also refuses the `measure-dropped` shape (a
   method with no `decreases`, decision 0013 item 5).
7. Note: three more redundant conditions survive weakening because other rules cover them: `d.has_body` in the
   measure rule (W6), `sh_m is None` (W16), the error-id half of the entry check (W20): state them or remove them.
8. Note (evidence vs snapshot): the lane's Viper and `lint-b/vpr` were regenerated at 03:34 from working-tree tests
   that are not the snapshot's (9 of the lane's 30 files differ from SNAP, one not in SNAP); with SNAP's own test
   files 5 of the 9 twins select no measure (the expected C line not in the map): "9 mutants, all killed" is a claim
   about the working tree. Whether each `expect:` change was approved (question 160) is for the status entry.
9. Note: lint-owner report-2's "12 files hold a result unit" is one spelling; the count is 52.
Pre-existing, for S9: a formal spelled `res` in a non-`__wf` method; the result's struct-types witness not compared
with the predicate's structure; the text-level lint alone accepts `f(x);` and `f (x)`.

## Reproduced / not
Reproduced: both real fixtures byte-identical with the regeneration; the 20 Part B lint tests pass; the 7
MeasureTests pass; text-level lint clean on the 108 and the 12 self-test files (the base refuses 106 of 108); 17 of 21
weakenings fail a test (every one the lint-owner listed but the user's-predicate one); the 9 `measure-dropped`
selections and the lane's results. Not reproduced: any Silicon run on real output (Q2's five files; the self and
mutual twins with a clause dropped; the bare `decreases`; the formal named `res`); the token-level check on the 108
and the 12; the Silicon-gated unit test and the lane.

## Files ready for Silicon
bl/m/m3/q2_null_call.vpr, q2_self_null_call.vpr; bl/m/m4/q2_stray_null_fod_rows.vpr, q2_stray_null_block_held.vpr,
q2_stray_null_fod_before_call.vpr; bl/sil/self_base.vpr, self_drop_40.vpr, mutual_base.vpr,
mutual_drop_caller_161.vpr, mutual_drop_callee_40.vpr, q6_bare.vpr (runner bl/sil.sh, gated, sequential).

## Process notes
At about 04:01 one JVM (the token check on three files, seconds) ran while the lane ran (gate printed, not acted
on); later java all gated. Two gitignored bytecode files left in m4.5f5-audit-l/scripts/__pycache__/.
