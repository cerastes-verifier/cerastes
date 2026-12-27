# edg-backend-k, report 2 (READY-2): constants the front end computed and kept nothing of; the statement-expression gap

`W` = worktree m5b, `S = W/build/m5b/p1`, `K = S/edg-backend-k`. [R] run or read here, [I] inferred. 2026-12-26, about 22:30Z.

## Outcome
`W/build` holds it. **No existing test changes its outcome** [R]. Patch (all unstaged `src`, J's too): `K/commit3d-src.diff`, applies to the index.

## Unsound beyond Audit K, all refused now [R]
- A `case` label, standard C++: `K/u/case.cpp` verified `r == 2` with Silicon; g++ 16, clang 21 (libc++ too) return 0.
- A global `constexpr`/`const` array element, **no dropped expression**: `K/r/g_arr_cmp.cpp` verified `r == 2`; the compilers give 1.
- Accepted before (stopped at Silicon): a local `constexpr` array, a `static` local array, a global struct and array initializer (`K/r/{cxarr,local_static,int_s,int_arr,p_struct}.cpp`).

## The rule as built
A constant of a verified file that holds no expression (nor the function's local reference) is refused when a call was evaluated for it (`is_result_of_constexpr_call`, builtins too), or when it has no source position and is none of the **named kinds**:
1. a written literal or enumerator (holds its position);
2. a string literal's constant (`ck_string`);
3. a **zero** (integer, `false`, null character, enumeration 0, null pointer): `{}`, `T()`, an element or member a braced list leaves out, the `return` added at the end of `main`; **not for an array bound**;
4. a positionless element that `init_element_value` reads (the literals of a temporary `S{1, 2}`; an aggregate's list shares no constant, so the call mark is on it).
(`is_named_constant_definition` is accepted with kind 1.) An array bound (`reject_bounds`): expression, or position and no call mark.
Message: `error #cerastes-unsupported_expression: a constant that the front end computed without keeping what was written is not supported by "cerastes verify" (decision 0012)`. The driver reports it behind the mode gate, one a line, only when nothing else refused.
- **Position alone does not tell** (my first answer was too wide): a `case` label's constant takes the label's position, so a dropped label looks like a literal; the call mark catches it. The mark alone does not do either: a shared constant loses it (`alloc_shareable_constant`, seen on a dropped bound).
- **What the zero kind rests on** [I]: a computed 0 that was shared would pass; the one shared slot seen is the bound, which is excluded. Probed in 11 places with a dropped computed 0 (`K/z0/`): all refused but `static_assert` (below).
- **Why the hook `constant_without_expr` missed it:** it only takes the branch for a converted constant (`orig_type`, no `expr`); a computed one has neither and fell to `literal()`.

## The check (contract, for S15)
`bool Encoder::kept_constant(a_constant_ptr c, const a_source_position& at)` takes a constant whose value is about to be used and the nearest position known, and returns false, noting the position, when the constant is not as written and the position is in a verified file (or there is none). Every note fails the run unless the run is refused already, so a caller may go on, and stops only if it has nothing safe to go on with.
It refuses only a constant **without** an expression: a member read that the front end folded keeps its expression (`K/d/e.il`) [R]. An element reader that takes a temporary's literals wraps itself in `const FrontEndsOwn element {*this, true};`.

## `static_assert` (question answered: (a))
No dropped form of a condition exists: 14 forms at block and namespace scope all keep their expression (`K/z0/sa_forms.cpp`, gdb) [R]. **Drop** `reject_constant_static_assert_wrong.cpp`. The check now runs ahead of every early return anyway (`static_assertion_condition`, `encode_named_enumerator`, `address_constant`, `fn_initial_constant`).
test-mutator-6's other 12 files: all as expected with this build (`T/cmp.sh`) [R].

## Gate (Audit K item 1) and note 6
A statement expression is refused when it holds a `;` or `if`, `while`, `for`, `switch`, `do`, `try`, `goto`, `return`, `asm`; 13 self-test lines. A refused bound without a position is reported without a place.

## Functions of `encode.cpp` touched (line in `W`)
On S15's list only `read_struct_global_init` (21056): **one inserted line**.
Inserted 1 line: `constant_value` 18300, `static_assertion_condition` 18940, `address_constant` 20114, `read_array_element` 21346, `encode_named_enumerator` 23532, `fn_initial_constant` 43335, `init_element_value` 45125, `Encoder::run` 53098, `verify_encode` 53608, class declaration 228 (3).
Inserted: `switch_statement` 48369 (5); new members at 51148 (76); `collect_constants_not_kept` 53536 (18); `reject_bounds` and its helpers 22969 (J's block and mine).
Changed: `decimal_value` is now a **non-static** member (static callers use `integer_text`; a new static caller on `s15` would not compile), `lone_zero_chain` 5146, `fn_source` 30906, `heap_is_null` 37389, `constant_int128` 49635/49639.
Also `verify_config.h` (two fields), `verify_main.cpp`, `two_readings.{h,cpp}`, `selftest.cpp`.

## The last sweep (`K/sweep5`, J's list, both gates and this rule) [R]
17,284 of 17,284 regenerated; record: no header mismatch (6,577 runs); compare with `proof-c2.expected`: **UNEXPECTED 0** in `.vpr`, record, texts, other runs, listing. Against `proof-c1/c3a-*`: every `.vpr`, raw rejection output and other run of an existing file is identical; 9 listings differ only in where a path wraps. Only new files of today are added. No Silicon; readings sweep not run.
(`proof-c1.sh`'s own default expectations report one listing line, `fn_type_contract_owns_incomplete.c`: Commit 2's.)

## Checks
`--selftest` 1371 pass; `format.sh --check` 174 conform; no compiler warning [R]. Silicon this round: 2 runs (the two unsound programs). counsel: 0. Not run: `run_tests.py`, the lint, `run_selftests.py`, the fork's build.
