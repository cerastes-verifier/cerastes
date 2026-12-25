# Fixtures of `KeptUserWalkTests` (record 0077, `lint_kept_walks`, a walk over a user's predicate with `CERASTES_KEEPS`) and of the `kept-*` classes of `lint_mutate.py`

The encoder's own output, copied unedited but for the absolute paths of the sources: `cerastes verify <name>.c --std=c23 --keep-vpr=<name>.vpr
--cerastes_verify_selftest=silicon_timeout` (S14 session 2's build; no Silicon) from this directory's copy of the source. A program here is a fixture of the lint and is no test: it is not run.

`b1_count` and `b2_push_all` are the planning programs of record 0077 (two ghosts; `b2_push_all` with a `for (;;)` walk and a `break`); `clause_param` a clause over a `bool` ghost; `keeps_nothing` `CERASTES_KEEPS()`
(no ghost, so no `else` package and no `when` row); `return` with a `return` out of the walk (its rows stand in the landing) and `two_walks` two walks of one function; `walk_in_loop` a `CERASTES_KEEPS()` walk
inside an ordinary loop, with a `break` and `return`s.

`false_refusals/` holds three programs of Audit FL whose own text the lint of Part F refused (their `.c` with one comment line added, emitted by the frozen build of Part F's final source, no Silicon): `x1_div` a ghost
whose value is one bare application of an operator function, `z7_zero` a ghost whose value is the zero of its type, `p7_two_good` a walk beside two instances of one predicate, whose leak rows are counted.
The `kept-*` classes of `lint_mutate.py` are not run over them (their tests read `*.vpr` of this directory alone).
