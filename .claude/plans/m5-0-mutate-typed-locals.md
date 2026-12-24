# `mutate.py` learns typed locals (side session before M5a)

## Context

`scripts/mutate.py` sorts surviving mutants. A weaker `CERASTES_CHECK` or `assert` is a correct program, so it goes in
the `safe-direction` bucket and needs no reviewed entry. The classifier trusts that only when every variable of the
clause is a signed builtin **parameter**; it does not read local declarations. So 24 entries of
`tests/mutants-equivalent.txt` rest on a reviewer's reading. You asked for this before M5, with its own audit
(2026-10-27, question 11; `plan.md` "Before M5", `internal/notes/m5.md`). No live branch (m4.7, m5b, s12) touches
`mutate.py`, its test or the list.

**Found while planning: the bucket is wrong today for shadowed parameters.** The shadow test only sees a name that
follows another identifier. It misses `unsigned a = 1, x = 3;`, `unsigned &x = u;`, `auto [x, y]`, `typeof(1u) x`,
`W<int> x`, `enum { x = 3 }` and a lambda capture, and it buckets a user's own function or macro named `assert`. No
test in the tree has these shapes. The new reader replaces that heuristic instead of adding to it.

**What is at stake:** test quality only. A wrong bucket hides a weak test; it cannot make a wrong program verify.

**Your answers (2026-12-23):** close on the PR tier, not the full check (an exception to `CLAUDE.md` for this session);
Opus for every audit round.

**Measured with a prototype on `main` at a2c6abbe31** (2,715 verified tests and doc examples):

| | Result |
|---|---|
| Mutants that join the bucket | 219 in 48 files (`tests/memory` 171, `tests/scalar` 23, doc examples 22, `tests/annotations` 3) |
| List entries that go stale | exactly the 24 expected, in 6 files |
| Mutants that leave the bucket | 2, both in `tests/annotations/lemma_own_header.c` (rule 6; the file is not in the list) |
| Prototype typing against EDG's own name resolution | 899 names agree, 0 disagree; the 4 unmatched names in checks include struct members; the 27 in asserts are not comparable that way (Evidence, item 1) |
| Declaration and shadowing battery | 64 cases, all as expected |

The prototype is `/tmp/claude-1000/s/870702476662/scratchpad/proto.py`. It is evidence and a starting point, not the
code to land.

## The rules (this text goes into the docstring and `tests/README.md` first)

They apply to `CHECK` and `ASSERT` clauses only. `requires`, `ensures`, the grid, the linearity rules and the
`==`/`!=` rule do not change. Anything the reader does not understand is `unknown`, so it must be killed or listed.

1. **The reader walks the body statement by statement** with one scope per block, `for` head, `if`/`while`/`switch`
   head and branch. A clause counts only if the walk reached it as a statement of its own (`CERASTES_CHECK(e);` or
   `assert(e);`), and it sees the names visible at that point.
2. **A name is typed** when its innermost visible declaration is a parameter or a local of a signed builtin type, by
   the existing `is_signed_builtin`. `const`, `static`, `register` and `constexpr` are allowed, so is
   `CERASTES_UNINIT`, and so is a declaration in `CERASTES_GHOST(int g = x);`.
3. **Never typed:** `bool`, plain `char`, unsigned types, typedef names, `auto`, `volatile`, `extern`, `thread_local`,
   pointers, references, arrays, and names declared later, out of scope or not in the function (globals).
4. **A name in a declaration the reader cannot parse is unknown in the whole function:** structured bindings,
   `typeof`, templates, `ns::T x`, parenthesized declarators, a type defined inside a statement, a declaration in a
   condition or as an unbraced branch, a name declared twice in one scope.
5. **`T(x);` may declare `x`.** The arguments become unknown unless `T` is a function declared in the file, or `x` is
   already declared in that same scope (there it would be a redeclaration error).
6. **No clause of the function is modelled** if the function holds a preprocessor directive other than `#pragma`, uses
   a macro the file defines (one that is only a numeric constant is fine), or contains a statement the walk does not
   know; nor in any file with an `#include "..."`, whose macros the lexer cannot see.
7. **`assert` is the macro** only if the file includes `<assert.h>` or `<cassert>` and neither declares nor defines
   `assert`. This also governs the existing bucket for deleted asserts.

**A false sentence to correct** in the docstring and README: "a weaker check never evaluates an operand in a state where
the original did not". `x == 5 || y > 0 || x < 6` with 5 changed to 6 is weaker, yet reads `y` at `x == 5`. The bucket
still holds, because cerastes itself reports the uninitialized read or overflow, so such a mutant is killed. That
argument needs a pin for locals (step 3).

## Steps

