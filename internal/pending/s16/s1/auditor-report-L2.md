# Audit L, second round (S16 session 1): the lint's fixes and the routing rule

Auditor L2, 2026-12-22, 21:19 to 21:40 UTC. Read: `git diff bbccc90bde1e 7dcb1bcd465b -- scripts` in `S/audit-l2-wt`. `S` = `build/s16/s1`,
`A` = `S/audit-l2` (every probe, script and log), `N` = `S/audit-l2-wt/scripts/lint_viper.py` (sha256 6d2a016ce8fb, the same as the s16
worktree's file and `S/lint-owner-3/part1.sha256`), base = `S/base-wt/scripts/lint_viper.py`. [R] = output I produced or code I read this
session; [I] = inferred.

## Verdict: BLOCKING (one finding, in the new rule), otherwise passed with should-fix

Round 1's findings 1 to 3 are closed for every text I could write against them, no right text is refused, and the new rule refuses the
first build's texts. But `lint_routed_reads` judges a routed read only when its chain is itself a conditional: a read whose chain is one
leaf is skipped without a word, and with such a text a wrong program verifies. The fix is about ten lines and refuses no emitted text
(measured). Blocking list: finding 1 only.

## Findings

**1. BLOCKING. A routed read whose then-arm is not a conditional is never judged** (`N`:16953, `head is None` -> `continue`; the marking at
16957 needs a conditional too). The docstring says COND names "exactly the chain's leaves"; for a chain of one leaf nothing is compared.
With `SA` = `loc(member(p_s__1, 0), 0)`, `SB` = `loc(member(p_s__1, 1), 0)`, `LEAF` = `(!(p_s__1 == null)) && ((res == SA) || (res == SB))`,
`CELL` = `(!(p_p__0 == null)) && (p_p__0 == res)`, the lowering's read (`testdata/s16/route_cell.vpr` line 56) is
`((LEAF) ? ((res == SA) ? SA.v_int : SB.v_int) : res.v_int) == 5`. [R]
- `((LEAF) ? SB.v_int : res.v_int) == 5` (the chain collapsed to its last leaf, one edit; where `res == SA` it states a fact of the other
  leaf): base clean, **new clean** (`A/rmut/r3_collapsed_last`, full lint). On a2's own Viper of a wrong program (`A/p/collapsed.c`:
  `cover_read_nobody_cell_wrong.c` with `if (q == &v.a) CERASTES_CHECK(v.b == 5)`; regenerated with frozen a2, no Silicon):
  the control reports the check (vpr L130), the mutant is lint clean and **Silicon VERIFIED** (`A/sil/collapsed_control.vpr`,
  `collapsed_r3.vpr`, `A/sil.log`).
- `(((CELL) || (LEAF)) ? SB.v_int : res.v_int) == 5` (the first build's own defect, question 792's form, over a one-leaf chain): new
  clean (`r3c`). Also clean: the first leaf (`r3b`), the else-arm `(res.v_int + 0)` (`r25`), a wrong chain inside `(0 + (..))` (`r30`),
  and at unit level `((true) ? SB.v_int : res.v_int)`: `routed_read_problems` returns no problem for each.
- Why it weighs: the position is assumed (a method without a body); no `lint_mutate` class changes the chain (the three `s16-route-*`
  classes change COND only); `S16RoutedReadTests` has no one-leaf case; and of the lane's tests with a value fact of `*r` that I read
  (`cover_read_nobody_cell`, `_two_structs`, their `_wrong` twins, `owning_param_nobody_route_member_free`) every one tests the cell's
  branch `q == &c` only, where the collapsed read gives the right answer, so neither a must-fail nor a must-verify test notices [R, grep;
  the pointer-valued `*_route*` tests were not analysed]. Today's lowering writes no one-leaf chain (Audit A2, note 4), so the hole is a
  mutant's and a later build's (one-leaf routing "with `by_leaf`" is named there as sound and not built).
- Fix I would make: a conditional of an `ensures` whose else-arm is `res.v_F` and whose then-arm reads a leaf cell (`L.v_F`, or holds
  one) is a routed read; the existing loop then reads a chain of no link, and COND must name exactly that leaf and equal the cover's leaf
  disjuncts. Measured on the assembled tree and a2's self-tests (`A/chains.py`): conditionals `X ? <leaf read, no conditional> : res.v_F`
  in an `ensures`: 0 of 716 + 162 routed reads, so no emitted text is refused. Then a class `s16-route-chain` (a link dropped) and the
  pair `A/p/collapsed.c` with its right twin (`CERASTES_CHECK(v.a == 5)`) as tests.
- Out of a text rule's reach, for the record: `((CELL) ? SB.v_int : ((LEAF) ? <chain> : res.v_int))` (`r26`) and a plain `SB.v_int == 5`
  (`r14`) are clean, and a user can write both; only a test with a check in a leaf's branch carries them.

