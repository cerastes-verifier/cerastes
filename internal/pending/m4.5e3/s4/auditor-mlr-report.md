# Re-read ML-R: the ground line's new form and the lint after Audit ML (M4.5e3 session 4)

Read: `git diff refs/tmp/e3-m2 refs/tmp/e3-m3 -- src`; `S/f2-wt/scripts/lint_viper.py` (blob 12acfe9ad4) against `70400a4066:scripts/lint_viper.py` (blob d2cc051db4). The blob of Audit ML's second half (fedf9b47ab) is not in git;
the late changes were read against `S/lint-owner3/lint_viper.before_msg.py` (12:57, an intermediate state). Probes, plants, scripts: `S/auditor-mlr/`. One Silicon run (the one allowed). `lower3.cpp` below = `src/vir/lower.cpp` at refs/tmp/e3-m3.

## Verdict: 0 BLOCKING, 0 SHOULD-FIX, 6 NOTE

## Sources: hold
- **Always a truth.** `lower.cpp:24999-25012`: both sides are built from one `E block`; the line is `block_of(loc(b, c)) == b`, the first conjunct of `loc_inv` (`src/viper/prelude.cpp:216`), whose trigger `loc(b, i)` the line itself holds. No field, no permission.
- **Well-formed.** `member_first_slot` (17520) admits only a base of member steps over a variable or a global's address, so no heap read can stand in `X`. A pointer read from memory (`none(w->q)`) reaches the row as a temporary: `member(t__0, 1)` (`v/k1.c23.vpr:478`).
- **It hides nothing.** It is an `assert` directly before the row it serves (25014 on); the row is unchanged. `held`/`unheld` are read in `note_member_ground` alone (grep: 17067, 19360, 25005), so the narrower `held` can only add such lines; no read, row or fact depends on it.
- **The narrower `held`.** `count_sibling` (18968) subtracts a disjunct only where its place is `loc(member(Y, k'), 0)` with `k'` another literal than the argument's: by `member_inv` never the same block. Every disjunct it counts was pushed just before, so `ds.size() - siblings` cannot go below 0.
  Not subtracted (so still "held", no line): the same number under another parent (`p->t.a` for `p->u.a`), a formal's range, a cell of another object. There the old internal row beside the user's can remain: fail closed.
- Emitted with `S/frozen/m3` (no prover): il-analyst-l4's `w1 w4 w8 x1 x2 x3 a27m` and the two `unheld` drafts in both modes, and `c/k1.c` (callers through `w->q`, `&w->s`, `v`; a held sibling; one number under two parents). Every ground line read is the truth, over the block of the next row's trigger.

## The lint
**Audit ML's plants, replayed on 12acfe9ad4** (`h1 h4 h6 h7 h11 h13 hm1 hm2 hm5 hm6`): half 1's blocking 1 and points 2 and 4 refused, for both roots; half 2's `l7` plants (bounds dropped, count 5) refused. Clean, as listed: `pres.c` `two` and `lost` (L10), `inloop`'s two flag lines (L2), a test narrowed by a conjunct (L11).
**Ground line** (`r3.py`): `assume`, `inhale`, `exhale`, another block on either side, a variable index, the line in an `f__wf` or before a row with no such trigger: refused. The old `perm` form is refused by reading (17554).
**The prior** (`r2.py`): a framing row's prior with a memory read that is no clause of the loop is refused; a clause of the loop is admitted.
**Duplicate names** (AST, module level and class bodies): one, `WHILE_WORD_RE` (630 and 8228); it is in Commit 5's lint too. `member_chain` is defined once.
**Battery:** `batm.py` over the 15 `testdata/fq/member_*.vpr`: 1,847 plants, 615 clean. Survivors were sorted by class and row kind. None with a wrong slot (`slot+1` 0 of 124) or a ghost's changed root step (0 of 66). The survivors of the member-block classes outside `f__wf`, and the framing-row survivors in `f__wf` whose change lies in the quantifier, were read one by one: none is in a value read. They are
constants of `E`, a disjunct dropped or a test made `true` (fail closed), a sibling cell's test in a chain, an unheld array's trigger (L5), an application's lines (L2), a formal's framing row (note 3). The survivors in priors, and the other classes, were counted and not read.
**Old text:** `dif.py` over 55 texts of Commit 5 (`S/f3-v0/vpr`, 30 with a quantifier in a loop; all 55 honest texts clean): 2,475 plants, 1,024 refused by the new lint, 1,451 clean in both, **0** clean here and refused by Commit 5's lint. The loosenings on old text that I know are by reading and by design: the prior (note 1), a callee's
`a[2]` at a global array, and the tie's parenthesis (Audit ML half 1, point 3).

## NOTE
1. `lint_viper.py:19953` `loop_checked_conjuncts`: the comment at 18449 says "the earlier clauses"; the code admits every `invariant` line of the loop, the row's own clause, a later one and a flag line included (`r2.py`: `136 + flag line` clean; Commit 5 refuses the text). No wrong program verifies by it: the conjunct is itself checked in the same state,
   so where it is false its own row fails; at most the category changes. The older rule for quantified conjuncts admits the same (19971-19973, and says so). Make the comment say it.
2. L2 should say "presence, and the interval": in an application's obligation lines `q < 3` or `q < 5` for `q < 4` lints clean (`r4.py`). Not new: with the old interval test put back they are clean too (`r6.py`). In my probe the backstop held: `c/part.c` (`s.a[3]` never written), both flag lines narrowed to `q < 3`, still fails in Silicon, at the
   `requires` of `pf_last` (`part_p.vpr@132`: the type range of the unwritten element), so for `int` elements another row stands behind. This corrects Audit ML half 2, point 3 ("nothing stands behind them"), which was by reading. An element type without a range fact was not tried.
3. In a FORMAL's scalar framing row a disjunct moved from the member's block to a formal's (`block_of(loc(block_of(p_p__0), 0))`) lints clean. Older: Commit 5 passes the same plant on formals (`r5.py`), and item 11 says that a formal's scalar rows were never judged whole.
4. The ground line's rule reads one exact statement. `.. && false`, `.. || true`, `!=` and a wrong constant `c` are now unread asserts, clean (the older form's rule refused `&& false`); and a ground line over a HELD array is clean (`member_keep`). An assert adds no assumption: at worst an internal error.
   Beside an application's row the line is also the evidence that the dummy may be read (17494), which item 11 lists ("a call's row .. of a callee's clause, that reads the dummy").
5. Legal text refused, older: an overflow row that reads the second of two arrays (`a[i] == b[i] + 1`), for two globals (`c/w1f.c` `g_two`, Commit 5's lint too) and two members (`c/w1g.c`, `p3/w1.c`), clean for two formals; and `reads(p->a)` in an `ensures` whose `requires` holds `reads(*p)` (`c/w1h.c`, Commit 5's lint too). No test has either;
   the first that does turns the lint stage red.
6. Changing the ground line's index constant is not seen (`index9`): the line then loses its use and the internal row can come back.

## Reproduced, and not
Reproduced: the plants above; 12acfe9ad4 is the file's blob; no second `member_chain`; old texts honest in both lints (55 of 55). Not reproduced: the whole suites (`test_lint_viper`, `test_lint_mutate`) on the final file, the 7,866-file corpus, self-test 6,050 / 1,948, il-analyst-l4's Silicon results.
Not covered: c++20 in the battery; conversion rows; a second Silicon run (the honest twin of `part.c`: its `uninitialized` rows are seen in the map alone).
