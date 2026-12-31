# test-mutator-2 report 1 (joined tree fd18dc90ea, S/frozen/t)

**Verdict:** no false claim verifies; no finding of the join; first.lst 101/101; 15 new tests in W/tests/memory pass (62/62, both modes); 45 comment homes rewritten; headers 17489/17489; the seven-calls program ends (31 s C, 29 s C++ variant).

## 1. Question 2314 with S15's form
- member and pointer-from-memory: right verifies, false claim `error permission` at the clause (L21: "enters this loop without owning `c->x`" / "`*pp->x`"), both modes.
- array member: BOTH refused, `rejected cerastes-unsupported_annotation` L21 (0064 item 15: a guard that reads memory). Fail closed. The false claim is now a rejection pin; the right program was dropped.

## 2. first.lst (without the two forall_strlen files and v6): 101 passed, 0 failed
owns_block_invariant_cond_site_leak_wrong.c passes both modes, its lines unchanged.

## 3. Join pairs
F18 (iv-a) pair passes as pre-registered; literal_beside_heap_ten_calls too. The other failures were wrong drafts (not the join), corrected (S/tm2/fix.py):
- do_once: the invariant did not state s.a[0], which the loop writes.
- forall_at_call, lent_cells: expected v[0].count kept while v[1].count is written (0085 item 3 A: index not compared; item 5: a lend is a store). S20 alone rejects the originals too.
- kept_member_beside_owned_block: an `int` store through v->data reaches every `int` place (0085 item 4). S20 alone rejects it too. Now `long n` and a kept member of a local.
- member_order: a positive `x <= y` in an invariant means one block (0088 item 1c); now `!(y < x)`. (M4.8's side build refuses the whole program for the quantifier under `||`, so the record decides.)
- const_owns_lending_call_wrong: the expected line named the closing brace.
Expect lines corrected (new files only): const_mem_reject_loop_owns_guard_array `error permission L21` -> `rejected cerastes-unsupported_annotation L21`; loop_keep_beside_owns_block_wrong L36 -> L40; loop_keep_call_lends_members_wrong L35 -> L36; const_mem_loop_owns_lend_call_wrong L38 -> L37.
Not moved (they pass corrected, but join independent features only): do_once, forall_at_call, member_order (S/tm2/tests/).

## 3b. memory.adoc ~L2317: forms listed as exit 3 (c23 only, one small program each, S/tm2/b5/)
| form | outcome | program |
|---|---|---|
| lend a place through a loaded pointer | exit 3 | f01_loaded_ptr_lend.c |
| through a global pointer | exit 3 | d02_lit_global_ptr.c |
| pointer local assigned | exit 3 | d03_lit_result_ptr.c |
| pointer local, address taken | exit 3 | f04_copy_address_taken.c |
| copied again, lend the FIRST copy | verified | f05_copy_copied_again.c (g05: const global) |
| copied again, lend the SECOND copy | exit 3 | f05b_lend_the_second_copy.c |
| owned range to a reading callee, another cell also read | verified | f06_...c (f06b other cell owned; g06 const global) |
| callee needs only cerastes_live | verified | f07 (f07b read cell, f07c range element, g07 const global) |
| pointer a call returned, caller reads the same const | verified | f08 (scalar), f08b (struct), f08c (reading callee) |
| wrong program, callee keeps a read cell | error permission (exit 1) | f09, f09b (not last call), f09c (const global), f09e (callee reads a literal), f09f (loop after), f09g (char: plus an internal-check note) |
| loop over a place through a loaded pointer | exit 3 | f10a_loop_loaded_ptr.c |
| through a global pointer | exit 3 | f10b_loop_global_ptr.c |
So the exit-3 clauses about owned range, live, call result and the wrong program (with its whole "gets its verdict ... where" sentence) did not reproduce on these shapes; "copied again" is true for the second copy only. None of S19's `literal` tests has these exact forms (call_two_given_results_literal is the nearest, for `live`).

## 4. Comments
45 files of t-test-home-list.tsv: homes to M8 (the lint one: S9), S21's three pins among them; line counts unchanged, no header line touched. ptr_spec_reject_apply_unindexed_read: the check form measured: refused (0086 item 7, tm2/probe/b5e_check.c), comment says so. ptr_step_reject_operands quotes the message with M8: true once edg-backend-T's t.patch is in (W/src still says M4.8 in check.cpp/encode.cpp messages).

## 5. v6_array7.c, alone
C23: verified, 31 s (no verdict in 600 s before). C++20: the file itself is rejected (`(void)a;`, `(void)s.x;` are C only); S/tm2/v6/v6_array7_cxx.c without them: verified, 29 s. Five and six calls not needed.

## Files to commit (in W)
New tests (15), under tests/memory/:
- const_mem_loop_owns_range_guard_member.c, negative/..._member_unheld.c
- const_mem_loop_owns_range_guard_loaded.c, negative/..._loaded_unheld.c
- negative/const_mem_reject_loop_owns_guard_array.c
- struct_framed_loop_member.c, negative/struct_framed_loop_member_wrong.c
- loop_keep_beside_owns_block.c, negative/..._wrong.c
- loop_keep_call_lends_members.c, negative/..._wrong.c
- heldgroup_loop_literal_ten_calls.c, negative/..._wrong.c
- const_mem_loop_owns_lend_call.c, negative/..._wrong.c
Comments (45): `git -C W diff --name-only tests`.
doc/ not touched. scripts/check.sh shows modified in W: not mine.

## Not run
Lint/self-test suites and check.sh with the new files (counts over test files may move); mutants; c++20 for the b5 probes; no run of the 45 comment-only files (headers check only). Counsel calls: none. No process of mine is left running.
