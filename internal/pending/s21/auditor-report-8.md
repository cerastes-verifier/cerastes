# soundness-auditor O6, re-read of O5's fix (S21 session 1, p4 b3bc305668 -> p5)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s21, D = W/build/s21/s1/auditor-O6, L = W/src/vir/lower.cpp (identical to p5's). Programs D/p/, logs D/res/<name>.<build>.<mode>.log, all lines D/results.txt.

## Verdict: BLOCK

- **Right programs without dead code that the base verifies are refused by o11: ten of them.** The loop gives the structure around the member anew and then loads the member. Every line runs. It is not new in this diff: p4 emits the same Viper for d4 and refuses it too. It is new against the base.
- **No wrong program verified** (5 on o11, all exit 1).
- **No new exit 3.** B7 and B8 stay closed in every variant that ran.
- **The sentence of question 2 does not stand.** Correction below.

## Blocking

**B9. A load of the member after the loop has replaced its parent counts as a use of the block that was there at the head.** The smallest program, D/p/d4_calloc_copy.c, with `struct mid *v CERASTES_OWNING`, `v->b` null at the start:

    while (i < 3) {
      free(v->b);
      v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
      if (v->b != NULL) { int *q = v->b->x; v->b->k = (q == NULL) ? 1 : 0; }
      i = i + 1;
    }
    free(v->b); free(v);

Base: verified (C23, C++20). o11: false `leak` at the end of the iteration and of the function (both modes).

- **Cause.** `stmt_member_use` (L:39552) and `expr_member_use` (L:39497) look for the first access to the *member* only. A store to a pointer *above* it (`v->b = ..`) is not looked at. So the load counts as `Read` and the closure is taken in. At the next head `v->b->x` is any pointer, the loop is asked for its block, and `free(v->b)` "loses" it.
- **Why the earlier probes missed it.** For `a.b->x` with `a` a structure variable, `may_replace_local` (L:37805) makes no closure at all where the loop replaces `a.b` by name (c2, c4: verified, no `hdb_`). It looks only at the owner itself. One step deeper (`v->b->x` with an owning pointer `v`, local or global; `a.c->b->x`) nothing looks at the middle pointer.
- **Repair (by reading, not built).** Count as `Stored` also a write that may put something other than null into a pointer of the path above the member, when it comes before the first access: by name, through a pointer, or by a callee. `path_cells` and the tests of `may_fill_cell` exist for this. It only leaves more closures out. k1 to k9, m10 and m9z put only null into the parent inside their loops (grep), so they should not change; measure them. Re-run the ten programs below, and add d4 or d8 as a test.

## Question 2: the corrected sentence (for o11 as it is)

"Right loops that verified before are refused only where they use the member itself, by its own path (`a.b->x`): they load its value, or call with the structure a function whose contract holds the member's block. That use is in code that never runs, **or it runs after the loop has given the structure around the member anew in the same round (`v->b = make(); .. v->b->x`)**. And either the member is null at the start but the loop may store something else into a pointer of the path, or the member's block is held under another name too."

With B9 repaired as above, I expect the old sentence to hold: a load that runs before any store to the path reads a value unknown at the head, and the base refused that in every shape tried (also a comparison with NULL: e2). That is an argument, not a measurement.

The invariant helps here too: d3 (`v->b == NULL || v->b->x == NULL`) verifies on o11.

## Runs (C23 unless said)

| Program | base | o11 |
|---|---|---|
| **Right, everything runs** d1 (`make()`, then `free` of the null member) | verified | **leak @ 24, 28** |
| d2 (callee gives a filled structure, the loop empties it) | verified | **leak @ 25, 29** |
| d4 (above); C++20 the same | verified | **leak @ 18, 22** (p4 too, same Viper) |
| d7 (the loop takes the member over into a local) | verified | **leak @ 25, 29** |
| d8 (the parent stored by a callee, `refill(v)`) | verified | **leak @ 25, 29** |
| d9 (`v` a global owning pointer) | verified | **leak @ 21, 26** |
| h1, h2, h4 (d1, d2, d4 as `a.c->b->x`) | verified | **leak** (27, 32; 28, 33; 21, 26) |
| d5b (parent replaced, then `v->b->x = q`: the block has another name) | verified | **leak @ 27, 32, permission @ 27** |
| d3 (d1 with the invariant) | not run | verified |
| c2, c4 (`a.b` replaced, `a` a structure) | verified | verified |
| n1 (inner loop writes an address-taken pointer by name) | verified | verified |
| n3 (inner loop two levels down drops the parent), n4 (inner `do`), n8 (drop in the inner loop's condition) | verified | verified |
| n2 (callee takes `v`, says nothing of `v->b`), e2 (load after `== NULL`) | exit 1 | verified |
| n6 (inner structure copy), n7 (inner loop only calls), n9 (`switch`, `continue`) | exit 1 | exit 1, same errors |
| c1, c3, c6, c7, d5, d6, e1, e3 (two loops in sequence) | exit 1 | exit 1 |
| n5 (drop in the inner `for` step, comma) | rejected | rejected |
| h5 | exit 1 | not measured (590 s) |
| **Wrong** w2 (filled member lost), w3 (sibling member lost) | exit 1, exit 1 | leak; leak |
| w4 (freed by an alias, then used) | exit 1 | permission @ 21 |
| w5 (inner loop loses the member), w6 (sibling lost after a replacement) | not run | invalid-free, leak; leak |

Native under ASan, LSan and UBSan: d1 to d9, d5b, the h, n and e programs clean; w1 to w6 each reported.

## Answers

1. **Soundness: nothing found.** By reading:
   - `hdb_` exists only where the closure is taken in, so no other site's guard names a closure that is left out.
   - A closure is taken in only if every left-out one above it is, and `block_cells_read` skips the left-out ones, so no place is made for them alone.
   - `may_fill_cell` without its `While` branch is covered: every closure with a `nul_` ghost passed `loop_inside_may_write`, which asks for all cells of its path, and the sites above it have a subset of those cells. Loops deeper down, an inner step and an inner condition are inside `writes_in`, `scan_assigned` and `calls_in_stmt`.
2. See above.
3. **Exit 3: none new.** The unmapped token row (O5's step 4) is still unmapped. n2, the callee route to it, verifies.
4. **Text that does not say what the code does:**
   - Record, *Used*: "a load of the member itself that runs did not (`lifetime`, in every shape tried)": false, d4.
   - Record, *Limit*: "in code that never runs": false for o11, as above.
   - Record, *Stored first*, and encoding.md: a callee that may store the member counts "whatever path it goes by" / "by any path". The code passes `by_owner` (L:39545): a callee that stores into a block the owners tell apart does not count.
   - Record, same item: the closure also stays out where the path has a shape that `path_cells` does not know and there is any loop inside. Not said.
   - memory.adoc, "only in code that never runs, where that code would give the member a new block": wrong twice. d4 runs, and neither d4's loop nor r16's dead callee gives the member a new block; it is the *structure* that is replaced or dropped.
   - internal/notes/m8.md, line 1292: the same "in code that never runs".

## Should fix
The five texts above, after the repair is decided.

## Notes
- Not run: w1, c5, c8 to c11; the base on d3, w5, w6; C++20 except d4; p4 except d4; the corpus, the lints, the self-test and mutants. `goto` back and a user's written block site were not tried.
- D/results.txt has one "usage" line without a program: a list I had emptied on purpose. Nothing was written outside D. No process of mine is left here.
