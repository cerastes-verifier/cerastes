# lint-owner-c2 report 2 (M4.6 s5, Part C1b): Audit CL's fixes, the `lit-*` mutation classes, the final runs

[R] = read in code or output I produced this session (file or command named); [I] = inferred. Every lint and test ran with `CERASTES_JOBS=1`, one process at a time; nothing is left running (checked at the end). Nothing outside `scripts/` touched; nothing committed. The lint is `scripts/lint_viper.py` of the worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`.

## 0. Outcome

Audit CL's two blocking items and its ruling on item 3 are fixed by positive identification, each with its twin in `LiteralBlockTests` and a `lit-*` class that **the previous lint accepts and this one refuses** [R]: with `--new build/m4.6/s5/audit-cl/scripts` (the audited snapshot) the three new classes leave 14, 8 and 40 clean mutants (`lit-return-run-dropped`, `lit-return-only-held`, `lit-value-offset-literal`), with this lint 0 of 14, 8 and 189 [R: `lint_mutate.py ... --max-per-class 10` then `200`, `lint-owner-c2/mut2.out`]. Should-fixes 4 and 6 are done; 5 (`ensures false` with no group back) is not changed (Silicon refuses the program: the auditor's own run). The 27 `lit-*` classes leave **0 clean mutants** over 8 files (7 emitter files and the base) [R: `final-mut.log`]; every condition of the new rules is killed by a twin (35 weakened conditions, 0 survivors in the final pass) [R: `mutcheck2-part1.out`, `mutcheck2-part2.out`].

| check | result [R] |
|---|---|
| the 236 `LIT_` files of edg-backend-c3's frozen/c1b regeneration | clean: `lint-lit-4.out` (after fixes 1 to 4) and, with the final code, inside the whole-corpus run below |
| the whole regenerated corpus (11606 files, token check on) | only the 200 MANIFEST lines "listed but not there" (C2's `const_array_*`, absent from that scratch regeneration), nothing else (`final-corpus.out`) |
| `python3 scripts/test_lint_viper.py` | `Ran 2423 tests in 1749.155s OK` (`final-test-lint-viper.log`); `LiteralBlockTests` 38 |
| `python3 scripts/test_lint_mutate.py` | `Ran 69 tests OK` (`final-test-lint-mutate.log`) |
| `CERASTES_TOKEN_CORPUS=.../edg-backend-c3/vpr:.../edg-backend-c3/st python3 scripts/test_viper_tokens.py` | `Ran 121 tests OK`, no skip (`final-test-viper-tokens.log`) |
| `lint_mutate.py` over the 27 `lit-*` classes, 8 files, 10 per class and file | 0 clean mutants, 0 regressions (`final-mut.log`) |

## 1. The fixes (all in `scripts/lint_viper.py`)

1. **One run per `return` and one at the end** (Audit CL blocking 1). `_lit_return_rows` now collects, for each valid run, the line it stands right before (`exits`: the `goto l_end` of a return, `label l_end`). For a holder (a non-empty held set, the entry excluded): every `goto l_end` of the body must be in `exits`; and the body's one `label l_end` must be in `exits` unless the line above it is `assert false` (a function that returns a value, a `noreturn` one: the lowering's `postconditions` call is at each `return` and, for a void function, at the end of the body: `lower.cpp` 22030 and 33463 [R]). So a run dropped whole at any return, and the end-of-body run of a void holder, are refused; each emitted file stays clean (the 236). The auditor's three cases (`lit_shared_callers` lines 80-82 and 179-184; `lit_recursion`'s first run) are twins: `test_the_return_rows_of_a_holder_cannot_be_dropped_whole` drops every run of every holder of the base and of four emitted files (`emitted_shared_callers`, `emitted_recursion`, `emitted_keeping_holder` (void, two runs), the base) and requires the refusal in that method.
2. **A value row names one literal** (blocking 2). `LIT_VALUE_ROW_RE` requires `offset_of(LIT_k())` for the same `k` as `block_of(LIT_k())` (back-reference). Twin `test_a_value_row_names_one_literal_in_its_block_and_its_offset`: in `program_start`, in a holder's `requires`/`ensures` and in loop invariants, the offset of another literal, the block of another, the offset of an undeclared one.
3. **Return rows are no use of a literal** (the orchestrator's ruling on item 3). The holder set (`named`) skips every line that is exactly one of the three return rows, so a method that names `LIT_k` only in return rows, with a facts row, a group and a run, is refused (twin `test_return_rows_are_no_use_of_a_literal`: `LIT_1` added to `h`; and the return rows alone).
4. **`main` must call `program_start()`** (should-fix 4): in a program with literal blocks a method named `f_main__<k>` with a body that does not start with the call is refused (twin `test_main_is_the_method_that_calls_program_start`: the audit's `e01`).
5. **The test base** (should-fix 6): `LiteralBlockTests` now also edits emitter files (`scripts/testdata/part_c1/emitted_*.vpr`, copies of edg-backend-c3's c23 regeneration: equal3_macro, ptr_local_strlen, memcpy_from_literal, shared_callers, recursion, keeping_holder); the hand-written base stays for the rows no emitted file has in one place.
6. Smaller: the map pin of a return row no longer re-states what the generic rules say (the line has an entry, one of each id, an id an `assert` can produce); it pins the expected reason and the category `permission` per entry (survivors of my first twin pass were redundant conditions; removed). The guarded-row twin now uses `f` (which holds all three literals) so that only the body rule can refuse a mixed row.

## 2. The mutation classes (`scripts/lint_mutate.py`, `scripts/test_lint_mutate.py`)

27 classes: the 24 of report 1 and `lit-return-run-dropped` (a whole run dropped), `lit-return-only-held` (a literal the method does not hold added everywhere a holder carries one: facts row, group in `requires` and `ensures`, three rows in every run, at the place of its id; only for a method with return rows that only the entry calls and no loop that carries a group; needs the new `Mutant.inserts`, applied by `apply` with the later lines and the map shifted and the new rows given a template row's entries), `lit-value-offset-literal` (one occurrence). `LitClassTests` (5 tests): counts per class and scope on the base (pinned), the trusted scope reaches `program_start` only, a mutant changes only what its class says, the inserting class keeps the map consistent (every inserted row has its entries), and the real lint refuses a sample while a blind one does not (7 files).

## 3. The lint's own twin (`lint-owner-c2/mutcheck2.py`)

35 conditions weakened one at a time in a private copy of `scripts/`, the named `LiteralBlockTests` run: cap (9), return rows (14), the new run rules (4), the value row's id, return rows as uses, `main`, the guard (4): **all killed**; the survivors of my first pass (the entry's held set, two map-entry conditions, the guard's literal id) were a missing twin (a full run in the entry), two redundant conditions (removed) and a twin that another rule refused first (moved to `f`).

## 4. Not pinned, and said so

(a) `ensures false` in place of a holder's `ensures` group (Audit CL 5): the lint accepts it as the encoder's `noreturn` form; Silicon refuses the program (the postcondition `false` fails), so nothing wrong verifies [I: the auditor's `c21`]. (b) a run in a loop body followed by `goto l_brk` (an `assert`, a check only). (c) the bytes of a group are the source's (trusted). (d) the holders' cap needs the amount to be capped only as far as the lowering does it: an uncapped lend stays accepted (a larger amount, but Silicon's exhale at the call is the arbiter).

## 5. Files

`scripts/lint_viper.py`, `scripts/test_lint_viper.py` (`LiteralBlockTests` 38 tests: +5; `method_k` writes its return rows), `scripts/lint_mutate.py`, `scripts/test_lint_mutate.py`, `scripts/testdata/part_c1/` (`make_literal_fixtures.py`, `lit_base.vpr(.map)`, `lit_globals.vpr(.map)`, `emitted_{equal3_macro,ptr_local_strlen,memcpy_from_literal,shared_callers,recursion,keeping_holder}.vpr(.map)`). Scratch: `build/m4.6/s5/lint-owner-c2/`; state `lint-owner-c2-state.md`.
