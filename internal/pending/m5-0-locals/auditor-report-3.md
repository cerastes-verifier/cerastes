# Audit 3: the patch since audit 2

**One blocking finding is open: `#pragma pop_macro("assert")` defeats rule 7.** A one-line move fixes it. Everything of report 2 is
fixed. I found nothing else that `cerastes verify` accepts.

Base: W/build/m5-0-locals/audit3/scripts/mutate.py, the same as the current file (sha256 44a3282c20270b54...).
W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/mutate-locals
S = /tmp/claude-1000/s/870702476662/scratchpad/audit1

## Blocking

**C1. A pragma can take the `assert` macro away again** (mutate.py:1779). C23 and C++20. `cerastes verify` ACCEPTS it.

    #include <cerastes.h>
    #pragma push_macro("assert")
    #include <assert.h>
    #pragma pop_macro("assert")
    void (assert)(int b) CERASTES_REQUIRES(b == 0);
    int f(int x) CERASTES_REQUIRES(0 <= x && x < 4) { assert(x > 5);  return x; }

`assert` was undefined at the push, so the pop undefines it, and `assert(x > 5)` calls the user's function. The include stands
first and no `#if` precedes it, so rule 7 says "the macro". The mutants `x >= 5` and `x > 4` ask more of the caller, are bucketed
as weaker, and verify. clang-21 and gcc-16 accept the program. Main buckets them too. No file of the tree that includes
`<assert.h>` or `<cassert>` has such a pragma.
Program: S/r/d1_pop_macro.{c,cpp}.
Fix: set `names_assert` (:1792) before the `continue` for pragmas (:1779), so that a pragma that names `assert` counts like
`#undef assert`. The operator form `_Pragma("pop_macro(\"assert\")")` is refused by the verifier (`preprocessor_state_change`,
S/r/d5_Pragma.c); a string token that contains `assert` after `_Pragma` could be refused in the same place.

## Notes (all need templates, which the verifier refuses until M5)

- **n1.** The `->` test (:947) does not cover a trailing `requires` clause:
  `int f(auto x = unsigned{4}, unsigned y = unsigned{4}) requires C<int(int y)>` types the unsigned `y` as int (S/r/d2_requires_clause.cpp).
  A rule for both: when the scan began inside a `(...)`, look for a signature only if the word before that `(` starts with
  `CERASTES_LEMMA`.
- **n2.** Not a typing matter, and on main too: a function template with a default template argument (`template <int N = 3> int f(int x)`)
  gives no mutant at all. `function_bodies` (:420) takes the `=` for an initializer. From M5 on such a body would be skipped
  without a word. For M5's list.

## (a) Programs and generators

No program of reports 1 and 2 has a wrong bucket. Declaration generator: 63,791 cases, 1,916 typed; of the 1,370 without `[[` after
the type and 400 others, clang finds none mistyped. Statement fuzzer with a new seed: 25,000 programs, 2,168 typed, 1,045 valid, none
mistyped.

## (b) The patch

- `using enum` in the span, `<` in a declarator, the `shlex` split, `->` and the leading `>`: no fault found but C1 and n1.
- Tree: 0 id differences, 0 `requires`/`ensures` differences over 287,519 mutants, 227 in and 2 out in verified tests.
- I removed the 16 pieces of the patch and of report 2's gaps one at a time: a self-test fails for each. S1's two cases are real now.
- 389 self-tests pass with CERASTES_REQUIRE_E2E=1; `--validate` passes.

## (c) README

- Rule 4 matches. Rule 6 matches for every function that gives mutants.
- Rule 7 matches except for C1. After the fix, "another directive (`#define`, `#undef`)" should also name `#pragma`.

## Not checked

The EDG comparison and the verifier over the whole tree, as before.
