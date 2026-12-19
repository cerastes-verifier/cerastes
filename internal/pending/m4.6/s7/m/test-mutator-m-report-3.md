# test-mutator-m report 3 (Audit M0 additions)

**Outcome.** Read auditor-m0-report.md (should-fix 2, 3, 6, note 3), m0-decisions.md, go-m.md and record 0075 item 17's "Amended before Part M's code".
Added 19 tests and re-registered 2: now **57 `main_args_*` files** (13 positives in tests/memory, 44 in tests/memory/negative). Evidence: `run_tests.py
--check-headers` on all 57: "57 of 57 headers ok" [R]; every `// <- here` marker equals the line(s) of its `expect:` lines (script check, 0 mismatches) [R];
the two new positives compile clean with `-Wall -Wextra -Werror` (clang-21, gcc-16; both modes, c23 only for `register`) [R]; every new file probed on
frozen/base with the `silicon_timeout` hook: no unexpected EDG warning or error (this found two: see "Probe findings") [R]. No Silicon, no run_tests.py runner. Generator:
$S/test-mutator-m/gen.py (`--write`); no process left.

## Re-registered before any run (S6; decision 8: the use row's category is `lifetime`)
- negative/main_args_pass_load.c: `error permission @ L14` -> `error lifetime @ L14` (the helper's `char *a = argv[0]`). Reason in its header (RE-REGISTERED line): the code's category
  for the use row of a loaded pointer is `lifetime` (edg-backend-m report 1: the base printed `L14 lifetime` for this very helper).
- negative/main_args_global_reload_other.c: `error permission @ L15` -> `error lifetime @ L15`, same reason.

## New must-fail twins (S2), each in `main(int argc, char **argv)`, one error, one line, one cause (twin: a positive named in each header)
| test | twin of | expect |
|---|---|---|
| negative/main_args_use_freed.c (`free(p); return p == NULL;`) | main_args_end | lifetime @ L17 |
| negative/main_args_use_after_scope.c (`int b[2]` in a block, `p = b`, `return p == NULL` after) | main_args_end | lifetime @ L16 |
| negative/main_args_cmp_heap.c (`argv[0] == p`, p a live `malloc(1)` char block) | main_args_local | pointer-comparison @ L15 |
| negative/main_args_cmp_local.c (`argv[0] == &c` through a live local) | main_args_local | pointer-comparison @ L13 |
| negative/main_args_cmp_plus_one.c (`argv[0] == p + 1`, p a live local array) | main_args_local | pointer-comparison @ L13 |
| negative/main_args_cmp_argv1.c (`argv[0] == argv[1]` under `argc > 1`) | main_args_local | pointer-comparison @ L13 |
| negative/main_args_free_string.c (`free(argv[0])`) | main_args_local | invalid-free @ L11 (prediction: heap_free_borrowed.c's category; argv[0] may be NULL, the failing case is argc > 0) |
| negative/main_args_free_argv.c (`free(argv)`) | main_args_end | invalid-free @ L11 (same prediction) |
| negative/main_args_store_char.c (`argv[0][0] = 'x'` under `argc > 0`) | main_args_local | out-of-bounds + permission @ L13 (the audit and record say permission; the bound row of a write through a pointer of unknown block is the read test's second category: two-category registration as main_args_local_read_chars.c) |
| negative/main_args_offset_one.c (`argv[0] + 1` under `argc > 0`) | main_args_offset_zero | out-of-bounds @ L12 |
| negative/main_args_register_wrong.c (`check(argc > 0)`, register params) | main_args_register | check @ L12 (c23 only) |
The comparison tests pin premise (i) of the soundness argument: the use row of `argv[0]` passes, the comparison row `bad = both non-null && blocks differ && (one past the end)` (lower.cpp:7446-7461, read) is unprovable.

## New positives
- main_args_offset_zero.c (`char *q = argv[0] + k;` with `k = 0`, under `argc > 0`): **the argv[i] well-formedness twin (note 3 / your item 3): yes, a C program reaches that row.**
  The place row of `argv[0] + k` needs `0 <= offset + k <= len` of the loaded pointer, which only the `wf_val` row of `program_start` gives (`offset <= len`, `loc` inverse);
  dropping the row flips this test to out-of-bounds; main_args_offset_one.c is its twin. Prediction: verifies (record: "a pointer equal to argv[i] plus an offset stays inside that block").
  One residual doubt: whether EDG leaves `+ k` as a pointer addition with a local `k` (it does not fold a variable).
- main_args_register.c (`int main(register int argc, register char **argv)`, c23 only, `register` is gone from C++17): verifies (go-m item 4).

## Pins (S3), each rejected, home M8, twin main_args_count.c
| test | form | expect |
|---|---|---|
| negative/main_args_reject_ensures_argv.c | `CERASTES_ENSURES(r, argv[0] == NULL \|\| r == 0)` (D2) | rejected cerastes-unsupported_annotation @ L10 -- **TAG IS A GUESS**: the base prints that tag for the sibling atom form; the brief says unsupported_declaration or the code's tag; first-run correction with its reason if the code says otherwise |
| negative/main_args_reject_ensures_atom.c | `CERASTES_ENSURES(r, cerastes_reads_range(argv, argc + 1))` | rejected cerastes-unsupported_annotation @ L10 (base prints exactly this today, probed [R]) |
| negative/main_args_reject_array_bound.c | `char *argv[5]` | rejected cerastes-unsupported_declaration @ L9 |
| negative/main_args_reject_default_arg.cpp | `int main(int argc = 1, char **argv = nullptr)` (c++20 only) | rejected cerastes-unsupported_declaration @ L7 |
| negative/main_args_reject_marker.c | `CERASTES_OWNING char **argv` | rejected cerastes-unsupported_declaration @ L9 |
| negative/main_args_reject_static.c | C `static int main(int, char **)` (c23 only; C++ is EDG #378) | rejected ... unsupported_declaration @ L11 + `frontend-warning declared_but_not_referenced @ L11` (EDG #177 printed [R]) |
| negative/main_args_reject_non_int.c | `long main(int, char **)` | rejected ... unsupported_declaration @ L10 + `frontend-warning bad_return_type_on_main @ L10` (EDG #951 in both modes [R]) |
| negative/main_args_reject_bodiless.c | `int main(long argc);` plus an ordinary function | rejected ... unsupported_declaration @ L8 |
Also still pinned from report 1: envp, argc-only, long, unsigned, const argv (all unsupported_declaration), requires (contract_on_main), call of main (unsupported_expression).

## Probe findings (base, no Silicon)
- My first drafts of use_freed / use_after_scope declared an unused `int *q`, which prints EDG warning #177 and would fail an `error` test (only two tags may be listed on a verify test): rewritten to a single use `return p == NULL;` [R].
- Not testable on the base, so left as predictions: every verdict after the change.

## Things for the orchestrator
1. Tag of the ensures-names-argv refusal (above): edg-backend-m's code decides; tell me or I correct after the first run with the reason.
2. A `rejected` test that lists EDG's warnings (static, non_int) depends on those two warnings continuing to print after the change; they come from EDG, not cerastes.
3. Survivor view for the lane: the wf row of `argv[i]` now has main_args_offset_zero; the ARGV_LIVE disjunct in the entry's use rows now has the four `lifetime`/`pointer-comparison`
   twins against ended and foreign blocks (should-fix 2).

State: $S/test-mutator-m-state.md. Next: freeze, then run all 57 via the wrapper, enter the three S61 fixtures, viper_mutate lane.
