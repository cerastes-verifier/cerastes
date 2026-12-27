# test-mutator-c, report 2 (2026-12-27, about 17:20Z): const_arr_ptr_null_* and const_arr_ptr_pick_*

## Outcome
**Every computed null and every picked address is refused at the element; every written form is accepted and verifies; every twin fails at its lines.**
21 files in tests/memory/ and negative/, run through run_tests.py with Silicon on `edg-backend-b/cerastes-d`: 47 results, 0 failed [R test-mutator-c/logs/np_final.log].
No form that should be refused verifies, so no URGENT file. W/build/cerastes is newer (11:59:30 local, `cerastes-e`) and I did not run it. Counsel calls: none.

## Files [R list: test-mutator-c/nullpick.lst]
Positives (verify, native-ok, both modes unless said):
- `const_arr_ptr_null_written.c`: `NULL`, `0`, `nullptr`, `(int *)0`, an element left out, in static, static local, frozen local, member array (static and frozen), element leaf (both), row (both). 
- `..._null_written_braces.cpp`: `{}`, `ip()`, a `constexpr` pointer written null (your correction 1). `..._null_written_void.c` (C): `(void *)0`.
- `..._null_callback_written.c`: written nulls in a function-pointer matrix and an element's callback member, static and local.
- `const_arr_ptr_pick_written.c`: `&g`, `(&g)`, `(int *)&g`, an array's name, in every place.
Must-fail twins (`precondition`, one claim a function): `negative/..._null_written_wrong.c`, `..._braces_wrong.cpp`, `..._void_wrong.c`, `..._callback_written_wrong.c`, `..._pick_written_wrong.c`.
Must-refuse (`unsupported_expression` at the element):
- null: `..._null_library_{static,local,leaf}.cpp` (`sizeof(std::string) - 24`: static, static local, frozen local, member array, element leaf, row, new struct's scalar leaf); `..._null_computed.cpp` (`1 - 1`, conditional, address comparison, a read of another array's element, frozen local); `..._null_computed.c` (`1 - 1`, `(void *)(1 - 1)`, conditional); `..._null_callback.cpp` (matrix and element callback, both values).
- pick: `..._pick_static.cpp`, `..._pick_places.cpp` (row, member array, element leaf, struct scalar leaf, and the follow-on line: your correction 2), `..._pick_local.cpp`, `..._pick_callback.cpp`, `..._pick_arithmetic.cpp` (`&g + 0`, `(0, &g)`, a named `constexpr` pointer holding `&g`).

## Times (one mode, one run each, load 36 to 70) [R logs/np_times.log]
Positives 14 to 27 s, `pick_written.c` 58 s; error twins 15 to 22 s; refusals 0.1 to 13 s.

## What the runs showed (none unsound)
1. Local forms and the callback forms of pick were refused before edg-backend-b's change, by other texts (library class size in code; "not a function's name"); they still are. So `pick_local` and `pick_callback` do not test the new rule.
2. `&g + 0` is refused by an older text that speaks of "an array member of `g`": the text is wrong for it, tag and line right.
3. Test-writing limits met, all fail closed: a contract cannot compare a pointer with a static array (`p == a3`, `p == &a3[0]`); in C a local `const` callback matrix read by literal indexes inside an argument is refused (record 0076 item 10), so those cells are read by a variable index; GCC C warns on `{}` around a scalar, so `{}` is in a .cpp file.
4. Before your corrections I probed 20 further places for a computed null (typedef'd array and element, braced scalar, nested element structures, nested member arrays, by-reference read, loop local) on `cerastes-b`: all refused, some first for another reason (C99 designator, template, parenthesised array initializer). Not rerun on -d. [R probes/adv, task output]

Also from report 1: 30 files there, unchanged; `test-mutator-c/new-files.lst` now lists all of mine. `--check-headers`: 15064 ok.
## Not done
The final pass (all new files and the 21 flips) on the frozen final build, and `viper_mutate.py` over the new twins.
