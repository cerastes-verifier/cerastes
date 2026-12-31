# il-analyst-C3, briefing 3 (Part A: one repair, then the proof's help)

Read `$S/briefings/common.md`; record 0086 items 1 to 5 (`$W/internal/decisions/0086-repairs-at-calls.md`); `$S/il-analyst-C2-report-1.md` and `$S/il-analyst-C2-state.md`; `$S/part-a-shapes.md`; the diff `git -C $W diff -- src/vir/lower.cpp`. Role
`il-analyst-C3`, state `$S/il-analyst-C3-state.md`, report `$S/il-analyst-C3-report-1.md`. You hold `src/vir/lower.cpp` (S19's column only) and `src/viper/selftest_cases119.inc` in the main worktree.

**1. The repair (question 2231; the plan's stop rule: no program that verified may be refused).** `$S/c2-p/unseq_keep_rd.c`: `keep(p) == keep(p)`, the callee keeps a `reads` share. Both calls' rows stand before the first call, so item 1 binds the second amount before the first
call has taken its share; the base evaluates it at the call. **Rule:** where the full expression already holds a call (at any depth of its effects, a branch's included) that is not in this call's PRE set, so that it may run between this site's rows and its call, the
cell sites of this call keep the base's text: no `amt__`, no step, no cap. Range sites and sites with array parts stay as they are bound today (the base has the same limit there: `unseq_keep_range.c`). Find out from the code which of two unsequenced calls is emitted first and whether the one lowered FIRST can be
emitted second (then the rule must look the other way too, or be decided where the order is known); say how you know.
Cases to run on the base and on the new build, C23, small: two and three keeping calls in one expression (`keep(p) + keep(p) + keep(p)`: with early bindings the third exhale may fail, exit 3), over one parameter, over a result, over a structure of two cells; two calls that give everything back; nested calls (`f(g(p), p)`, `push(&a, get(&a))`),
where the inner call IS in PRE and the names stay; `&&`, `?:`, a comma, an argument that assigns the pointer; two calls in one initializer list. No verdict may be lost against the base in any; each new exit 3 is a stop.
Self-tests for it in `selftest_cases119.inc` (one right, one wrong). Look for any OTHER statement that can stand between a binding and its call (the advisor asked: under decision 0026's base sets, can an effect stand between a `bind` obligation and its call?): a write of a cell the amount's text reads (a loaded pointer), an allocation, an owner's
release. Answer from the code, with a probe for each that is possible.

**2.** Bring `$S/part-a-shapes.md` up to date with the rule (which sites keep the inline text), because lint-owner and edg-backend work from it.

**3. Not yours to change:** `src/viper/selftest_cases74.inc` (`mc_lend_owns_cell_ro`, `mc_lend_local_copy_owns_cell_ro` and their `_vacuity` twins pin the inline text with its outer parentheses): the question is with the owner (2230). I tell you the answer.

**4. Then** regenerate (8 jobs, no Silicon) into `$S/c3-regen`, classify with `$S/c2-classify.py`, and give the new counts by item and the new list of programs that take a cap (`$S/c3-capped.txt`). Hand back with the self-test's result. Other sessions use this machine: at most 2 verifier runs here; the lane for more.
