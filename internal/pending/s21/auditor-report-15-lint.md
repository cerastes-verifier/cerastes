# Audit L: the lint of F5 and of record 0087 item 7

**Verdict: BLOCK** (the lint's commit only), on one point with a small repair. No verifier run. The breaks are of Viper text, not C programs, so the base question does not arise. No emitted row was found wrong.

## Blocking
1. **`stated_offset_zero` (scripts/lint_viper.py) exempts a token that the loop need not carry.** It asks only for an invariant `A ==> (.. offset_of(P) == 0 ..)`. On the fixture `siteread_order_after.vpr`, findings:

| break | HEAD | now |
|---|---|---|
| none (right text) | 1 | 0 |
| line 203, `A ==> (acc(loc(block_of(q), (-1)).tok) && ..)`, made `invariant true`: q's token is exempted and not carried, a leak is lost | 1 | **0** |
| a guard without parentheses, `q != null && x ==> x && t == ..` or `x ? true : ..`, the invariant alike: Viper then exempts every token when q is null, or when x holds | 1 | **0** |
| the offset only under an inner `c ==> ..` or `c \|\| ..` | 1 | **0** |

   No other rule catches them. HEAD refused the whole form, the right text too; it accepts the first break where the term has its own `offset_of` or is of the family `replaced`. Record 0065 item 19b binds `kt` for this reason.
   **Repair, as `carried_binding_problem` does:** the whole disjunct is `A && (t == loc(block_of(P), (-1)))`, `A` in its own parentheses; the row's loop has exactly one `A ==> (acc(loc(block_of(P), (-1)).tok) && loc(block_of(P), (-1)).tok)` and one `A ==> (B)` with the offset in `_flatten_and(B)` (`ValueError` refuses), `A` the same text. Tried (`repaired` in repair.py): it accepts all 136 emitted rows that need the family and refuses every break above.
   **Tests:** `StatedExemptionTests` accepts the term beside the offset clause alone, so it pins the gap. Add the token clause, and a mutant class that drops it.

## Should fix
2. **`_carried_read`: a layer of another member may stand alone.** In `second.c` (c23), member 2 read only through `lpb`'s member 0: 0 findings, also where only the invariants change. There L5's "fails closed" does not hold: the atom is off while the leak row still exempts the token. HEAD accepts the same break of the `eob_` form; F3's uncommitted rule refused it.
   Repair: such a layer needs the layer of `A`'s own member on the same line. Tried (own.py): 0 false alarms on all carrying files of L5, L7, r1, r2, r3-st; the mutant is refused.

## Notes
3. The chain of places is sound: each layer reads the same cell and the end is the zero value. A bare default for the whole read (the defect of 2314) passes.
4. Item 7's rule is new, nothing looser. Changes made alike at both places pass (rows dropped, `==> true`, `false ==> ..`, another message): only the must-fail twins cover them. A statement between a kept walk's entry and the `while` passes here; record 0077 item 3's rule refuses it.
5. End values of the ghosts inside an `if` pass; fails closed, Silicon proves both conjuncts.
6. The wider window in `_lint_carried_site`: by reading, it can lose a place and assumes nothing.
7. **The 64 findings are gaps of the lint.** Three programs read (p1_arrdata_make_ok, p2_arrv_ok, p3_arrdata_held_ok): tie, `forall` rows, entry value and retake use one pointer and one guard.
8. The suffix rule agrees with lower.cpp:34278. r4 is not there: not linted.

## Self-tests
They edit Viper and run the whole lint: they test the rule, except in point 1. L7's un-ablated `_carried_read` fix is covered: with the old code one test fails.

## Reproduced / not
Reproduced: the 20 tests of the three new classes; all breaks above. Read only: L5's and L7's sweeps, corpus lints and other ablations. Not checked: unlive.py.
# Audit L2: the repair of the lint

**Verdict: PASS.** Blocking: none. One should-fix. No verifier run.

1. **`stated_offset_zero`: whole.** Same text `A` in the row, the token clause and the offset clause, one of each. All my breaks are findings on 24 emitted r4 rows (24 of 24 for each of 7 breaks; as emitted: 0).
2. **`_carried_read`.**
   - The agent's claim is right: my same-line form passes an invariant whose antecedent keeps the own layer while the token reads through the other one. The new form refuses it. My `second.c` break on the r4 file: 150 findings; only in the invariants 84; only in the temporaries 14.
   - **It lets one thing through that mine refused (should fix).** It takes the length of the own path from `B`, not from `A`. Where `B` is nested deeper, `own_layer` is None and nothing is asked: `v->data` read only through `loc(member(loc(member(lpb, 1), 0), 2), 0)` (`v->in.x`) passes, also only in the invariants. The reverse, `v->in.x` (member 0 of member 1) read only through `v->data` (member 0), passes both forms. Not looser than HEAD, which has no such rule.
   - **Repair:** take the path from `na`: all its trailing `,k),i)` groups, no more than its leading `loc(member(`; ask for that layer only where `held_text` holds the own cell with the field read (an alias into an inner structure has none). Tried (`tight` in tight.py): it refuses both cases and all earlier ones; 0 false alarms on 278 emitted carrying files (r4, L5, L7).
3. **Nothing else is looser.** The new conditions only add refusals; the mutate diff only adds a class. "Before" is the lint I audited and "now" is the tree's, byte for byte.

Reproduced: 23 lint and 7 mutate tests of the changed classes, OK. Read only: the agent's sweeps and the r4 corpus lint. Scripts: auditor-L2/r4.py, second.py, layers.py, tight.py.
