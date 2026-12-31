# il-analyst-F4b, report 1: the F4 repair, the rule turned round

## Outcome
Done. Built as asked; all 20 files of S/test-mutator-7/list.txt give their `expect:` lines in both modes, and the twelve programs of the audit verify again.
Snapshot refs/tmp/s21-s1-f4b = d41b6225167984784218c57c4d2139ade77b3bc2 (on 6ae35522f3), worktree S/f4b-wt, frozen S/frozen/f4b. Nothing committed.
S/f4src holds the same src and tests; your documents there are untouched.

## The rule, for record 0087 item 3
A fill flag starts as before this item (true where the loop stores any value of the pointee's type, hands the block's owner to a callee, or cannot
put a block without a value into the site), except that it starts false where every block the loop can put into the site comes without a value:
the pointee is no structure and no array; a function the loop calls gives a block of the site's pointer type without a value; no store of the pointee's
type goes through a pointer value, in a statement or inside an expression; no callee gives a block with values, owns a cell of the type or takes the
owner; and no pointer of the site's type, or value that holds or leads to one, reaches the site from outside (no store of one loaded from anywhere but a
variable declared in the loop's body or returned by a call that does not hand it out as a new block without a value, no callee argument through which
one can be reached, no `unfold` or give-back). So a flag only goes from true to false against the base, never the other way.

Why each condition: (1) a loop that allocates nothing has no new block to excuse; (2) a store through a pointer may fill the block, also one moved in
later; (3) a callee can hand over a filled block or fill one; (4) a block filled before the loop can only arrive as a pointer the loop did not get itself.
Against your list: the structure/array pointee limit, the callee argument, the call result, `unfold`/give-back are the "fifth ways"; a compound literal
keeps the old value (its address is not a plain variable chain); C++ `new` is rejected by verify; `goto` does not matter (the walk is by syntax).

## Table (here, memrun, 2 at a time, --timeout=280)
| what | build | result | how |
|---|---|---|---|
| 20 files of the list, C23 and C++20 | f4b | 80 passed, 0 failed (native clang 18, GCC 18) | rtt.py, log S/il-analyst-F4b/rtt.log |
| r02 r08 r10 r11 r12 r36 r37 r61 r62 r65 r67 r71, both modes | f4b | 24/24 verified | run.sh, out/batch2.txt |
| the pin struct_copy_int.c | f4b | verified, both | out/batch1.txt, rtt.log |
| w01 w02 w05 w09 w10 w11 (the wrong ones whose .vpr differs from the base) | f4b | refused `uninitialized`, both modes | batch1, batch2 |
| every other auditor program (r*, w*) | f4b | .vpr byte-identical to the base's, C23 and C++20, so the base's outcome | emit.sh, cmp.sh, cmp.txt |
| VIR self-test | f4b | 6236 lowering, 2012 rejection cases, 0 problems | st.log |
| regeneration, no Silicon, -j 8, against S/c2-regen/vpr | f4b | 19983 files, missing 0, no common file differs | regen.log, tools/cmpreg.py |
| format.sh --check | f4b | 192 files conform | |

Regeneration, the one-sided files: 4 only in c2 (the removed pin negative/..struct_copy_int_false_alarm, now struct_copy_int.c, which differs from it
by the two `wef_0_0__0 := true` lines turned false); 84 only new: 38 .vpr(+map) pairs of the 19 new owning_field tests and 4 of Commit 1's two
heldgroup_loop_two_literals_* pins, which c2 predates and which equal frozen f4's.

New self-test cases (selftest_cases123.inc): lown_flag_moved_in (true), lown_flag_moved_unfilled (true; the block's own flag judges the read),
lown_flag_in_expression (true), lown_flag_named_in_expression (false).

## Refutation: new right programs (S/il-analyst-F4b/p/), C23
Run on the base (f4b's .vpr is byte-identical for each, both modes, so its outcome is the base's). All ran natively clean under ASan+UBSan.

| program | base | first F4 (frozen f4) |
|---|---|---|
| n01 scratch block beside a moved-in filled one | verified | uninitialized |
| n02 block from before the loop, untouched, beside a scratch block | verified | verified |
| n03 two structures swapped, scratch block | verified | uninitialized |
| n08 conditional move | verified | uninitialized |
| n10 a callee swaps two structures | verified | verified |
| n11 compound literal moves it in | verified | uninitialized |
| n13 out and back through a loop local that held a `malloc` | verified | uninitialized |
| n14 an inner loop moves in a block the outer body made | verified | uninitialized |
| n15 a new block each turn in `s2`, an older filled `s` read after | uninitialized (s2) | verified (f4b too, both modes) |

Not counted (the base does not verify them): n04 `leak` (a move through locals), n05 array-member pointee `uninitialized` at the read,
n07 `uninitialized` (a store in the loop condition), n09 `lifetime`/`permission` (move out of a heap node), n12 exit 3 (below), n06 (inner loop moves)
no outcome: Silicon past 280 s on base and f4, not measured. (n05, n07 show the same outcome on f4.)

## What stays refused though the base verifies it
None found: the right tests of the list, the auditor's right programs that the base verifies, and the 8 of mine above. By construction a difference from the base needs a flag that starts
false, and that needs conditions 1 to 4. The other side, for the record: F4's lift is narrower now. A loop keeps the base's false alarm where it also
does any of: a structure or array pointee; a call passing a pointer to a structure that holds the type (e.g. `print(&s)`); a store of an outer
pointer or structure; a compound literal holding one; `unfold`.

## A finding on the base, not from this change (needs a row or a bug entry)
An internal error (exit 3, "assignment.failed ... the position map does not explain ... t__9.v_ptr_int") on the session base 6a648313a2 and on f4b:
S/il-analyst-F4b/p/z12_global_move_no_loop.c, a `static struct buf g` with an owning member: `g = w; w.data = NULL; ... free(s.data); s = g; g.data = NULL;`.
No loop is needed (log out/z12_global_move_no_loop.c.base.c23.log). Not reduced further, not looked up in the pins.

## Not run
C++20 verifier runs of n01 to n14 and of the auditor's other programs (their .vpr equals the base's; the outcome is by that identity, the auditor
measured his on the base); the refusal texts over the corpus, the lint suites, mutation, clang4, check.sh. counsel: not called.
Note: frozen f4b was built at d8046e9d86; the ref was then moved to d41b622516 for one self-test case (selftest_cases123.inc); the self-test binary is rebuilt, the other binaries are of identical sources. S/f4b-wt's HEAD stays at d8046e9d86 with that one file updated.