**0. Setup.** Worktree `.claude/worktrees/mutate-locals`, branch `mutate-locals` from `main`; submodules with
`--reference` to the main checkout's stores; `scripts/bootstrap.sh` in the background. Absolute paths and `git -C`
only, never `cd`. Save this plan as `.claude/plans/m5-0-mutate-typed-locals.md` and the prototype under
`internal/pending/m5-0-locals/planning/`. Write the rules above into `tests/README.md`.

**1. The reader and the classifier** (me): `scripts/mutate.py`.
- Reuse `lex`, `matching`, `function_bodies`, `skip_labels`, `is_signed_builtin`, `declarator_indexes`,
  `_is_declaration`. The reader keeps each declaration's position, so the EDG comparison can check it.
- One cached function gives, for each clause, its typed names. `is_safe_direction` uses it for `CHECK` and `ASSERT` in
  place of `signed_params - body_decl_names`; `Signature.body_decl_names` goes if nothing else needs it.

**2. Self-tests** (Sonnet `test-mutator`, from the README rules, not from my code): `scripts/test_mutate.py`.
- One bucketed case and one refused case per rule, the nine shapes the old classifier got wrong, and the prototype's
  battery. Removing any one rule must make a test fail.
- `test_a_check_over_a_local_or_a_shadowed_parameter_is_not_modelled` pins the old behaviour for `int i`: its first
  assertion flips, by design. No `// expect:` line changes.
- `LocalsOracleTests`: walks the fixtures and the `tests/scalar` files with typed clauses through
  `--cerastes_walk`, and requires EDG's type and declaration line for each typed name. It skips without a build, and
  must run under `CERASTES_REQUIRE_E2E=1`.

**3. Well-definedness pins** (same agent): `tests/scalar/negative/guard_changed_check_uninit.c` and
`guard_changed_assert_uninit.c`, the example above with an uninitialized local `y`
(`error uninitialized`), and their must-verify twin `tests/scalar/guard_kept_local.c`.

**4. The list** (me): remove the 24 entries of `assert_cassert.cpp`, `assert_holds.c`, `check_stmt.c`,
`exit_main.c`, `goto_cleanup.c` and the doc example `verifying/assert.c`; add a dated comment saying why. If any other
entry goes stale, stop and explain it first.

**5. Evidence** (a second Sonnet agent; scripts in `internal/pending/m5-0-locals/tools/`).
1. EDG comparison over the whole tree, both modes. An `assert(e);` is rewritten to `CERASTES_CHECK(e);` in a temporary
   copy, because the walker does not list ordinary statements; names after `.` or `->` are skipped. **Pass: 0
   disagreements, and every other unmatched name explained.**
2. Every newly bucketed mutant through `cerastes verify`, by calling `mutate.run_all` with filtered subjects. **Pass:
   each survives.** Any kill is explained before the audit.
3. Old against new classification over the tree. **Pass: only the 2 known mutants leave the bucket**, and every
   difference from the table above is explained.

**6. Audit** (`soundness-auditor`, run on Opus, a fresh instance): the diff, the rules, the evidence, and its own attempts
at a program where a name is typed wrongly. Blocking findings are fixed and re-read, also on Opus.

**7. Documents.** `tests/README.md`; the `mutate.py` docstring; decision 0015 item 10 (rule 7, one sentence); the item
marked done in `plan.md` and `internal/notes/m5.md`; `internal/questions.md` (your two answers); a short status entry
and handoff line.

**8. Close.** Commit on the branch, no attribution trailer, nothing pushed. Clean up processes, scratch files and the
worktree's build. `main` is not moved: you get the exact merge command. Expect small document conflicts in the status
and handoff files with the live branches.

## Verification

| Run | When | Pass |
|---|---|---|
| `python3 scripts/test_mutate.py` (10 s today) and `mutate.py --validate` (4 s today) | after each change | green; the list has no stale entry |
| The three evidence runs | before the audit; again if a fix changes the reader | as in step 5 |
| `mutate.py` on the 6 files of step 4 and `guard_kept_local.c` | after the audit | 0 unexplained survivors |
| The 3 new tests in both modes | with step 3 | as their headers say |
| `CERASTES_CHECK_BASE=<branch point> scripts/check.sh` | once, after the last change | green |

**Machine limits:** other sessions are live, so at most 8 verifier runs at once from this one, inside a
memory-limited slice (`memrun`, from branch `m4.7`). Check the load first. Independent runs go side by side; scripts
use worker pools so that each sweep takes about a minute where the verifier is not involved.

## Not in scope

Typedef, unsigned, `bool` and `char` variables; `[[cerastes::check(...)]]` written as an attribute (never bucketed, as
today); reading the macros of included headers; the full mutation run over the M4 tests (M4.8's, which this makes
smaller by up to 219 hand-reviewed entries).
