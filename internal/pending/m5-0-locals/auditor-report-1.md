# Audit 1: typed locals in mutate.py

Base: the frozen snapshot; every finding was re-run on the current scripts/mutate.py (sha256 66eac38a8024...).
W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/mutate-locals
S = /tmp/claude-1000/s/870702476662/scratchpad/audit1

Verdict: NOT ready to commit. Four blocking findings are open in the current file. Each has a program that clang-21,
gcc-16 and `cerastes verify` accept, with a bucketed mutant that verifies and is not weaker in C. No file of the tree has
any of these shapes today, so no current bucket entry is wrong.

## Blocking, open in the current file

**1. A type name followed by an attribute: the declaration is not seen** (mutate.py:1997 with `[` in `_AFTER_A_VALUE`,
:1720; and `declaration`, :2000-2010). C23 and C++20.

    typedef unsigned T;
    int f(int x) CERASTES_REQUIRES(0 <= x && x < 100)
    { { T [[]] x = 4;  CERASTES_CHECK(x - 3 <= 1); }  return x; }

`x` is typed as the `int` parameter; EDG says `x: T`. The mutant `3->4` is bucketed and verifies. In C the clauses hold for
x in {3,4} and x in {4,5}: incomparable.
- Two paths: `T [[` is read as a subscript expression; `const T [[]] x`, `static T [[]] x`, `enum E [[]] x`, `struct S [[]] x`
  declare a variable called `T`/`E`/`S` instead.
- Also in a `for` head, and as `CERASTES_GHOST(T [[]] x = 4);` (accepted by the verifier).
- Rule 3 says "a declaration with another attribute" is never typed. The hole is on main too.
- Programs: S/s/s1_type_attr.{c,cpp}, s6_ghost_type_attr.c, s7_const_type_attr.c.
- Fix: in both places, `[` directly followed by `[` refuses every name of the statement.

**2. `CERASTES_LEMMA(...)` in a body declares a ghost local that is not seen** (:1885 without a `;`, `annotation` :1919 with
one). C23 and C++20. A regression: main does not bucket it.

    { CERASTES_LEMMA(unsigned x = 4)  CERASTES_CHECK(x - 3 <= 1); }

The macro expands to `static_assert(...); [[cerastes::ghost(unsigned x = 4)]];`. EDG says `x: unsigned int`; the reader says
the `int` parameter; the mutant `3->4` is bucketed and verifies.
- Programs: S/s/s3_lemma.{c,cpp}, s9_lemma_semi.c.
- Fix: a closed list instead of a prefix. Only INVARIANT and DECREASES may stand without a `;`; only CHECK, GHOST, FOLD,
  UNFOLD, INVARIANT and DECREASES with one; any other `CERASTES_X(` makes the function unreadable.

**3. A comma inside an initializer is taken for the next declarator** (:2025). C23 and C++20. A regression: main does not
bucket it.

    int f(unsigned x, int c) CERASTES_REQUIRES(x == 4)
    { int y = 0; { int a = c ? y++, x = 4 : 2;  CERASTES_CHECK(x - 3 <= 1); }  return 0; }

The middle operand of `?:` is a full expression, so this assigns the unsigned parameter. The reader declares an `int x`. The
mutant `3->4` is bucketed and verifies.
- Same path with template arguments: `int a = W<1, x, 2>::v;` and `int a = h<1, x, 2>();` type an unsigned `x`. The verifier
  refuses templates today; M5 brings them.
- Programs: S/s/s4_ternary.{c,cpp}; S/p/c06_template_args.cpp, d10_fn_template_args.cpp.
- Fix: once an initializer has a `?` or `<` at its top level, a later comma refuses the rest of the declaration.

**4. A C variable whose name is a Python word is evaluated as Python** (`clause_relation`, :855; `clause_is_modelled`, :1038).
Not a typing error; an older defect of the grid. Main has it for parameters; this change extends it to locals.

    int not = -3;  CERASTES_CHECK(not + 5 <= 5);      // C23

Python reads `not (+5 <= 5)`. The mutants `not + 6 <= 5`, `not + 5 < 5` and `not + 5 <= 4` are all STRONGER in C; all three
are bucketed and verify. `int True = x; CERASTES_CHECK(True == 2 || x >= 0);` has the same fault (`2->1`).
- Programs: S/l/g1_not.c, g2_True.c, g3_param_not.c.
- Fix: `clause_is_modelled` refuses an identifier that is a Python keyword. This also covers `requires`/`ensures`.

## Should fix

**5. The self-tests do not pin every rule** (test_mutate.py:2901 says removing a rule, or a part of it, makes a test fail).
I removed 65 pieces of the code one at a time and ran the typed-locals classes; 22 removals passed. Many are redundant or
defence in depth. These are not: with the piece removed, a program is mistyped (clang agrees `x` is not an `int`):

