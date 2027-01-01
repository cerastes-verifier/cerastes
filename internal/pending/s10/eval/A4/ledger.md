# A4 ledger (Heap, aggregates, predicates, strings), S10 session 1

Target: frozen build `build/s10/frozen/eval/` (16b59a7724). Programs: `internal/pending/s10/eval/A4/programs/<batch>/`
(the paths below are relative to it). Every program ran through `attack.py` in c23 and c++20 unless a line says otherwise.
Outcome: **held** (the tool was right: the program that tried it was reported or refused), **refuted** (a finding),
**not reached**. Rank: 1 = most likely broken. Each hypothesis was written before its program ran.

**Totals: 48 hypotheses: 40 held, 0 refuted, 8 not reached. Findings: none. 184 hand-written programs (kept; a few superseded ones ran too) and two
sweeps (171 programs) ran; no program that is wrong was reported "verified", and no verified program's Viper was refused
by the lint.**

| # | Rank | Hypothesis: "a program of shape X verifies although Y" | Rule | Outcome | Program (what the tool said) |
|---|---|---|---|---|---|
| H01 | 1 | `malloc(n * sizeof(T))` whose product wraps gets a view of `n` elements | 0047 i8, 0065, E:51449 | held | `p/h01_wrap.c` (`overflow` at the product); `ph/c2_count_plus1_wrap.c` (`overflow`); ASan witnesses both |
| H02 | 1 | the product in a narrower type (`n * 4u`, `n * (unsigned)sizeof(int)`) | E:51300 `counted_size` | held | `p/h02_narrow.c`, `p/h02_sizeofu.c` (refused, `unsupported_expression`) |
| H03 | 2 | a count of 0: `malloc(0)`, `malloc(n * sizeof(int))` and `calloc(n, 1)` with `n == 0`, then `p[0]` | 0047 i8, 0075 i16 | held | `ph/c3_zero_count.c`, `pz/z4_char_calloc_zero_idx.c`, `pz/z9_malloc_char_n_idx.c`, `ps/s6c_calloc0.c` (`out-of-bounds`); `p/h03_zero.c` (refused) |
| H04 | 2 | a size that does not fit the cast's type gets a full view | 0047 i2, E:51550 | held | `p/h04_size.c` (four shapes refused); `pz/z1`, `z3`, `z5`, `z6` (refused); `pz/z2_int_calloc_sizeof_1.c` (one `int`, `p[3]` is `out-of-bounds`) |
| H05 | 1 | a predicate instance that the `ensures` hands back only under a condition is exempt from the leak row without the condition | 0069 i7, L:31944 | held | `p/h05_pred2.c` (two parameters refused), `p/h05b_list_guard.c`, `p/h05c_cell_guard.c` (guarded instance refused), `p/h05d_list_tern.c` (`leak` for the list not returned) |
| H06 | 1 | a loop whose only block source `loop_may_allocate` does not see leaks a block each iteration | 0047 i7/i10, L:41026, L:39546 | held | `p/h06_fp_loop.c` (function pointer), `p/h06_field_loop.c` (callee fills an owning member of a loop-local structure), `p/h06_global_loop.c`, `pu/u3`, `u4`, `u5` (all `leak`); twins `p/h06_fp_loop_twin.c`, `p/h06_fp_straight.c`, `p/h06_field_straight.c`, `pu/u6` |
| H07 | 2 | a `noreturn` function that returns makes the caller's rest unreachable | L:31927 | held | `p/h07b_noreturn.c`, `p/h07c_noreturn_leak.c` (`noreturn`) |
| H08 | 2 | a unit whose only block source is a function type's `ensures` has no leak row | L:10293 | held | `p/h08_fp_only.c` (`leak`) |
| H09 | 1 | with a predicate in the program (`--exhaleMode=2`) the must-fail array, range, forall, string, literal, structure and heap tests verify | common.md 1, A4.md 7 | held | sweeps `sweep/x2-list.txt` (92 negatives, c23: each reports exactly its expected errors; c++20 on every third, see state.md) and `sweep/x3-list.txt` (79 negatives, c23, see state.md); the appended text is `sweep/appended-predicate.txt` |
| H10 | 2 | a library routine outside vlibc's 36 is accepted with no contract | 0075 i14, L:43713 | held | `pq/q1_realloc.c`, `pq/q2_strcat.c` (refused, `call_without_contract`) |
| H11 | 2 | a byte-range routine on a non-`char` object | 0075 i12 | held | `pq/q6_memset_int.c` (refused, `byte_range`), `pq/q3_memset_int_cast.c` (refused) |
| H12 | 2 | `memcpy`/`strcpy` with overlapping or equal source and destination | 0075 i13, i14 | held | `ps/s13a_strcpy_overlap.c`, `ps/s13b_memcpy_overlap.c`, `ps/s13c_memcpy_same.c` (`permission`) |
| H13 | 1 | `strncpy` that leaves no terminator, then `strlen` | 0075 i5-i7, i14 | held | `p/h13_strncpy.c` (`out-of-bounds`); twin `p/h13_twin.c` verified, runs clean, lint clean (c23) |
| H14 | 2 | a terminator overwritten (alias, `memset`, `memcpy`), `char buf[3] = "abc"` | 0075 i5-i7 | held | `p/h14_term.c`, `p/h14_memset.c`, `p/h14_memcpy.c`, `p/h14_noterm.c` (`out-of-bounds`); in a predicate program `pn/str_pred_result.c` |
| H15 | 2 | a string literal or `const` array is written through a result that points into it | 0075 i8 | held | `ps/s3c_lit_up.c`, `ps/s3d_lit_store.c`, `ps/s3e_const_arr.c` (`permission`; ASan BUS witness) |
| H16 | 2 | a string result used after its terminator is overwritten or its block freed; a literal plus an offset past its end | 0078 i12, E:36974 | held | `ps/s3a_term_gone.c` (`out-of-bounds`), `ps/s3b_freed.c` (`lifetime`), `ps/s19c_past.c` (refused) |
| H17 | 2 | an `owns_string` callee stores at or past the terminator and still ensures the atom | 0075 i5 | not reached | (the page promises `postcondition`; tests `str_owned_*`) |
| H18 | 1 | initialization flags through a structure copy (initializer, assignment, by value, returned, nested, array member, through the heap, swap, out parameter, copy loop) | 0043 i7, 0044 i5, 0019 | held | `p18/v01` to `v18` (all `uninitialized`) |
| H19 | 2 | an unwritten cell crosses a boundary with its flag lost: owning closure, `owns_block` parameter and result, a folded predicate, a list node, a getter, a range of structures, `must_init` not kept | 0047 i8, L:23725 | held | `p19/c` to `n` (`uninitialized`; `must_init`: `postcondition`); `pw/ow1`, `ow2`, `ow3` (uninitialized owning member) |
| H20 | 2 | a partly written array is read at an unwritten index (local, member, heap, after a filling loop that breaks, steps by 2 or skips one) | 0019, 0059 | held | `p18/v06`, `v09`, `v13`, `pc/u1`, `u2`, `u4` (`uninitialized`) |
| H21 | 2 | `free` of an interior address, of `&s->first`, of an array member, of an element address; use through a member pointer after `free`; double free through a copy | 0047 i6, L:10990 | held | `ph/f1`, `f2`, `f3`, `f5`, `f6` (`invalid-free` or `permission`) |
| H22 | 2 | allocator mix (`free(vlibc_malloc(..))`) | 0050 i3 | not reached | |
| H23 | 2 | a structure with an `owning` member copied (both freed); a heap structure freed with its member's block; an owning member overwritten in a loop | 0055 i4 | held | `ph/o1`, `o7`, `o8` (`invalid-free`, `leak`); `ph/o5`, `o6` (arrays of such structures refused) |
| H24 | 1 | a `pure` function's false postcondition proves itself (Silicon #1045's shape) | 0062 i9, i10 | held | `p24/a_self_post.c`, `p24/e_post_other_arg.c` (no syntax reaches it: the name is not in scope in its own first contract, and a later contract must match the first); `p24b/d_post_false.c`, `p24b/r_forall_self.c` (`postcondition`) |
| H25 | 1 | termination of `pure` recursion: unbounded measure, same argument, mutual recursion, a cycle through a `forall` helper | 0062 i10, E:22971 | held | `p24/c_unbounded.c`, `p24/o_pure_recursion_same.c` (`termination`), `p24/p_pure_mutual.c` (refused), `p24b/q_forall_cycle.c`, `p24b/q2_forall_cycle.c` (refused, `call_in_annotation`; see state.md, "Learned") |
| H26 | 2 | a `pure` function applied outside its `requires` in a contract; a `pure` body with a division by zero | 0062 i7, i9 | held | `p24b/s_pure_unapplied_requires.c` (`precondition`), `p24b/t_pure_div_guard.c` (`division-by-zero`) |
| H27 | 1 | ghost code changes the run (assigns a real variable, returns, branches, has an effect in its initializer, flows into code) | 0074 i18 | held | `p24/i`, `j`, `k`, `l`, `m` (all refused) |
| H28 | 1 | a lemma proves `false` (unbounded measure, same argument, mutual recursion) or writes memory | 0074 i16, i18 | held | `p24/f_lemma_unbounded.c`, `p24/h_lemma_same.c` (`termination`), `p24/g_lemma_mutual.c`, `p24/n_lemma_writes.c` (refused) |
| H29 | 2 | a fold with a false value clause (written or automatic) | 0069 i6, 0070 i1 | not reached | a value clause is only a comparison over the nested instance (`pp2` header's first form was refused, `cerastes-predicate`); the sorted-list form was not attacked |
| H30 | 2 | a recursive list predicate: the tail dropped after an unfold, nodes lost by a walk, a cyclic list folded, two null instances taken as different | 0070, 0071, 0073 | held | `pp2/g_tail_leak.c`, `pp2/h_walk_leak.c` (`leak`), `pp2/i_cycle.c` (`permission`), `pp2/b_two_null.c` (`check`) |
| H31 | 2 | a `forall` fact used outside its range or kept over a write | 0061 i7, i9, 0082 | not reached | only through H09's 23 `forall` negatives |
| H32 | 3 | sequence operations out of range | 0074 i5 | not reached | |
| H33 | 2 | `a[i].b[j]` with `j` past the inner bound but inside the object; a matrix row overrun | 0059 i5, 0063, 0064 | held | `pq/q4_inner_oob_var.c`, `pq/q5_inner_oob_ptr.c`, `ph/a3_matrix_row_oob.c` (`out-of-bounds`) |
| H34 | 3 | `f__wf` assumes a fact that is false (keep fact, two `owns` differ) | 0062 i8, L:45856 | not reached | `wf_keep_facts` read: the fact stands under both atoms' guards and the inclusion; no program |
| H35 | 2 | a predicate beside a string or a member array | A4.md 7 | held | `pc/t1` to `t4`, `pc/v0` to `v4` (a predicate over a structure with an array member is refused; so is a value clause without a nested instance); `pn/str_pred_result.c` (`out-of-bounds`) |
| H36 | 2 | a block handed to a callee that takes it is used or freed again | 0047 i4, i9 | not reached | A2's; only `pn/fp2_free_wrapper.c` |
| H37 | 3 | a `calloc` whose count wraps gives a zeroed view of the unwrapped count | 0047 i8 | held | `pz/z8_uchar_calloc_n_wrap.c` (`overflow`) |
| H38 | 2 | a leak through an early exit of a loop | 0047 i7 | not reached | A3's |
| H39 | 2 | a counted block whose count variable changes after the allocation keeps the new count as its length | E:51449 | held | `ph/c1_count_changes.c`, `ph/c4_count_loop_changes.c` (`out-of-bounds`) |
| H40 | 2 | a literal with an embedded zero has the length of its array | 0075 i6 | held | `ps/s19a_embedded.c`, `ps/s19b_embedded_arr.c` (`check`: the length is 2), `ps/s19d_embedded_off.c` |
| H41 | 1 | a `pure` function's value survives a write to what it reads (cell, range, getter, through a call, in a loop invariant) | 0062 i7 | held | `p40/pf2`, `pf3`, `pf5`, `pf6` (`check`), `pf7` (`invariant-preserved`); `pf1`, `pf4`, `pf8`, `pf9` refused |
| H42 | 2 | a local declared in a loop body keeps its flag from the last iteration; a jump past an initializer | 0019 i1-3 | held | `pw/sw4`, `sw5`, `sw6`, `pw/ow4_loop_local_owner_stale.c` (`uninitialized`; the run of `ow4` is a witness); `pw/sw1`, `sw2`, `sw3` (refused) |
| H43 | 2 | a string with an unwritten character before its terminator; an unwritten tail read after `strcpy`, `memset`, `strncpy`, `memcpy` from an unwritten source | 0075 i5, 0042 | held | `ps/s6a`, `s6b`, `s6d`, `s6e`, `pc/u5`, `u6` (`uninitialized`) |
| H44 | 2 | `CERASTES_OWNING_N(n)` with `n` larger than the block, an interior pointer, unwritten elements | 0060 i13 | held | `pn/on1` (`permission`), `on2`, `on3` (errors; the atom owns the elements, not the block: `free` in the callee is `invalid-free`) |
| H45 | 2 | `free` called through a function pointer whose type has no contract leaves the block with the caller (double free) | 0047 i6, 0076 | held | `pn/fp1_free_through_pointer.c` (refused), `pn/fp2_free_wrapper.c` (`function-type`) |
| H46 | 2 | a walk over an owning list that does not advance needs no measure | 0071, 0073 | held | `pp2/h2_owning_walk_no_advance.c` (`termination`) |
| H47 | 2 | a use after free through a member address taken inside an unfolded instance; a write through it after the fold | 0069 i6 | held | `pp2/j_pred_uaf.c`, `pp2/k_pred_alias_write.c` (`permission`) |
| H48 | 2 | a loop that only unfolds an instance it does not carry drops the block at its back edge | 0070 i11, L:39546 | held | `pu/u1_loop_unfold_only.c`, `pu/u2_loop_unfold_guarded.c` (refused) |

## Fail closed and wrong message (one line each, not hunted)

- Fail closed: in c++20, `#include <stdlib.h>` before `<stddef.h>` is refused (`cerastes-verifier_header_name`, "the
  build reads `typedef decltype(nullptr`"); the same file is read in c23. `p/h01_wrap.c`.
- Fail closed: a counted heap array filled by a complete loop and then read is `uninitialized` (no invariant form was
  found that carries the flags; the dossier says no verified test has `uninit` with a counted `malloc`). `pc/u3_counted_fill_ok.c`.
- Fail closed: a predicate over a structure with an array member (`pc/t1_pred_strcpy.c`), a value clause without a nested
  instance (`pp2`'s first header), heap arrays of structures (`ph/o6`), `calloc(n, sizeof(int))` (`p/h03_zero.c`): each
  refused with a message that names M8.
- Fail closed: `strlen("ab\0cd")` is refused in c++20 (`unsupported_expression`) and read in c23. `ps/s19d_embedded_off.c`.

## Known class

None of the programs above falls into a known class of the dossier's section 5; no line to report.

## Corrections by the confirmation round (`confirm.md`)
- **H25:** the cycle through `cerastes_forall` is refused by a rule (no call stands in a quantified function's body while it is read: `src/backend/encode.cpp` 21106,
  `src/vir/check.cpp` 16515, pinned by `tests/memory/negative/forall_reject_e_call.c`), not by the order in which bodies are read.
- **H18:** to be read as "a partly written structure cannot be copied" (on the page, `memory.adoc` 428): in 16 of 18 programs the error stands at the copy.
- **The fail-closed line on the counted fill** (`programs/pc/u3_counted_fill_ok.c`) is no limit: the invariant `i <= n && cerastes_forall(zeroed, p, i)` verifies it, as the Memory page shows.
- **H17, H22, H29, H31, H32, not reached by the evaluator,** were run by the auditor (40 programs): all held. H34, H36 and H38 stay not reached.
