# Audit TL2: re-read of the lint's fixes (snapshot 00658646b8 against b60fd51020; Opus)

**Verdict: BLOCKING, one item (a one-line repair).** B1, S1, S2, S3 and the offset rule hold on every plant of the first report and the near variants tried. B2's closing sentence does not hold for a row without a prior.
`A` = S/auditor-tl2 (programs `A/c`, planted Viper `A/v`, plants `A/p1.py` to `A/p12.py`). Line numbers are of the snapshot's `scripts/lint_viper.py`.

## Blocking
**1. A `permission` row that has no prior is not judged when its consequent names no element slot** (`leaf_framing_row_problem`, the lines `parts = _split_top(text, "==>")` and `conclusion = ...`).
The first top-level `==>` of `assert forall q0 :: { .. } A ==> C` is the quantifier's own, so `conclusion` holds no quantifier, `span in conclusion` is false and the row is skipped.
- The tool writes this form when nothing is owned before the quantifier: `A/c/frst.c` (`REQUIRES(cerastes_forall(x_pos, p, n))`), L54 `assert forall q0 .. ==> false`.
- `false` replaced by `(0 == 0)`, `(p_p__0 == p_p__0)`, `(q0 == q0)` or `(0 <= len(block_of(p_p__0)))`: lint 0 problems each. The same consequents in a row with a prior are refused. A literal `true` is refused (older rule).
- Silicon on the `(0 == 0)` plant (`A/v/frst0_plant.vpr`): the framing row's error is gone; one error is left, the liveness row in the body (L39).
- Item 11: its list does not name this; (5) says the opposite ("Any other conclusion of a `permission` row ... is `false` or a binder-free read's"), as does the lint's docstring. Carrier: none. 0 of the 652 leaf rows in f2's emitted files and `l2-emit` have no prior.
- Repair, tried in memory only: take the whole text where it begins with `forall` (`if len(parts) > 1 and not FORALL_RE.match(text)`). Both plants are refused, `frst.c` and `first.c` stay clean; the corpora were not run. It needs a twin, and a must-fail test with the quantifier first.

## Should fix
**2. What is left of B1: where the antecedent reads EVERY trigger leaf, the first set is the lowering's word.** `A/c/thr2.c` (`(i > 3 && p[i].x > 0 && p[i].y > 0) || p[i].x < 5`, only `q->y` held, `q == p`): the row of the second read of `x` is `==> false`.
With the sets exchanged AND the site `q` (holds `y` only): lint 0, Silicon verifies the whole file (`A/v/thr2_plant.vpr`). With the order kept, the same site is refused, so it takes two faults in one row.
- Item 11's list does not name it. Carrier: none. 54 emitted rows have this shape, none with the consequent `false`.
- I see no rule that closes it from the text. By item 11's own sentence ("a limit without a carrier blocks the commit") it needs a line and a test: "*Of a framing row:* where its antecedent reads every trigger leaf, which of them it frames (the first set's is taken)"; `thr2.c` can be the test (`permission` at the quantifier; I did not run it unplanted).

## Notes
- N1. The older-form exception does let a leaf row through (claim 4): `false` or a site test replaced by a true place test, or by the same test on the root instead of the slot (`block_of(p) == block_of(q) && offset_of(p) == offset_of(q)`). The list names it.
  Carrier `forall_struct_types_unframed.c`: with a true place test Silicon verifies the file, so its `permission` is lost and the test turns red (run). The root-test spelling still fails there (run), so that spelling has no carrier shown.
- N2. A row triggered in both states, framed by the other clause kind: admitted, named in the list. Carrier `forall_struct_old_other_leaf.c` (`keep_unheld`): planted and run, its `permission @ L36` is lost. That function is in W and not in the snapshot: it must be in the commit.

## Covered
- (1) The first report's plants `b_plant`, `b_both`, `e1_plant`, the offset-only, swapped-sides and `len` plants: refused. 34 consequents on one cell row (test dropped, swapped, doubled, against itself, mixed sites, `|| true`, `?:`, nested `==>`): refused, except four place tests that name no slot (N1). 21 plants in the guarded loaded-pointer row (each guard dropped, exchanged, halved, negated, other member or constant; interval ends; count): refused.
- (2) Global structure and global array, 12 plants in each state; loads at nested steps, 8 plants (other formal, path, state, `hv_g`, `hv_e`); a wrong or missing type in `program_start`'s witness: refused.
- (3) Compound counts, scalar: every changed count, offset, shape line and membership test refused, but for the count without parentheses in some `k` rows of a body (same value). For simple counts the base lint and the new one admit and refuse the same mutants (2 functions, one with a loop). 14 plants in two leaf rows: refused.
- S2: a wrong type on the `__wf` head, and on both heads: refused. A missing map is itself a reported problem.
- Legal text: the first report's programs and mine lint clean, except `g1` and `n2` (older rules, as lint-owner2 reports).

## Not covered
The whole corpora, the full suites, `test_lint_mutate.py` and lint-owner2's weakening runs (taken from the report, not rerun); owner2's refused global-pointer and two-load contracts; two-variable quantifiers (my probe did not compile); C++ files; the mutation classes' quality.
6 prover runs, all through `memrun`, one at a time. No process of mine is left.

# Re-check of the repair (12:32 to 12:35 EST; W's `scripts/lint_viper.py`, sha256 86a2bf78211067db; no prover run)

**Verdict: passed. The blocking item is closed.** Plants in `A/p1.py` to `A/p13.py`, run on the snapshot's lint and on W's.
1. **Plants and legal text.** The four consequents on `frst` and the prior-less plant of `p3.py` are refused now. All other verdicts of my plants are the same, so every plant refused before still is. On W's own test file 7 consequents were planted in each of its 5 `false` rows (two have no prior): refused, but for the true place test (N1's limit) and the later atom's range test (the new limit).
   `frst.c`, `first.c` and my other legal files are clean, but for `g1` and `n2` as before (older rules); W's `forall_struct_types_unframed.c` is clean.
2. **Nothing is skipped that was judged.** The change only widens the text searched for the row's own quantifier, from the part after the first `==>` to the whole line. Checked on 10,041 ghost rows (f2's files, `l2-emit`, mine): 0 judged before and not now.
3. **The record.** Both sentences under "Of a framing row" say what the lint does: every trigger leaf read (`other_member_held`), and an atom after the quantifier (`atom_after`). I replanted the second: it lints clean, so the limit is real. That each carrier turns red is `S/carriers-4.md`'s run, which I read and did not repeat.
   The list no longer names a guard's element read; it stands under the refusals of legal text. That is right on two more programs (`A/c/gua.c`, `gua2.c`: guards `gi[1]`, `gs.a[1]`): both refused, fail closed.
- **Open:** lint-owner3's corpora runs and `test_lint_mutate.py` had written nothing to their logs at 12:34, so I confirm neither. I did not run the new twin test.
  The repair cannot change those lint runs: no ghost row in `base/vpr`, `base/st`, `f2/vpr`, `f2/st` or `l2-emit` begins with its quantifier (searched), and the repaired line reads every other row as before.
