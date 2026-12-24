# Tests agent report (M5.0 typed locals)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/mutate-locals. Nothing committed. mutate.py as of 16:48.

## Status
- `test_mutate.py`: 373 tests (was 299), 358 pass, **15 fail, all from two real wrong typings in mutate.py** (below).
- LocalsOracleTests about 8 s. `oracle.py -j 12`: 385 files, 750 runs, 1119 names compared, 0 disagree, 0 not shown.
- The 3 new C tests pass in both modes (native-ok clang and GCC for the kept file). `--check-headers`: 11354 ok.
  `mutate.py --validate`: exit 0.
- `mutate.py guard_kept_local.c -j 2`: 49 mutants, 32 killed, 11 safe-direction, 4 stillborn, 0 tool failures,
  2 survivors (proposed for the list, below).

## Wrong typings (code against rules; the failing tests stay as written)
1. A parenthesized declarator in a CONDITION is not seen (rule 4: "a declaration in a condition ... is unknown").
   `typedef unsigned U; int f(int x) { if (U(x) = 3) { CERASTES_CHECK(x <= 5); } ... }` types x as the parameter;
   EDG says `x: U`. Same for `if (U(x){3})`, `while (U(x) = 3)`, `switch (U(x) = 3)`, `for (; U(x) = 3;)`,
   `if (N::U(x) = 3)`, `if (W<unsigned>(x) = 3)` (alias template), `if (decltype(0u)(x) = 3)` (EDG: unsigned int).
   Also wrong "whole function" (the check outside the statement is still bucketed). `if (U x = 3)` is handled.
   Suggestion (fail closed): a condition with a `=` or `{` at its top level makes every identifier in it unknown.
2. `using enum` (rule 2, innermost declaration): `namespace N { enum E { x = 3 }; } int f(int x) { { using enum N::E;
   CERASTES_CHECK(x <= 5); } }` types x as the parameter; EDG has a constant of type N::E. Also a global unscoped enum.
   The rules' text does not name it (x is not written in the declaration). Suggestion: any `using` statement other
   than `using namespace N;` and an alias `using A = T;` is unknown to the reader.

## A gap in the rules (no test added)
`// verify-options: -D...` macros are invisible to the reader. With `-DDECL=unsigned x=3` (escaped in the header) and
`{ DECL; CERASTES_CHECK(x <= 5); }`, typed_clauses types x as the parameter and EDG says `unsigned int`. mutate.py
verifies mutants with these options, so it applies to `verified` tests; no current test has such a shape.
Suggestion: a file whose verify-options hold `-D` has no modelled clause, and rule 6 says so.
Reproducer: build/m5-0-locals/tests-agent/dmacro.c.

## Proposed for tests/mutants-equivalent.txt (not edited by me)
- `tests/scalar/guard_kept_local.c:19:41:literal:6->5`
- `tests/scalar/guard_kept_local.c:33:33:literal:6->5`
Reason: `x < 6` and `x < 5` differ only at x == 5, where the first disjunct `x == 5` is already true: the two clauses
have the same value and read the same names in every state (the grid calls them `equal`). The third disjunct is what
makes the pinned 5 -> 6 mutant `weaker`, so it cannot be dropped.

## Oracle: the 26 "not listed"
All 26 were in runs whose walk had failed, caused by my blanking of the ghost wrapper (lemma and spec calls became
code). Checked by rerunning the first helper: 26 of 26 lie in one of its 32 failed runs; with the original text walked,
all are listed. Names: `k` (examples/annotations/lemma.c, lemma_dbl_twice.c), `acc`, `n`
(tutorial/sequences_sum_prefix.c, lemma_sum_prefix_loop.c), `n` (lemma_call_each_iteration.c), `x`
(lemma_prefix_extension.c, lemma_wrapped_{define_l,define_w,id}.c). Today no name is "not listed" anywhere.

Both fixes are in: optional ` lvalue`; a `var`/`param` line that does not match is reported as "listing line not
understood" (in the disagreements, so oracle.py exits 1); the original text is walked with `--no_wrap_diagnostics`,
and a run is accepted with `end walk` and no error but the ghost refusal (listing on stdout, diagnostics on stderr).
The header pattern and the type pattern allow the `@` of a closure type (`<lambda@L4:12>`). `signed int` and
`signed long long` are accepted as signed. Fixtures for `&x`, a lemma call plus ghost local, and a front-end error.

## What was added to scripts/test_mutate.py
TypedLocalsTests (rules 1 to 7, a bucketed and a refused side each), TypedClauseOffsetTests, `locals_oracle(items,
jobs, typing=None)` with its helpers, OracleReaderTests, `e2e_gate` + OracleGateTests (the gate's self-test),
LocalsOracleTests, GuardChangedPinTests (both pinned clauses are `weaker`, and is_safe_direction accepts the mutant).
Your two changes: rule 5 tests follow the new text; `case 1 ... 3:` is now bucketed; rule 4 has the
`int [[gnu::mode(QI)]] x = 3, y = 1;` case (its twin is `int x = 3, y = 1;`).

## Existing assertions changed (no `// expect:` line changed)
1. `test_a_check_over_a_local_or_a_shadowed_parameter_is_not_modelled` renamed
   `test_a_check_over_a_signed_local_is_modelled_and_a_shadow_counts_only_in_its_scope`: `int i` False -> True (rule 2);
   the ended `unsigned x` False -> True (rule 1); added the check inside that scope (False).
2. `TriageRuleTests.asrt` gains `#include <assert.h>` (rule 7); hence `line=3` -> `line=4` in
   `test_an_assert_equality_flip_is_never_bucketed` and `test_an_assert_needs_no_caller_check`.
3. `test_only_the_assert_macro_is_a_check` and `test_an_assert_that_is_not_a_statement_is_not_a_check`: include added
   to the refused sources, or they would pass for the include alone.
4. `test_an_assert_argument_must_be_modelled_like_a_check`: includes; ended shadow False -> True (rule 1); added the
   check inside the scope (False).
5. `AssertDeletionTests.SRC` gains the include (rule 7).
`test_each_source_is_read_once...` is unchanged and passes.

## New C tests
tests/scalar/guard_kept_local.c, tests/scalar/negative/guard_changed_{check,assert}_uninit.c.
**Differs from the task's `requires(x == 5)`:** `requires(x >= 0)`, `ensures(r == x - 5)`, and `y = x - 5` assigned only
when `x != 5`. The clause is the same. With `x == 5` alone, `y > 0` and `x < 6` are never evaluated and many of their
stronger mutants survive; in this shape all die but the equivalent one. The assert form needs the conditional
assignment to compile without `-Wuninitialized` (native-ok is required in tests/scalar).

## Ambiguities in the rules (not pinned either way unless said)
- `int y [[maybe_unused]] = 1;`: the code does not type y; rule 2 says "beside the type". I removed it from the
  positive table (my over-reading). `int [[maybe_unused]] x` types nothing either (clang refuses that form).
- `CERASTES_GHOST(int a = 3, y = 4);` is refused by cerastes-fe in both languages ("spec-only code must be a declaration
  of variables, an expression or a function definition"). The reader tests keep it (rule 2's "each declarator"), but no
  accepted program has this shape.
- `if (int y = g(); y > 1)`: is an init-statement "a declaration in a condition"? Only the refused `unsigned` form is pinned.
- `for (int x : a)`: range-for over a signed variable is not named by any rule.
- Rule 6: `#define N 5u`; a macro defined after the function; `#include "cerastes.h"`.
- Pinned beyond the text's words: `using N::x;` is refused; an unbraced branch is a scope of its own (`if (c) T(x);`).
