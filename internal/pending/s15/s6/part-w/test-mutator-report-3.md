# test-mutator report 3 (S15 session 6): repairs, item 1, Part W tests

## Outcome
- The 38 failures were all front-end warnings (tests must be warning-free); no verdict was wrong. 23 changed files plus item 1's pair: **86 passed, 0 failed on frozen e2** (`test-mutator/fix-run-e2.log`).
- Item 1 is in W: `tests/memory/const_mem_arr_one_element.c` and `negative/const_mem_arr_one_element_wrong.c` (`check`, with a body only: without the clause a function without a body is refused, pinned by `const_mem_arr_reject_bodyless.c`).
- Part W's tests are in `S/tests-w/` (NOT in W): **94 passed, 0 failed on frozen w3** (`test-mutator/w-final.log`); nothing wrong verified, no exit 3 on a right program.

## Two things for the orchestrator
1. **`run_tests.py` takes CERASTES_VERIFY from `build/env.sh`, not from the shell.** A run "on frozen e2" through W's runner with exported variables ran W's LIVE binary; check how `orch/tests-e2.log` was made. Use `test-mutator/rt.py test-mutator/env-e2.sh <paths>` (or `env-w3.sh`; `--no-twins` for files outside `tests/`).
2. **Decision needed: the C array without initializer.** `const_mem_arr_local_noinit.c` (and its twin) cannot pass: EDG warns `var_with_uninitialized_field` (#370), which `run_tests.py` `VERIFY_WARNING_TAGS` does not allow in a `verified`/`error` test, diagnostic pragmas are refused, and every spelling I tried (member of a struct, `__attribute__((unused))`) warns too. The pair is moved out of W to `S/test-mutator/pending-noinit/` with the `frontend-warning` lines ready. Options: (a) add the tag to `VERIFY_WARNING_TAGS` with a decision and a self-test (then copy the pair back; I recommend this: without it "frozen at its declaration, flags false" for arrays has no test); (b) leave the form untested.

## For Commit 11
- Copy `S/tests-w/memory/*` to `tests/memory/`, `memory/negative/*` to `tests/memory/negative/`, `doc/const_member_loop.c` to `doc/modules/ROOT/examples/memory/`.
- Delete `tests/memory/negative/const_mem_loop_owns_local.c` and `_param.c`: both give `verified` on w3 in c23 and c++20 (base: `permission` at L20/L19; `test-mutator/pins/measure.txt`, 3 to 5 s). Their programs are `const_mem_loop_owns_decl_local.c`/`_decl_param.c` with `_wrong` twins (Part E's naming).
- Then `run_tests.py --check-headers` (the twin paths exist only after the copy; I checked them by script) and one run of the files through the runner.
- Page example: `const_member_loop.c`, a pointer moving between two `struct account`s; verified in C and C++, native-ok, both compilers.

## Found while writing (no defect)
- A `const` array member loses its values in a loop that writes its element type (`int`), under `owns(*c)` as without it on the base: the record's documented limit. The page sentence should not promise more. The tests use a `long` neighbour (probes `test-mutator/arr/`).
- A back edge is reported at the loop body's closing brace; an entry at the `INVARIANT` line.

## Item 3: rows of record 0078 item 10 (Part W) and the twins that exercise them
| Row | Must-fail twin (`negative/const_mem_loop_owns_*`) | Kept by positive |
|---|---|---|
| Entry asks at least the const share | `param_reads` | `local`, `param`, `decl_*` |
| Back edge asks the share (and the amount of the entry) | `heap_keep` (lost in body), `move` (heap to local), `null_reads` (guard false at entry) | `heap`, `two`, `null` |
| Two atoms on one object: the second finds nothing | `two_same` | `two` (two objects) |
| Const array member: first slot's amount, its marked row at the back edge | `array_heap_keep` | `array`, `array_heap` |
| Store into a `const` leaf or member array in the body | `local_store`, `array_store`, `nested_store`, `decl_local_wrong`, `decl_param_wrong` | `heap` (cast write by the owner of a block) |
| Value of a `const` leaf forgotten after a call that took the half and did not restate it | `call_forgets` | `call` (restated), `local`, `two`, `null`, `nested` |
| The exit and the body are consistent (no vacuity) | `vacuity` (11 functions), `heap_vacuity` (2) | |

Rows with no twin of their own: the exit's give-back (only the positives and vacuity see it); the "place is held" row separately from the entry's row (both fail in `param_reads`); the lint's root words (lint-owner's lane).

## Not run
The mutation check `viper_mutate.py` over the new shapes; `run_selftests.py`; `check.sh`; the long tier. No harness or tool source was edited.

## Calls to counsel
None.
