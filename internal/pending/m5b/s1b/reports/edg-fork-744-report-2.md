# edg-fork-744, report 2: question 744 is built (branch `m5b-744`, tip `1c84f4d9fc`, not pushed) -- 2026-12-23 14:35Z

A typedef declared again whose types differ in a contract behind a pointer (or anywhere inside the type) is now error
3607. No IL layout change, no new diagnostic, no `cerastes` string, no attribution trailer. No question blocks.

## Commits (on `7ca74c058a`) [R `git log`]
- `dff5527ddb` the parallel walk (`check_typedef_function_type_attributes`, `src/attribute.c`); macro
  `EDG_TYPEDEF_REDECLARATION_ATTRIBUTES` (`src/attribute.h`; added because the older macro says only that the
  attributes exist, and cerastes must be able to tell that the check is there); `ext_intf.rst`; pending note
  `src/pending_changes/gh-typedef-ptr-redecl.txt`.
- `40683ddb78` types that cannot be walked in parallel (a template parameter on one side): error if either has a list.
- `436d5a58f2` tests only: the list of typedef declarators (session 1's owed item), C23 and C++20, refusal and `-ok`.
- `1c84f4d9fc` tests only: another parameter count, two specializations in a template.

## Position (a choice to confirm)
A function typedef declared twice: exactly as before (at the later attribute, else the declarator). A difference
**further inside** the types: at the later declarator, note at the earlier declaration. The attribute there is written
on another typedef, so "at the attribute" would have pointed at neither declaration.
Seen and left alone: today's `typedef int A(int); typedef first_fn A;` (`al2.c`) reports at `first_fn`'s attribute
line and never names the second declaration.

## Proofs [R]
- New error tests fail on their parent and pass on the commit: 20 C23 + 29 C++20 cases on `7ca74c058a` (all accepted
  there); 8 dependent cases on `dff5527ddb`. Each case gives exactly one error on the expected line
  (`$S/744/gen/check.py`). The `-ok` files pass on both. The two commits of tests only record what holds
  (`1c84f4d9fc`'s two new cases fail before `40683ddb78`).
- All 24 `GH-typedef*` files: 0 failures at the tip.
- Differential, parent binary against `40683ddb78`'s, over every `tests/tests/**/*.sft.c[pp]` that has `typedef` or
  `using` (12209 files, 14554 cases; `$S/744/diffrun.py`, `diffrun.txt`): differences only in the new tests (58 cases)
  and one crashing clang import (`SemaCXX/coroutines-exp-namespace`), which segfaults or asserts at random with
  **both** binaries (3 runs each).
- `GH-*` files naming `r_` attributes (143), parent against `dff5527ddb`: same summaries and outputs but for one
  compilation time stamp. `GH-spec-only-empty-decl-c` gives rc 4 under this runner with both.
- Build: clang-21 stock, 0 warnings.

## Not done / not testable here
- EDG's harness (`edgy`, both 64-bit configurations, the generated C++) and the gcc build: not run (box only). The
  recordings are `default.N.*` made with `$S/tools/edgyrun.py --record`; the box may want to re-record them.
- The `distinct class entries` branch is reached only through two specializations in a template (tested); class against
  struct and error types in the walk have no case of their own.
- Row 21 of the table, a soundness edge outside this rule: `S<F *>` and `S<int (*)(int)>` are one specialization; the
  first template-id written decides whether its members carry the contract, silently. Also still silent: the four
  lookup merges of §5.16.

## For the pin's move
Two cerastes tests `fnptr_*` "the second declaration's contract is not read" flip (question 744); cerastes should test
`EDG_TYPEDEF_REDECLARATION_ATTRIBUTES` where it registers. A redeclaration of a dependent typedef against a contract
typedef is now an error even where the instantiation would agree.

Files: `$S/744/table.md`, `$S/744/upstream-section.md`, `$S/744/probe/` (programs, `parent.txt`, `final.txt`).
