# Audit L (Opus): the scoped re-read for Audit P's B1, before Commit 1L — M4.8 session 1

Scope: `git diff HEAD -- scripts/{lint_viper,lint_mutate,test_lint_viper,test_lint_mutate}.py` (HEAD efde8c268a) and `S/tools/unorder.py` (byte-equal to HEAD's copy).
My tools: `S/audit-L/{harness,part2..part7,polarity2}.py`; mutants `mut/`, hand-made texts `hand/`, programs `probes/` with both builds' `.vpr` and `.out`.

## Verdict
**B1 is closed. BLOCKING: none.** Both of Audit P's mutants are refused by both tools, and no form of B1's shape that I made (7,066 mutants of p1's own 52 + 17 files, and the hand-made texts) passes both.
What both tools still accept is one exchange only: a statement of C's order written with today's meaning, or the reverse (S3, N1). Three should-fix, all on the lint.

## BLOCKING
None.

## SHOULD-FIX
**S1. The rule refuses right text: an ordering in an index of code** (`scripts/lint_viper.py`, `_OrderWalk.walk`, `inner = "an index"`). `arr[a < b] = 3;` is accepted C, and cerastes emits `loc(block_of(arr), offset_of(arr) + ((C's order) ? 1 : 0))`.
- `probes/i1.c`, `probes/i2.c` (also `f(arr + (a < b))`, `&arr[a < b]`, `loc[a < b]`): **verified on base and on p2**. The new lint: 1 and 33 problems, all "an ordering of two pointers in an index"; on the base's text of the same programs it is clean. `probes/r1.c` (lowering only): 16.
- Fails closed, and only for us: the first test or page example with such a line turns the Viper lint red. The record refuses an ordering in an index of an *annotation*, not of code. The docstring says "never ... an index" too.
- Fix: keep the place for clauses (`requires`, `ensures`, `invariant`) and drop it for a method's body. The place "a permission" must go with it (`assert perm(loc(.., <order>)..)`, `acc(loc(.., <order>)..)`): with only the index lifted, i2 keeps 12 problems and r1 keeps 4 (`part7.py`). Add both programs' lines as an accepted case.

**S2. A row's guard is read without its sign** (`_order_row` strips `!`; `_lint_order_method` asks only that the atom occurs in the use's line). `probes/g1.c`, `g_pol`: `r = c && a < b; r = c || a < b;` with `requires c == 0` and two unrelated objects: a wrong program, reported on both builds.
- In p2's own text the rows are l. 51 `assert (c != 0) ==> T` and l. 55 `assert (!(c != 0)) ==> T`. **With l. 55 dropped the whole lint is CLEAN:** l. 51 counts as the row of l. 56, although it says nothing where `c == 0`. The second comparison would then go unreported.
- The same by hand (`hand/flow_guard_*.vpr`): one row with its guard negated, or behind `false ==>` where the line holds a `false`, is accepted.
- Not blocking: `unorder.py` refuses all of it (the text is not the base's), nothing emits it, and the base's lint has no rule for these rows at all. The lint owner's report discloses the weak check, not that a dropped row passes through it.
- Fix: keep the sign, and compare it with the use's position in the line (right of `g &&` or then-arm: `g`; right of `g ||` or else-arm: `!g`). `lint_mutate` needs a class for it: `rank-one-dropped` drops every row of the pair in the method, so it can never show this.

**S3. A negated statement written with today's meaning passes both tools; for negations the lint could refuse it.** Of the 101 C's-order statements, 65 written as `(nulls && one block) && (offsets)` pass both (28 fail in both, because `rank` is then declared and unused; 8 fail in the lint alone, by the accident of note 8).
- What it would let through: `probes/n1.c`, `check(!(&s.x < &s.y))`: **base verifies it** (wrong, the reason for the record), p2 reports it. The base's text of it is clean under the new lint and "identical" for `unorder.py`.
- Not blocking: it is the base's own emission, Audit P named the limit under B1 ("not fixable by text"), and neither the record nor the docstring claims it. What holds 1c is the tests and lower.cpp's backstop.
- But part of it is fixable: in p1's tree (890 files with such a statement) **none stands under a `!`**; in the base's tree 12 do (`polarity2.py`). A rule "today's meaning never stands under a negation" refuses nothing right today and catches this slip. A positive `check` stays undecidable by text.

## NOTES
1. **The reverse exchange, S written as C, also passes both** (string results, `requires`, `ensures`: 4 files, `part3.py`). By reading, no unsoundness: one contract text serves both sides, and C's order only says less. For a string result, siblings compare strictly, so `s <= r && r <= s + n` cannot hold across two members, and `rank` proves nothing.
2. **One shape passes `unorder.py` and is held by the lint alone:** two comparisons of the same two in one method, the first with C's row and a plain value, the second with the one-block row and C's value (`pair_check` counts rows, not places). The lint refuses the first value. No such text in the 52 + 17.
3. `unorder.py` refuses right text: a guarded row, a discarded comparison, two values behind one row (`probes/r1.c`). Fail closed, and the record's proof is not touched (0 failed there); a later whole-tree proof over such a test will need the tool widened.
4. Lint alone, all refused by `unorder.py`: a line that cannot be parsed is skipped in silence by the "behind a row in force" check when it holds no part of C's order (`|s|`, `s[0]`, `let`); offsets compared as a difference; `lvloc(..) != lvloc(..)` beside plain offsets; a plain value after a loop head or a jump target; a row before a native `while` whose condition is the order (the emitter writes `while (true)` or a comparison of integers: no `while` of the tree holds `offset_of`).
5. The operator changed in every arm at once is C's order of another operator: the lint cannot see it, `unorder.py` refuses it.
6. A clause nested 12,000 levels deep raises RecursionError in my call of the rule (3,000 is read in 0.1 s). I did not run it through the command line.
7. `S/lint1L/steps.txt`: `newvpr rc=1`, 364 problems, all in the four files of `ptr_order_member_keeps{,_wrong}.c`, none of record 0088. The two tests are now out of `tests/`; **the step is owed a green run without them.**
8. "An offset comparison beside a test of one complete object" looks at every conjunct of the flattened `&&`, not at the next one. A right line with C's order and an independent `offset_of(x) <= offset_of(y)`
   as direct conjuncts of one `&&` would be refused. Fail closed; none in the 52 + 17, and I did not look for a program.

## The five attacks
1. *Texts that are not the record's* (`harness-vpr.log`, `harness-st.log`): refused by both, for every use: operands exchanged in any one arm or in all, another operator in one arm, the index comparison weak or turned, the edge dropped, halved, turned or negated, `parent_of` dropped, negated or of one operand twice, `rank` with `!=`, `==`, one operand or `true`, the one-block test `true`, negated or `lvloc`; the test over (B, A) or (A, A), without one or both null conjuncts, with `lvloc` negated, dropped, or joined by `||` or `==>`; plain offsets with the test left. Accepted by the lint alone: S2, S3, notes 4 and 5, a dropped outer `!`, plain offsets with no test at all.
2. *`rank`*: an axiom (tagged, untagged, split over lines, in another domain), a prelude function's contract, a predicate, a macro, a lemma's `ensures`, six other signatures, declared twice, unused, undeclared: all refused. The declaration moved to another domain is accepted by the new rule and refused by the older one on domains.
3. *Right texts*: S1. The departure for `(void)(a < b);` is right, and opens nothing I could use: a plain value behind such a row is refused, by the "row in force" check.
4. *Older rules*: none is weaker. By reading, the change in `_lint_argv_domain` only adds conditions and admits the one declaration text. By running, HEAD's lint against the new one on 82 files: every older refusal stays, except one line where record 0081's default deny is silent because 0088's rule already refuses that line.
5. *lint_mutate*: every mutant of the nine classes over the 69 files (1,607) changes what its name says, compared with texts I built myself. axiom 69, edge 140, weak 140, turned 140, refs 420, op 140, plain 140, dropped 126, weakened 292. A class asked for by name that made no mutant ends with status 1 (`none_ran`); without `--classes` it does not. The rank classes are made only under `--scope contracts`.

## Reproduced
`unorder.py --test` ok; both of Audit P's mutants: `restored 0, failed 1`, and the lint refuses l. 42 and l. 78; `PointerOrderTests` 28 OK, `RankClassTests` 4 OK; p1's 52 + 17 files clean under the rule and `restored`.

## Not reached
The full `test_lint_viper.py` and `test_lint_mutate.py` (running beside me, not finished when I wrote this); the rule over the 26,148 files (the lint owner's count, not repeated); the lines that `read_return_unfolds` takes out before the rule reads the file; no mutant was run through Silicon.
