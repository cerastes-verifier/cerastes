# test-mutator-4, report 2: drafts for question 1609

Drafts in `test-mutator-4/drafts-1609/scalar/` (14 files; `W/tests` untouched, `edg-backend-j-state.md` did not exist at 19:30Z).
Move: `cp -r <drafts>/scalar/. W/tests/scalar/`.

**One thing to check before moving:** the record names no category. I wrote `cerastes-unsupported_expression` as an ASSUMPTION. If J's text has another:
`sed -i 's/cerastes-unsupported_expression @/cerastes-<tag> @/' drafts-1609/scalar/negative/reject_array_bound_*.cpp`

**State without the rule (frozen/t2) [R]:** all 11 must-fail files verify, so each tests the new rule alone; the positive verifies; its `error check` twin fails at L11. None run through the harness, none run with the rule.
- 9 wrong programs (`negative/reject_array_bound_*_wrong.cpp`): x9, b5, d3, v8, w2, w3, x7, d4, v9. `f(1)`: g++ 16 returns 2 at -O0 and -O2 (d3: 1 at -O0, 2 at -O2), clang 21 returns 1 at both.
- `..._kinds.cpp`: a `constexpr` library call, a statement expression, an assignment, a trait, `__builtin_constant_p`, a read of a plain variable (`true ? 3 : n`, EDG folds it), `new`.
- `..._places.cpp`: a namespace initializer, a default argument, `sizeof`, a local's `__typeof__`, a `static` initializer.
- `array_bound_accepted_forms.cpp` (native-ok: g++, clang with -Werror) and `negative/array_bound_accepted_forms_wrong.cpp`.
All must-fail bounds are under a pointed-to array (`(int (*)[X])0`): in a declared array, a typedef, a member or a parameter an older rule already refuses the library call, so J's rule may add a second report there; no draft pins that.

**For J [R, at t2]:**
- A comma in a folded bound is already refused ("the comma operator in ... an expression the compiler folded"), though item 3 lists comma as accepted. The positive has no comma.
- A `constexpr` global in a member's bound is already refused ("not a local or a parameter"); the positive uses a literal there.
- Off the written list and verified today in a declared array, so newly refused: `sizeof(new int)`, a compound literal under `sizeof`, `sizeof "ab"`.

Nothing of mine is running. counsel: 0 calls.

## Addendum: questions 1610 and 1611 (20:10Z; `edg-backend-k-state.md` did not exist; `W/tests` still untouched)

Tag `cerastes-unsupported_expression` is now from J's and K's briefings, no longer assumed.
- `drafts-1609/scalar/` (14 files): the positive has J's additions, plus `negative/reject_array_bound_list_edges.cpp`. With J's 1609 build (14:58) every 1609 draft gives exactly its expect lines [R].
- `drafts-1610/scalar/` (16 files): `reject_mode_query_{names,static_assert,c,paste,command_line,system_macro,contract,dropped_bound_wrong}`, `reject_statement_expression_{argument_order_wrong,dropped}`, the positives `mode_query_system_headers.cpp`, `statement_expression_braced_lists.cpp`, `statement_expression_c.c`, each with an `error` twin.
- `drafts-1610/system_fixture/`: `sysfix_mode_query.h` (for `scripts/testdata/system_fixture/include/`) and `test_run_tests.diff` (SystemFixtureTests' list; `git apply --check` on W passes; the self-test not run).

[R] With J's 1609 build, which has no gate, every 1610/1611 must-fail verifies (the system-macro one not run: the header is not in the fixture directory), so each pins the gate alone; the positives and twins give their expect lines; the positives build with both compilers under -Werror.
`x9_find` shape and `order_max`: g++ 16 returns 2, clang 21 returns 1, at -O0 and -O2 [R].
**Which rule reports a 1609 draft:** 1609's alone, one report, in all of them (the new gate is last, so silent for the whole file).
**Assumed, to check against K's build:** one report a line, at the line of the name or of the `(`; so `..._dropped_bound_wrong` expects two lines (`({` and the name), and `names` two for `if consteval`.
**For the record/list [R]:** in a declared array's bound an older rule refuses an element of a local `constexpr` array and `sizeof *&x`; the positive takes the element under `sizeof` from a file-scope array.

## Moved into W (20:50Z), K's build
31 new files (30 tests, `sysfix_mode_query.h`) with `git add -N`, and `scripts/test_run_tests.py` (SystemFixtureTests' list, unstaged). Nothing newly staged.
[R] the 30 tests through `run_tests.py`: 42 checks, 0 failed (`test-mutator-4/run-w2.log`); SystemFixtureTests 6/6; `--check-headers` 14469 ok; `check_paths.py` ok. No must-fail verified.
Commit 3's tests/ and scripts/: 83 new files and 1 modified (`test-mutator-4/commit3-tests-final.txt`).
Corrections of my own lines after a first run (question 160): `reject_mode_query_c.c` gained L20 (the identifier's use is a second line);
10 files gained `frontend-warning` lines (the front end's own warnings on the queries), with their line numbers moved by that; two locals got `[[maybe_unused]]`.
