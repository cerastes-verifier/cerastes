# lint-owner, briefing 1 (Commit 1L: the lint of record 0086 items 1 to 5)

Read `$S/briefings/common.md`; **record 0086** (`$W/internal/decisions/0086-*.md`), above all items 1 to 5 and 11; plan §3 "Part A", lint-owner's sentence; `$S/part-a-shapes.md` (il-analyst-C2 writes it: one
example line of every new form). Role `lint-owner`, state `$S/lint-owner-state.md`, report `$S/lint-owner-report-1.md`. You own `scripts/lint_viper.py` (S19's column of §2's table: 3389 to 3608,
`lint_perm_locals` 3960, `_row_before` 10433; 19093 for Part B), `scripts/lint_mutate.py` and their two test files (`test_lint_viper.py`, `test_lint_mutate.py`: new classes at the end; existing ones never change). Other sessions edit the other functions of the same file now.

**What to build:** `perm_value_ok`, `_min_leaves`, `_site_amount_inner`, `_struct_range_minimum_ok`, `_range_amount_inner` take a local that is assigned once, in the run of statements that ends at its call, and look through it to the
value it names, so that every rule judges the amount as it judged the written-out text; `_row_before` passes over such an assignment. The old, written-out forms stay accepted (`scripts/testdata`, `tests/viper-smoke`).
**What must be refused, each with a mutant class or a test:** a local assigned twice, or assigned in front of another call and read here; an assignment after the first row that reads it; an amount that is a cap alone (`amt_j`, an output temporary,
`write`) without the `perm(..)`; `max` for `min` (the comparison turned round, or the arms); a sum; a leaf of the chain missing; the guard of `(none < o) ? o : write` dropped or its arms exchanged; `o` that is no output temporary of a call; a `wildcard`; a
statement between the assignment and the call that changes a permission (`inhale`, `exhale`, a field assignment, another call).
Do not re-derive rows for shapes the record does not name (decision 0067): the mutation run judges the rows.
The oracle for "no worse than before" is the base's lint (`$S/base-wt/scripts/lint_viper.py`) over the base's Viper; the new one runs over both trees with `CERASTES_JOBS=1` (the regenerated tree is named by edg-backend).
You may start with the tests from the record's text before `part-a-shapes.md` exists. Hand back with the suites' results (`run_selftests.py` over the two files), the lint over Part A's regenerated Viper (0 findings, or each one quoted), and the time it takes against the base's.
