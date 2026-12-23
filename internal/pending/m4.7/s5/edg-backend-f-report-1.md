# edg-backend-f report 1 (M4.7 s5): Part N2 (Commit 9), `&x` of a pointer local as the by-reference argument

**Outcome: record 0076 item 17 is built in `$S/n2x-wt`, uncommitted. The spike's programs verify and the twins fail; no existing Viper or rejection changed. One thing is not green: the self-test case `placerej_addr_of_local` (N1's cases85) now fails, because it pins the refusal of item 17's own form. I did not edit it.** Diff (src and internal): `$S/edg-backend-f/n2.diff`. New file `src/viper/selftest_cases86.inc` (`git add -N` done in `n2x-wt`).

## Decision needed
1. **`placerej_addr_of_local`** (`selftest_cases85.inc`, and the same block in `$W`'s copy): `x = v; walk(&x)` is now accepted. Proposal: delete the block (`$S/edg-backend-f/cases85-obsolete.patch.py <file>`); cases86 pins the refused neighbours. [R]
2. **Diverges from item 17 or goes past it, for you to confirm** (all built):
   - For an expression statement, `fold`, `unfold` and `return`, the reader's temporaries and the statement are wrapped in one VIR `Block`. Without it `goto done;` over `nodes_dispose(head);` was refused as "a goto that jumps past the declaration of head", and `case 1: nodes_dispose(head); break;` without braces likewise. A declaration of the program's own (`T *y = f(x);`) is not wrapped. Item 11's `v->m` temporaries keep the old behaviour (not touched). [R]
   - A `const` local is excluded from item 17 (the record does not say; fail closed). [R]

## Table (form, function, accepts, refuses, text). Refusals are `unsupported_expression` unless said.
| Form | Function | Accepts | Refuses (text) |
|---|---|---|---|
| which `x` | `address_argument_candidate`, `scan_address_arguments` (whole body, annotation arguments included) | automatic pointer local, no marker, not `const`, every `&x` a direct argument at a place position | parameter ("`&p` of a parameter: copy it into a local ..."), global/`static` ("`&g` of a global or `static` variable ..."), marked/`owning`/`const` ("of a marked, `owning` or `const` variable"), any other `&x` ("whose address is also taken for something else, at line N") |
| `&x` argument | `place_argument_ok` | cell exactly the predicate's parameter type | other type (existing text); own initializer (`unsupported_declaration`) |
| by value | `instance_call_stands_alone` -> `address_local_copy` | a statement-form call (`item11_calls`) | macro-expanded call, `for` step, comma, `?:`, `(void)` (existing texts) |
| `fold`/`unfold` | `fold_statement` | `P(x)` | others: existing texts |
| `x = f(..)`, `T *x = f(..)` | `note_assigned_call`, initializer path, `instance_result_local` | call into a temporary, then the store | converted result; `y = (x = f())`, in a condition, comma, `for` step (existing texts) |
| getter, lemma, `cerastes_unfolding` over `x` | existing rules | - | `unsupported_annotation` / `ghost` (existing texts) |
| `&x->next`, `&x` for a function without an instance over the place, through a function pointer, `int **pp = &x`, `{&x}`, `check(&x != NULL)`, `return &x` | scan | - | the "also taken for something else" or existing text; C++ `T *&`, lambda, `__builtin_addressof` refused earlier |
| `check_program` | `local_address`, `address_argument_rules` | `AddrOf(x)` at a place position, exact type | any other `AddrOf(x)` anywhere in the function |
| lowering | `place_arg_text` | rows spell `head` (no `*&head` in any map) | - |
`instance_call_argument_ok` is not widened; no new row, no lint rule.

## Behaviour to know [R]
- An ordinary loop beside such a local verifies. A call `push(&head, i)` inside a loop fails with `permission` (the loop holds no instance). A loop with an instance invariant: `unsupported_annotation` (existing). A loop with `fold`: `unsupported_statement`, "with the cell variable".
- `goto`, `switch` (braced or not), bare `if`, shadowing, an inner block (held list at its end: `leak`), two locals: all as expected.
- `drop_first(head);` with the result discarded is a `leak` (correct).

## Runs [R]
- Spike programs, twins and extras (`$S/edg-backend-f/src`, `src2`; generators `gen.py`, `gen2.py`), C23 and C++20, Silicon, 2 at a time: the positives verify (`want.c` C23 only); every twin fails at its expected category and line (`sil2.txt`, `sil3.txt`). `sil2.txt` also holds 5 wrong first versions of the result positives (my contracts gave no count, so `push`'s precondition failed); `sil3.txt` is the corrected run.
- Rejection probes (`src2/rej_*`, `src3`, `src4`): no-Silicon hook, all refused.
- F7's three pins: covered by the comparison below (lines and texts unchanged).
- Self-test: 5144 lowering cases, 1568 rejection cases, **1 problem** (decision 1). The 7 new `local_instance_*` under Silicon (`vsil.sh`): 3 verify, 4 fail at their expected rows. Against `$S/n2f/st` only the 14 new files differ.
- Against `$S/n2f`: regeneration 14938 entries identical; `rejections.txt` identical; 5623 rejection texts identical (all tests, not only `pred_*` and co.).
- Lint: `$W/scripts/lint_viper.py` clean on 106 emitted files of my programs and cases, and on `place_instance_*`. `n2x-wt`'s own older lint reports problems on `place_instance_*` already, so it was not used.
- `format.sh --check`: 153 files conform. Build clean (`-Werror`).
- Not run: `run_tests.py`, `check.sh`, `viper_mutate.py`; no test files written under `tests/`.

## For the auditor to attack
1. Stale value: is there any path where one temporary serves two statements, or a statement changes `x` between the copy and its use (`f(&x, x)`, `x = f(x)`, a nested call in an argument)?
2. `CellTempScope`: anything that expects a flat statement list (inserted `unfold`s: `cell_temp_blocks`; loop steps: temps cannot arise there; `goto`/`switch` checks).
3. The scan: an address-taking form that yields `AddrOf` without `eok_address_of` in the IL (`check.cpp` repeats the rule over the VIR).
4. `instance_result_local` runs for any address-taken target; it relies on the standalone rule to refuse all but item-17 locals.
5. `standalone_calls` now holds initializers and assignments of item-17 locals.

## Left
- Pages (not mine): "Memory and ownership" and the chapter should show `&head`; the old message "not built yet (record 0076 item 17)" is gone.
- `internal/encoding.md` and `il-inventory.md` notes are written in `n2x-wt`.
- No process of mine is left. No agent spawned, no advisor call.
