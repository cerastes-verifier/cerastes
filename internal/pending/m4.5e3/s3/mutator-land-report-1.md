# mutator-land report 1: briefing items 1 to 6 (run, extend, land the F1b tests)

M = S/mutator-land. Final binary W/build/cerastes sha256 1b6cf135fef9 (after REACH REPAIRED and the owns_block unmarking).

## Landed (git add -N; nothing else in the index)
- tests/memory: forall_struct_{loop_fill,loop_search,loop_leaves,loop_cell_and_range,loop_sites,check_writes,check_code,check_alias,const_local}.c, forall_quotient.c
- tests/memory/negative: forall_struct_{loop_fill_wrong,loop_touch_wrong,loop_unframed,loop_outside,loop_search_wrong,loop_leaves_wrong,loop_cell_and_range_wrong,loop_sites_wrong,loop_reject,loop_binder_free,check_wrong,check_code_wrong,check_alias_wrong,check_guard_false_alarm,const_local_wrong}.c, forall_quotient_overflow.c
- deleted (working tree only, no git rm): tests/memory/negative/forall_struct_reject_code.c
- doc/modules/ROOT/examples/memory/forall_struct_loop.c (second_value as you wrote it), forall_struct_loop_error.c. arrays_items_clear.c waits for Commit 4; A2's drafts stay in S/mutator-f1b/drafts.
- --check-headers: 15164 ok. scripts/test_run_tests.py: not edited, not run (no count pin counts these files).

## Soundness
No must-fail verified and no expected row was missing on the built tool. 

## Pre-registrations changed after the first run (question 160; each noted in the file's header)
1. check_wrong `past`: two `out-of-bounds` (one bound row per member read), not one.
2. check_alias_wrong `on_heap`: the claim could fail on the unwritten member too (`check` beside `uninitialized`); now a claim that holds whatever y is (program only).
3. loop_unframed `none` and `sibling`: rejected, not `permission` (an invariant over p[k] needs a range on p: 0064 item 10): moved to the reject file (renamed loop_reject, 5 rows); `sibling_cell` added (cell of the sibling member beside a range).
4. loop_binder_free: the unframed value is arbitrary, so the claim also failed to be preserved; now held by p[k].x == 0.
5. check_writes, check_guard_false_alarm: first run gave a false `out-of-bounds` for `!range || !used || v >= 0` (scalar `check`s of base1 do the same: M/probe/scalar_guard.c); repaired by il-analyst-l2; both files are back in the pre-registered flat spelling.
Added after the first run: check_wrong `guard_past` (2 x out-of-bounds), `guard_unwritten`; loop_leaves `sparse_invariant` / wrong `used_unwritten`.

## The page (memory.adoc "Structures in an array"), against the tool
- forall_struct_loop.c verifies both modes; without `t[0].value = 0;`: `uninitialized: in `item_ok`: `p[i].value` may be read here before it is given a value` at the check (both modes). As the page says.
- forall_struct_loop_error.c: `invariant-preserved` at the invariant. As the page says.
- WRONG SENTENCE: "A `check` and a loop invariant ask that every member the function names holds a value." A loop invariant does NOT: the guard over `.used` narrows the rows of `.value` there (an unused element with no value verifies; a used one is `uninitialized`; now pinned by sparse_invariant / used_unwritten). Say it of the `check` only.
- A check over `q = p` and over one malloc'ed structure passes (forall_struct_check_alias.c, both modes). "a `check` over ANY pointer to the structure" is too wide: a loaded pointer (`s->first`) is rejected `unsupported_annotation` (M8, question 248). Say "a pointer variable".
- "An invariant over a pointer variable that is not a parameter is rejected": as said (loop_reject).
- The exit-status-3 sentence: not tried (mutator-ts measured it).

## Cell places (for il-analyst-l2; done)
Global atom and atom behind a load: loop_sites pair. owns_block: cannot be written (rejected beside the range, 0064 item 7); unmarked by il-analyst-l2.

## Carriers
S/carriers-1.md: 3 planted faults (sibling leaf everywhere alike in a check and in a loop: const_local_wrong L25, L34; binder-free row against the sibling cell: loop_binder_free) each loses its row on Silicon. Lint not run on the planted text (its rules were not built then). Planted on frozen g1's Viper, before the reach repair.

## Runs
- Every positive passed the vacuity probe (M/vac2.py: assert false at each method and loop end; vac.py of the tools takes function braces and does not parse here): 65 probes on the first set, 19 on sites/check_writes/page loop, all reported. sparse_invariant was added after and has no probe.
- Longest single run 36 s (load 55): no file near 60 s; no long-tier need.
- Deviations: (a) my harness run of the sites pair started while il-analyst-v's run_tests.py was running (two runners at once; separate vpr dirs); (b) M/probe has one run on frozen base1.
- No counsel call. No permission denied.

## Final run (after every edit)
run_tests.py -j 2 over the 26 test files and the 2 doc examples on 1b6cf135: 104 passed, 0 failed, native-ok clang 22 and GCC 22 (M/rt/final.log). No process of mine left.
