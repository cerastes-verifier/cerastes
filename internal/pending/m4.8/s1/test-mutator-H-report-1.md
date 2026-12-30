# test-mutator-H, instance 1, report 1 (M4.8 session 1)

**Verdict: no finding. No CH2O program that CH2O calls undefined verifies on the base.** Part P's C tests and the harness design are drafted and pre-registered. Nothing in tests/, scripts/ or src/ was edited. `frozen/p` (built 01:16Z) is not Part P: it gives `pointer-comparison` on c19 as the base does, so nothing has run on a Part P build.

S = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s1`

## 1. Part P's tests: S/tests-p/ (source: gen.py)
- `memory/`: 11 verified; `memory/negative/`: 37 must-fail; `flip/`: the successor `ptr_spec_order_members.c` and `negative/ptr_spec_order_members_reversed_wrong.c` (drafts; the flip goes with Part P's commit). All c23 + c++20.
- Coverage: members in code (four operators, `check(false)` in the excluded arm; difference and two-structure twins), in a check (negated, `||`, `?:`), one past the end (scalar, array and structure members; both directions), array beside scalar, nested with one and two parents, array-of-structure elements, matrix rows incl. `&m[0][3] < &m[1][0]`, contracts (`!`, `?:` condition, `p <= q` and `||` with members reported), `result == (p < q)`, unrelated objects (and two `owns` parameters), loop invariants, heap structure through a parameter.
- Not written twice: `p <= q && q - p == k` is `tests/memory/ptr_spec_diff_compare.c` (and `ptr_spec_result_order.c`); the string idiom is `tests/memory/str_result_*.c` (e.g. `str_result_find.c`, `str_result_order_forms.c`); code ordering in one array is `ptr_arith_order.c`; two arrays and two globals in code are `negative/ptr_arith_order_two_objects.c` (L22, L33).
- Not covered: a lemma body, predicates (the draft says "T-P FILLS"), "consequent of an implication" (cerastes has no implication macro), a `pure` body (refused, below).

**Base run** (lane, `S/tests-p/lane-base/`, `lane_cmp.py`; one added twin run locally): no rejection, no warning.
- 26 of the 50 files already give their `expect:` lines on the base, in both modes (behaviour that Part P does not change).
- **Must change under Part P:**
  - verified tests that fail on the base today (10 of 11): array, check, code, contract, elements, end, heap, loop, nested, result (`unrelated` passes).
  - negatives that VERIFY on the base: check_cond, check_negated, contract_cond, contract_negated, elements_negated, end_negated, heap_negated, loop_negated, nested_two_parents_negated, rows_negated (each is an annotation that C contradicts, or asks what Part P asks).
  - negatives that fail on the base for another reason: code_arm, code_le (`pointer-comparison`), result_wrong (`precondition` @ L23).
  - flip: `ptr_spec_order_members.c` gives `check @ L19` on the base.
- Native: the 12 verified drafts compile with gcc-16, clang-21, g++-16, clang++-21 `-Wall -Wextra -Werror`. Header check 50/50.

To run on Part P's build (copy env-base.sh, point CERASTES_VERIFY and CERASTES_FE at it):
`S/tools/memrun python3 S/tools/rt.py <env> --no-twins -j 1 S/tests-p/memory S/tests-p/flip`
When copied into tests/, drop `--no-twins`; the twin paths already say `tests/memory/...`.

## 2. CH2O (thesis of 2015-12-23, S/ch2o/pdf/; programs S/ch2o/c*.c, gen_ch2o.py; C23; output S/ch2o/base*/)

| Program (page) | CH2O | Base | Class |
|---|---|---|---|
| c01 dangling after scope (25) | undefined | lifetime | agree (goto restated: backward goto is refused) |
| c02 byte-wise copy (26) | defined | rejected (cast to `unsigned char *`) | gap: character-type access (M8) |
| c03 padding (27) | unspecified | rejected | same gap |
| c04 `f(&x,&x)` (28) | defined | permission at the call | gap: aliased arguments (1707) |
| c05 union effective type (28) | undefined | rejected (union) | agree |
| c06 punning pointer (30) | undefined | rejected | agree |
| c07 free, malloc, `p == q` (30, 102) | undefined | lifetime | agree |
| c08 `p < a + 4` loop (31, 102) | defined | verified | agree (counter for the measure: `p - q` in `decreases` is M8) |
| c09 `&x + 1 == &y` (31, 101) | undefined | pointer-comparison | agree |
| c10 the same through a call (32) | undefined | pointer-comparison | agree |
| c11 `(x=3)+(x=4)` (32) | undefined | rejected (unsequenced) | agree |
| c12 `(x=3)?(x=4):(x=5)` (33) | defined | verified | agree |
| c13 `assign(&x,3)+assign(&x,4)` (33) | defined, 3 or 4 | unsequenced | gap: two calls that may write one object (0039) |
| c14 indeterminate uchar `+ 0` (34) | undefined | uninitialized | agree |
| c15 pointer to integer (35) | undefined | rejected | agree |
| c16 `s1.a == s2.b` (101) | defined | verified | agree |
| c17 `s1.a == s1.b + 3` (101) | defined | pointer-comparison | gap: one past across members' blocks (0037 item 12, 0028 item 16); Part P does not change `==` |
| c18 `s1.a == s2.b + 3` (101) | undefined | pointer-comparison | agree |
| c19 `s1.a <= s1.b` (101) | defined | pointer-comparison | **Part P changes it** (must verify, result 1) |
| c20 `s1.a <= s2.a` (101) | undefined | pointer-comparison | agree; Part P must keep it |
| c21 `s.a - s.b` (102) | undefined | pointer-comparison | agree; keep (restated with pointer locals: the folded form is refused) |
| c22 `(s.a+3) - s.a` (102) | defined | verified | agree (same restatement) |
| c23 `a + 15` of `int[10]` (103) | undefined | out-of-bounds | agree |
| c24 `(short*)(void*)&x` (103) | undefined | rejected | agree |
| c25 misaligned `int*` (103) | undefined | rejected | agree |

For Part P's build: `S/ch2o/run_ch2o.sh <binary> S/ch2o/<dir>`; then c19 becomes a test (`&s1.a[0] <= &s1.b[0]` is already in the member tests' rules).

## 3. Harness, Part N: S/harness-n.md
The header line, the parse of the note, the comparison, messages, each other script, 9 self-tests. One thing outside my files: `viper_mutate.py`'s `expected_mapped` (test-mutator-M's) would mark every test with an internal note `invalid` unless it adds the noted internal rows, and must not then mutate those rows. `mutate.py` moves "user error + internal failure" from tool failure to killed.

## 4. For the orchestrator, before the record is filed
1. Draft 1c gives "the body of a `pure` function" C's order, but every pointer ordering in a `pure` body or quantifier function is refused today (`cerastes-unsupported_expression`, 0065 item 1, M8). The record should say it stays refused, or lifting it is new scope.
2. A written ordering of two constant offsets inside one local array (also `&ps[0].x < &ps[1].x`) or one global is refused; `&s.y - &s.x` in c23 too. The tests use pointer locals; the page should not show the direct form.
3. Fail-closed, on the base already: in a function with no permission to global `g`, a local's address is not provably distinct from `&g`: `check(!(p <= gp))`, `check(!(gp <= p))` and `check(p != gp)` are all reported (S/tests-p/probe/lg.c). So 1e's "the negation holds" is not true for that pair; I left it out of the verified test.
4. Draft 1a does not say which operator `rank` compares for `<=` and `>=` in the undecided cases. No test depends on it.
5. The harness compares notes by line only (as the draft says): one internal row can replace another on a listed line unnoticed. A message substring would close that.

## Notes
- No counsel call. Verifier runs here: one at a time through memrun; the base table ran on clang4 (3 jobs, `~/cerastes-lanes/m4.8/runs/tmh-base/`, finished). My earlier local harness runs used the default `build/vpr` of this worktree, which a harness run empties.
- Not mine, seen in the worktree: modified `scripts/viper_mutate.py`, its test, four `tests/memory/verifast/*.c`; untracked `fnty.vpr`, `lemma.vpr`, `pred.vpr` (with maps) at the root.
- Two of my shells blocked on a bare `cat` (a `find` with no result); both stopped with `stopours.sh`. One command of mine used `cd` inside the worktree, against the rule; no effect.
