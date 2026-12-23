# test-mutator (M4.7 session 3): the tests of Part B, written before its code

Read first: `$S/briefings/common.md`, `$S/briefings/part-b.md` (the rule), record 0076 items 1 to 8, 12, 18 and "Not built", `$W/internal/notes/m4.7.md` "Session 2", `tests/README.md` (the grammar; `function-type:<category>`).
Look at Part A's and X's tests (`tests/memory/fnptr_*.c`, `tests/memory/negative/fnptr_*.c`) for the form, the headers and the names; do not repeat what they hold for plain types.
Role `test-mutator`: report `$S/test-mutator-report-<k>.md`, state `$S/test-mutator-state.md`, scratch `$S/test-mutator/`. **Write into `$S/part-b-tests/{memory,memory-negative,annotations,annotations-negative}/`, not into `tests/`. No verifier
run, no build** in this step: every outcome is a prediction from the rule, marked "unsure" where it is (C23 and C++20 both where the program is C and C++).

**About 35 files** (the plan's number; Part A and X ran far over theirs: more only where a rule would else have no must-verify or no must-fail test), `fnptr_ct_*.c`:
1. K with value clauses; with `owns(*p)`, `reads(*p)`; with `cerastes_old`; with a named result; with a pointer result that hands over a fresh block (`ensures(r, r == NULL || cerastes_owns_block(*r))`) or `owns(*r)`; with a global in the contract; one that consumes a block. Each: a caller that verifies
   through `p`, and twins: the call breaks K's `requires` (`precondition` at the call), the caller needs more than K's `ensures`, no `p != NULL`.
2. Implementers against each clause (`function-type:<category> @ <conversion>`): needs more than K's `requires`, promises less than K's `ensures`, needs a permission K does not give, changes a global K does not name, leaks or keeps what K hands over, returns without what K promises; an implementer without a
   body here; the same function converted to two contract types, one of which it does not meet; a function converted to K and to the plain type.
3. B3's refusals: a value of one contract type for the other, for the plain type and from it, at each site (argument, initializer, assignment, `?:`, `==`, `return` only if a result exists: Part R).
4. B1's spellings, positive and negative: `T *p`, `T p`, `U *p` with `typedef T U;`, `PT p` with `typedef T *PT;`, `const PT p`, `typeof(p)`, a typedef in a namespace, `extern "C"`: a caller that needs K's `ensures` (so a lost contract fails the test), and an implementer that breaks K (so a lost contract verifies it).
5. The typedef written twice (same list: verifies; another list, or one without: the front end's error); B4's refusals, one pin each, with the tag you expect.
6. Item 8 with contract types: a `static` local handed out by an implementer under K's `owns(*r)`; K's `ensures(r, owns(*r))` and a caller that compares the result with this unit's local; the rules (A) to (C) on `fnptr_ext_<k>`; an exported `static`-local owner and a call through K.
7. Ill-framed contracts (`requires(*p == 0)` without `reads` or `owns`): the error at the typedef's line.
8. F3's file as a positive with a caller that uses the contract, its header rewritten (deliver it as `$S/part-b-tests/annotations/requires_on_typedef.cpp`; the old one stays until Commit 4).

Report 1 when written: a table (file, item, expected line, twin, unsure why). Then wait for my message: the frozen build to run them on.
