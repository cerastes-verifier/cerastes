**Verdict: proceed after the changes.** Your six items are closed. The repairs add two new blocking points, both in item 3e and Part D. "Read" means I read the lines in W; I ran nothing.

## STILL BLOCKING

None.

## NEW BLOCKING

**1. Item 3e ends in status 3 on the dispatcher's last path.**
- The dispatcher ends in `return fnptr_ext_<k>(args, fp)`. Every row outside a branch becomes `internal` (read: `dispatcher_rows` 30161, applied at 44028). A failed `internal` row in `fnptr_call_N` is never "explained" (`encoding.md` §5, read), so the run prints "cerastes bug".
- As written, 3e puts the use rows of the type's `ensures` on that path too. A type whose `ensures` compares a pointer without evidence fails there, beside 3f's `lifetime`. The user gets status 3.
- 3d has the same problem at that call. A type's `requires(s->next != NULL)` is assumed at the dispatcher's entry, gives no liveness there, and is asked again for `fnptr_ext`.
- **Repair:** new rows stand only inside an implementer's branch, and none on the `fnptr_ext_<k>` path. Its `requires` was asked of the caller, and its `ensures` is checked by 3f. `wf_method` does run on `fnptr_ext_<k>` and never on the dispatcher (read: 1040-1047). Add a type without evidence to T-F; expected result: `lifetime`, status 1.

**2. The category name is wrong.**
- `function_type_rows` sets the category to `function-type` and puts the row's own category in the message, as `[lifetime]` (read: 30135). `function-type:lifetime` is only the test header's spelling.
- `rowsonly.py` and the lint, built as §5.4 and §5.2 say, would refuse every such row.
- **Repair:** in both places, say "category `function-type` whose message holds `[lifetime]` or `[pointer-comparison]`".

## SHOULD FIX

1. **Item 3c/3d: the scratch rows cannot be told apart by category.**
   - `lifetime` would do for item 2's rows. Item 5's `pointer-comparison` is also the category of a difference's one-object row (read: 8853), which belongs to `f__wf`.
   - `OblCore` (read: 752) has no mark. Add one field, set only by the new helper, and have both sites copy marked rows only. Item 4's rows may be statements (`stmts`), so the copy must handle those too.

2. **3f's advice leads into a refusal.** `cerastes_live(p)` on a parameter in the `ensures` alone is rejected for a function without a body (record 0052 item 2a, read). The text must say "in its `requires` and its `ensures`", and `p == NULL || cerastes_live(p)` where null is allowed.

3. **3f's refusals are already known; §5.5 says "none is known".**
   - By reading, these verified tests are refused: `trusted_ptr_cmp_null.c`, `_input_reads_load.c`, `_input_member.c`, `_desig_not_ne.c`, `_order_weak.c`, and `heap_call_results_many.c`.
   - The commonest right contract refused is `bool is_null(int *p) ENSURES(r, r == (p == NULL))`; next is `ENSURES(r, r == a)`.
   - Have Step 0 list them all and ask the owner one question then, not at the end of Part D.

4. **3f does not say what happens to pointers under a binder.** `forall(nn, p, 2)` in such an `ensures` has no evidence form. Say that it is refused at the clause.

5. **3f's evidence list must name both site lists.** `atoms_of(f).sites` does not hold `owns_block` sites; those are in `blocks_of(f).sites` (read: both loops in `wf_method`). Without the second list, `malloc`'s contract is refused.

6. **§2's base check can move S10's target in mid-evaluation.** It runs at every session's start, and M4.8's last session will commit documents when the check ends.
   - Say: the target changes only if `src`, `include`, `scripts` or `third_party` differ **and** no area has been opened.
   - §1's "merge nothing" needs "but `m4.8`, by §2".

7. **Fable is assigned by session, but parts float.** If B and D fall into one session with the advisor's read, that makes three calls. Add: "a third in one session is made by Opus and owed". Part C on Opus is right: D's facts are the riskier ones.

8. **Part B must say that the dispatcher's gate stays.** It changes `postconditions` and `call`, which the dispatcher also runs, before Part D defines 3e. Write: "in a dispatcher, no new row until Part D".

9. **"Answered" needs a definition.** §2 and §5.4 agree, but the 15-minute rule does not cover `expect:` lines. State that the default (a rewritten program under an unchanged line) may be taken at the timer, and a changed line only on the owner's word.

## YOUR QUESTIONS ON 3f

- **(a) Sound for its purpose: yes,** in the model's reading, where `==` is identity. If the contract is true, its atoms hold, and a pointer in the same complete object is alive. The worst contract it accepts is one that contradicts itself (`owns(*u) && reads(*v) && u == v`), where every row passes vacuously. That gap is older and is in the handoff's §5. `ENSURES(false)` passes too, rightly. By reading, every vlibc contract in `string.h` and `stdlib.h` passes, provided item 5 above is done.
- **(b) `wf_method` can host it.** `prior` accumulates in `go`, and the block for functions without a body already uses `prior && v.e` with `site_guard` and `block_ptr` (read). The uses must be collected during `go`, with their guards, and written after its last call. The block must come before the ghost formals are listed ("must not add a ghost late").
- **(c) Yes.** For `r == NULL || owns_block(r)`, either `r` is null or the atom's guard holds, so the row passes.
- **(d) Accepted, and it should be:** `r == a` puts `r` in the block that `a`'s atom holds.

**Can Part D be executed as written?** Not without guessing four things: the `fnptr_ext` path (blocking 1), the category (blocking 2), pointers under a binder (item 4), and which site lists count as evidence (item 5).

## CLOSED

1. **Always-true clauses:** "taken from the clause's scratch right after `pure_full` and before the `continue` that skips a clause whose value is always true". 3d has the same.
2. **`cerastes_old`:** "and the one tie `X == cerastes_old(X)`, the same place on both sides"; 2407 and 2408 are now the owner's.
3. **Call state and `free`:** "not the callee's own parameters", "with `&pre.ex`: after all the arguments' effects", "registers no access to the liveness cell".
4. **Function types:** "the dispatcher asks the uses of the type's `ensures`"; the gap is closed, its form needs the two blocking repairs.
5. **Where reported:** "for an `ensures` at the `return` … for a `requires` at the call, with a note at the clause".
6. **Machines:** "each row has 2 verifier runs in 6 GB …; no clang4 lane"; 2 × 3 + 1 + 2 = 9 adds up. Set `MEM_ONE` below 6 GB there: `memrun` defaults to 9 GB a run (read).

The first report's should-fix items are taken up in the text, apart from the points above.

## NOT CHECKED

The lint, `check.cpp`, and whether any negative `trusted_ptr_cmp_*` test gains a second error under 3f (likely; table row (iv) covers it).
