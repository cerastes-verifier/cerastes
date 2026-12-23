# Audit L (S16 session 1): the lint's change for lane A

Auditor L, 2026-12-22, 20:17 to 20:31 UTC. Read: `git diff bbccc90bde1e^ bbccc90bde1e -- scripts` in `S/audit-l-wt` (the parent's
`lint_viper.py` is byte-identical to `S/base-wt/scripts/lint_viper.py`, and the snapshot's to the s16 worktree's). `S` = `build/s16/s1`,
`A` = `S/audit-l` (all probes and logs), `N` = `S/audit-l-wt/scripts/lint_viper.py`. [R] = output I produced or code I read this session;
[I] = inferred.

## Verdict: BLOCKING (one finding), otherwise passed with should-fix

The two false refusals are fixed without a regression against the base that I could find, and no right text is refused. But
`lint_cover_guards` does not hold what it says: two guards that are `false` where the contract holds, one parenthesis away from
`!(C)`, are accepted, and each makes the must-fail twin `owning_param_nobody_carried_drop` verify. The base accepts them too, so
this is not a regression: it is the new rule not closing what lint-owner report 2 says it closes. The fix is a few lines.

## Findings

**1. BLOCKING. `cover_guard_problems` compares the guard through `norm_viper`, so a regrouped negation passes** (`N`:16771-16772,
the same reading of the cover at 16755-16756). `got` is `norm_viper` of what follows the first `!` of the innermost antecedent,
compared with `norm_viper` of the carried disjuncts; `norm_viper` drops every grouping parenthesis (question 654's hole), and
`under.startswith("!")` does not ask that the `!` negate the whole antecedent. [R]
- `(!(!((p_p__0 == null) && (p_p__0 == res)))) ==> ` in the place of `(!((!(p_p__0 == null)) && (p_p__0 == res))) ==> ` (fully
  parenthesized; it is `p == null && p == res`, false beside the clause's own `res != null`): base clean, **new clean**
  (`A/mut/c7_regrouped_neg.vpr`); on the twin `owning_param_nobody_carried_drop.c.c23.vpr`: new lint clean, **Silicon VERIFIED**
  (`A/sil/drop_c7_regrouped_neg.vpr`, `A/sil.log`; the control reports the leak at L83).
- `(!(!(p_p__0 == null)) && (p_p__0 == res)) ==> ` (one pair of parentheses dropped; the same formula as above): base clean, **new
  clean** (`c5_ungrouped_neg`), **Silicon VERIFIED** on the twin (`drop_c5_ungrouped_neg`).
- By the same code, with two carried disjuncts `!(d0) || (d1)` reads as `!(d0 || d1)` [I, not run on a block guard; run on the
  cells' cover: `A/mut/d5_ungrouped_or.vpr`, new clean].
- What the rule does refuse [R]: dropped, `(C)`, `(false)`, `(!(!(C)))`, the full cover or the other disjunct on the mixed pair
  (`c2 c3 c4 c6 d1 d2 d3 d4`), an exact second copy under the null test or under `(C)` (`c8`, `c11`).
- Fix I would make: `under` must be exactly `!(` group `)` to its end (as `_cover_null_test` asks), and the disjuncts are compared
  as `_exact` text (or `same_viper`), never `norm_viper`; then add `c5`/`c7` as `lint_mutate` classes and as cases of
  `S16CoverGuardTests`.

**2. Should fix. A second block clause that the rule does not read.** The rule reads a block clause only as a bare conjunct
`acc(loc(block_of(P), (-1)).tok)` and finds its carrier by the pointer's text. [R]
- A second copy with the pointer respelled, `... && ((!(P == null)) ==> acc(loc(block_of(loc(member(res, 0), (0)).v_ptr_int),
  (-1)).tok))`: base clean, new clean (`c9`), **Silicon VERIFIED** on the twin (`drop_c9_second_copy_respelled`: the block twice,
  an inconsistent state).
- A second copy inside a conditional, `((C) ? acc(..tok) : true)`: base clean, new clean (`c10`; not run under Silicon).
- `_clause_atoms` returns without a word when `_flatten_and` cannot read a clause (`N`:16716), and `cover_guard_problems` returns
  `[]` when it finds no cover (`N`:16757-16758): an unreadable `ensures` is not judged, where positive identification would
  report it [R, code; no mutant run].
- A bound that would close these: in a method without a body whose output is covered, the number of `.tok)` accessibilities in
  the `ensures` text equals the number of block atoms read, and carriers are matched on a canonical form.

**3. Should fix (low). `_lend_share_sum` identifies a shape, not the emitted form** (`N`:21733-21749, 21766). Refused by the base
(by its false refusal of the whole line) and clean under the new lint, on `share_sum.vpr` lines 73 and 140 [R, `A/mut/s73_*`,
`s140_*`]: `perm(..) + ((none + T0) + T1)` (`_plus`); any condition, `((true) ? amt_0 : none)` (`_cond_true`); a nested arm,
`? (write / 2) : (false) ? amt_1 : none)`, which `LEND_REMNANT_RE` does not see (`_nested_cond`); an amount of no formal, `amt_7`
(`_other_amt`). Still refused: a held group's `(write / 2)` share in either term, a third `- ((..) ? (write / 2) : none)`, `write +`
for `none +`, `-` between the terms. Weight: the base admits exactly these for the ONE-term sum (`A/mut2/one_plus`,
`one_nested_cond`, `one_cond_true`: base clean), the line is a body's assignment that Silicon checks, and the callers see only the
`ensures`; so it is the admission "as wide as the base's for one cover", not "exactly the emitted form". Tightening is cheap (only
after ` - `; the condition `lvloc(block_of(X)) == lvloc(block_of(E))` of the head's own place; no second ` ? ` in a term).

**4. Note. `lint_mutate --base` says nothing on the two files where the admissions are.** A regression is counted only on a file
both lints judge clean; the base refuses `cond_wf.vpr` and `share_sum.vpr` whole, so "regressions 0" there is vacuous, and no
class writes finding 3's mutants.

**5. Note. Thin coverage of the cover rule.** Over lane A's a2 Viper (17,847 files) the rule judges 22 block clauses in 107
bodiless methods with a covered output. The cells' own cover (a base row) is read by no rule: `(!(false)) ==> ` or no guard above
the cells is clean under both lints (`A/mut2/c16`, `c17`), and the block rule then finds no cover and judges nothing. Older than
this diff.

**6. Note.** One change of the null test of a conditional pointer's well-formedness to another condition is judged by neither
lint (`A/mut/e4`: base clean, new clean): the grouping rule counts tokens, and the tokens no longer match. Older than this diff.

## What I reproduced
- `_paren_conditional_args` [R]: the only texts it turns from refused to clean are a conditional pointer's well-formedness in the
  emitter's own grouping (`d0_control`) and the same with the argument's parentheses written (`e3`, the same formula). Four
  regroupings of it are refused by both lints (`e1 e2 e5 e6`). Reading [R]: it only adds parentheses around a whole argument, so
  the text matched is a text of the same formula, and `norm_viper` of both is equal.
- No right text refused [R]: the full new lint over the 80 files of lane A's 40 new tests and the 19 `s16a_*` self-test cases, a2
  Viper (`S/il-analyst-a3/vpr-a1new`, `st`): 99 files, 0 problems (`A/full-new.out`). Rule-level sweep of a2's whole regeneration
  and self-tests (`A/sweep.py`, `A/sweep.out`): 17,847 files, cover problems 0, grouping newly refused 0, 30 clauses the base
  refused now accepted. The lint-owner's own sweep ran on base and a1 Viper, not a2; mine is on a2.
- Older classes [R]: `lint_mutate.py --new .. --base .. --scope contracts --max-per-class 2` on 10 files (the 4 of `testdata/s16`,
  2 lane A tests identical to two of them, 2 held-group lend tests, 2 others): regressions 0; every `lend-*` class 4 of 4 refused,
  every `s16-*` mutant refused under the new lint (`A/lm.out`).
- `scripts/testdata/s16/` [R]: `cond_wf`, `carried`, `uncarried` (`.vpr` and `.map`) are byte-identical to a2's regeneration of
  `owning_cover_mixed_nobody.c`, `owning_param_nobody_carried.c`, `owning_param_nobody_free.c` (C23); `share_sum` to frozen a2's
  (and a1's) output of `S/lint-owner-2/a/p/two.c`, which I regenerated (`A/gen/`).
- The tests [R, read; not run]: each of the three classes has an ablation by `mock.patch` (`_paren_conditional_args`,
  `_lend_share_sum`, `lint_cover_guards`). Their mutants are the literal ones only (finding 1).
- The return rows [R]: `(false)` or `(C)` for `!(C)` in the block row (L110) of `owning_cover_body_carried_freed.c.c23.vpr` is
  clean under both lints (`A/mut2/row_false`, `row_positive`), as the lint-owner says.

## The open point: the return rows
My reading [I]: a rule of a sensible size exists for the case that matters, and it need not rebuild C. In a body the method's own
`ensures` holds the block clause under the same chain (`(!(P == null)) ==> ((!(C)) ==> ..acc(loc(block_of(P), (-1)).tok)..)`,
L42 of the file above), and the rows of that block are the asserts whose consequent names `perm(loc(block_of(P), (-1)).tok)` or
`lvloc(block_of(P))`, each under `(!(P == null)) && (!(C))` (L108-122). The rule: for each block clause of the `ensures` read by
`_clause_atoms`, every such row's antecedent is exactly the conjunction of that clause's chain. It picks the rows by `P`'s text and
reads C from the `ensures`, which Silicon checks against the body. It does not cover the case the lint-owner names (every term
carries, the contract states `true`, and there is no row to find): that stays with the twin. So: the twin and `viper_mutate.py`
carry it today, which is what the lint-owner reports record 0067 allows for assert rows (I did not read 0067); a consistency rule
"rows under the chain of their `ensures` clause" is about 30 lines if you want one, and it would need finding 1's exact
comparison first. Not determined: why the postcondition alone does not catch the freed block in that twin; reading the row's
consequent against the `ensures` in `lower.cpp` would settle it.

## Not checked
- `test_lint_viper.py` and `test_lint_mutate.py` were not run (1710 s and 331 s: outside the box); the lint-owner's counts stand
  unreproduced.
- The full lint over all 12,910 a2 files (only the three changed rules at rule level, and the full lint on 99 files).
- S11's battery as such; C++20 forms of the four test files; `lint_mutate` without `--max-per-class`.
- Whether the emitter can write a carrier under a guard that is no null test (the rule then judges nothing, and a test pins that:
  `test_only_a_clause_with_a_carrier_is_judged`). Not determined; `closure_cover` in `lower.cpp` or one probe with a guarded
  `owns` would settle it.
- Records 0055 item 3 and 0067 were not read; the rule was judged against its own docstring and the briefing.

Runs: 4 Silicon runs under `lane-b.slot` (limit 5), one at a time; 2 no-Silicon regenerations with frozen a1 and a2. Nothing
written outside `S/audit-l/` and this report. No process of mine is left.

## Addendum (20:31 UTC): the carriers the rule sees, measured on a2's Viper [R]
`A/near.py`, `A/near2.py` over the same 17,847 files: 83 bodiless methods with a cover and a block token; 83 block clauses of a
pointer read from `res`: 22 judged, 61 not judged (no carrier found). Of the 61, none has a block clause of the substituted
pointer under a chain that is not null tests only, and only 4 stand under any guard that is no plain null test, all four the C23
result test `!(((res == null) ? 1 : 0) != 0)` (`owning_field_get_bodiless.c` and three others), which is no cover. So in today's
emitted text no `!(C)` above a block clause goes unjudged, and no carrier is missed for its chain. Two limits follow: no emitted
clause has two or more carried disjuncts (the set comparison of several disjuncts runs on no real text), and
`_cover_null_test` does not read the C23 form of a null test, so a carrier under it would not be seen (none exists today).
A carrier through a chain of two fields was not probed.
