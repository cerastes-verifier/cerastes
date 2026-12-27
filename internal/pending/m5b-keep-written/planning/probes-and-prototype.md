# Planning spikes of M5b keep-written (2026-12-26; the owner, question 2001: "Probes and a fork prototype")

Everything here was run. The front end: `cerastes-fe` of the pin move's build at 18:49 local (pin `9a224d16f2`), a copy
in the session's scratchpad; `--il_display`, no prover, one run at a time. Programs: `probes/`; summaries by
`tools/consts.awk` and `tools/tailconsts.awk`.

## 1. IL probes at the pin

**p1.cpp** (named constants in a function's constant expressions):
- `enum { W = 2 * 8 };` (namespace scope), `constexpr int x = W + 1;` in `f`: the constant 17 has **no expression**,
  position 6:21 to 6:25, `null_pointer_constant_ruled_out` TRUE: a literal to any reader. An ordinary form is dropped.
- `enum { V = 5 };`, `constexpr int x2 = V + 1;`: expression kept. `const int N = 2 * 8;`, `constexpr int x3 = N + 1;`:
  kept. `const int x4 = W + 1;`: kept. `int a[W + 1];`, `int b[N + 1];`: kept as scope references ("constant-expr
  referrer"). `case W + 1:`: kept.

**p2.cpp** (what everyday constants look like):
- `int z {};`, `int z3 = {};`: an integer 0 with no position, no expression and no flag. `int z2 = int();`: 0 with an
  expression and a position.
- `P p = {7};`, `P q {};`, `constexpr P r {};`, `constexpr int ca[3] = {4};`: a `ck_aggregate` with `partial_aggr_value`;
  there is **no constant** for a member or element left out.
- `long l = 3;`, `char c = 65;`, `double d = 1;`: the literal, and a second constant with an expression (a cast over the
  literal) and `orig_type`. `-1`, `+6`, `(int)8`: the literal and a result with an expression.
- `(5)`: **one constant, position 18:13 to 18:15 (the parentheses), no expression.** `9u`, `true`, `'a'`: the token.
- `true ? 13 : 14` in a `constexpr` initializer: 13 with an expression. `int e = B;`: expression and `orig_type`.
- `enum E { A = 1, B, C = B + 1 };`: A a positioned constant without expression (`is_named_constant_definition`); B the
  same, no expression; C with an expression.
- `nullptr`: 0 with `nullptr_keyword`, `implicit_cast`, an expression and `orig_type`. A string: `ck_string` with a position.
- `g(P{21, 22})`: an aggregate with `explicit_cast_applied`, elements 21 and 22 as positioned literals.

**p3.c** (C23; `constexpr` is not read by the front end in C and was taken out): `static const int x2 = W + 1;`,
`const int x3 = W + 1;`, `int a[W + 1];`, `struct P p = {W + 1};`, `static struct P q = {.y = W + 1};`,
`static_assert(W + 1 == 17, "");`, `case W + 1:`, `sizeof(char[W + 1])`: **every constant keeps its expression**; four
scope references. No dropped constant was found in C.

**The four probes before the fix** (`x9_find`, `z21`, `c09`, `dropped_case`): no expression and no scope reference
for the bound (`x9_find`, `z21`); `c09`'s initializer 2 without expression; `dropped_case`'s label 2 with
`is_result_of_constexpr_call` and no expression.

## 2. The prototype (old computer, lane `~/cerastes-lanes/keep-written-proto`, deleted after the planning)

`proto-mixed.diff`: in `check_node_for_mixed_memory_regions` (`il.c` 27171) the walk is suppressed below an
`enk_constant` whose constant lies in file scope (9 lines). Built from an export of the fork at `9a224d16f2` and of
this branch's `CMakeLists.txt`, `cmake`, `src`, `include`, `scripts` at `5408be799f`: a stock `cpfe` (`linux-clang-debug`,
clang 21) and `cerastes-fe` in cerastes's configuration, each in about 90 seconds (`tools/build.sh`); an unpatched twin
the same way (`tools/build-orig.sh`).

**After the fix:**
- `x9_find`: "array-bound referrer: file-scope type: int [3]" and "constant-expr referrer: file-scope constant: 3" on
  `f`'s scope; the literals of the bound's tree are there (`'a'` 97, the zeros). The statement expression needed no
  copy; exit 0.
- `z21`: "constant-expr referrer: file-scope constant: 4".
- `c09`: the initializer's constant 2 has an expression; a reference for the inner bound.
- `dropped_case`: the label's constant 2 has an expression (and still the call mark).
- `p1`: `constexpr int x = W + 1;` has its expression. `p2` and `p3`: the summaries are byte-identical to the pin's.

**The corpus** (`tools/cmp2.sh`; `cmp2-result.txt`): the IL display of both front ends over 5,301 files of the tree at
`5408be799f` (every `.cpp` under `tests` and the doc examples, 1,364; the `.c` files of `tests/scalar`,
`tests/annotations`, `tests/vlibc`, `tests/il` and the examples, and every tenth `.c` of `tests/memory`, 3,937),
addresses normalised: 4,982 identical; 319 differ, each with the same count of `expr:` lines and of scope references
on both sides; a rerun of four of them gave three identical and one that differs by `time_of_compilation` and
`__TIME__` alone, which also differ between two runs of one binary. **No file gains or loses an expression or a
reference.** The walker's listing (`--cerastes_walk`) is identical for both front ends on all 5,301 files and on the
probes too: it does not show this change.

**Not run:** the fork's test suites (IL write and read, lowering, the generating back ends); any verifier run; the
tests of the pin move's Commit 3 (they are not in `5408be799f`).