**2. Should fix. The cover rule reads only the innermost antecedent; the null test above `!(C)` is free** (`N`:16855). With
`P` = `loc(member(res, 0), 0).v_ptr_int`, in `carried.vpr` line 41 the chain is `(!(P == null)) ==> ((!(C)) ==> (..acc(..tok)..))`. [R]
- `(false) ==> ((!(C)) ==> ..` : base clean, round 1 clean, **new clean** (`A/mut/g1`, full lint); on the twin
  `owning_param_nobody_carried_drop` (Audit L's `drop_control.vpr`, which reports the leak at L83 in Audit L's run, not repeated):
  **Silicon VERIFIED** (`A/sil/drop_g1_false_at_nulltest.vpr`). One edit, the outcome round 1's finding 1 was about.
- Also clean under all three: `(C) ==> ((!(C)) ==>`, `((!(P == null)) && false) ==>`, `((!(P == null)) && (C)) ==>`, `(P == null) ==>`,
  another pointer's null test (`g2` to `g6`).
- Weight: not this diff's and not the rule's claim. The null test above a block clause is read by no rule for any clause: `(false)` for
  it in `uncarried.vpr` line 47 is clean under both lints (`A/umut/u1`). But for a carried clause the rule can close it in three lines: the
  chain is exactly (the null test of the clause's own pointer, `!(C)`). In the assembled tree all 12 carried clauses have that chain
  (`A/chains.py`; 4 of them with a routed pointer, whose null test prints the pointer in parentheses).

**3. Should fix. The two-edit mutant c12 is a hole, not a carrier that is rightly none** (`N`:16834, 16725). The carrier is recognized by
the spelling `!(X == null)` of every antecedent above it. Respelled `(X != null) ==>` it is the same formula and still hands the block
over where the cover holds; the rule then finds no carrier and judges nothing, and with the guard `(false)` the twin **verifies** under
Silicon (`A/sil/drop_c12_carrier_hidden_false.vpr`; base clean, new clean). Same with the carrier's outer guard respelled (`c12d`) and
with `null == X` (`c12e`); extra parentheses are seen through (`c12c` refused). It takes two edits in two clauses that two different
parts of the lowering write, so I do not rate it blocking. The closure is free today: a block clause of a covering place's pointer (`P`
with `res` turned into a term's `E`) under a chain that is not null tests only is refused as unreadable; in the assembled tree 0 of 12
such clauses stand under any other chain (`A/chains.py`).

**4. Note (the question "can a wrong cover and a wrong COND agree"): yes; the cover is the base of both rules and nothing reads it.**
- The deviation is right as built: with the advisor's wording 10 right a2 clauses are refused, and the cover is the only text in the
  method that says whether a parameter's leaf term has a guard. It is stricter than the wording on one side (COND holds every leaf
  term of the cover) and looser on the other (an unguarded term of a parameter is admitted when the cover has it unguarded).
- Clean, both wrong the same way [R]: the null test dropped from the cover and from COND (`A/rmut/r8`; [I] fail closed where `s` may be
  null: the `ensures` then reads a cell the method does not hold; not run); the cell's term dropped from the cover with COND right
  (`r22`: the caller receives the cell twice); the cover turned into `!(false)` or `(C)` with the block guard `(false)` (`A/mut/h2`,
  `h3`: `cover_guard_problems` returns at 16813 when it finds no cover). These are Audit L's finding 5 (older); the routing rule now
  rests on the same unread text. A rule that reads the cover against the method's own parameter clauses would pin both; not built, a
  line for `internal/notes/m4.8.md` if none is there.

**5. Note. Finding 2's rule reads pointers from `res` only.** A second block clause of the PARAMETER's pointer (the carrier stated
twice, under its null test or under `(C)`) is clean under both lints (`A/smut/s5`, `s6`, `s10`): the `seen` test stands after the `res`
filter (`N`:16840, 16846). The block twice is the same inconsistent state as round 1's c9. Older, and one line to move.

**6. Note (low). Finding 3: each term's form is read, not that the terms are the method's own.** Refused by the base (with the whole
line) and clean now, `share_sum.vpr` lines 73 and 140 (`A/smut/q73_*`, `q140_*`): a guard `(false) && (E)`, the condition
`lvloc(block_of(res)) == lvloc(block_of(res))`, the two amounts swapped, one term twice, a third term, the other structure's place
under this amount. Refused: a negated condition, `!=`. The line is a body's assignment that Silicon checks (Audit L's weight stands).

