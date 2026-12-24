# Audit B2 (M4.7 session 7), auditor on Opus

**Verdict: no blocking item. I found no wrong program that verifies, and no reason in the code to pin B2 as a refusal.** There is one should-fix item (a misleading refusal text, fail closed) and five notes.

- **Audited:** `refs/tmp/m4.7-s7-b2` (bd2a4539d8) against `refs/tmp/m4.7-s7-b1f`, with the frozen binary `frozen/b2`.
- **Time:** 15:46Z to 16:28Z, 42 of the 120 minutes.
- **Evidence:** every claim is from my own runs or from code I read, unless marked [I] (inferred).
- **Paths:** `S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7`, `B` = `S/b2-wt/src`, `A` = `/tmp/claude-1000/s/322064495391/scratchpad/b2a` (probes in `A/p`, outputs in `A/out`).
- I may not write in the repository, so there is no report file in `S`. `A` is temporary: copy the probes you want to keep.

## Blocking
None.

## Should fix

**1. A predicate loop that names `n` without the pair gets the old refusal, which never says what to write.**
- **Where:** `B/backend/encode.cpp:39357-39363` refuses first. The helpful text (`B/vir/vir.cpp:3914-3918`, "without an instance over `*n` in its invariant (write `cerastes_owns(*n) && nodes(*n)` there)") therefore cannot be reached from C through this path; only a self-test case reaches it.
- **What the user reads:** `uses the pointer variable "n", which is not the argument of an instance of its invariants (record 0070 item 11: M8)`. This suggests `nodes(n)`, which has the wrong type, and says the form is M8, although writing the pair works now.
- **Programs:** `A/p/d11_fold_only_loop_named.c`, `A/p/k10_inner_names_outer_not.c`, and the draft `pred_place_loop_reject_name_no_atom.c`.
- **Same problem:** `cerastes_owns(*n)` without the instance (`encode.cpp:39332-39338`, draft `reject_owns_no_instance`) says only that the invariant holds a permission atom.
- **Fix:** in `predicate_loop_ok`, leave a parameter whose `requires` holds the pair to `predicate_loop_by_ref`. The line and category stay; only the text changes.

## Notes
1. **One refusal has no test for a place.** `vir.cpp:3995`, "beside the instance over `*n`, other than one more instance of the same predicate", has neither a C pin nor a `refprej_*` case. It is reachable: `A/p/j03_owning_loop_named_place.c` puts a list instance of `owning` fields beside the pair. "Another predicate over `*n`" has a self-test case but no C pin (`A/p/i08_other_pred_same_place.c`).
2. **Two newly accepted forms have no draft:**
   - An outward `goto` beside a named `*n`: `d07` verifies, and its wrong twin `d08` fails.
   - A loop over an `owning` list while `*m` stays in the frame: `j01` verifies, `j05` reports `leak`, and `j02` shows it is not vacuous.
3. **`internal/encoding.md`, the B2 section, describes the reader only.** The rows before the loop and at the back edge, the framed case, and the bare `old(.. p_n.v ..)` read (`lower.cpp`, `deref`) are missing.
4. **"`check.cpp` repeats it" is not an independent check for `n` assigned.** The reader and the checker call the same `predicate_loop_by_ref`. Soundness does not rest on it [I]: the written atom's rows handle `v_n != p_n`.
5. **Older limit, now easier to meet.** An ordinary loop that reads `*n == NULL` in such a function gives a false `lifetime` error (`m01`, the same on the base binary). It also happens for an inner ordinary loop inside a loop that carries the pair (`d03`).

No `inhale`, `assume` or axiom is added in the B2 diff.

## Attacks and what I found sound

**1. The cell's block against the instances' blocks**
- `fill(&v->next, 2)` after an `unfold` verifies, also from inside a caller's loop. A link that points to its own node, two parameters on one cell, `f(&b->next, b)` and `f(&a, a)` all fail at the call.
- `free(n)` in the loop and after it: `invalid-free`. A callee that takes the whole block: `permission`.

**2. The lent amounts**
- A heap cell (`malloc`, `fill(c, 3)`, `free(c)`) verifies, so the share comes back.
- A callee that keeps the cell is caught before the loop, at a `break`, and with the cell in the frame.

