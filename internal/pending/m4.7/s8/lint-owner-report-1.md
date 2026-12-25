# lint-owner report 1 (M4.7 s8, Part Q): steps 1 to 3 done

## Outcome
The lint rules for record 0076 item 24 (i), (ii) and (iii) are in the worktree, with tests and mutants. Both lint suites pass on the final state (with one test-file fix, below). Nothing of mine is running.

Patches, each against the one before, apply in order to the base and reproduce the worktree [R: `git apply` in a scratch copy, `cmp`]:
- `$S/part-q1l.patch` ((i), `== NULL`)
- `$S/part-q2l.patch` ((ii), `== f` / `!= f`)
- `$S/part-q3l.patch` ((iii), getters; includes the new fixtures `scripts/testdata/q740_getter/`, the lowering's own `.vpr`/`.map` of 13 il-analyst `sq_*` cases)
Files: `scripts/lint_viper.py`, `test_lint_viper.py`, `lint_mutate.py`, `test_lint_mutate.py`, `testdata/q740_getter/`.

## Rules
- (i)/(ii): a member clause is `cell (==|!=) N`; the `fold` row is the clause's own condition; one clause per member.
  `N > 0` must be a branch number of the member type's dispatcher (`lint_member_clause_numbers`), also with no `fold` in the unit.
- (iii): a callback getter is identified positively: `Int`, no `cerastes:result` tag, value made of the cell's read (bare or guarded), `0`, and `c ? V : V`, over one cell suffix.
  Its `ensures` is at most one `result != 0` / `== 0`; its `__wf` states nothing of the cell's ghost or of `res`; any other getter (never `pg_unf__`) reads a cell only under `==`/`!=` with 0 or a branch number.
  An application is `(G ? pg(a) : 0)` or `old(..)` of it, an operand of `==`/`!=` beside 0, a branch number, a variable, a cell or application of the same suffix (or `?:` of these), in a method that is no `__wf`; no predicate or function names the getter.

## Things you should know
1. **`fn_<n>` in a field name is not the dispatcher's `<k>`** [R: src/vir/lower.cpp cell_suffix]: `<n>` is numbered by first use in the lowering. The lint finds the dispatcher by the type's name (sanitized, from the trusted method's reason). Two types with one name (block-scope typedefs): the number must be a branch of each. Fail closed. In the base corpus, il-analyst `st` included, all 1137 cell suffixes beside a dispatcher map to one [R].
2. **`$S/tools/lintsuites.sh` is broken** [R]: it calls `shard.py {} 6`, but shard.py takes `<scripts-dir> <module> <n> <i>`. All six shards die with `ModuleNotFoundError: No module named '6'`, and its final grep does not match a traceback, so only the other two suites show. Not my file. Anyone who read "SUITES DONE" from it got no `test_lint_viper` result. I ran `shard.py scripts test_lint_viper 6 {}` myself.
3. **Existing assertions of my own suite that changed**, each because item 24 accepts the form: `== 0` / `== 1` / `!= 1` left the refused bodies; two tests use `<= 1` / `>= 1` instead; `test_no_getter_reads_the_cell_or_has_a_ghost_for_it` is rewritten as `test_an_integer_getter_reads_no_cell_as_its_value_and_has_no_ghost_for_one`; one mock of `fnptr_comparisons` takes `*a`. No `expect:` line touched.
4. **Limits (stated, not closed)** [I]:
   - Without a `fold`, a body clause with `!=` turned into `==` (or N into 0) cannot be told from the text; the mutator makes those body mutants only beside a `fold`.
   - A getter that only returns NULL is not identified as a callback getter (its value is 0).
   - A variable compared with an application is held to equality uses; its function type is checked only where the text unifies it (`lint_fnptr_values`' older limit).
   - A negated comparison `!(app != 0)` is accepted: the application is still an operand of `!=`.

## Checks on the final state
- `test_lint_viper.py`, all 6 shards rerun on the final files: 2997 tests, 0 failures, 0 errors [R: lint-owner/suites5/]. (An earlier run had 1 error, the one-argument mock of item 3, since fixed.)
- `test_lint_mutate.py`: 156 OK. `test_viper_tokens.py` with the base corpus: 121 OK.
- Base corpus, vpr + st, 21364 files: clean [R: corpus3.log].
- il-analyst's 65 `sq_*.vpr`: clean. Viper of the test-mutator's Q programs through frozen q3 (no Silicon): 97 files written of 106 (9 are front-end errors at the hook), all clean; their clause and `cb-*` mutants: 0 clean [R: e2e-mut.log].
- Not weaker than base [R]: clause mutants on the 64 base files with member clauses, 0 regressions, 0 clean; fnptr/cell/elem mutants (2 per class per file) on the 195 base files with function pointers and a predicate or getter, 0 regressions (24 `fnptr-branch-dropped` clean under both, the stated limit).
  Not run: a mutant comparison over the other 1601 function-pointer files; no new rule reads them unless they hold a member clause or a cell-reading getter (my first wider run was too slow under load and I stopped it).
