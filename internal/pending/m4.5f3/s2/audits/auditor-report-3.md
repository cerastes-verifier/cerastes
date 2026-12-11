# Audit B2, report 3 (M4.5f3 session 2): Part B's fixes (scoped re-read) and the lint's Part B rules (full read)

Snapshots: `B3` = `4f142ba57c13` against `B` = `4d9b1be7` and the base `7deedf9e`; the lint at `B3L` = `b7dd6690f6dd`.
`scripts/lint_viper.py` is byte-identical in B3, B3L, the audit worktree and the session worktree (sha256 `61acce28662e`),
and `src/` is identical in B3 and B3L [R: `git diff --quiet`, `sha256sum`], so every run below is on the final form.
Binaries: the audit worktree's, `cerastes` `c4c6acb656cd`, `cerastes-vir-selftest` `bf4b70ee9c47` (= `frozen/b3`) [R].
Probes and outputs: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s2/audit-b2/`
(`AB2/` below). [R] = read or run by me; [I] = inferred.

## Verdict

- **Blocking: none.** Part 1 (`src`, B to B3): the three fixes are sound and no weaker than what they replace; no wrong
  program verified in 37 verifier runs; the diff adds no `inhale`, `assume` or axiom [R].
- **Should fix: 3, all in the lint, none changes a verdict of the tool.**
  1. **An old refusal was weakened** (the lint-owner's deviation 3, the `__wf` framing rows counted per distinct
     application). The final lint accepts a file the base lint refuses, on an integer-getter program with no Part B
     construct, and that file verifies where the encoder's own output reports the user's error. Fail-open in the
     second line of defence only (the encoder writes every row). I would fix it before the lint is committed.
  2. The value-clause rule admits a length against anything of type `Int` (another length, a negative constant); the
     reader refuses those.
  3. The getter-value rule refuses the encoder's real output for correct programs (10 of 95 real programs; 4 of them
     are known to verify). Fail closed.
- **Notes: 9.**
- Deviation 1 (the left-nested exemption chain): **held**, 24 mutations, none admitted that the base lint refuses.

## Part 1: the diff of `src/` from B to B3

1. **(A) the back edge's leak rows count the pair: sound, exact.** `src/vir/lower.cpp:22612-22640`: for an instance of
   the counted pair the bound is `perm(P(x)) <= ((a == b) ? (2 * write) : write)`; every other instance keeps
   `<= write`; the `forperm` row after them is unchanged [R]. By cases on the state before the invariant's exhale: both
   null, the invariant takes two units and a third fails the bound; distinct, each bound is `write` as before; equal and
   not null is already an error of the held row. The bound is weaker than `<= write` only where two units are carried,
   so no leak the old rows caught is lost [I, from the cases; R for the runs]. If the leak rows' pair test and the held
   rows' ever disagreed, either direction is fail closed (strict held rows make `a != b`; a strict bound is a false
   `leak`) [I].
   Runs [R: `AB2/p1/*.ver`]: `pred_seq_pair_two_nulls.c` verified; a list drained until the pair is two nulls verified
   (`q1c`); a pair of unknown aliasing verified, both modes (`q7`); a stray null fold exactly when the pair becomes two
   nulls: `leak` at the body's brace, both modes (`q1`); a stray fold before a `continue`: `leak` at the body's brace,
   where the back-edge rows stand (`q5`); its control verified (`q5c`); a stray fold with unknown aliasing: `leak`, both modes (`q7s`, note 1); the
   two distinct twins of report 10: `leak @ L65` each.
2. **The third-null twin is a real must-fail.** `tests/memory/negative/pred_seq_pair_third_null_carried.c`: `leak @ L65`
   in both modes, text "... holds more `nodes` over the pointer ..." [R: `AB2/p1/t_third.c.*.ver`]. Direct Silicon on
   its emitted Viper [R: `AB2/p1/sil/`]: unedited, one error, at the first bound row (line 205); both bound rows
   deleted, verified; `2 * write` made `3 * write` in both, verified. The same deletion on my `q1`: verified. So the
   error rests on the two bound rows and on nothing else (the `forperm` row exempts `x == a`).
3. **(C) the counted pair as one assertion: sound, equivalent.** `src/vir/lower.cpp:10373-10401`: one `emit` of
   `((a != b) || (a == null)) && (perm(P(b)) >= ((a == b) ? (2 * write) : write))` at the place of the later instance's
   held row; the conditions are those of B's two rows [R]. The `owners` list stays in step (one `emit`,
   one entry) [R].
4. **No row outside the counted pair changes.** `base/vpr` against `b3/vpr`: of the base's 10174 `.vpr` files 8 differ
   (the 4 F3 programs x 2 modes; their 8 maps too), 2 are only in base (the retired test), the rest are byte-identical;
   132 `.vpr` files are only in b3 [R: `diff -rq`, `find`]. In the 4
   programs the changed lines are exactly the later instance's held row, the strict pair row (gone) and the two leak
   bounds [R: `diff`, 4 files read]. VIR self-test rerun: 4384 lowering and 1086 rejection cases, 0 problems; identical
   to `b3/selftest2`; every file of `base/selftest` identical (46 new files) [R: `AB2/st`, `AB2/st.log`].
5. **The one text reads true in each failing state** [R: `AB2/p1/t_*.ver`, one error each]: equal and not null
   (`pred_seq_pair_equal_not_null.c`, L57), both null with one held (`pred_seq_pair_one_instance.c`, L57), distinct
   with the later one not held (`pred_loop_back_edge_two_chunks_dropped.c`, L75), and the alias made in the body
   (`pred_loop_pair_back_edge.c`, exactly one `permission @ L76`). See note 2.
6. **The self-test case fixes.** The four pair twins of `b3/selftest2` through Silicon match their `expect:` lines:
   alias, one error at L96 (the first conjunct); one held, one error at L98 (the second); third instance, one error at
   L133 (the bound); two nulls, verified [R: `AB2/st2/*.sil`]. The corrected count of the alias case (one, not two) is
   right: with `a == b != null` known, the failed first conjunct is assumed and the path is dead.
7. **The reader's narrowing: sound (it only refuses more).** `src/backend/encode.cpp:10248-10268`, `:10281` [R]. 16
   probes, both modes, no Silicon [R: `AB2/r/`]: accepted, the length against a constant, the length under
   `(unsigned long long)` against a constant, a getter against the same getter; refused with `sequence` at the
   predicate's line, `_of`, `_concat`, `?:`, `_empty` against `_empty`, a length of `_empty` or of `_of`, a length
   against a length (cast or not, either side), a length against an integer getter; refused with `predicate`,
   `!(g == empty)` and `!(g != empty)` (note 5). A conversion around the length is no way round the "constant only" rule.

## Part 2: the lint's Part B rules (the whole diff from the base read: `AB2/lint-base-b3.diff`, 479 lines)

Method: 169 hand edits of real b3 output (5 of them identity controls) through `lint_vpr` of the final lint
(`AB2/lint/b1.py`, `b2.py`, `wd.py`; outputs `b1.out`, `b2.out`, `wd.out`), the lint-clean ones named below rerun through
the whole `lint_viper.py` with its token check; a differential on the base's Viper, 5329 mutants of 137 base programs, each one the final lint accepts given
to the base lint (`AB2/lint/bd.py`, `bd.out`); the final lint over 95 regenerated real programs (`AB2/corp/lint.out`).

- **Item 10's combined row: both conjuncts pinned** [R: `b1.out`, 26 mutations]. Refused: the tautology (my M5),
  `&&` to `||` and to `==>`, the first conjunct dropped (= the old separate counted row), the old two-row form,
  `(a == null)` to `(b == null)` and to `!=`, `!=` to `==`, arms swapped, `3 *`, `1 *`, another condition, `> none`,
  `>=` to `<=`, `perm(P(a))`, the other order, a second copy, the plain row in its place, wrapped in `|| true`, at a
  function's end, in a loop of three instances or of one. Accepted (3): the row deleted, or left as the pair condition alone (note 3).
- **The counted leak rows** [R: 17 mutations]: every weakened bound, a row dropped, both over one pointer, a plain
  `<= write` in a two-instance loop, the counted form at a function's end (three sites), in a loop of three or of
  one, in a `__wf` method: refused.
- **Deviation 1, the left-nested chain** [R: 24 mutations at a back edge and at a function's end, `AB2/x/`]: a null
  term, `x == x`, a repeated term, a fourth term, a term that is no `x == a`, `&&`, `!=`, right-nested, a chain of
  two for three instances, an extra row in the body: refused. Accepted (1): the flat chain, as by the base lint (note 4). The base lint refuses the encoder's real output for
  three `ensures` instances (`AB2/x/x1_three_ensures.c.c23.vpr:175`), as the lint-owner says [R]. In the differential,
  0 of the nested-chain mutants is accepted [R].
- **The value clause** [R: 26 mutations]: a clause changed at one of its three sites, the `__wf` assumption
  strengthened, unguarded or with another guard, `sq_len(sq_empty())`, a negation, `|| true`, arithmetic, another
  argument, `sq_one`, `sq_cat`, `Seq[Int]()`, `<` of sequences, a length against `sq_empty()`: refused. Accepted (5):
  issue 2 (2); the fold row or the assumption deleted (note 3); a getter against itself, which the reader accepts too.
- **The getter's value, its `ensures`, fact (i), the measure** [R: 40 mutations, all refused]: an unguarded leaf or application,
  another default, another guard, `++`, `Seq(...)`, `Seq[Int]()`, `sq_at`, `old`, `perm`, a leaf of the next node, a
  pointer leaf, a count that is no literal, the `ensures` dropped, doubled, `true` or of no standard range, a narrower
  range in fact (i), in `res` or in a contract's ghost, any other fact over a ghost, a measure with arithmetic,
  another default, a `true` guard, a bare sequence, `decreases *`: refused.
- **A guarded application as an argument** [R: 11 mutations]: another default, a `true`, negated or extended guard,
  unguarded, a `false` guard in an invariant, text after the default: refused. Accepted (2): notes 4 and 6.
- **The `__wf` framing row** (report 1's issue 4 (d)) [R: 6 mutations, then issue 1]: the real files are clean; a row
  dropped where each application stands once, both rows dropped, another guard: refused. Accepted (2): notes 4 and 6.

## Issues

1. **should fix: the `__wf` framing-row count was weakened** (`scripts/lint_viper.py:8545-8563`, the key
   `(line, conjunct, old or not, application text, guard text)`). The encoder writes one row per occurrence of an
   application in the C contract, whatever its prior: `(c > 0 && c < 0 && g(p) > 3) || g(p) >= 0` gives two rows with
   two priors; `g(p) / 2 + g(p) / 2` gives two rows with one prior; the same for sequence getters and for entry values
   (4 rows for 2 occurrences in 2 states) [R: `AB2/w/w1*.vpr`, `w2`, `w3`, `w4`, `w6`, `w8`, the `__wf` bodies]. The
   only application it writes one row for is the one C application whose Viper shows it twice, as the guard copy and
   the argument copy of `sq_in(X, lo, hi) ? pf(X) : d` [R: `seqb_stack_reverse.vpr:114`, 315-317; I: that this is the
   whole of the three files the rule was fitted to]. The lint's key makes every repeat within a conjunct one row.
   **Demonstration** [R: `AB2/w/w1d_int_only_empty_body.c`, `AB2/lint/m/w1d.drop2/`]: an integer getter only, no
   sequence; the real output is clean under both lints and cerastes reports
   `permission: the contract of f calls nodes_count(p) without holding nodes(p)`; with the second `__wf` row deleted
   (the one whose prior is reachable) the base lint refuses ("has no row `prior ==> false`"), the final lint says
   "1 files clean" (whole lint, token check included), and Silicon verifies the file. The same deletion is accepted for
   the held-instance guard `p == p` and for the three sequence forms [R: `wd.out`, 7 of 7]. The differential did not
   meet it: none of its 137 base programs repeats an application with an equality guard inside one conjunct (every
   framing-row deletion there was refused), and its row pattern skipped the guard `false` [R: 0 of 5329]. The lint-owner's battery names two survivors on this key (`key without text`,
   `key without guard`, `lint-owner/srcmut8.out`) [R]. Suggested: count per occurrence as before, and treat as one
   only the guard copy of a `pure` application's `sq_in(X, ...)` [I: not tried against the corpus].
2. **should fix (small): the value-clause rule is wider than the reader for a length**
   (`scripts/lint_viper.py:5336-5365`: operand kinds are compared by type only). Accepted at all three sites, whole
   lint: `sq_len(pg(link)) < sq_len(pg(link))` and `sq_len(pg(link)) < (-1)` [R: `m/V04_*`, `m/V04b_*`]; a length
   against an integer getter follows from the same lines [I]. The reader refuses all three [R: `AB2/r/r1`, `r14`,
   `r15`; report 1 attack 4 for `< -1`]. The files are self-consistent (body, fold row and assumption agree), so no
   verdict is at stake; record 0074 item 3 says "against an integer constant" and the report says "nothing wider".
3. **should fix (fail closed): the getter-value rule refuses real output of correct programs**
   (`_seq_value_ok` at `:7884`, `_guarded_unit_problem` at `:7827`). Of 95 real programs regenerated with b3, 10 are
   refused, all at the getter's value [R: `AB2/corp/lint.out`]: the nested application as the first argument of
   `sq_cat` (a getter that appends), or inside `sq_take`, `sq_drop`, `sq_at`; a condition on a leaf; arithmetic on a
   leaf; a `bool` payload; a scalar pointee; two leaves under a condition. `g1_snoc`, `g10_nested_cond` and
   `g12_take_tail_lit` verify (my runs, `AB2/p2/*.ver`), `a1_bool_pay` verified in report 1 [R]. No test of the tree
   has these shapes (10304 files clean), so `check.sh` is green; the first such test turns it red.

## Notes

1. `q7s` (a stray null fold, the pair's nullness unknown): two `leak` errors at one line with two texts, the `forperm`
   row on the path where both are not null and the bound row elsewhere. One cause, two true reports [R].
2. The one text, in the state "equal and not null", no longer says that the two may be the same object (the strict
   row's text did); it reads true [R: `t_equal_not_null.c.c23.ver`].
3. The lint requires the presence of no instance row: the combined row, the fold's value row and the `__wf`
   assumption can be deleted [R: `C13`, `C13b`, `C18`, `V15`, `V14`]. Not weakened: the base lint accepts the same
   deletions (193 fold rows, `bd.out`). With the combined rows deleted, Silicon's own exhale fails for
   `equal_not_null` and `one_instance` ("insufficient permission", `AB2/p2/*.sil`), so the tool fails closed [R].
4. Admissions older than Part B that the differential shows unchanged (the base lint accepts each): the prior of a
   `__wf` framing row is not read, `false ==> G` passes (873 mutants; `W05`); a guard that is an equality with another
   identifier of the line (193; `A02b`); a flat chain `(x == a) || (x == b) || (x == c)` [R]. The first matters for
   issue 1: the row count is the only check these rows have.
5. `!(g(p->m) == cerastes_seq_empty(T))` and `!(g(p->m) != ...)` are refused with `predicate` ("a negation"), after
   a consequence error at another getter's line; `?:` gets `sequence` with the general text. Fail closed [R].
6. The explicit `sq_in` row of a `pure` application's sequence argument (in `f__wf`, in a loop invariant) is neither
   required nor range-checked (`W04`, `A09`); the base lint is the same on 6 Part A files [R: `AB2/lint/seqwf.txt`].
7. Deviations 1 and 3 stand in no record (0074 item 19, 0067; `git grep`) [R].
8. The fixture `seqb_pair_three_instances_keep_the_strict_rows.vpr` is the il-analyst's `st2` output, as declared: it
   differs from b3's in two lines (41, 163: the getter the case fix corrected). The other fixtures are byte-identical
   to b3's output or to Audit B's real files, `seq_getter_cell` hand-adapted as declared [R: `cmp`, `AB2/fx`].
9. The lint's test file gained lines only (no expectation edited or removed) [R: `git diff 7deedf9e b7dd6690`].

## Reproduced, and not

- **Reproduced [R]:** the binaries' hashes; the lint's identity across the snapshots; the VIR self-test (0 problems,
  old outputs identical); the regeneration difference (16 files, F3's); the twin's `leak @ L65` in both modes and the
  boundary result of report 10 (`3 * write` in both rows verifies); the two distinct twins; the single error of two of F3's
  programs (`pred_loop_pair_back_edge.c`, `pred_loop_back_edge_two_chunks_dropped.c`); the four pair self-test twins against their `expect:` lines; the base lint's refusal of the three-instance
  row; the reader's refusals of edg-backend report 3 by my own 16 probes.
- **Read, not rerun:** test-mutator reports 9 and 10 (run 3's 242 + 1; the mutation lane's 611 mutants; not `run3.out`
  itself), F3's `pred_loop_pair.c` and `pred_loop_pair_alias.c`, the lint gate over
  `b3/vpr` (10304) and `b3/selftest2` (4384), `test_lint_viper.py` (2161), `test_lint_mutate.py`, `test_viper_tokens.py`.
- **Not determined:** whether a per-occurrence count with the one `sq_in` exception fits every real file (issue 1);
  what would settle it is that rule run over `b3/vpr` and `b3/selftest2`.
- **Not read:** `tests/` and `doc/` beyond the twins named; the lint-owner's batteries' sources.

Runs: 37 verifier runs (at most 4 at once, each batch after a check that no `run_tests.py` or `viper_mutate.py` was
active); the lint work is Python only. Nothing of mine is running. I wrote only under `AB2/` and this file.
