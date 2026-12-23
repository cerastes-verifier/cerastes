# test-mutator-d report 1 (M4.7 session 2, Part X second round): tests of the "handed out" rule

## Outcome
[R] 60 files written in `$W/tests/memory/` (47 new, 13 of Part X's uncommitted ones changed), 2 doc examples. Every
expectation was written from record 0076 item 8 before any run; **no test file was run on any build**. Hashes:
`test-mutator-d/prerun.sha256` (list: `test-mutator-d/files.txt`; generator `gen.py`, check `check.sh`). 25 verified,
15 `error check`, 5 `error permission`, 7 `error leak`, 8 `rejected`. 240 gcc/clang compiles of them, 0 failures;
`run_tests.py --check-headers` 11348 of 11348, 0 orphans; `cross_file_problems()` 0 on a mirror; every positive has an
`error` twin. No harness change, so `test_run_tests.py` not run. Nothing staged. No line of a test committed in
bd865404 was touched.

## RULE CHANGE (Part X's uncommitted tests whose expectation changes; not question-160 corrections)
| Program as Part X had it | Was | Under the rule | Now in the tree |
|---|---|---|---|
| `reject_owning_cover_result` | rejected | nobody hands `s` out: accepted, then `error leak` (it never frees `p->data`) [I] | file rewritten: same program with a wrapper of `get` (handed out by type), rejected; the accepted form, with `free(p->data)`, is `static_local_ext_owning_not_handed_out.c` |
| `reject_owning_cover_pointer` | rejected | verified | rewritten with a wrapper, rejected; old program is `..._not_handed_out_pointer.c` |
| `reject_hidden_block` | rejected | verified | rewritten with a `where` that hands `last` out; old program is `hidden_block_not_handed_out.c` |
| `cover_result_aliases` | error check | verified | rewritten with a `where` that hands `n` out (error check); old program is `not_handed_out.c` |
Same verdict, program changed so that it still tests something: `owning_other_type`, `_other_pointer` (+ `_dropped`)
got a wrapper of another type; `hidden_block_other_type`, `_struct_output` (+ `_leak`) got a `where` that hands the
local out. `cover_result.c`: description only. `cover_not_escaped.c` got a new twin (`_wrong`).

## New (all `static_local_ext_*` but two `fnptr_ext_static_address_arg*`)
- (C): `reject_nested` (e02), `reject_array_elem` (e12), `reject_loaded` (`owns(**r)`), `reject_leaf_and_array`; accepted
  side: `nested_leaf` (leaf cover in a nested structure) + `_checked`; whole: `hand_out` + `_wrong`.
- (A) by type: the two rewrites above, `reject_ctor_carries` (e05's constructor, made to carry `s`).
- How a local is handed out, each with a not-handed-out positive: `formal_hand_out` (`if (p != &n) abort();`),
  `reads_hand_out`, `live_hand_out`, `counter_wrapper` (the wrapper case).
- Accepted correct programs: e14 (`nested_not_handed_out`), e03 (`get_put`), e11 (`get_bump`), e05 (`ctor`), f02
  (`two_counters`), each with an `error` twin.
- `init_state`: `address_arg` (`owns`), `_reads`, `_member` (each `error permission`); `_internal` and `_file_scope`
  verified (+ `_file_scope_checked`).

## For you
1. **"Through a function pointer too" is not expressible in Part A** [R, record item 1]: a plain type has the empty
   contract, so no pointer parameter of one asks for `owns` or `reads`; contract types are Part B. Written instead:
   `fnptr_ext_static_address_arg.c` (verified: `f(&st)` asks for nothing) and `_checked` (`st` unknown after). A
   must-fail under `owns` through a pointer is Part B's.
2. **`reads_hand_out` is the stop test**: if it verifies (either mode), a wrong program verifies. Also
   `address_arg_reads`. I will report either at once in the frozen run.
3. **Page** (coordinator's doc item): `examples/memory/static_local_callback_error.c` and `_fixed.c` written. Console
   block of `memory.adoc` (replace `@@CONSOLE@@`), output identical in c23 and c++20 [R], run on the frozen **x1** binary
   (this example has no handed-out local; to be re-run on the new build):

       static_local_callback_error.c:17: error: check: this `check` may not hold

   `_fixed.c`: verified (1 function), both modes [R]. **`scripts/check_doc_examples.py` still fails**: `_fixed.c` is an
   orphan until the page includes it (`include::example$memory/static_local_callback_fixed.c[tag=source]` in a
   `[source,c]` block, after "Two ways out"). The fix is the plain one: `static int last` at file scope, `notify`'s
   contract does not name it; `next_event` needs `requires`/`ensures(cerastes_owns(last))`.
4. The page's sentence "or if one of those functions returns a pointer that could point into it in a way cerastes cannot
   tell apart" matches (C); it says "returns", while (C) is about any output atom (a formal's too). [I] A detail only.

## Expectations I am least sure of (lines written from the rule, not measured)
- `live_hand_out` rests on the rule's "owns, reads or live output"; sound either way, pinned as the record says.
- `formal_*`: `requires(live(p))` with an `ensures(owns(*p))` and no `live` in the `ensures` (0052 item 2 allows it, [I]).
- `get_bump_handed_out` / `get_put_handed_out`: `permission` at the call that passes `p` on.
- `owning_not_handed_out*`: `check(p != &s)` follows from the two write permissions; an incompleteness would show here.

## Not done (the frozen run)
Every new and changed Part X test, `-v -j 2`, time per file (those over 60 s named); the `init_state` message checked by
eye (names the local, the call-back, the way out: the harness does not compare text); `f01`, `i01` (and `f02`'s form if
it ends in exit 3) to `pending-probes/` with times.