**7. Note [I].** `_route_leaf_root` and `_cover_place` match with an unbalanced `.+`: a text that begins `loc(member(` and ends
`, k), i)` is read as one leaf whatever stands between. I found no clean wrong mutant through it (COND's names must then equal it).

## The briefing's five items
1. **Finding 1: closed** [R]. `c5`, `c7` refused (base clean, round 1 clean). My variants on the guard (`A/mut/f*`, three lints): refused
   are the wrong De Morgan form, `!((C) && false)`, `!((C) || true)`, `(!(C)) && false`, `&&` turned `||`, a double negation of the first
   conjunct, another pointer, `<==> true`, a conditional guard, and also four texts of the same formula in another spelling (the null test
   `!= null`, the right De Morgan form, the equality swapped, `(C) ? false : true`). Clean: extra parentheses only (`f1`, `f9`/`c7b`),
   the same formula. c12: finding 3 above.
2. **Findings 2 and 3: closed as reported** [R]. Round 1's `c8` to `c11`, `d1` to `d5`, every `s73`/`s140` mutant but `term_dropped`:
   refused. Mine (`A/smut/s*`): a second clause on its own line, with a conditional pointer, `wildcard`, an equal pointer
   `loc(block_of(P), offset_of(P))`, inside `let`, inside `forall`, `[.., true]`, `0 * 1`, an unparenthesized mix: refused. Residue:
   findings 5 and 6.
3. **The new rule** [R]. Refused: the four `_first` texts and 22 reads of a1's 80 files (`S/il-analyst-a3/vpr-a1new`; the advisor's file
   `cover_read_nobody_cell_wrong.c.c23.vpr` refused there, clean in a2's); a leaf missing from COND; the cell's term added, alone, inside
   the leaves, written `res == p`; another structure's null test; the null test dropped from COND only; `true`, `|| true`, `&& false`, a
   negation; arms swapped, a link on another leaf, a leaf twice, `+ 0`, the inner equality swapped, the else-arm a leaf or `(res)`, the
   chain alone, the outer arms swapped. Clean and right: the chain in another order (`r9`). Clean and wrong: finding 1; finding 4.
4. **No right text refused** [R]. Rule level (cover, routing, grouping, share sums; `A/sweep.py`, `A/sweep.out`) over every file that
   holds a routed read, a covered output or a share sum: a2 suite 114 of 12,910 and self-tests 23 of 4,857, ab1 self-tests 23 of 4,867,
   the assembled tree 153 of 17,819, b1 34 of 12,830, c2 34 of 12,866, base 34 of 12,830: 0 problems. The FULL new lint on the same
   369 suite files (`A/full-new.tsv`): 0 refused.
5. **Tests** [R]. Read: each new case has an ablation by `mock.patch` (`_cover_negated`, `_cover_key`, `lint_cover_guards`,
   `lint_routed_reads`, `_route_cover`, `_lend_share_sum`). Run: the four S16 classes only (`S16CoverGuardTests`, `S16RoutedReadTests`,
   `S16ReturnShareSumTests`, `test_lint_mutate.S16ClassTests`): 18 tests, OK, 31 s (`A/unit.out`). `lint_mutate`: see the last section.

## Not checked
- `test_lint_viper.py` and `test_lint_mutate.py` whole (2625 and 104 tests, 1416 s and 305 s by the lint-owner): his counts stand
  unreproduced; I ran 18 tests.
- The full lint over all files of any tree (369 selected files only); b1's, c2's and c3's self-test trees; C++20 forms of my mutants.
- `r8` under Silicon (the fail-closed reading is inferred); whether a pointer-valued `*_route*` test notices a collapsed chain.
- Records 0055, 0054 and 0067 were not read: the rules were judged against their docstrings, the briefing and advisor report 3.
- A routed read of a flag cell (`res.d_F`) is not read by the rule (`ROUTE_FIELD_RE` asks `v_`); none is emitted (0 `: res.d_` in the
  assembled tree and a2's self-tests), so not probed.

Runs: 4 Silicon runs under `lane-b.slot`, one at a time (3 to 4 s each); one no-Silicon regeneration with frozen a2. A first batch of
four exited before starting Java (`CERASTES_JAVA` not set) and ran nothing. Nothing written outside `S/audit-l2/`, this report and
`S/auditor-l2-state.md`. No process of mine is left.

## `lint_mutate`: no regression [R]
`lint_mutate.py --new S/audit-l2-wt/scripts --base S/base-wt/scripts --scope contracts --max-per-class 2 --jobs 1 S/lint-owner-3/lm`
(the lint-owner's 15 files; 174 s; `A/lm.out`): **regressions 0, clean mutants of expected classes 0**. Every `s16-*` class has 0 clean
mutants under the new lint (`s16-cover-ungrouped` 2 of 2 and `-regrouped` 2 of 2 refused, both clean under the base; `s16-second-*`
5 of 5 each; `s16-share-form` 4 of 4; `s16-route-cell` 6 of 6, `-leaf` 16 of 16, `-null-test` 3 of 3); every `lend-*` class 4 of 4
refused. The generic classes' counts differ from `S/lint-owner-3/lm.out` (`ensures-false` 12 clean of 28 against 14): the sample is
seeded by the file's path as given (`lint_mutate.py`:2541) and I gave the directory by its absolute path; not chased further.
Round 1's note 4 still holds: a regression is counted only on a file both lints judge clean, and no class changes the chain of a
routed read (finding 1).
