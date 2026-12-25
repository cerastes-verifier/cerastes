# Audit Q1/Q2 (M4.7 session 8, soundness-auditor, Opus): record 0076 item 24, (i) and (ii), with the move and the seal

Audited: refs/tmp/m4.7-s8-cq0, -cq1, -cq2 (read with git show), run on /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s8/frozen/cq2; base = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s8/frozen/base; (i) alone on /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s8/frozen/q1. Everything below is [R] unless marked.

## Verdicts
- **The move and the seal (cq0): PASS.** Nothing blocking.
- **(i) `p->cb == NULL` (cq1): PASS.** Nothing blocking; it can land without (ii).
- **(ii) `p->cb == f`, `!= f` (cq2): PASS.** Nothing blocking.
- **Blocking list: empty.** No program was found that these commits verify and whose binary breaks a check.

One wrong "verified" was found that is OLDER than these commits (item 2 below, reproduced on the frozen base). It needs a question of its own.

## Should fix
1. **cq1 and cq2 hold no C test, no page and none of the three deletions** (invariants 2 and 8). `git ls-tree cq2 tests doc` has none of `fnptr_pred_clause_*` or `predicate_callback_idle`; the message of cq1 names "the page's example". The three pins of `Q1/DELETE.txt` and `Q2/DELETE.txt` flip with these commits.
   The files stand in `test-mutator/Q1` and `Q2`; I ran the 51 files that were there on the frozen cq2 and every category and line is as its `expect:` says (the subcategory of `function-type` I did not compare). They must be in the same commits.
2. **Older, not from this diff, unsound across files: a declared contract that names a `static` function of a header.** `p/multi/pick.h`: `static inline int inc(int)` and `cb_t pick(void) CERASTES_ENSURES(r, r == inc);`. `pick_a.c` (returns `inc`) and `pick_b.c` (`check` that the result is `inc`) both verify, on the BASE too, C23 and C++20.
   Linked, the binary finds `c == inc` false (gcc 16 and clang 21, -O0 and -O2): each file has its own `inc`. The same through a cell: `p/multi/ctr.h`, `ctr_a.c`, `ctr_b0.c` (base), `ctr_b.c` (cq2, with a fold of `h->cb == inc`).
   (ii) opens no new way: a predicate instance in the contract of a function without a body is refused (0069 item 4; `p/multi/multi_b.c`, both modes). When M6 lifts that refusal, a predicate that names an internal function gets this hole.
   What I would do: refuse, in the contract of a function without a body, the name of a function of internal linkage (fail closed), and note it for M6's manifest. The page's "single-unit assumption" does not cover it: it says that the definition is checked in its own file, and here it was. For the orchestrator: an owner's question, or a row of M4.8.

