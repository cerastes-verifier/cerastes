# Audit ML, first half: the lint of Commit 5 (`git show 70400a4066:scripts/lint_viper.py`, blob d2cc051db4), the block `GB_g()` as a root

Verdict: 1 BLOCKING, 3 SHOULD-FIX, 4 NOTE. No verdict looser than the base's was found on old text. One Silicon run (the allowed one). Probes and plants: `S/auditor-ml/` (`p/`, `plant/`, `h*.py`, `bat.py`, `dif.py`).

## BLOCKING
1. **A framing row that stands behind an application is not judged.** `lint_viper.py:19495`: a line of `f__wf` that holds an `hva_` ghost goes to `hva_line_problem` (23673), which asks `wf_assert_verdict` alone, then `continue`: neither
   `block_framing_row_problem` (18881) nor `leaf_framing_row_problem` runs. The form is `reads(g) && first(g, 4) > 0 && forall(pos, g, 5)` (`p/hv.c` `past`, `hv.vpr:174`).
   Lint clean there: the disjunct without its interval, against `GB_h()`, `loc(..) == loc(..)`, `0 <= offset_of(..)`. The same four plants are refused where the quantifier stands before the application (`hv.vpr:192`).
   Silicon (`plant/run_all.vpr`): the honest twin `a_h` gives `permission @ L28`, the planted `a_p` has no `permission` row (its L34): the wrong contract is accepted.
   Not on item 11's list. No carrier: of 771 emitted files that hold both ghosts, one has a quantified row behind an application, over a formal (`forall_global_contract_formal_wrong`).
   For a LEAF the hole is older (Part F1a): base and new lint both pass `runb_b`, and `b_p` loses `permission @ L46` where `b_h` gives `@ L40`.
   Tried in a private copy (`trial-fix.diff`, first hunk): run the two framing rules after `hva_line_problem`. It refuses all of these plants; 114 corpus files (those with the shape's parts or a `GB_` trigger) stay clean. Owed with it: a twin, and a must-fail test of that shape.
   `S/f2-wt/scripts/lint_viper.py:20202` has the same dispatch.

## SHOULD-FIX
2. **The rule "a read chain over `g`'s slot holds `g`'s own test" looks at the line, not at the read** (`_own_block_test_problem`, 19540, test at 19551). Two reads of one slot (`old(a[i]) <= a[i]`, `a[i].x <= a[i].y`): the own test of either one swapped for
   `GB_h()` lints clean, in both orders; a read under `old(..)` is not looked at at all (`p/olds.c`: its only read's test swapped, clean). A test narrowed by a conjunct (`&& (q0 != 1)`) or negated is clean too.
   Silicon: `c_h` (writes 1 over 5 under `old(a[i]) <= a[i]`) gives `postcondition @ L56`; `c_p`, planted alike in its `ensures` and return row, verifies: a wrong program.
   Not BLOCKING: the record's older general limit covers it ("that a read stands behind its own membership and is not its dummy"), and the base passes the same plants over a formal. But the new paragraph names only call, return and conversion rows, so it reads as if contracts were covered.
   Either count one own test per chain (second hunk; refuses the swaps, not the narrowings) or name `requires` and `ensures` in the limit, with a carrier.
3. **Legal text refused:** `forall(le2, p, g, 4)`, first class a formal, second a global (`p/mix.c` `pg`, `mix.vpr:62`): the tie `q1 == (q0 - offset_of(p))` loses its parentheses before the match at 17706. The other order passes. The tool accepts the program; no test has it, so
   the first one that does turns the lint stage red. Third hunk: clean. Add both orders as a twin.
4. **An application's site over a global block one slot too wide** (`.. + 4) <= (offset_of(loc(GB_g(), 0)) + 5)`, `app_site_plus5`) lints clean. The base passes it over a formal; but the paragraph says "nothing narrower or wider" and does not list it.
   By reading, its carrier is `pure_global_contract_wrong.c` `past` (`permission @ L48`); not run. List it, or read this form in `block_site_bounds_problem`.

## NOTE
5. A parameter whose C name holds `__GB_` (`a__GB_b`) is taken for a block by `block_class` (`"__GB_" in ghost_base(g)`): legal text refused (`idx.vpr:289`). Fails closed.
6. A tie whose index divides (`100 / g[i / 2]`, `c_udiv`) is refused, over a formal on the base too (`idxf.vpr:96`). Fails closed, older.
7. A fact over a ghost name that no domain declares (`hvq_.._GB_h__1_pre` in a method without it) is not classified and lints clean; by reading, Silicon refuses the undeclared function.
8. "314 mutants of the new files, none lints clean": the nine `fq-block-*` classes over the nine `testdata/fq/block_*.vpr` of the commit give 461 for me, none clean. The claim holds, the count in "As built" does not match. The battery also prints
   "31 ROWS NOT READ: the battery misses them" (563 rows present, 532 attributed to a method); I did not look into which.

## What held
- 7,411 single plants by script over 13 new texts (blocks, ghosts, counts, slots, binders, states, sets, tests, operands; the 1,584 of the third set ran on the trial fix) and about 60 by hand. Survivors that I sorted are items 1, 2 and 4, narrower rows (they fail closed), or listed limits (operators and constants of `E`,
  an `old` dropped, a clause dropped, the trigger's state of a framing row). I read the survivors by class and sampled `rel`, `drop-*` and `dummy`; I did not read each one.
- Refused, each by hand: a keep fact under `owns(g)`, without its bounds, over one slot more, across leaves, in ground form; a fact between two applications or an application and a ghost; a narrower type range; fact (c) between a formal and a global and between two globals, guarded or not; `len(GB_g())` changed; a lemma's `ga_g` bound to another block or slot.
- **Old text (point 3):** 2,720 plants over 30 old texts (loops, applications, leaves, globals; 2 of them my formal twins): 1,121 refused by the new lint, 1,599 clean in both, 0 clean in the new and refused by the base. The one loosening I saw is the intended one (a loop's prior that names an earlier clause beside an application).
- The carriers' table: every row it names stands in the `expect` lines of its test. I did not repeat the carriers' plants.

## Not covered
- Function-pointer conversion rows; c++20 text; lint clean of the whole baseline.

---

# Audit ML, second half: the lint of Commit 6 (`S/f2-wt/scripts/lint_viper.py`, blob fedf9b47ab; the file is now 18e9eda45c, which differs in the words of one message) against Commit 5's

Verdict: 3 BLOCKING (each a limit without a carrier or off the list, none a wrong verdict of the tool), 2 SHOULD-FIX, 3 NOTE. No Silicon run in this half: the one run allowed was used in the first. "Loses its row" below is by reading. Probes: `S/auditor-ml/pm/`, plants `hm*.py`, `batm.py`, `difm.py`, `drops.py`.
Points 1 to 4 of the first half are closed for both roots: every plant of `h1`, `h4`, `h6`, `h7`, `h11`, the swap of `h13`, and the member twins (`pm/hvm.c`) are refused; `mix.vpr` is clean. A test for point 1 exists (`forall_global_contract_behind_application.c`).

## BLOCKING
1. **The presence rule closes only the case of one row for one ghost; the state file says it closes the limit.** `lint_block_framing_presence` asks one framing row for each ghost FUNCTION of the method. Clean when dropped (`pm/pres.c`, `hm1.py`, c23 and c++20):
   the second clause's row of `forall(nn, p->a, 4) && forall(nn, p->a, 5)` (the only row that reports the 5), and in `ENSURES(forall(grew, p->a, 4))` without an atom the `==> false` row of the current read (the `old` read's row has both ghosts in its triggers). In `pm/twop.c` any one of ten rows can go.
   A lowering that writes one row for each ghost makes this very fault. Keep "a framing row dropped" on item 11's list, as: where another row of the method names the same ghost. Carrier: `pm/pres.c` `two` and `lost`. I found no Commit 6 test with this shape.
2. **L3 and L7 have no carrier, and a member array is judged less than a global one.** In a FORMAL's framing row (`pm/l7.c`: `same(q, p->a) && forall(nn, q, 5)`) the disjunct over `p->a` without its bounds lints clean, and so does one with the count 5 for 4 (over `GB_g()` that is refused).
   No emitted Commit 6 test has a `permission` row expected at a formal's class with a member disjunct. Cause: `_member_verdicts` skips a line whose triggers name no member array (`if not binders: continue`).
   Tried (`trial-fix-2.diff`): run `member_test_problem` on every quantifier line that tests such a block. Both plants are refused, and all 123 files with that text (m1-v0, the new tests) stay clean. Or take `pm/l7.c` as the carrier and name L7 wider than for a global.
3. **L2 has no carrier.** `pm/appu.c` `inloop`: an application in a loop invariant over `s.a`, never written. Its two `uninitialized` rows (lines 109, 116) dropped together lint clean, and nothing stands behind them: `pf_last` requires permission to `.v_int` alone. The two member tests that expect `uninitialized` hold a quantifier, not an application;
   `pure_loop_local_unwritten.c` is over a local array. Carrier: `inloop`. (In a `check` the first application's flag row is asked.)

## SHOULD-FIX
4. **Legal text refused in c++20:** a quantifier's function that writes its range as a condition, `(0 <= i && i < n) ? a[i] >= 0 : true`, in an invariant over a member array (`pm/tern.c`, `pm/forms.c`). `_is_application_obligation` takes the program's own flag and bound lines for an application's, by the plain interval, and skips them;
   the clause then "has no flag line". c23 is clean. With that function off, both texts are clean. Tell the two apart by the map's message (`calls ..`), not by the interval.
5. **L1, a call's row:** the category changes and Silicon's own check stands behind it, as for a global; but every call row over a member array in `forall_member_contract_wrong.c` has a clause false of the dummy (`pos_at`), so no C must-fail turns red. Add the twin of `forall_global_contract_chain_wrong.c`. L1's `check` half is moot for a quantifier: a `check` reads the element bare.

## NOTE
6. The ground line hides nothing: it is an `assert` of a truth. `inhale`, another block, the `d_` field, `&& false` are refused; `> none` lints clean (an assertion all the same). It is also the lint's evidence that a block is unheld (`unheld_member_block`): with it an application's clause may read the dummy in an `assert` row; Silicon's own precondition stands behind.
7. A test narrowed by a further conjunct is still clean, over both roots (the older general limit, as the state file says).
8. L4, L8 and L9 have carriers in `carriers-f2.md`. L5 and L6: I agree that no verdict depends on them, by reading.

## What held
- **Leaf against member slot (b):** `loc(member(loc(GB_gv(), q0), 0), 0)` written `loc(member(loc(GB_gv(), 0), 0), q0)`, and back, line by line and everywhere: refused. Ghost names as a leaf, a formal, another member, one step more: refused. `p->a[0]` read for `p->a[i]`: refused in contracts, clean in a call or return row (L1).
- **Facts:** (c) between every pair of `g`, `p->a`, `p->b`, `q->a` and a formal, and one guarded: refused. (d) under `owns(*p)` and in ground form: refused.
- **Loops and `check`s:** in `pm/lp.c` and `pm/twop.c` (two clauses, two arrays) every framing, bound and flag row dropped alone is refused.
- **Battery:** 3,522 plants over 18 texts. No plant with a wrong slot (`q + 1`) or a changed root step or base in a ghost's name survives. Of 1,280 plants that change a member block's step or base in the text, 154 survive, none in a value read and one in a trigger (an application's bound line in a loop, L2); the others are in tests of other cells, in priors and in an application's own rows. I sorted the other survivors by class and sampled them; I did not read each one. Those I read are the points above, `E`'s constants, or a prior made false in another spelling (listed).
- **Legal text:** 77 files (the new tests in c23, `fqa_*`, il-analyst-l4's texts with the ground line) lint clean.
- **Old text:** 1,760 plants over 22 texts (loops, leaves, applications, globals): 952 refused, 808 clean in both, none clean here and refused by Commit 5's lint. One loosening by design, seen by reading: a loop's framing row may stand under a prior that reads memory where that is word for word a clause of the loop.

## Not covered
Conversion rows over a member array; the plants on c++20 text but for `hm1.py`; the whole baseline; `carriers-f2.md`'s plants were not re-linted.
