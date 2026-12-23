# lint-owner-c report 1 (M4.7 session 2, Part X), 2026-12-22 about 05:05Z

## Outcome
All four items are in the lint; the three unit-test files pass, and the self-test output and the regenerated fnptr and Part X
tests lint clean. LR1 is a stated and pinned limit, not a rule. Nothing found here is a wrong verification by the tool.

## What changed [R: scripts/lint_viper.py]
1. **X3:** `returns (res: Int)` in a method's head is read as the declaration of a result that holds a pointer (that one place
   only). Comparisons pass; an order, a range or a number with no branch is refused. This also clears the 3 self-test cases
   `fnptr_decl_result*.vpr` that auditor-report-2 found refused.
2. **X1/X2:** new rule `lint_static_atoms` (with `static_local_blocks`, `static_mentions`), over the methods whose trusted
   reason is one of the three "no body" texts, and `fnptr_ext_<k>`:
   - what such a method says of a `static` local (`requires` beyond layout facts, and every `ensures`) is, amount numbers
     aside, a `requires` clause of an `f_` method with a body;
   - all of that local's clauses are there, none twice;
   - `ensures` equals `requires` (with `ensures false`: none);
   - all these methods carry the same set;
   - literal and read-only group lines never count.
   A written contract may name a `static` local only to test its address in a cover guard or an amount's `?:` (the encoder
   does emit both; the first version of the rule refused valid tests over them).
   Also: the L2 witness set `atoms` now comes from `f_` methods WITH a body only.
3. **LR2:** `char` has one range, the signed one (record 0075; `--unsigned_chars` is refused by the driver).
4. **LR1: not taken.** The text does not say that a local or a formal holds a function pointer. Stated in the module
   docstring and in `lint_fnptr_values`, pinned by a test (`fnptr_dead_local`).
   Closing it needs `lower.cpp` to list each type's numbers in the dispatcher's comment (the il-analyst's file; programs with a
   function type only, but it would change the comment in Commit 1's outputs). `check.cpp` already holds one branch per
   implementer. I would leave it.

Mutation class `static-atom-bodiless` in `lint_mutate.py` (atom's `requires` or `ensures` dropped, a value added to `ensures`).

## Limits of the new rule (in the docstring)
- A `static` local's atom left out of EVERY method without a body alike (in a unit with one such method, its only one) is not
  seen: the text does not say which functions are escaped. [I] `check.cpp` does not see that either; the tests are the guard.
- A global whose Viper name reads as `<function>__<name>` for a function of the unit is taken for a `static` local of it
  (could only refuse a valid file).

## Proofs [R], all after the last edit of the lint unless noted
| Run | Result |
|---|---|
| `test_lint_viper.py`, whole, 3 shards | 2610 ran, 0 failures, 0 errors, 0 skipped |
| `test_lint_mutate.py`, whole | 109 OK |
| `test_viper_tokens.py`, corpus = `base/vpr` + my self-test + my regeneration + fixtures | 121 OK |
| lint over the current self-test output (binary of 23:08 local) | 4841 files; the one "problem" is the missing MANIFEST of my directory, no file problem |
| lint over regenerated `tests/memory/**/fnptr_*`, the two `function_type_*` doc examples and `s2/part-x-tests` | 381 files clean (run before the last docstring edits); 402 files with fixtures and probes clean after them, token check off |
Silicon was not run by me. `check.sh` not run.

## Seen, pre-existing, not fixed [R]
The lint refuses a valid unit with `static` structures beside an `int` `static` local of a helper function: "rows of
`GB_helper__h__0` ... are read under a structure type's table, and no type witness entry names it". HEAD's lint gives the same
8 problems. Program: `lint-owner-c/pr2/d.c`. It would matter only if a test had this shape.

## Files (all under `scripts/`; 14 new testdata files need adding)
`lint_viper.py`, `lint_mutate.py`, `test_lint_viper.py`, `test_lint_mutate.py`; new `testdata/q76_fnptr/{fnptr_result,
fnptr_char,fnptr_dead_local,static_atoms_declared,static_atoms_cover,static_atoms_noreturn,static_atoms_owning}.vpr` + `.map`;
`testdata/q76_fnptr/fnptr_heap.vpr.map` (absolute home-directory paths, committed with Commit 1, made relative).
`viper_tokens/` unchanged.
