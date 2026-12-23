# test-mutator-h, report 1: examples of the tutorial chapter "Function pointers" (2026-12-23, 19:06Z)

## Outcome
10 files written, all behave as their expect lines say in c23 and C++20. [R] final pass of 20 runs with the final bytes,
`frozen/x1/cerastes` (5a63637), logs in `test-mutator-h/out/`. Lint: `lint_viper: 20 files clean`.
`run_tests.py --check-headers <dir>`: `10 of 10 headers ok`. No run_tests.py test run (not given to me).
Native: the 5 positives compile with clang-21 and gcc-16, c23 and C++20, `-Wall -Wextra -Werror -U__CERASTES__`, no output.
Directory: `chapter/doc/modules/ROOT/examples/tutorial/` under `$S` (nothing written into `$W`'s doc).

## Positives (console line: `<file>: verified (N functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)`)
| file | N | tags | lines |
|---|---|---|---|
| fnptr_apply.c | 4 | type, apply, caller | 50 |
| fnptr_object.c | 3 | source | 42 |
| fnptr_member.c | 4 | source (count_click and main are outside it) | 51 |
| fnptr_table.c | 5 | source (main is outside it) | 47 |
| fnptr_filter.c | 6 | list, filter, main (push and nodes_dispose are in no tag) | 101 |

## Error files: the messages as printed, identical in c23 and C++20 (exit 1); paths shortened to the file name
fnptr_apply_weak_error.c (tag source; `x >= 0` of `halve` becomes `x > 0`; the comment above `halve` is dropped):
```
fnptr_apply_weak_error.c:42: error: function-type: `halve` does not satisfy `step_fn`: [precondition] the precondition of `halve` may not hold
fnptr_apply_weak_error.c:33: note: this is the requirement of `halve`
```
fnptr_apply_null_error.c (tag source; `f != NULL &&` removed):
```
fnptr_apply_null_error.c:17: error: null-dereference: calls `f`, which may be null
fnptr_apply_null_error.c:17: note: a call through a function pointer needs it to be non-null
```
fnptr_object_error.c (tag source; `a->balance += 10` becomes `-= 10`):
```
fnptr_object_error.c:33: error: postcondition: the postcondition of `add_bonus` may not hold
fnptr_object_error.c:28: note: this is the postcondition
```
fnptr_table_index_error.c (tag source; `op < 3` becomes `op <= 3`; no note line):
```
fnptr_table_index_error.c:40: error: out-of-bounds: reads `table[op]`, whose index may be outside `table`
```
fnptr_filter_error.c (tag filter; `free(node);` removed; line 51 is the closing brace of `filter`; no note line):
```
fnptr_filter_error.c:51: error: leak: `filter` may return while it still owns an allocation that its `ensures` does not hand back
```

## For you
1. **Object error, a choice.** The file above reports `postcondition` at the action, which shows no function type. If the
   page should show the type: the action forgets the balance clause (`ENSURES(cerastes_owns(*a))` only, body unchanged).
   [R] probe `test-mutator-h/alt_object_forgets.c`, both modes:
   `alt_object_forgets.c:38: error: function-type: `add_bonus` does not satisfy `action_fn`: [postcondition] the postcondition of `action_fn` may not hold`
   `alt_object_forgets.c:16: note: this is the postcondition` (38 = `run_action(&acc, add_bonus);`, 16 = the type's ensures).
   I kept the postcondition form ("an action that breaks the fact", as briefed).
2. **A papercut a reader will meet (fail closed, not built, not in my remit).** `push(&head, -1);` is refused, exit 2, both
   modes: `error #cerastes-unsupported_expression: an argument of the call of 'push', whose contract holds an instance, is
   neither a constant nor an unmarked variable that is not address-taken (record 0069 item 4: M8) ...`. A negative literal
   is not taken as a constant. `doc/.../memory/predicate_place.c` already works around it (`int negative = -1;`). The
   filter example pushes 3, 0, 4 instead. If the page or "not supported" list mentions call arguments, say so there; M8's
   notes may want the row.
3. Vacuity probes [R], c23: a wrong `CERASTES_CHECK(b.clicks == 5)` in the member's main and `CERASTES_CHECK(false)` at the
   end of the filter's main both report `error: check` (`probe_member.c:50`, `probe_filter.c:99`). member has no error file.
4. `test_fn` in the filter has no contract (`typedef bool test_fn(int value);`): accepted, and any function fits it.

No process of mine is left running.

## Addendum (orchestrator's choice)
`fnptr_object_error.c` is now the alternative (`add_bonus` promises `cerastes_owns(*a)` only; expect
`function-type:postcondition @ L38`, tag source); it replaces the entry above. Run in both modes, linted, headers checked.

## Addendum 2: Audit X2 should-fix 1, tests for Commit 9 (19:20Z)
New: `tests/memory/pred_addr_jumps.c` and `tests/memory/negative/pred_addr_jumps_leak.c` (`error leak @ L93`, the label of
`goto done;` moved below `dispose_ref(&head);`). [R] 12 passed, 0 failed with `x1-wt/build/cerastes{,-fe}`; 4 `.vpr` lint
clean; headers 2 of 2. [R] Without the fix (`frozen/x1`) the positive is refused at both gotos, and with the goto functions
cut out at both case labels.
`x1-wt/build/env.sh` still names `frozen/x1` (the build WITHOUT the fix) as CERASTES_VERIFY and CERASTES_FE, so
`tools/runtests.sh $S/x1-wt` as it stands tests the old build (4 FAIL). I did not edit it: the passing run used a copy with
those two lines changed (`test-mutator-h/env-fix.sh`, `run_fix.py`). The copies I put in `x1-wt/tests/` are removed.
