# test-mutator-2 report (S3: a merge-sort formulation that verifies in time)

Worktree m4.5e2-s3, today's build (HEAD 13720dfe), nothing under tests/, doc/, src/ or scripts/ written. All files are under build/m4.5e2/s5/tm2/. Every run was under `flock build/m4.5e2/s5/run.lock`, by `tm2/batch.sh <timeout> <file>:<mode> ...` (runs the listed files in parallel inside ONE lock hold, at most 6 jobs; each file's wall time is `/usr/bin/time` of its own `build/cerastes verify <f> --std=<mode> --timeout=<t>`; the lock wait is not in the times). After the orchestrator's change every probe was capped at 120 s (`--timeout=120`); the first two probe batches (merge_into_only at 300 s, one batch at 150 s) ran before it arrived. No process of mine is left running. No `expect:` line of an existing test touched; no new test's expect line corrected (none of them has been through run_tests.py: they are in tm2/, outside tests/).

## Result in one line
**The loops are the cost, not the quantifiers.** The merge written as a RECURSIVE helper (one call per output slot, contract only, no loop invariant) and the copy-back written as a recursive helper verify: the whole program (`merge_rec`, `copy_rec`, `merge`, `mergesort`; the temporary a parameter) verifies in **27.7 s (c23, run alone, load avg 5) and 36 s (c23 and c++20, three jobs in parallel)**. Every loop form I tried is over 120 s.

## Task 1: merge_into_only.c (the merge loop alone)
| file | mode | result | wall / user | uptime before |
|---|---|---|---|---|
| tm2/merge_into_only.c (copy of the probe: invariant with `sorted_at`/`sorted_from` over `a`, `sorted_at` over `tmp`, four scalar clauses) | c23 | **Silicon timeout at 300 s** | 300.22 s / 29.7 s | 1.68 1.80 2.21 |
So the merge loop alone is slow; the copy-back is not the only obstacle.

