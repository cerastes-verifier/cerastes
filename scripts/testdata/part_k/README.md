# Fixtures of `KeptWalkTests` (record 0077, `lint_kept_walks`) and of the `kept-*` classes of `lint_mutate.py`

The encoder's own output, copied unedited: `cerastes verify <name>.c --std=c23 --keep-vpr=<name>.vpr
--cerastes_verify_selftest=silicon_timeout` (the build of S14's Commit 1; no Silicon) from this directory's copy of the source
(`a1_last`, `a4_break`, `a5_return`, `c4_two_walks`, `n1_rounds` are the planning programs of
`internal/pending/s14/planning/programs/`; `tree_min` is a walk over two links, `walk_in_walk` a walk of a second list inside a walk, `inner_return` the source of the test `own_walk_return_inner_loop.c` without its
header lines).  Each `.map` names its source by the file name.
A program here is a fixture of the lint and is no test: it is not run.

`a1_last` a walk of a list; `a4_break` with a `break`; `a5_return` with a `return` (its rows stand in the landing);
`c4_two_walks` two walks of one function; `inner_return` a `return` of an ordinary loop inside a walk (its step stands in the
landing); `n1_rounds` a walk inside a loop; `walk_in_walk` a walk inside a walk; `tree_min` the link row and the nested blocks of
two links.
`return_behind_inner` a `return` directly in an outer walk behind a walk inside it (that step stands in the landing, behind the inner give-back), the inner walk under an `if`; `walks_in_if` two walks in the arms of
an `if`, no loop around them (their sources are the programs `d1_return_behind_inner` and `w5_two_walks_if` of S14's re-read R1).

`cond_chain` is Part C (record 0077 item 10): the cursor dereferenced in the walk's condition, `while (c->next != NULL && c->next->value < x)`, so the inserted `unfold`s of the cursor and of the chain
stand before the test and the chain's member is read through a temporary.  It is S14 session 1's Commit 2 encoder.

Audit R2's fixtures (S14 session 1, the build of Commit 2b, no Silicon): `cond_flag` is `while (c->flag)` (the test is `if (!loc(member(..)).v_bool)`, no temporary); `cond_addr` is
`while (c != NULL && geti(&c->value) != k)`, whose rows read the node with no `unfold` before the test (the program does not verify); `for_break` is a C++ `for (;;)` with `break`s before and behind `c = c->next` and a
`return`, whose `!more(..)` breaks print `if (!t__N)`, the form of a test (only the one behind the assignment owes the step).
