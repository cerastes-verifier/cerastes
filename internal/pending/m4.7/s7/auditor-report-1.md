# Audit B1 + question 830 (M4.7 session 7), auditor on Opus

**Verdict: no blocking item, in either part.** I audited snapshot b1 (4b335f9e57) and the getter in a `check`, b1c (d294d2684d). I found no program that verifies and is wrong. There are two should-fix items, both fail closed (a correct program refused or given a false error), and five notes.

Time: 14:22Z to 15:04Z. All claims are reproduced by my own runs or read in the code, unless marked [I] (inferred).
Paths: `S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7`; `A` = `/tmp/claude-1000/s/322064495391/scratchpad/b1` (probes `A/p`, outputs `A/out/<name>.<std>.<b1|b1c>.out`). My role may not write into the repository, so there is no report file in `S`: this message is the whole report. Copy the probes you want to keep, since `A` is temporary.

## Blocking
None.

## Should fix

**1. An outward `goto` with a cell declared AFTER the loop gives a false `lifetime` error instead of item 23's refusal.**
- **Where:** `src/vir/vir.cpp:3576` (`declared_around`), used at 3725 and 3795.
- **Cause:** `declared_around` collects only the declarations ahead of the loop in each enclosing block. The scope exit of a `goto` also covers a cell declared later in that block. That cell is in the frame, so its exit row fails inside the loop.
- **Program** (`A/p/u01_goto_late_cell.c`, correct; gcc and clang run it clean under ASan and UBSan):
```c
{ struct node *cur = NULL; CERASTES_FOLD(nodes(cur)); int i = 0;
  {
    CERASTES_INVARIANT(nodes(cur) && 0 <= i && i <= k) CERASTES_DECREASES(k - i)
    while (i < k) { if (i == 2) { goto out; } ++i; }
    struct node *late = create(); push(&late, 1); dispose_ref(&late);
  }
out:
  nodes_dispose(cur); }
```
- **Result:** `105: error: lifetime: the address of `late` may still be in use when its lifetime ends`. The base build refused it with a proper text.
- **Same result:** `y04`, `ac6` (the declaration is in an outer block), and `y08` (the loop names `head`, and `late` is the framed one).
- **Correct today:** `y05` (the cell is declared before the loop) is refused; `ac1` and `ac5` (the `goto` leaves no scope with such a cell) verify.
- **Fix:** collect every declaration of the enclosing blocks, those after the loop included. Add a pin for a cell declared after the loop.

**2. (b1c) A getter under a guard in a `check` reads the cell unguarded.**
- **Where:** `src/backend/encode.cpp:15305` with 38819 to 38828. The copy stands before the whole `check`, so `||`, `&&` and `?:` do not protect it.
- **Programs**, each with a by-reference `head`:

| Probe | Check | b1c reports | The form with a plain local |
|---|---|---|---|
| `cc03` | `k == 0 \|\| nodes_count(head) == 1`, list disposed when `k == 0` | `lifetime` | `cc04` verifies |
| `cb04` | the same guard, `head` without a value when `k == 0` | `uninitialized` | `cc01` verifies |
| `ca06` | a guard that is never needed, `head` dangling | `lifetime` | `cc02` verifies |

- This follows item 23's wording ("taken where the `check` stands") and is safe. But the user is told that `head` is read where the `check` does not read it.
- **Fix:** either pin it and state it in the record and on the page, or refuse a getter over such a local under a guard with its own text. The first is enough for soundness.

