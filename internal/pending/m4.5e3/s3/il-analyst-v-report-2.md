# il-analyst-v report 2: phase 2 (Part F1b in the checker, and its self-test cases)
No commit, no counsel call, nothing unsound seen. Phase 3 (A2) not started (no edit of old_in_invariant).

## check.cpp
- forall_member_read: also in a loop invariant (not CERASTES_KEEPS) and a check.
- Deref rule: in an invariant the admitted read's ElemAddr goes into loop_struct_elem_ok_.
- forall_shape, invariant: a member read through an element of a pointer variable needs a parameter's copy with a range over structures in requires (new text, "a heap array of structures is not framed in a loop").
- forall_shape, check: a pointer member has its own text ("a pointer member ... in a `check`"); the text for pointer elements is unchanged.
- vir.h, vir.cpp: unchanged. Checks take every pointer the scalar form takes (ruling 2): no new restriction.

## Cases
- src/viper/selftest_cases110.inc (new, git add -N): 51 lowering cases fqm_loop_* / fqm_check_*, 10 rejection cases fqm_rej_*; two lines in selftest.cpp.
- Flips (question 1980): fqm_rej_loop_invariant -> fqm_loop_invariant_holds + _nofact; fqm_rej_check -> fqm_check_holds + _nofact (the _nofact programs are the old ones verbatim). selftest_cases109.inc loses only the two rc calls and their helper lambda.
- Self-test without prover, tree of 15:2x: 5918 lowering cases, 1849 rejection cases, 0 problems (floors for edg-backend, if no one else adds cases).
- Silicon, -j 1 under memrun, on the REACH REPAIRED build: 50 of 51 passed (il-analyst-v/sil.log); fqm_check_outside lacked a row, corrected and run again: pass. After il-analyst-l2's 15:20 change all other 50 files regenerate byte-identical, so the results stand.
- format.sh --check: 179 files conform. -Werror build ok.

## Expectations of new cases corrected once, each row read and true
| case | now | why the added row is true |
|---|---|---|
| fqm_loop_other_place, _other_type | permission x2 | p[2] is as unframed at the end of the body as at entry |
| fqm_loop_local_outside | permission x2 (out-of-bounds x2 as before) | a[3] outside at both |
| fqm_check_outside | out-of-bounds x2 | .x and .y are both read at index 3 of 3 |
| fqm_check_unwritten | fail_only uninitialized 1 of 2 | one flag row per leaf read; .x is written, .y not (static count, before Silicon) |
| fqm_loop_local_far | replaced by fqm_loop_local_entry_unwritten | PROGRAM changed, not only the header: the old loop reached i == 3 and read a[3] at the back edge (those rows were true); the new one writes a[i + 1] while i < 2, so only the entry fails |
| cell_and_range pair | rewritten (ruling 9): q == p && owns(*q) && owns_range(p+1, n-1); twin fqm_loop_cell_and_range_no_cell, permission x2 | n == 3 stands first, so the count n - 1 has no overflow row |
Also fixed before any prover run: the search case read a local in the quantifier's body (now an argument).

## New since report 1
- The spelt-flat pair: fqm_check_guard_spelt_flat (+ _unwritten: a[2].v never written, a[2].used true -> uninitialized). Both pass with the repaired reach.
- One lapse: my one-file rerun started while mutator-land's runner (-j 2) was running (at most 3 verifier runs together); it passed.
