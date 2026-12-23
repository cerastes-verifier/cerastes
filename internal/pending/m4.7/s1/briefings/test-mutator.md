# test-mutator (M4.7 session 1): the flips' lists; Part A's tests pre-registered; Commit R's test comments

Read first: `$S/briefings/common.md`, `tests/README.md`. Role `test-mutator`: report `$S/test-mutator-report-<k>.md`,
state `$S/test-mutator-state.md`, scratch `$S/test-mutator/`. **Machine share: 0 verifier runs** until the orchestrator
gives you some (nothing you write here can run before Part A is built, in session 2). You own `tests/`, but in tasks 1
and 2 you change nothing there.

1. **The flips' lists by rule** (the plan's §1, "Flips", F1 to F7). For each group: the rule as a command (a `grep` or a
   small script saved under `$S/test-mutator/`), the files it finds, and for each file whether its `expect:` line
   stays, goes (retired) or changes, and why. **F1** is the list of every place in `src/ tests/ doc/` that names M4.7
   for a form this row does not build (the plan's §1 "Not built", with the home it gives: M8 unless said), and next to
   it the places that name M4.7 for a form a later part of this row does build (those keep "M4.7", or name the part);
   `internal/notes/m4.7.md` and the plan say which is which. **Then look for what the rules miss:** every existing test
   (positive and negative) and doc example whose program contains a function pointer type, a function designator used as
   a value, a call that does not name a function, a contract on a typedef, or a predicate instance over a loaded place
   (`rg` for `(\*`, typedefs of function types, `&f`), which no group lists. A pin the rules miss is a finding for the
   orchestrator, not something you fix.
2. **Part A's tests, pre-registered**: the files of the plan's §4 "Part A" (plain function types only: a contract on a
   typedef is Part B's, cells are Part C's, arrays and results Part R's; "what this unit did not convert" is Part X's)
   written into `$S/part-a-tests/tests/memory/fnptr_*.c` (and `negative/`), not into `tests/`. About 70 files: each
   accepted operation with a must-fail twin at its own row; a call with and without `p != NULL`, and inside a loop;
   none, one and two implementers; an implementer that needs more than the type gives, promises less, leaks, or
   touches memory the type does not grant (each `function-type` at the conversion); an implementer that uses a string
   literal, a `const` global and a `static` local; recursion through a pointer (direct, mutual, through a parameter
   passed on), refused; one rejection pin per form of §1's "Not built" that Part A owns, in both modes where the form
   is valid in both. The header of each: the `expect:` line you predict, with the line and the category, and what it
   pins (the plan's item number of record 0076). Native semantics matter: each positive must compile without warnings
   under `gcc -std=c23 -Wall -Wextra -Werror` and as C++20 where the file says it runs in both modes
   (`include/cerastes.h` is on the path). Remember that for a plain type the contract is empty: an implementer of it
   may need nothing, and a caller learns only that the result is in its type's range. An index
   `$S/part-a-tests/INDEX.md`: file, item, expected outcome, twin. Where the plan's text does not determine the
   outcome, list the question instead of guessing.
3. **Commit R's test comments** (F1; string-only) start when the orchestrator sends you the agreed list.
Report 1 after task 1 (soon: the orchestrator needs it for Commit R), report 2 after task 2.