## Notes
3. The lint does not see one wrong function named consistently: the body's clause and every row changed from number 1 to number 2 (another implementer) is CLEAN (`lm/all_to_another_function.vpr`). The row's map message names the function and the dispatcher's branch calls it, so the two could be tied. Ten other hand-made mutants are refused.
4. In a message a function is spelled by its first declaration: `h->cb != b::hook` is reported as `h->cb != a::hook` (`p/externc.cpp`, one `extern "C"` function in two namespaces).
5. A clause that names a declared-only function without a contract is refused with "the call to \"ext\" cannot be verified": there is no call. The text is the older one of every conversion site.
6. A predicate that nothing uses is not judged: `== main` (`p/unread_main.c`; refused by the base) and `== bad`, `bad` not satisfying K (`p/where/unread_eq.c`), verify. Right by the record (the unread body); the page should say that the function is proved only where the predicate is used.
7. `h->cb == &*f` is accepted in C and refused in C++ (C's front end folds `&*f` to `f`). Harmless.

## What was attacked
1. **Row against conjunct.** `gen_mat.py`: 5 clauses x 8 stored values x guard x nested instance, both modes: in each of the 8 runs exactly the 28 folds of 40 that C does not give fail, and every `check` of the clause after `unfold` holds. The null pointer folds and unfolds under the guard. A macro stands in one clause.
   `fuzz.py`: 20 files, 480 random functions (8 predicates per file, stores, branches, calls that keep only the instance) against an exact oracle over the concrete values: 26 runs, all agree line by line (20 files in C23, 6 of them in C++20 too). `natfz.py` ran them natively (gcc -O0, clang -O2): no line that verified fails in a binary.
   Recursive lists, popping loops and a list by reference with `== inc` and `!= dec` (`p/lst`): right, the wrong ones fail.
2. **A function not proved against its type.** `f` that breaks K, named first in: a contract, a predicate nested two deep, under a guard, a lemma's contract, a getter's `requires`, a value clause's getter, a header; K's own contract still pending: `function-type` at the clause each time, for `==` and `!=`.
   A contract added by a later declaration or definition is found; `using`, unnamed and named namespaces, `noexcept`, default arguments and one `extern "C"` function in two namespaces are read right.
   Struct redefinition (C23), a typedef redeclared with another contract, `alias`, asm labels, `redefine_extname`, `weak`, plain C `inline`: refused.
3. **Item 4 and item 8 at the new site.** 52 written forms in both modes (`ref.txt`): accepted are `f`, `&f`, `(f)` (also with a `const` parameter), the null constants, and note 7; everything else has a diagnostic. String contract met late: refused at the clause.
   Recursion through a function converted only by a late-read clause: refused (`late3`; its control without the clause verifies). A `static` local of such a function is unknown after a foreign call (`late_static`; the control verifies).
4. **`!= f`** over an unknown value, over a loaded cell, over `f`: fails; over NULL and another function: holds, and gives no right to call.
5. **The scan.** 58 C bodies in both modes and 24 C++ bodies, unread (`scan.txt`): each one that names a function outside the exempt operand, or a global, is refused. `p->cb == f && p->cb(1)` in an unread body is accepted: the call uses only a pointer that the caller already holds.
   In bodies that are read, the comparison is still refused (`p/rd`: getter, applied or not, direct form, lemma).
6. **The move.** 17 shapes outside the corpus (late predicates, getters, pending contracts, cycles, recursion, strings, all errors at once): same Viper and maps, same texts but for the reworded clause message.
   Own differential, base against cq2, 2718 C files of tests/memory and the page examples (C23, no Silicon): 2711 identical in text, Viper and map; the other 7 are the 3 approved flips and the 4 reworded messages that edg-backend's report names.
7. **Vacuity.** `CERASTES_CHECK(1 == 2)` at the end of the bodies of 13 positive tests of Q1 and Q2, each in its modes: every one fails.
8. **No inhale or assume is added** (read in the diff: the lowering gains a conjunct's operator and literal and the row's). `cerastes-vir-selftest` of cq2: 5321 cases, 1648 rejection cases, 0 problems. The lint is clean over the sq_ cases and a sample of my programs (the matrix, `z1`, `own`, `late*`).
   check.cpp refuses a designator that is no implementer's number of the member's own K, and the self-test has the rejection cases (`sq_rej_*`, `sq_seal`).

(i) alone on frozen/q1: the 7 C files of Q1 as expected; the Viper of its 3 positive ones equals cq2's; `== f` is refused there.

## Not done
- (iii); the C++20 half of the corpus differential; the lint suites (`test_lint_*`) and `lint_mutate.py`; Silicon over the sq_ self-test cases (il-analyst's 39 not repeated).
- The seal's throw was not reached by any C program; only the self-test reaches it.
- The 32166-file claim of edg-backend's report was not repeated, only the 2718 files above.

## Runs
267 verifier runs with a recorded exit through memrun, at most 5 at a time, 175 reached the prover (exit 0 or 1), none at the memory limit, none timed out; the rest without Silicon. No process left. Scripts and probes: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s8/audit-q12` (`run.sh`, `nosil.sh`, `mv.sh`, `gen_*.py`, `fuzz.py`, `p/`, `out/`).
