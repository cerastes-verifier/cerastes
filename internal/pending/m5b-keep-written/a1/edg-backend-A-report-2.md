# edg-backend-A, report 2: 0037, 0038, 0039 committed on their branches (not merged into F); no counsel call

Branches from `6c9d69db9f`, one commit each, author Matt Borland, no trailer, subject `[GH #?]`, `src/pending_changes/` entry
(`edg-collect-changes --check` passes with a number in place of `#?`), tests with harness recordings.  Worktrees
`.claude/worktrees/keep-written-fork-00NN` (clean; remove at the merge).  `git merge-tree` of each into `cerastes-keep-written`: no conflict.
F is unchanged (`9a224d16f2`).

**Suites** [run]: `changes`, both 64-bit configurations, `6c9d69db9f` against each branch (lane `runs/chg-{up,0037,0038,0039}`): upstream has 0
differences from its own expectations; each branch's non-PASS list (case and status) is the same as upstream's in both
configurations, and 2 or 3 more test files ran (the new ones), all PASS.  No expectation line changed.

## 0037 `c16e22601a` (`git -C C show 0037`)
`src/decl_spec.c` `apply_c11_noreturn`: the position entry stays on `dps->extra_positions` for the later declarators; each function gets its
own copy (`add_element_position` to a local list, prepended as before); the entry is removed only after an error, so a non-function
declarator is diagnosed once; a later declarator that finds no entry returns.
Tests `GH-noreturn-declarators{,-error,-il}.sft.c` (C11, C23, gcc, clang, IL): upstream crashes (8 of 8 cases fail), branch passes.
Observable: no "missing return" after a call of each of the three; IL `does_not_return`.  [run] In a build with source sequence lists (stock
`cpfe-cp --il_display`, by hand) each of `f`, `g` has its own secondary declaration entry with a `noreturn` position and the generated C++ is
`_Noreturn void f(void), g(void);`.  The harness records the front end on the generated C++, so no recording shows `g`'s position.
**Try first:** `_Noreturn void *p, f(void);` (error once, `f` then not marked: only in an erroneous program); the gnu-mode `main` warning
(issued once, `m` of `_Noreturn int main(void), m(void);` is noreturn) [run, not a test].

**Found beside it, not fixed (for you):** a **block-scope** `_Noreturn` declaration, even of one function, is an internal error on
unmodified upstream in a build with source sequence lists: `int t(void) { _Noreturn void k(void); k(); }`, `cpfe-cp --c11`:
"assertion failed at: mem_manage.c, line 1982 in expensive_il_entry_prefix_of" [run] (inferred: the position entry is allocated in the
function's region and hung on a file-scope entry).  `cpfe` and our `cerastes-fe` take the single form [run].  So
`_Noreturn void k(void), l(void);` in a block: upstream segfaults everywhere; with 0037 `cpfe` accepts it [run], `cpfe-cp` still asserts, as for
one declarator.  I left the block case out of the test.  My recommendation: a bug file of its own (0040, "open"); it blocks nothing in cerastes.

## 0038 `dcbb4a95ba`
`src/attribute.c` `apply_noreturn_attr`: `else if (ap->family == af_std && entity_kind == iek_routine)`; other entities fall to
`get_func_type_for_attr`, as the `__attribute__` form does.
Read under gdb and ASan on upstream [run]: param and type-id reach the redeclaration branch with `first_decl` FALSE; ASan: SEGV at
`attribute.c:5568` for the parameter, **the type-id** (usually silent without ASan) **and a valid program**,
`void p([[gnu::noreturn]] void (*cb)(void));`.  Variable, field: `first_decl` TRUE, the cast is made but nothing is read; typedef: no crash;
lambda: a routine.  With the fix an ASan build is clean on all 13 forms [run].  `[[gnu::noreturn]]` on a redeclared **function** still gives
"did not appear on original declaration" (unchanged; GCC accepts it: not this bug).
Tests `GH-noreturn-target.sft.cpp`, `GH-noreturn-target-c.sft.c`: upstream 5 of 5 cases crash, branch passes.
**Try first:** which other entity kinds reach the function (constraint `t|p|r|v|d`); a `[[gnu::noreturn]]` typedef of a function type.

## 0039 `7f1982a3cb`
The crash is **Clang mode only** (`attributes_on_using_declarations`).  `class_decl.c`: the `using enum` path takes up the unscanned
attributes, `disallow_attributes(&attributes, es_warning)`.  `decls.c` (namespace and block scope; the same small change, so made):
`disallow_attributes(&state->prefix_attributes, clang_mode ? es_warning : es_error)`.
Before and after, upstream build [run]:
| position | strict, g++ before | after | clang mode before | after | GCC 15 | Clang 21 |
|---|---|---|---|---|---|---|
| class | error "expected a declaration" | same | internal error | warning 1847 | error | warning (std), error (GNU) |
| namespace, block | silent | **error 1847** | silent | **warning 1847** | error | warning |
A `using` declaration there: error 1847 outside Clang mode, warning "does not apply here" in it.  An unrecognized attribute stays silent here
(it is dropped before).  **A behaviour change outside the crash:** strict and g++ modes now reject `[[maybe_unused]] using enum E;` at
namespace and block scope.
Tests `GH-using-enum-attribute{,-error}.sft.cpp`: upstream 3 of 3 cases fail (silent or assertion), branch passes.
**At the merge into F:** `GH-pp-events-attributes.sft.cpp` (a fork test) passes, but its recordings gain one warning, at line 53
(`[[gnu::constructor]] using enum E21;`) [run: m39 = pin + this diff]: record them again in the merge commit.

## For the bug files (yours; suggested text)
Status, each: `fixed on branch `00NN`; not filed`.
- **0037, Fix:** "`apply_c11_noreturn` leaves the position entry for the later declarators and gives each function a copy; it removes the entry only after an error."
- **0038, Fix:** "The branch for the standard attribute is taken only for a routine; other entities are handled as the `__attribute__` form."  Add to Summary/Actual:
  the type-id case segfaults under ASan, and the valid `void p([[gnu::noreturn]] void (*cb)(void));` crashes.
- **0039, Fix:** "The class-scope `using enum` path takes up the unscanned attributes; `disallow_attributes` diagnoses them there and at namespace and block scope."
  **The reproducer needs Clang mode** (`cpfe --clang --c++20`; the file's command gives "expected a declaration" without it), and "At namespace scope" is true of block scope too.

## Left behind
Lane: clone, `up` and `pin` builds, `runs/` (23 GB in all); temporary worktrees and builds removed; EDG's image kept.  Nothing of mine runs.
New tools: `S/tools/sft2.py` (copied), `kwbuild.sh` now writes `out/<label>.tree`.