| Removed | Program that needs it |
|---|---|
| refuse at :1909 (a definition in a statement) | `{ enum E : unsigned { A } x = A; CHECK }` |
| refuse at :1944 (a definition in a head) | `for (enum E : unsigned { A } x = A; x < 1; x++) { CHECK }` |
| the refusal of every definition in `__init__` | `switch (c) { case sizeof(enum E : unsigned { x = 3 }): CHECK }` |
| `len(parts) > 1` at :1952 | C++ `if (T x; c) { CHECK }` |
| the splice in a directive, and the unknown directive word, in `file_facts` | `#def\<newline>ine DECL unsigned x = 3` |

Findings 1 to 3 need tests too. The battery already covers `struct S { int a; } x;`, but it is not a self-test.

**6. A signature found in the wrong place** (:935). `u` stops at a `}` or `;` inside the parameter list, so the first
`ident (` after it is taken for the parameter list.
`int f(unsigned x, int a[sizeof(struct { int q; })], int g(int x))` and
`int f(unsigned x = unsigned{5}, int g(int x) = nullptr)` type `x` as int. clang and gcc accept both; the verifier refuses
function pointers today. Older than this change, and it affects `requires`/`ensures` as well.
Programs: S/p/d03_fnparam_c.c, d04_default_arg.cpp.

## Notes

**7. Rule 7, a block-scope declaration.** `{ void assert(int b); assert(x > 5); }` with `#include <assert.h>` after the function
counts as the macro (:1775), though rule 7 says "declares". clang and gcc accept it; the verifier refuses it (S/p/e02).
**8. Raw strings with a prefix.** `u8R"`, `LR"`, `uR"` and `UR"` are not refused by `lex` (:340), so they can hide a declaration.
The verifier refuses such literals until M8 (S/l/g5_raw.cpp). Fix: refuse any prefix that ends in `R`.
**9. Rule 6's text.** It says "the C and C++ standard headers"; the code accepts any `<name>` in lower case (:1710, :1762).
**10. A wrong comment and battery case.** :1885 and the battery's "loop annotations" put the annotations between a loop's head
and its body. EDG refuses that (#3605); they stand before the loop. The code handles the real position.
**11. README.** "or `y > 0` were `y + 1 > 0`, the mutant is a wrong program" holds only if `y` can be INT_MAX. That half has no
pin. I checked it by hand: the verifier reports the overflow (S/l/l4_overflow_local.c).
**12. oracle.py:30** exits 0 when names are "not shown". The self-test does fail on them.
**13. The plan's evidence item 2 asked that every newly bucketed mutant survive.** 14 do not. The explanations hold, but the
status text should state 213/12/2, not "all survive".

## Fixed since the snapshot, confirmed on the current file

`using enum E;` (also with a global enum) and `-D` in `verify-options` are no longer bucketed; I had found both with verified
programs. The condition with a parenthesized declarator is refused too.

## Review of the two new list entries

guard_kept_local.c:19:41 and :33:33 `literal:6->5`: **accepted.** `x < 6` and `x < 5` differ only at x == 5, where `x == 5` has
already short-circuited; `y` is read in exactly the same states. Both applied together verify in C23 and C++20.

## Reproduced

- mutate.main.py is main's file. Over 10,095 files (29 do not lex) and 287,519 mutants: 0 id differences, 0 differences in
  `requires`/`ensures`. In verified tests 227 mutants join and 2 leave (snapshot).
- The later fixes change the typed clauses of one file, tests/annotations/pp_cmdline_plain.c, and no bucket differs from main there.
- All 24 removed entries are in gained.json; for each I read the source and the two clauses: each is weaker over typed names.
  `--validate` passes.
- The three guard files give their headers' verdicts in both modes.
- The stillborn reason (`logical_operand_parentheses`), on one of the 12.
- test_mutate.py: 375 tests pass with CERASTES_REQUIRE_E2E=1.
- The EDG comparison: 81 names in 30 random files, 0 disagree, 0 not shown. Given my programs, it reports findings 1, 2 and
  3, so it is not vacuous. It cannot see finding 4.

## Tried without a finding

- 63,791 generated declarations (specifier x attribute x declarator x initializer x position, both languages). The reader typed
  `x` in 6,438. Of the 1,370 without `[[` after the type, clang finds none mistyped; the rest are finding 1's shape (400 sampled).
- The bucket's argument for locals: an address-taken uninitialized local, a static local, a ghost `int`, and an overflow in
  the weakened part. Ill-defined mutants were killed; the others were correct programs. A ghost `int` has the C type.
- `T(x);` after a ghost `x` in the same scope: the reader keeps it typed, and EDG refuses the program (#101).
- Ghost statement followed by a check, by a block or by a statement, and `[[__cerastes__::__ghost__(...)]]`: mistyped by the
  snapshot, but EDG or the verifier refuses each (S/p/c08 to c11). The closed list of finding 2 covers the first three.

## Not checked

- The EDG comparison and the verifier run over the whole tree (your limits): I read your logs and sampled.
- Whether the loop variant of the uninitialized-local argument holds: my loop program did not verify, so it shows nothing.
- vlibc headers beyond their macros (only include guards), and the documents other than tests/README.md, 0015 and the plan.
