# Tests of Part F1a (mutator-ts, briefing test-mutator-f1a.md, points 1 to 5)

State: written; `run_tests.py --check-headers` 14913 of 14913; every new file rejected on `S/frozen/base` (fbbfcbde7d) in every
mode it lists (logs `S/mutator-ts/base-rej/`, run with the `silicon_timeout` hook); every `native-ok` file compiles with
clang 21 and gcc 16, c23 and c++20, `-Wall -Wextra -Werror`. Nothing has run on the Part F1a code. One Silicon run in this briefing: the
base probe `S/mutator-ts/probe/a.c` (a write through `&p[1].x` fails the postcondition; a must_init struct parameter verifies).
Paths below are under W/tests/memory/.

## New files (26, the cap)
- The 18 drafts, landed: 8 positives `forall_struct_{leaf_apart,leaf_kinds,neighbours,nested,old,two_leaves,types,unindexed}.c`
  and 10 in `negative/`. The negatives are byte-identical to the drafts. Three positives gained functions before their first
  run (their `Pins:` line says so): leaf_kinds an enum leaf; nested `v[i - 1].t.x`; two_leaves a clause of exactly 8 sets
  (one class of 8 members).
- `forall_struct_facts.c` + `negative/forall_struct_facts_wrong.c`: slot tie (p[0].x / p[1].x), fact (d) (`reads(p->y)` keeps
  y / `reads(p->x)` keeps nothing of y), fact (c) (`q == p` / no `q == p`), a clause over `struct P` says nothing of an `R`;
  positive only: a must_init parameter read through a member in an ensures.
- `negative/forall_struct_member_wrong.c` (twin two_leaves): write through `int *` into p[1].x (postcondition L31), caller
  breaks the clause through y alone (precondition L45), callee's clause over x used for y (postcondition L53), sum of two
  members (overflow L57).
- `forall_struct_namespace.cpp` + `negative/forall_struct_namespace_wrong.cpp` (precondition L35).
- `negative/forall_struct_reject_marked.c`: three `unsupported_annotation` rows.
- `negative/forall_struct_reject_values.c`: `== &p[i + 1]`, `== &p[i].x`, `== p + i` (unsupported_expression); load in the chain,
  whole structure through `?:` (unsupported_annotation); owning member (forall_function); applied as pure, pure function's own
  contract (pure_function).
- `negative/forall_struct_reject_code.c`: `check` L22 and loop invariant L30 (unsupported_expression).
- Doc: `doc/modules/ROOT/examples/memory/forall_struct.c` (tags `source`, `old`) and `forall_struct_error.c` (postcondition L23:
  `release` writes -1 and leaves `used`). Both as asked; I see no better shape for either. The `others_kept` clause of tag `old`
  keeps both members of every other item; `used_kept` keeps every `used`.
- F-1: `negative/forall_reject_member_array_code.c`, the L52 row became a comment line; 55 lines before and after.
All new files are `git add -N`ed. No other existing expect line changed. `scripts/test_run_tests.py` not edited: its pins are the
VIR floors, which only go up, and no pin counts these test files.

## Changes to my own predictions before the first run on the new code (after the base run; count them as you see fit)
1. reject_values: the pure_function row of the applied function moved from the function's line to the application's (L105): the
   base already reports it there.
2. forall_struct_facts.c: the must_init caller first passed `CERASTES_UNINIT struct P a[2]`, which the base refuses on its own
   (uninit array of structures). It now passes an initialized array.

## What the first run should settle (predictions with a real chance of being wrong)
- The pins' tags are read off today's code paths, not the new gates (edg-backend writes them last).
- reject_values mixes encoder refusals; if the encoder admits `&p[i].x` and only `check.cpp` refuses it, that row will be
  absent (check.cpp does not run after an encoder diagnostic). Then it needs a file of its own: one over the cap of 26.
- member_wrong L57: the overflow's note and its text `p[i].x` are not in the expect grammar; I check them by eye after the run.

## Not writable
- Fact (c) across two structure types: no source program can state that a `struct P *` and a `struct R *` are one block
  (`(const void *)`, `(const char *)`, `uintptr_t` and `(const struct R *)` are all refused; `p == s` is a front-end error).
  `two_types` in facts_wrong pins that no fact ties the two types without that condition; the condition on the type itself is
  left to the lint and the self-test.

## Owed
Point 6 (the run of every new and changed test in both modes with the final build, timed, then the mutation lane): on your word.
Counsel calls: none.