**3. The frame case**
- `walk` verifies. Without `*n = NULL` it fails `postcondition`; with `nodes(*n)` promised it fails `permission`.
- Also tried: `return`, `break`, a nested loop either way round, two places, and a B1 local beside the place in both roles. Wrong variants fail and right ones verify.
- I injected a store to `p_n.v`, a read of it, and an `unfold` of its old instance into the emitted loop. Silicon reports insufficient permission for all three. I found no C program that reaches the framed cell another way.

**4. Stale values**
- `cerastes_old_value(nodes_count(*n))` is the function's entry state, also after a `push` before the loop, in nested loops and in two loops in a row. Reading it as the loop's state fails (`b01`).
- Sequence getters, a swap through a holder, `*n = *n`, an alias `q = n` declared in the body, and an alias declared outside (refused) all behave.

**5. `n` assigned or its address taken**
- Every form I tried is refused: `n++`, `(n) =`, `+=`, a `for` header, a comma, a condition, a ternary in a `return`, a `switch`, a declaration's initializer, a chain, a call's result, a nested block, `&n`, a C++ reference and a lambda capture. Shadowed names and a definition with swapped parameter names are read correctly.

**6. Invariant forms**
- 44 forms in C23 and C++20. The verdicts agree except `*&*n`, which C++ refuses, as the record says. Accepted: one clause or two, parentheses, and pure conjuncts between or before the pair.
- Refused or failing: the wrong order, twice, guarded, `reads`, `live`, `n[0]`, `*(n + 0)`, casts, another place, a getter before the instance.

**7. Leaks**
- Reported for `*n = NULL`, an empty list stored over a list, a dropped node, a `malloc` in the body, `break`, a third null unit, and an outer ordinary loop. A `return` with the list unfolded is `permission`.

**8. Vacuity**
- All 35 `check(1 == 2)` probes in the eight positive drafts are reported, and all 60 in 25 of my own verified probes.
- An infeasible `requires` (`n == m`) verifies its body, as it does without a loop, and no caller can establish it.

**9. Reader against `check.cpp`**
- No run ended in an internal error or exit 3, in either mode.
- The twelve pins I compared (eight named files and the five `pred_loop_reject_cell_*`, less `pred_addr_reject_getter_check.c`) give output identical to the base. That one and `pred_place_reject_predicate_loop.c` are the approved flips; the second verifies in both modes.

## Claims of others that I reproduced
- **VIR self-test:** 5240 lowering cases, 1622 rejections, 0 problems. All base files are byte-identical.
- **B2 drafts now in the directory (43 files), C23:** all as predicted. 16 of them (all eight positives) also in C++20 with Silicon.
- **The four dropped drafts** (`S/test-mutator-c/dropped-B2`) fail as predicted, so dropping them hides nothing.
- **Corpus:** 9118 of the 15534 `.vpr` files regenerated with this snapshot, both modes, are byte-identical to the base. They include every `pred_*`, `own_list*`, `loop*` and `lemma*` test in `tests/memory`. The rest was not compared, because my first pass hit its time limit.

**Native runs** (gcc and clang, ASan and UBSan, checks as asserts): the eight positives and every verified probe that links exit 0. `v01` does not link (ghost sequence functions). Probes whose `main` only returns 0 show nothing natively.

## Not reached
- The lint, the mutation lane and the pages (not in the snapshot).
- The other 6416 corpus files, and `rejections.py` over the whole corpus.
- `--strict-init` and `--strict-owner`: both refuse these programs at `malloc` and `free`, before any loop rule.
- A getter with an integer argument, or over two places, under `cerastes_old_value`: older rules refuse such getters.
- The il-analyst's 40 direct Silicon runs of the `ref_*` cases: I did not repeat them.

## Runs
About 310 `cerastes verify` runs (roughly 230 reached Silicon) and 5 direct Silicon runs, all through `memrun`, at most 6 at a time. The self-test, two regenerations (8 jobs) and the two-mode reading pass started no Silicon. No process of mine is left, and I wrote nothing in the worktree.