## Notes
1. **`internal/encoding.md` is out of date for b1c.** Lines 2887 and 2893 still say that a getter over `x` in a `check` is refused. The new section covers the reader only: the framing row, the separation row and the bare read in the unit are not described there.
2. **Must-fail tests missing for 830.** The B1check drafts pin a stale and a wrong count, but not a `check` where the instance is not held (`ca07`) or the cell is not held (`ca08`). Both report `permission` correctly. I would add both.
3. **Two refusals in `predicate_loop_by_ref` have no test:** two instances over one local (`vir.cpp:3748`), and a list instance of `owning` fields over the local (3755). I reached neither from C: the reader refuses the first earlier, and my one attempt at the second (`ac4`) was refused by older rules. A `refrej_*` self-test case each would do.
4. **No `inhale`, `assume` or axiom is added under `src/`.** The two hand-made smoke files have `inhale` and `assume` without an `inhale-ok` tag. They are test inputs, not emitted Viper.
5. **Stray files, not mine:** `pred_place_loop_two_places.vpr` and `.vpr.map` are untracked in the root of the m4.7 worktree (written 14:42Z; the name is a B2 draft's). I left them.

## Attacks and what I found sound

**B1**
- **Stale values:** disposing of an old copy after `push`, `head = one()` with and without the old list, a swap with a plain holder, a write through `r == &head` returned by a callee, conditions and steps that read or assign `head`, pure-read arguments, and sequence contents. Wrong programs fail and right ones verify.
- **A loop that does not name `x`:**
  - Consuming the list through `cur = head` is caught after the loop, and so is a cell a callee kept.
  - I injected a store to and a read of the framed cell into the emitted loop. Silicon reports insufficient permission for both.
  - Naming `head` only in a `check`, an `assert`, the measure, the step, ghost code or a nested loop is refused.
- **Counts:** both null with one fold, a third null unit, an alias at the entry and at the back edge, `append(&head, head)` and `splice(&x, &x)` all fail. Two cells, three instances and two predicates are refused.
- **Leaks** are reported at the back edge, `break`, `continue`, `return` (nested, and with a framed list) and `goto`, for a second list, a local of the body, an `owning` list, a raw block and an instance of another predicate.
- **Vacuity:** 74 `check(1 == 2)` probes in the 15 positive drafts (start and end of each body, before jumps, after each loop, function end), C23 only. All 74 are reported: 26 in the combined files, 48 one per run.
- **Spellings:** `*&head`, a cast, a C++ reference, a parameter, a `static`, a compound literal, `volatile`, a macro, two clauses, the attribute form and `do ... while (0)`. Each is refused, or accepted with the right meaning.
- **Reader against `check.cpp`:** no run ended in a tool failure (exit 3).

**Question 830**
- Each getter has its own fresh copy, read after the `push` (seen in the emitted Viper). Stale checks fail in a loop body, after a swap, after a store, in a `switch`, after a label, in `do ... while (0)`, and with shadowed names.
- Two getters, two lists, sequences, and an inserted `unfold` of an `owning` node in the same `check` behave correctly.
- A getter as an argument of a quantifier is refused by an older rule.
- Ghost initializers, ghost assignments, lemmas, `cerastes_unfolding`, `cerastes_old_value`, `g(*n)` in a `check`, and C's `assert` over a getter all stay refused.

**Claims of others that I reproduced**
- The VIR self-test (b1): 5217 lowering cases, 1604 rejections, 0 problems. The 10400 base files are byte-identical.
- The 17 `ref_*` cases and the smoke pair in Silicon give their expected results. Without the separation row, Silicon's own invariant check fails, as claimed.
- The B1 drafts now in the directory (58 files, C23): all as predicted.
- The three B1check drafts are as predicted, and `pred_addr_reject_getter_check.c` now verifies (the approved flip).
- Regeneration of every C test in C23 with **b1c**: 7245 `.vpr` files identical to the base, none different. The only newly accepted tests are the three approved flips. 20 files (19 `vlibc`, one `scalar`) are rejected by both binaries, with the same text, under my command, so I did not compare their Viper.

**Native runs** (gcc and clang, ASan and UBSan, each `check` as an `assert`): every verified probe and positive draft that links exits 0. Not run natively: the two sequence programs (ghost functions do not link) and `pred_addr_reject_getter_check.c` (no `main`).

## Not reached
- The lint, the mutation lane and the pages (not in the snapshots); `run_tests.py` (not given to me).
- Regeneration in C++20. The verdicts of 68 B1 probes and 36 b1c probes were the same in both modes.
- `--strict-init` and `--strict-owner`; tree predicates beside a framed cell; B2.
- A proof that the list-instance refusal (note 3) cannot be reached from C: not determined. A read of `contract_instances` for list sites over a place would settle it.

## Runs
About 460 `cerastes verify` runs (354 output files for b1, 103 for b1c, a few on the base), some of them refusals that never started Silicon, plus 24 direct Silicon runs. All of these went through `memrun`, at most 6 at a time. The regenerations and the self-test started no Silicon. No process of mine is left, and I wrote nothing in the worktree.

