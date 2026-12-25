# il-analyst-l, report 2: Part F in the lowering (S14 session 2, 2026-12-25)

## Outcome
K2 is lowered and builds (tree uncommitted). `b1_count` and `b2_push_all` with their clauses verify from C (4 s, 5 s). One thing needs your decision: a narrow class of clauses ends in exit 3 (fail closed), below.

## Measured [R]
- Self-test: `cerastes-vir-selftest`: 5,377 lowering cases, 1,689 rejection cases, 0 problems (floors in `scripts/check.sh` raised to these).
- Every lowering case that existed is byte-identical to `S/base/st` (`diff -rq`, 0 differences outside `s14f_*`).
- Corpus regeneration with my binary (`regen_vpr.py`, -j 8, 16,632 files, 0 missing): all baseline files identical to `S/base/vpr`; only `MANIFEST` and `.regen.lock` differ, and 232 files are new tests' (`il-analyst-l/work/regen.diff`).
- The 10 `s14f_*` cases pass in Silicon (`run_tests.py`, 10 passed); `lint_viper.py` on them: "10 files clean" (lint-owner's tree at that moment).
- The test-mutator's `pred_walk*`, `push_all*` and `verifast/push_all.c` tests (tree at 14:41Z): 204 passed, 0 failed (`il-analyst-l/work/tm-run.log`).

## Decision needed: clauses that end in exit 3
Silicon takes a bound variable of a `forperm` wand only as a whole argument (`e1` yes; `e0 != 0`, `e0 == MIN`, `!e0` no: "Quantified arguments can only be used directly"; run, also under `old[lhs]`).
K2's leak rows bind each ghost. So an obligation conjunct with a part made of ghosts and literals alone is refused by Silicon; the driver exits 3. Never a false verification.
- Fixed: a negated ghost in a guard (`g || ..`, `g ?: ..`) is now written as a disjunct (`guarded_conjunct`); run: `i == 0 || nodes_count(n) + i >= 0` verifies.
- Left: a `/` or `%` with a getter's value in it whose other operand is a getter-free part that is no literal: `i / (nodes_count(n) + 1)` (conjunct `i == INT_MIN`), by the same rule `nodes_count(n) / m` (`m != 0`), and shifts. Run: `il-analyst-l/c/x_divghost.c`, `x_divgetter.c` exit 3; a literal divisor (`x_divlit.c`) verifies. `%` and shifts by inference [I].
- The test-mutator's `100 / k` cases are getter-free ghosts and are not this.
Options: (1) refuse such a clause at the clause, `unsupported_annotation` (M8), about 20 lines, lowering or reader: **my recommendation**; (2) bind each ghost-only part instead of the ghost in the `forperm` rows: changes record item 6's shape and the lint's; (3) keep exit 3 and list it.

## Your question: a getter that returns a data pointer in a clause
It does not exist today. `CERASTES_PURE struct node *nodes_self(..)` is refused at the getter (`unsupported_pure_function`, exit 2: "does not return `bool`, an integer, an enumeration or a sequence (a pointer or a structure: M8) (decision 0062)"), for `g(v) == NULL`, `g(v) == g(v)` and `cerastes_whole(g(v)) == cerastes_whole(g(v))` alike (run: `il-analyst-l/c/x_ptrget*.c`; `check_program` refuses it in the self-test too). So there is a `bool`, a callback (`Int`) and integer/sequence getter, no data-pointer one: item 11's "returns a pointer" should say "a callback". Two self-test cases stand (`s14f_getter_bool`, `s14f_getter_callback`), not three.

## What is built [R: `src/vir/lower.cpp`]
- `keeps_side`, `wand_of` (`lower()` substitutes ghosts and getter applications through `wand_sub_`; the clause's tree is not copied), `pgw_` functions in `wrapper_decls`.
- Ghosts: snapshots, resets (0 / false / empty sequence), rows at entry and step (`full_expr`; at a jump relocated, clause in the note), invariants.
- `keeps_step` (link row, script, `else` package under "a ghost changed", `w_g := w_n`), `keeps_give_back`, item 6's rows by wand shape (`wand_shapes`: equal shapes once, so a nested walk with the same clause does not reject the outer's wand), item 12's texts and the two marked rows.
- Backstops (`internal_error`): `cerastes_old`/`old_value` in a clause, a callback ghost, a `whole` entry not met exactly once in `then` or met in `when`, an obligation that holds a permission term (counsel Q2).
- The give-back's condition row has the one text you gave.

## lower.cpp walkers over a loop's `invariants` / `measure`
Take the clause (added): `escapes_in_stmt`, `stmt_touches`, `collect_global_uses`.
Need not: `loop()`'s invariant and measure lowering (the K2 rows lower it); `nothing_runs`, `do_once` (no clause on `do`); `has_loop_block_site` / `loop_block_atoms` (no atom in a clause); `poison_in`, `each_check` (lowered lines, the wand lines among them); `owner_loop_sites` (builds invariants, reads none of these).

## Differences from the record's text, for Audit F [I where not run]
1. Behind the wand invariant, each ghost's own obligations stand as invariant lines before `w_g<k> == <expr>` (well-definedness: a divisor).
2. `g || c` for `!g ==> c` in a conjunct.
3. `pgw_` has an empty `decreases` line, no `cerastes:result` tag.
4. K2 jump steps have no held rows (no fold on demand, so nothing before the step).
5. Not shown by me: a program where K2's row `w_r ==> (perm(W) == none)` is the only report (an open node left by a `return` also fails the ordinary rows).
6. Question 1416 for K2: the passed node's `fold` consumes the cursor's unit (one unconditional nested instance); a walk of two nodes fails the link row (`s14f_two_nodes`).

## Files changed
`src/vir/lower.cpp`; new `src/viper/selftest_cases103.inc` (`git add -N` done); `src/viper/selftest_cases101.inc` (one expected text); `scripts/check.sh` (two floors). Outside my list: `src/viper/selftest.cpp` (include, `define_s14f_cases()`, and `fold/package/apply.failed` in `harness_category`), needed to reach the cases. Formatted with the pinned clang-format.

## Counsel
No calls of mine. Your two corrections from counsel report 1 Q2 are in.
