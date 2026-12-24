# edg-backend-c report 1, M4.7 session 6: Part T, the encoder (2026-12-24 02:25Z)

**Outcome: Part T's encoder half stands, in W and in the shared build. No walk of item 8 needed a change. The two flips: `fnptr_tab_reject_grant_type.c` is `rejected cerastes-function_pointer_recursion @ L34` (not `verified`, as il-analyst-b predicted); `fnptr_kconst_reject_fn_type_param.c` is `verified`.** [R: both, c23 and c++20, encoder; the second also Silicon c23]

## Built [R]
- `src/backend/encode.cpp`, `fn_routine_signature`: a parameter with `il_fn_depth` 1 (`K2 **`, `K2 *const *`) is read by `fn_type_of(declared, true, at, true)`, as a function's is. The function gained an `at` position (two callers). 18 lines.
- `internal/encoding.md`: item 21, and three sentences that now said otherwise.
- Patch: `part-t-encoder.patch` (against `refs/tmp/m4.7-s6-a1`); copies of both files in `edg-backend-c/after-t/`.

## Item 8 through the table (il-analyst-b's point 1), no code change [R, probes in `edg-backend-c/u/`]
- A recursion that closes through the table is `function_pointer_recursion`: by a declared-only function, by a call through a pointer, with a `const` table, and with the atom under a guard.
- A table under no atom, and a plain type's table: no edge (accepted).
- `static` local of an implementer of K2: `fnptr_ext`/`fnptr_call` of the table's type and their callers hold its atoms (read in the Viper). **No test can tell this from any call through a pointer**: every escaped function counts already. So the plan's test of it is real but does not depend on the table.
- **The signature fallback has no probe** [I]: I found no atom the walk cannot read in a contract without a body (`void *` is refused in a signature; such contracts hold no predicate instance).

## Forms [R]
- Open: plain and contract type; range atom, `owns_range`, quantifier; `const` table; `K2 *t[]` in an unnamed function type; a table of a contract type.
- Refused with the text of before: `K2 *`, `K2 ***`, `K2 *const *const *`, a `K2 *` or `K2 **` result, rows, `[static N]`, an array parameter in a *typedef* of a function type (refused at the typedef).
- **Text changed:** a `volatile` or `restrict` table now says "a `volatile`, `_Atomic` or `restrict` function pointer: M8" (a function's parameter's text). No existing test has it.
- A table of another K2 (argument, implementer) is refused; a `const` table for a `K2 **` parameter is a front-end error.

## Silicon (c23, memrun, two at a time) [R]
`ct_range`, `ct_const`, `ct_const_mut`, `ct_forall`, `ct_owns`, `plain_pp`, `plain_cc`, unnamed `K2 *t[]`, a contract element type, a member beside a table: verified. Twins: `check(false)` fails (`check`) after the call and in the body; an index past the table fails (`precondition`). Sources `edg-backend-c/v/`.

## Proof [R]
- Regeneration of the 1096 test files that hold a function type (1645 runs, 3290 `.vpr` and maps): byte-identical to the orchestrator's `a1/vpr`.
- `rejections.py --base a1/rejections.txt` over W's tests (5806 runs): the only changes from Part T are the two flips. The other lines are Part A's flips and test files that one of the two trees does not have.
- `format.sh --check`: my files conform (it lists `check.cpp`, `lower.cpp`, `selftest_cases92.inc`, not mine).
- Not run: `run_tests.py`, lint, the VIR self-test, `check.sh`.

## For you
1. Record 0076 (yours): "Not built" still lists a `K **` parameter of a function type, and item 10's last point says "not a function type's".
2. Noted, not changed: a typedef of a function type declared again with a C-compatible but different K2 keeps the first silently, as a redeclared function-pointer typedef does today (`typedef k1_fn *slot; typedef unop_fn *slot;`). The first is used everywhere, so nothing false is assumed.
3. For the test writer: `(void)t;` on a table parameter with no atom is a `lifetime` error, as for any pointer.

No process of mine is running.
