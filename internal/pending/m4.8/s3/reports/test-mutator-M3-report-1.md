# test-mutator-M3, report 1 (2026-12-31)

## Verdict
**No survivor is a wrong program that the tool verified, as far as measured.** 1,487 of the 2,710 unexplained survivors were run (1,099 from a
`main`, 388 from a written driver over boundary values); 1,223 were not run, part of them read by hand. Nothing was sent to you during the work.
No src/, tests/, doc/ or scripts/ change; no test written; nothing committed or staged. counsel: no call.

## 1. Running the survivors
- From a `main`: 1,256 survivors in 102 doc files (mask positives have no `main`). Builds, each only where the original builds: gcc 16 run
  contracts level 1/2 (C files also as C++ with `-fpermissive`, else no contract runs in C; level 2 with `const` written on parameters a `post`
  names), ASan+UBSan, clang MSan, clang unsigned-overflow and implicit-conversion, loop invariants asserted at the body's start (423 mutants,
  28 files). Without `-Werror`. Canaries showed each build catching its fault. Every original ran clean.
- Candidates: two, `tutorial/lists_pop.c:65` and `tutorial/sequences_stack.c:138`, `!=` -> `==` before `abort()`: the program now aborts, which
  no contract forbids. Not wrong. 222 mutants change `main`'s exit status; no such `main` has an `ensures`.
- No `main`: a written `main` calls every function with integer parameters on boundary values that satisfy its (mutated) `requires`: 600 mutants
  with a result. Candidates: four, all a dropped upper bound (`n <= 100`) that ends at the time or memory limit (loops to 2^31). Not UB.
  Harness artifacts only otherwise (dropped allocations reported as leaks, a global precondition it cannot set up).
- Read by hand on top: the 81 `ensures`/invariant/`check` survivors not run whose change could strengthen the clause (all true, weaker, or on a
  function without a body); the 67 `requires` lines with a changed bound or `&&` not run, and the 40 dropped `requires` conjuncts not run,
  opening the body where the weakening could reach an index or an overflow (none unsafe; this is reading, not a run).
- Limits: run contracts do not evaluate `cerastes_old`, sequences, ownership (2 reached clauses that may be unevaluated and possibly stronger:
  both true on reading); pure and predicate bodies (73) and functions with pointer parameters outside a `main` were not run.

## 2. Table and sample
`internal/pending/m4.8/s3/mutate/survivors-mutate.md` (operator x place for doc and mask; run/not run by place; the 30).
30 of 535 not-run executable statements, seed 20261231: value never read or overwritten 16, equivalent 6, contract says less than the code
does 8, dead code 0, wrong 0.

## 3. Tool failures (all exit 3 or no verdict; per cause: runs / mutants / files)
| cause | runs | mutants | files | listed? | base 6a648313a2 |
|---|---|---|---|---|---|
| Silicon's "Could not resolve expression loc(member(..)) during the axiomatisation": a mutated getter reads a member under null; the proper errors print after it | 72 | 36 | 17 | partly: m8.md:438 has only the `sq_empty` form on correct getters | same (keeps_count) |
| time limit, doc | 4 | 3 | 3 | yes | not tried |
| time limit, mask (none mutates a mask constant) | 19 | 17 | 6 | yes | not tried |
| **internal inconsistency "the exemption of a list instance over a leaf was never read at a return" (record 0071 item 12)**: the last `return` of a non-`void` function over an owning list deleted | 16 | 8 | 5 | **no** | same (leak_list_fixed) |
| **"if.failed at line N ... the position map does not explain"** beside the right errors: a conjunct dropped from an invariant or `requires` | 10 | 5 | 3 | **no** (m8.md:1376 is another program) | same (heap_loop_swap_invariant; other two files not tried) |
| **"(cerastes bug: Assert might fail)" at a loop invariant, plus an unmapped `if.failed`** (`owning_field_loop_taken.c` 23:37 `!=` -> `==`) | 2 | 1 | 1 | **no** (0087/0088 do not name it) | base refuses the file (exit 2): new with the rows |
| prover crashed ("yielded null", `sequences_stack.c`) | 1 | 1 | 1 | no; likely memory | not tried |
| `strings_library.c` delete `memcpy`: the text is cut after a warning; here it ends exit 1 with the right `uninitialized` | 1 | 1 | 1 | not measured | - |
Apart, not failures of the tool: an internal note beside the errors (0088 item 2), 14 runs / 7 mutants (`forall_struct.c`,
`owning_field_loop_taken.c`). Apart, NOT MEASURED: 63 doc mutants "not run" (Silicon killed by a signal).
Reproducers: `internal/pending/m4.8/s3/mutate/repro/` (the mutant files; keep their old `expect:` lines, they are not tests).
My verifier runs: 10, one at a time, memrun 8 GB: six mutants on S/frozen/t2, four of them again on s1/frozen/base (leak, swap, taken, keeps).

## 4. Mask positives (question 49)
207 mutants of a mask constant: 14 `undecided` (the only `undecided`), 16 unexplained survivors, the rest killed, stillborn or bucketed. All 16
are `literal` mutants of the returned expression of `mask_or_xor_chain8_range.c`, whose `ensures` is only `0 <= r`: equivalent under the contract.
The other 55 survivors: swap-bitwise 15, `ensures`/invariant drop-conjunct 16, others 24; 70 of the 71 were run by the driver, none wrong.
Owed and NOT done: the 14 `undecided` once more on a quiet machine (my ten runs were used; the full check holds the machine).

## 5. Summaries
`build/m4.8/s3/tmM/acceptance-2.md` (for M4's acceptance entry), `build/m4.8/s3/tmM/s22-2.md` (for s22.md).

## For you to decide
Whether the three unlisted internal errors (bold) go into `m8.md` as they are. The list-exemption one is the one a user can meet by a plain
mistake (a forgotten `return`); it fails closed and is on the base.
