# Audit 2: the fixes since audit 1

Base: W/build/m5-0-locals/audit2/scripts/mutate.py, the same as the current file (sha256 8e693311a3bdf68f...).
W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/mutate-locals
S = /tmp/claude-1000/s/870702476662/scratchpad/audit1

**Two blocking findings are open.** Both are gaps beside fixes of this round; both have programs that clang-21, gcc-16 and
`cerastes verify` accept, with bucketed mutants that verify. Both are bucketed on main too, and no file of the tree has either
shape. Findings 1 to 4 of audit 1 are fixed.

## Blocking

**B1. `__extension__ using enum E;` is not refused** (mutate.py:1999). C++20.

    enum E : unsigned { x = 4 };
    int f(int x) CERASTES_REQUIRES(0 <= x && x < 100)
    { { __extension__ using enum E;  CERASTES_CHECK(x - 3 <= 1); }  return x; }

The test looks at the first word of the statement only. With `__extension__` first the statement is read as a declaration of
`E`, and `x` stays typed as the parameter. `3->4` is bucketed and verifies. Program: S/r/a1_ext_using_enum.cpp.
Fix: `using` directly followed by `enum` anywhere in the function makes it unreadable.

**B2. Rule 7 misses declarations of `assert`** (:1787). C23 and C++20.

    #include <cerastes.h>
    void (assert)(int b) CERASTES_REQUIRES(b == 0);
    int f(int x) CERASTES_REQUIRES(0 <= x && x < 4) { assert(x > 5);  return x; }
    #include <assert.h>

`assert` is the user's function here. The mutants `x >= 5` and `x > 4` ask more of the caller (`b == 0`), and both are bucketed
as weaker and verify. The same with `typeof(void) assert(int b) ...`, and with `#include <assert.h>` inside `#if 0` before the
declaration. Programs: S/r/a3_paren_assert.{c,cpp}, b1_typeof_assert.c, b2_if0_include.c.
Fix: a position rule instead of looking for declarations. `assert` is the macro only when the include stands before every
`assert` token of the file and no conditional directive (`#if...`) stands before the include. The macro then always applies.
Cost in the tree: none, see the count under Reproduced.

## Should fix

**S1. The test of finding 3's fix is vacuous** (test_mutate.py:3308). `x` is a parameter and `int a = ...` stands in the same
scope, so the spurious `int x` is refused as "declared twice". With the fix removed the test still passes. Needed:
- `unsigned x` as the parameter, and the declaration in a nested block: typed without the fix, refused with it;
- `int x` as the parameter and `{ unsigned a = c ? 1 : 2, x = 4; CHECK }`: typed when the refusal is replaced by a plain return.

**S2. A template-id inside a declarator** (`declarator`, :2066). `int a = 1, W<1, x, 2>::*p = nullptr;` and
`int *W<1, x, 2>::*p = nullptr;` still declare an `int x`. clang and gcc accept both; the verifier refuses templates until M5.
Program: S/r/a2_memptr.cpp. Fix: a `<` in a declarator refuses the rest of the declaration.

## Notes

- **N1.** A trailing return type is taken for the parameter list when a `}` stands in the real one (:943):
  `auto f(unsigned x = unsigned{4}) -> Fn<int(int x)>` types `x`. Templates again (S/r/a4_trailing.cpp).
- **N2.** `template <int N = int{3}> int f(int x)` is not seen as a template, which rule 6 says is refused. The names are still
  typed correctly (S/r/a5_template_brace.cpp).
- **N3.** `// verify-options: '-'DDECL=...` defines a macro for the harness (it splits like a shell) and is not matched by :1721.
  Fix: split the line with `shlex`, as the harness does.
- **N4.** No test pins an enumerator behind an attribute with parentheses (:1848):
  `int z = sizeof(enum __attribute__((packed)) E : unsigned { x = 3 });`.

## (a) Programs and generators on this file

- No audit 1 program has a wrong bucket now, the unreachable ones included (raw strings raise LexError).
- Declaration generator, the same 63,791 cases: 1,916 typed (6,438 before). Of the 1,370 without `[[` after the type and 400
  sampled others, clang finds none mistyped.
- New statement fuzzer (`?:` with commas and assignments, `T(x);`, typedefs, enums, `extern`, `using`, nested scopes, heads):
  50,000 programs, 4,382 typed, 2,033 of them valid; clang finds none mistyped.

## (b) Outside the reader

`requires`/`ensures` are classified as on main: 0 differences over 287,519 mutants in 10,095 files (29 do not lex, the same ones),
0 id differences, 227 in and 2 out in verified tests. A function after `CERASTES_LEMMA(...)` gets its own parameters, signed and
unsigned (S/r/a8_after_lemma.c). I found no fault in the Python-word and suffix changes; octal literals, `$` names and
non-ASCII names already end as `unknown` or LexError.

## (c) Removal experiment

82 pieces removed one at a time (3 more no longer exist). All the rows of my first table are pinned now. Of the pieces of this
round, these removals pass: the `?`, the `<` and the refusal of the inner comma (S1); the `ghost` word test, which
`[[cerastes::check(true), cerastes::ghost(unsigned x = 4)]];` needs (clang and gcc accept it, the verifier refuses it, S/r/c1_group.c);
the closed list of clause attributes and `_cdiv` (redundant). Of the older ones, N4 is the only gap with a program behind it.

## (d) README rules 1 to 7

They match the code except: rule 6 says `using enum` is refused (B1) and that a template is (N2); rule 7 says "neither declares
`assert` anywhere" (B2); rule 4 names the comma in an initializer but not in a declarator (S2).

## Reproduced

386 self-tests pass with CERASTES_REQUIRE_E2E=1. `--validate` passes. The 24 removed entries are all still in the bucket.
Cost of B2's position rule: 17 files of the tree use the macro; in none does a use or an `#if` stand before the include.
No file has `using enum`.

## Not checked

As before: no run of the EDG comparison or of the verifier over the whole tree. I did not re-read `test_mutate.py` beyond the
new tests and the removal experiment.
