# Counsel report 1, S15 session 1: the freeze of an array by `fz_arr_T`

**Proceed after the changes** (1 to 4 below). 4 questions answered, 0 sent back, 0 the owner's. The text may stand for il-analyst-d now, with changes 1 and 2; Commit 1 waits for 3, 4 and the runs under "Evidence".

## Changes
1. **(blocking, build) The method must be printed with its body.** `low::LMethod::has_body` defaults to `false` (`src/vir/lowered.h` 347) and `emit.cpp` 476 and 541 then print a bodiless method with a trusted-contract tag: the `ensures` would be assumed, not proved. Set `has_body = true`, and give every clause its map rows (`not.wellformed`, `postcondition.violated`) and the call its `call.precondition` row, all `internal`. The lint refuses an `fz_arr_*` without a body or with a trusted tag; a mutant deletes the body.
2. **(blocking, record text) Other sentences of record 0078 still say `exhale`:** item 2 "A `switch` body" ("the `internal` rows, then the `exhale`s": "then the freeze"); item 13's whole placement rule, which must govern the call as it governs the `exhale` (behind its `internal` rows, once at the freezing statement, once before each `goto l_brk__n` that has not passed it, none behind).
3. **(blocking, lint) Pin the call's arguments to the allocation.** By reading, not run: `fz_arr_int(a, N - 1)` would verify in Silicon. The last element stays at `write`, the exit's marked rows (`acc(.., write / 2)`) pass with `write` in hand, and the exact row reads element 0 only. A write to that element of a `const` object would then verify. The old `exhale`s had the same gap, and `_freeze_problem` closes it by comparing with the allocation's cells (`lint_viper.py`, "exactly the cells of the allocation, each once"). Read the call as the two ranges `[0, N)` of `v_T` and `d_T` over the block of `r`, and keep that comparison. Mutants: `N - 1`, another array's `r`, another `T`, the call dropped, the call doubled.
4. **(blocking, proof and audit)** `S/tools/unfreeze.py` knows only `exhale` freezes. It must take out the call and the method, or the plan's stop rule "a change `unfreeze.py` does not prove" applies. Audit L read the `exhale` text: a re-read by an Opus auditor, scoped to this diff (plan §6), is owed before the commit.
5. (should fix) `viper_mutate.py`'s class `exhale-dropped` finds lines by `^\s*exhale ` (line 356), so an array's freeze drops out of the mutation lane. Add the `fz_arr_*` call lines.
6. (should fix) The reason in the text claims a cause ("the scope exits then sum the two halves over every element store"). The runs show where the cost is, not why: 29.5 s without the exit rows, 230 s with them. Say that. Report 1 is still the interim one and holds none of the candidate times; they are in `b3` and `b5`.
7. (note) The plan's "End to end" expects one `exhale ... write / 2` per frozen local and names `const_obj_local_array_loop.c`, an array. List it with the deviation.

## Questions
**Q1. Fails closed. Settled: right as drafted, with changes 1 to 3.**
- *Nothing trusted:* with its body Silicon checks the `ensures` in every program that has the method, and any error in it, mapped `internal` or not mapped, ends as a failure and never as `verified` (`report.cpp`, the `hits.empty()` and `internal` branches).
- *No new fact:* the `ensures` state only the halves and equality with `old` on `[0, n)`; no length, null or liveness fact. The body has only the `requires` to prove them from.
- *Nothing kept:* the call takes `write` of both fields and returns the half. The caller's net change is the `exhale`'s.
- *Names:* user functions are `f_`, `pf_`, `pg_`, `P_`, `PL_`, `fnptr_` (`lower.cpp` 76 to 91); the locals are `fz__<n>`. No clash.
- *Termination:* `check_cycles` (`lower.cpp` 2641) skips a callee that is no VIR function, and the method calls nothing, so no cycle forms and no caller's measure is compared. The empty `decreases` is needed: batch `b3` ran candidate D without it and got 1 error; with it, `b5` verifies.
- *The lint pins:* the exact text with the body, one method per `T`, present only if called; change 3; the call only as a freeze; the exemption from the global-facts rule by the clause set and not by the name, as for `copy_arr_<t>`.
- *Alternative:* candidate A (one `exhale` per element) needs no method: 52 s against a base of 37 (`dyn`), 97 against 107 (`cstr`), and its text grows with N. It is the fall-back if D fails a run below.

**Q2. No soundness content. Settled: agree, yours with this read; a deviation, not the owner's question.** The method is no `inhale`, axiom or trusted row, and it changes the lowering, not the rule: the permissions after the freeze are those of the filed text. `f__wf` methods are a precedent for a method that Silicon proves. The limits: amend the record before the code (invariant 6); no program without a frozen array changes; T-L's programs keep their verdicts. If the method ever lost its body it would be a trusted row, and then it is a stop.

**Q3. No soundness content. Settled: keep two shapes.** A scalar's exit row is exact (`perm(..) == write / 2`), so a skipped or partial freeze is seen there without help. A method would only add text to every program with a frozen scalar. That scalars cost nothing measurable I take from the brief.

**Q4. Fails closed. Settled: both stay, neither is wrong or idle.** The marked rows at the half find a share that a callee kept. The exact row is the only Silicon row that sees a path which skipped the freeze. It does not see a freeze of too few elements, before or after this change: that is change 3's.

## Evidence: what would change the answer
At the time of writing I found no results for `b9` or `b10` on disk.
- **`store` verifies** (D): stop; the half was not given up. **`kept` verifies:** stop; the exit is not exact. **`early` verifies:** the exact row is idle, and Q4 changes.
- Each must fail at its own row: `store` at the inserted `assert`, `kept` at a marked row, `early` at the exact row. A failure inside `fz_arr_T` or at its call, or a timeout, is no evidence.
- **D slower than about 1.5 times the base, or near 300 s, on a T-L program or at 16 or 64 elements** (`b5` has no such row): back to me, with A beside it.
- Not covered by the alterations: they touch element 0 only. Add one by hand, `store` on the last element (must fail).
- The harness adds `--exhaleMode=2` where a program declares a predicate; no `b10` program does. One program with a frozen array beside an owned list should be run in the targeted pass. A failure there would be a false alarm, not a hole.

## Checked
Read: the proposed text; record 0078; the plan's §1, §6 to §8; the state log; advisor report 1; `part-l-rows.md`; lint-owner report 1; `cand.py`, `mut.py`, the D texts, the `b1`, `b3` and `b5` results; `freeze_rows`, `compute_cycles` and `check_cycles`; `emit.cpp`'s method printer; `report.cpp`'s mapping; `lint_freezes` and `_freeze_problem` in part. `cfp`'s 3 errors in C are the same three for base, l1 and D.
By reading only: Silicon's behaviour on the shortened call. From the brief or the log: the scalar cost, and T-L's verdicts on l1 and l2.

## Needs
The results of `b9` and `b10`, the times at 16 and 64 elements, and il-analyst-p's final report 1.
