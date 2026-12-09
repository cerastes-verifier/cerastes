# Audit L report (M4.5f5 session 2): the loop items, Part L (SNAP 97ec6a3f against Commit 2 b84b0f66)
(saved by the orchestrator from the auditor's hand-back, in substance; auditor a2a646b0957ca6f8f, Fable; probes,
logs, kept Viper and the self-test re-run in /tmp/claude-1000/s/480463328446/scratchpad/audit-l/)

## Verdict
**No wrong verification found, no blocking issue.** Both verifying "pins" verify on Commit 2's binary too with
byte-identical Viper, and every variant that frees, stores into, hands over or reads a freed head fails on both.

## Priority answer: the two pins that verify
(1) Baseline, not Part L: `own_list_loop_ordinary_local_copy.c` and `own_list_loop_ordinary_local_holder.c` verify on
bB/bin and on SNAP's binary (c23), kept `.vpr` cmp-identical. (2) Sound: the copy `n` gets an ordinary heap place whose
only non-zero amount is its block's liveness (the node's token and cells sit inside the folded instance in the
frame); the local holder verifies only because its head is NULL (the load's lifetime row is trivially true).
Variants on both binaries, identical logs: copy + `free(n)` (guarded or not), `nodes_dispose(n)`, `n->next = NULL`,
`total = n->value` in the loop: refused `unsupported_statement` at the loop; loop stores into `s->head` while using
`n`: 4 errors; list disposed before the loop, loop uses `n`: `lifetime` at the use; `CERASTES_CHECK(0)` inside and
after: reported. Holder with a non-null head, loop only loads it: `lifetime` at the load (the real listed limit); +
`free(s->head)`: 3 invalid-free + leak; `free(m)`: refused at the loop; stores NULL, `s` freed after: leak;
`stack_dispose(s)` in the loop: refused; head freed before the loop: `lifetime` at the load.

## Issues
1. **Should fix (the owner's decision, invariant 1, as the auditor reads it):** the two new tests
   `negative/own_list_loop_ordinary_local_copy.c` and `negative/own_list_loop_ordinary_local_holder.c` expect
   `error lifetime` but the programs are correct and verify: they cannot remain must-fail pins and must not be
   re-expected silently. Record 0073 is inaccurate about the tool in two places: "Not built" ("for a holder the
   function holds otherwise than by a `requires` site (both stay `lifetime`)") holds only for a non-null leaf; the
   facts row S59 (l) "a local copy of the leaf in a loop that does not load it stays `lifetime`" does not hold for the
   tool. `own_list_loop_ordinary_loads_head_alias.c` loses its must-fail twin when local_copy goes. Replacements that
   fail on both binaries: `lh_nonnull_load.c` (the true limit), `p13_copy_read_freed.c`, `lh_read_freed.c`.
2. **Should fix (process, invariant 1):** four new tests' expect lines changed after the first run (after the
   snapshot): `frees_head.c`, `own_tree_loop_ordinary_frees_root.c` (one row became six), `stores_head.c` (`permission`
   at the store became 2 permission at the return + a leak), `own_tree_loop_ordinary_two_link_leaves.c` (`error
   lifetime` became `rejected unsupported_statement @ L24`); reproduced the six and the three rows on SNAP's binary;
   each fail closed; the acceptance is the orchestrator's or the owner's to state for each; SNAP holds the
   pre-correction files: the commit must take the corrected ones.
3. Note: the two C refusal pins for item 14 (outer variable, parameter) do not exercise Part L (the outer-variable pin
   is the same on Commit 2's binary: the reader's record 0070 item 11 rule); check.cpp:2118-2161 and the backstop
   lower.cpp:10213-10239 are covered only by the self-test; no C program found reaches the new check.cpp text (outer
   local, parameter, outer loop's variable, global, body alias, call result, static local, guarded site: refused
   earlier). Invariant 2 for item 14 is met by the six `error` twins.
4. Note: item 13's not-lost row (partl13_loop_loads_head.vpr:121) has no must-fail test and none can be written in C;
   Viper's own invariant preservation covers the same amount; expect survivors in the lane (and for item 14's own
   empty-instance fold: without it only a false `termination`).
5. Note: the self-test has no must-fail case for "loop frees the head"/"stores into it" (the C tests carry it).
6. Note: the plan's `Derived::leaf` flag was not built; not needed (`key_root_ref`'s internal error fires).
7. Note: the gate's "no enclosing predicate loop" branch (lower.cpp:23731-23737) has no test (the reader refuses it).
8. Note: at SNAP three tests mis-shaped (since reshaped in the main worktree); the reshaped tree positive verifies on
   SNAP's binary and a `CERASTES_CHECK(0)` after its hand-over is reported.

## Answers
1. The place holds liveness only and is given back: emitted Viper (partl13_loop_loads_head.vpr): guarded snapshot
   75-78, `kl` 83, invariant 101, not-lost row 121, liveness back at write asserted 166; no token, cell or instance.
   Silicon on partl13_read_through_head_fails: one error at 122. C probes, none verifies: `free(s->head)` 6 rows (and
   with `stack_dispose(s)` after on one branch), `s->head = NULL` 3 rows, load then store 4, `clear(&s->head)` 4, head
   loaded into a body local and handed over: refused; inner predicate loop freeing the list: refused. Controls verify.
   Alias guards (partl13_alias_local.vpr): the leaf's place first, unguarded; later heap places guarded against every
   earlier; Silicon verified; an unguarded pair would fail at loop entry.
2. No predicate loop gets one; no other loop changes: own comparison: regeneration bB vs b3L 19178 files in both, 0
   non-map differences, 286 maps / 4468 lines, 4 base-only (the retired limit pin); self-test 8568 in both, 0 non-map
   differences, 13 maps / 160 lines; of 38 new `.vpr` only the five ordinary-loop files carry `kl_lb_`.
3. The hand-over's fold meets a leak row: disposed on some iterations or skipped by `continue`: leak at the back edge;
   `break`/`return` before the dispose: leak at the end; head overwritten before the dispose: leak; handed over twice,
   or holder and node both: `permission` at the second call; no detach, or a wrapper taking `n` while `next` is kept:
   `lifetime` at the next use; wrapper with `n` unchanged: `permission` at the back edge; the empty fold under
   `leaf == null` only (lower.cpp:10089-10106, flag 10329); a non-null head handed over once verifies (correct).
4. Vacuity: every marker reported (item 13: while, alias, tree root, for with the load in the condition, do-while,
   after a `break`; item 14: holder, node, detach, for, after-inner, tree holder; five also in c++20).
5. Item 15: all 4468 + 160 changed lines differ in the last of 7 tab fields only; no b3L file holds the old text.
6. Answered above.

## Other checks
No `inhale`/`assume` added (the 38 new `.vpr` and probes hold none; 152 axiom lines each tagged); the self-test re-run
from SNAP's binary: 4297 + 1008, 0 problems, 8594 files identical to b3L/selftest; Silicon on six self-test cases
matches the headers; the audit binaries cmp-identical to b3L/bin; on Commit 2's binary the item-14 positives are
refused at the call and loads_head is `lifetime` (so they exercise Part L); `loop_stack_` push/pop balanced.
Not run: viper_mutate; the 26 tests through run_tests.py; the reshaped predicate pin and tree twin; check_item15.py;
the lint fixtures (Audit LL's). Most probes c23 only.