## Task 2: variants (all c23; cap 120 s unless noted)
| file | what | result | wall / user | load (1 min, before) |
|---|---|---|---|---|
| merge_scalar.c | merge loop, invariant `true`, no quantifier (the structure's floor) | verified | 21.4 s / 38.7 | 0.6 |
| merge_aonly.c | merge loop, only `forall(sorted_two, a, m, n)` carried (one pure function with `k + 1 != m` instead of two) | verified | 28.1 s / 52.7 | 0.6 |
| merge_tmponly.c | only `forall(sorted_at, tmp, k)` carried | `invariant-preserved` at the invariant (expected: no fact on `a`) | 54.6 s / 80.6 | 0.6 |
| merge_A.c | both quantifiers (`sorted_two` over `a`, `sorted_at` over `tmp`) + the four scalar clauses = merge_into_only with one quantifier over `a` | **timeout at 150 s** | 150.2 s | 0.6 |
| merge_3.c | the merge as three loops (main merge, left tail, right tail), each with the full invariant | **timeout at 150 s** | 150.2 s | 1.4 |
| merge_join.c | one branch then one `tmp[k] = x` (branches joined) | **timeout at 150 s** | 150.2 s | 1.4 |
| merge_split.c | merge_A with the invariant split into five `CERASTES_INVARIANT` lines (so the quantifiers are not guarded by the scalar prefix) | **timeout at 120 s** | 120.2 s | 1.0 |
| merge_long.c | merge_A with `tmp` a `long *` (a different pointee class from `a`) | **timeout at 120 s** | 120.2 s | 1.4 |
| cb_same.c (idea a) | copy-back, invariant `forall(sorted_at, tmp, n) && forall(same_at, a, c, tmp)` (pure `same_at(k, a, n, b) = !(0 <= k && k < n) || a[k] == b[k]`: ACCEPTED, two pointers) | **fails `postcondition` at the closing brace**: sortedness of `a` is not derived from equality + `tmp` sorted | 35.6 s | 0.6 |
| cb_same_eq.c | same loop, ensures only `forall(same_at, a, n, tmp)` | verified (the loop is fast: 18.6 s) | 18.6 s | 0.6 |
| derive.c | NO loop: requires `forall(sorted_at, tmp, n) && forall(same_at, a, n, tmp)`, ensures `forall(sorted_at, a, n)` | fails `postcondition` | 10.9 s | 0.6 |
| derive d7.c | no loop: requires `forall(mixed_at, a, n, tmp)` (`tmp[k] <= a[k+1]`) and `forall(same_at, a, n, tmp)`, ensures sorted `a` | fails `postcondition` (so the failure is not the shifted index) | 11.1 s | 1.9 |
| d0.c | control: requires and ensures `forall(sorted_at, a, n)` | verified | 6.9 s | 1.9 |
| cb_mixed.c | copy-back with `sorted_at`(tmp), `same_at`, `mixed_at` carried | timeout at 120 s | 120.2 s | 1.9 |
| copy_in_same.c (idea b, the first half) | copy `a` into `tmp`, invariant `forall(same_at, tmp, c, a)` only | verified | 22.0 s | 0.6 |
| **merge_rec.c** | the merge as a recursive function, contract = the merge loop's invariant, `decreases n - k`, ensures `forall(sorted_at, tmp, n)` | **verified** | **15.7 s** | 1.5 |
| copy_rec.c | the copy-back as a recursive function (requires `sorted_at(tmp, n)`, `sorted_at(a, c)`, `c == 0 || a[c-1] == tmp[c-1]`) | verified | 20.4 s | 1.6 |

Rejected by the front end (fail closed, recorded for the orchestrator): a pure function for `cerastes_forall` whose body is `(A || read) && (B || read)`, or `a[k] == tmp[k] && a[k+1] == tmp[k+1] && ...` (merge_comb.c, cb_comb.c, sorted_copy): `cerastes-unsupported_annotation: a quantifier whose function has a guard that reads memory, beside reads of several classes ... each obligation row is over one class's binder (M8, decision 0061 item 7)`. A body that is one guard on non-memory values and ONE comparison (`sorted_at`, `same_at`, `mixed_at`) is accepted.

What I looked at: the Viper of merge_A (`tm2/merge_A.c23.vpr`): the quantified facts are inlined as `forall q0 :: { loc(block_of(v_a__0), q0) } ...` with a case split between the ranges of `a` and `tmp` (one binder class for both ranges), every invariant conjunct is guarded by the conjunction of the earlier ones. I could not tell the cost's cause from that and did not trace Z3; the table says: a quantifier over a read range alone is cheap (aonly 28 s), a quantifier over the written range alone is cheap (forall_local, test-mutator-1: 12 s), both in one LOOP invariant are over 120 s (and in a loop whose body is only `a[c] = tmp[c]`: copy_back_only over 300 s, test-mutator-1). A different pointee class (long) did not help, nor did splitting or three loops. The same facts as a function CONTRACT (recursion) are cheap.

## Task 3: the chosen form, whole program, tmp a parameter
File tm2/full_rec.c (`sorted_at`, `sorted_from`, `merge_rec`, `copy_rec`, `merge`, `mergesort(a, n, tmp)` with the recursion `mergesort(a, m, tmp); int *r = a + m; mergesort(r, n - m, tmp); merge(a, n, m, tmp)`).
- c23 and c++20, two jobs of three in parallel: **36.4 s and 36.1 s, verified (4 functions)**, load before 1.6. c23 alone: **27.7 s**, load 5.1 (other agents' runs).
- Wrong twin 1, tm2/wrong_copy.c (`copy_rec` returns at `c >= n - 1`): ONE error, `postcondition` (`copy_rec`) at the early `return;` line (L38 in that file), both modes, 60.7 s and 59.4 s (four jobs in parallel, load 11).
- Wrong twin 2, tm2/wrong_cmp.c (`a[i] <= a[j]` flipped to `>=` in `merge_rec`'s guard): TWO errors, `precondition` of `merge_rec` at its two recursive calls (L25 and L28 in that file), both modes, 78.4 s and 65.0 s (four jobs in parallel, load 11).
Cost caveat: the helpers recurse once per element, so the native program uses O(n) stack depth in `merge_rec` and `copy_rec` (a tail call a compiler may or may not turn into a loop; `-O0` does not). Tests with a handful of elements are fine; a tutorial text that presents it must say so. The loop forms are the natural reading of "loops over it" (record 0065's narrowing) and all exceed the limit today.

## Task 4: the heap form (written, NOT run: today's build rejects `n * sizeof(int)`)
- tm2/merge_sort_array.c: `merge(a, n, m)` does `int *tmp = (int *)malloc(n * sizeof(int)); if (tmp == NULL) { abort(); }`, `merge_rec(a, n, m, tmp, 0, m, 0); copy_rec(a, n, tmp, 0); free(tmp);`; `mergesort(a, n)`; `expect: verified`, `expect: native-ok`, `// mode: c23, c++20`, a `Pins:` line (question 462; record 0065 items 16, 17, 19) and a `Pre-registered ... before any run` line with the four UNSURE points. `parse_header` of scripts/run_tests.py accepts it (ran, `python3 -I`).
- tm2/merge_sort_array_wrong.c: `expect: error postcondition @ L42` (the early return of `copy_rec`, found by script from the file), `twin: tests/memory/merge_sort_array.c`.
- tm2/merge_sort_array_flip.c: `expect: error precondition @ L30` and `@ L33` (the two recursive calls of `merge_rec`), same twin.
UNSURE, to be settled by the H1 build (each fails closed if wrong, none unsound as far as I can see): (b) whether a counted n-slot block, whose slots a `malloc` leaves uninitialized, may be passed to `merge_rec`/`copy_rec`, whose `cerastes_owns_range(tmp, n)` and quantified reads of `tmp[k - 1]` need the slots' flags (today's `owns_range` parameter is a caller-provided range; a call that draws `uninitialized` or `permission` means the helpers cannot take the heap block and the only heap form is the in-function loop form of tm/h1/tests/memory/merge_sort_array.c, which exceeds 300 s); (c) whether `free(tmp)` is accepted after the callees return their `owns_range(tmp, n)` (the block's token stays with the caller); (a) the time with the heap temporary; (d) the narrowing says "in one function": passing the block to a callee is outside the words of item 1's amendment ("loops over it, in one function"), so the orchestrator should say whether S3 may pass the block to helpers or not.

## Task 5 and what would be needed otherwise
Something verified under 120 s, so I did not use the 900 s run. For the loop forms (the in-function form the narrowing words): none finished: merge loop alone > 300 s, copy-back loop alone > 300 s (test-mutator-1), the full loop program > 300 s. The nearest to finishing is unknown; a `tests/long/` placement (`// timeout: 900`, as tests/long/memory/insertion_sort_array.c) would need a run with a limit the driver allows to see whether any loop form finishes at all; I did not spend it.

## Survivors/rows
This task builds no emitted rows; the twins above are for the heap rows named in the drafts (test-mutator-1's list). The wrong twins exercise the callee-contract rows (`postcondition`, `precondition`) on the recursive helpers.

## Files
build/m4.5e2/s5/tm2/: run.sh, batch.sh, batch1..11.log, every probe `.c` with `.c23.vpr/.out/.time` beside it; the chosen form full_rec.c (+ wrong_copy.c, wrong_cmp.c); the heap form merge_sort_array.c, merge_sort_array_wrong.c, merge_sort_array_flip.c. State: build/m4.5e2/s5/test-mutator-2-state.md.
