# Audit L1L report 1 (M4.6 session 7): the lint's rule for question 657's snapshot form

Start 17:39 UTC, end 17:59 UTC (inside the 40-minute box). Read-only; machine share 2 respected (lint single-job,
Silicon one file at a time with one verifier, `setsid -w timeout 300`); `run_tests.py` never run; advisor never called.
Nothing under the repository or `tree3` was written (bytecode writing disabled). No process left running.

S = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s7
X = /tmp/claude-1000/s/069860729182/scratchpad/l1l   (harness `h.py`, probes `t1.py`..`t12.py`, `sweep.py`, escapes in `X/esc/`, Silicon copies in `X/sil/`)
Lint under audit: S/lint-owner-m3/tree3/scripts/lint_viper.py (line numbers below are of that file).

## Verdict: PASS (no blocking item)

No accepted escape verifies wrongly. The exact-text check refuses every wrong term I built (about 60 hand-written
variants on 5 real files). What is lint-clean but is not the lowering's text (items 1 to 5) is in every case either
refused by Silicon at loop entry or a correct program that carries less in the loop; none turns a must-fail into a proof.
Five should-fix items, the first two worth doing before the port.

## Blocking
None.

## Should fix

1. **One blank line in the loop header switches the new rule off** (lint_viper.py:21095 `loops = viper_loops(src, d)`, 21109-21110
   `if loop is None ... continue`; 15091 the reader stops at a blank line; C2 at 7363).
   Insert an empty line after the `while (...)` head (map shifted so it stays consistent) and write the snapshot plain
   (`kl := perm(lvloc(block_of(p)).lv)`, the term dropped). Without the blank line that text is refused by the rule
   ("the snapshot ... is `perm(..) - ((..) ? (write / 2) : none)`"); with it the full lint (rules and token check) is clean:
   - `X/esc/bl_heap_blank_plain.vpr` (from negative/main_args_loop_literal_free_heap.c.c++20: entry, literal, malloc/free),
   - `X/esc/bl_nonheap_blank_plain.vpr` (from `mb_cell_char_lit`, kl+kv+kd all plain),
   - `X/esc/bl_entry_blank_plain.vpr` (from main_args_loop_literal.c.c++20).
   `lint_viper.py` on the three: "files clean". Controls: `bl_*_plain_no_blank` refused by the rule; `bl_*_blank_exact`
   (blank line, real 657 text) refused by the old rule, so the direction is fail-closed for real text and open for the
   plain text. Silicon on the three, default mode and `--exhaleMode=2`: 1 error each, at loop entry ("insufficient
   permission", the double count). So not a wrong verification, but the rule's one job (refuse the dropped term) is
   bypassed by a line the emitter never writes.
   Cause: the rule finds its loop with `viper_loops`, which skips a `while` it cannot read, and "no loop" is read as "not
   mine". In a method that calls a granting method the base lint refused such a `while` ("a `while` the lint cannot read",
   7370); C2's `blank_ok=True` removed that refusal for blank lines (`X/esc/blank_inserted_117/126/135.vpr` on
   `mb_beside_heap_lit`: clean in tree3). In the other methods the silent skip is older than this diff.
   Fix: fail closed. Either refuse, in every method, a `while` that `viper_loops` does not return (one rule, not only for
   granting or predicate methods), or in `lint_held_snapshots` refuse a `k[lvd]_` snapshot of a formal when the method has a
   `while` word the reader did not return. Plus a twin.

2. **C2 fixes one reader of a view that thirteen others read** (7363 against the callers at 6593 `lint_null_fold_runs`,
   6988 `lint_predicates`, 7208 `lint_leak_row_placement`, 7537, 7583, 7591, 7657, 7735 `lint_predicate_loops`, 8018
   `lint_list_loops`, 8122 `leaf_place_snapshots`, 9033 `lint_pg_applications`, 15235 and 15333 the loop-place rows, 19241
   `lint_ghost_locals`). From line 21388 on every rule reads `lits.view(full)`, in which the group rows of a loop are
   blank, and `viper_loops` without `blank_ok` returns no loop there: every loop that carries a held group is invisible to
   those rules. The base lint refused such a loop only by accident (the granting-method refusal); C2 removes the refusal and
   leaves the skip.
   Evidence that nothing is lost today: `X/sweep.py`, 512 one-line mutants of the snapshot lines, loop header and loop body
   of `mb_range_lit`, `mb_beside_heap_lit`, `mb_cell_int_ro`, `mb_entry_lit_ro`, each linted twice (normal, and with
   `viper_loops` tolerating blanks for every caller): controls equal, and no mutant is clean in the normal lint and refused
   when all readers see the loop (`X/sweep.out`, "forced-only-accepts 0" and no "REFUSED").
   Not determined: a held-group loop in a method that names a predicate, or whose body calls a granting method with leak
   rows in the loop. No real file has either (294 emitted files with a held-group loop; none declares a predicate; none calls
   `malloc` inside the loop; negative/main_args_loop_literal_free_heap calls `free` inside it, no granting method by the rule's own definition; not tested). What would settle it: one emitted program of each kind, linted
   normally and with the tolerance forced.
   Fix: make the tolerance a property of the view (the reader recognises a blanked row), not of one caller, or a test that
   every caller finds the same loops in the blanked view as in the full source.

3. **"Admits exactly that form there" is not what the rule enforces** (21046 `SNAPSHOT_BASE_RE`, 21101-21106). The rule
   decides that a line is its own from the right-hand side's first token, not from the local's role (the amount of a
   formal's place in the invariant of a loop that carries a group). So in such a loop the snapshot of a formal's place may
   still be anything the old allow-list takes; full lint clean on each (from heldgroup_loop_callee_keeps.c.c++20 and
   main_args_loop_const_array_and_literal.c.c++20):
   - `kl := none` (`X/esc/s_kl_none.vpr`, `ent_none.vpr`), `kl := write` (`s_kl_write.vpr`),
   - `kl := (p_n__1 > 0) ? perm(lvloc(block_of(p_p__0)).lv) : none` (`s_kl_cond.vpr`),
   - `kl := perm(lvloc(block_of(v_p__0)).lv)`, the plain amount through the local copy of the formal, the same value as the
     refused dropped term (`s_kl_plain_local_alias.vpr`).
   Soundness: `none` put in every 657 snapshot of the 25 negative tests that have one (`X/t7.py`, `X/esc/neg_*_none.vpr`):
   lint clean 25 of 25, Silicon reports errors in 25 of 25 (1 to 3 each). The others take more than is held when the
   blocks coincide and fail at loop entry. These texts were admitted before the diff; the point is the amended wording of
   decision 0038 item 9 and the report's "anything else at that line is reported", which hold only for a line that begins
   with `perm(` of a formal. Fix: decide applicability from the loop's invariant row, then require the text; or state the
   rule as it is.

4. **`_cap_local_ok` is not tied to the capped dividend** (3379-3386; call sites 3746, 3756). Its docstring says "a `Perm`
   local that a holder's capped dividend names"; the code checks only holder, one assignment, `_range_amount_inner`. So a
   loop snapshot may take the hoisted-minimum text that names `amt_0`:
   `kl_p_p__0__0 := (p_n__1 > 0) ? <min(perm(F.v_int), perm(F.d_int), perm(L), amt_0)> : perm(lvloc(block_of(p_p__0)).lv)`
   (`X/esc/c1_kl_is_min_form.vpr`, also with the local `v_p__0`): full lint clean. Ablation (`X/t6.py`): with
   `_cap_local_ok` returning False the line is refused at 99; the same minimum without the formal leaf is admitted by the
   old rule already. So the delta of C1 is exactly "a `Perm` formal as a leaf of a minimum", which only lowers the value.
   Silicon on `c1_kl_is_min_form.vpr`: 1 error (invariant not established on entry). Refused as they should be: the maximum
   for the minimum, `amt_0` alone, `amt_0` as the else arm, `+ amt_0`, two assignments, an uncapped or re-shared `t__3`.
   Accepted and older than the diff: the guard is any heap-free `E > 0` (`c1_cond_true.vpr`); a call's amount actual is not
   pinned by the lint at all (`t__2`, `amt_0`, `write`, `none`, a snapshot, `t__2 / 2` all clean at the call of line 138;
   Silicon checks the callee's precondition), so "used only as the capped dividend" cannot be read at the call.
   Fix: require that the local is named by a capped dividend `(t < (write / D)) ? t : (write / D)` of the method and is no
   `k[lvd]_` local; twin.

5. **Whose groups a loop carries (the implementer's first point).** Literals are pinned: "the invariants of a loop hold
   the groups of every literal block the method holds, once, in id order, together, or none"; a missing liveness row, a
   changed share (row and term together), a group twice, the liveness rows swapped, a `LIT_` the program does not declare,
   a method that holds no group: all refused by `lint_literals`. Read-only groups are pinned row by row ("byte for byte";
   a dropped or re-shared liveness row refused). But each kind may be dropped whole, independently:
   - the read-only group removed from the entry's loop, the snapshot with the literal's term only
     (`X/esc/ent_loop_drops_GB_snapshot_follows.vpr`),
   - the literal's group removed, the read-only term only (`ent_loop_drops_LIT_snapshot_follows.vpr`),
   - both removed, the snapshot plain (`ent_loop_drops_both_plain.vpr`):
   full lint clean on the three. Silicon: 1 error each in the default mode (the mode the driver uses for a file without a
   predicate, src/driver/silicon.cpp:88); verified in `--exhaleMode=2`. The program is a must-verify test and the loop
   body reads neither block, so the proof is right; the text is not the lowering's. Not determined: whether the lowering
   still writes a holder's loop that carries none (the "or none" arm predates loops that carry groups). If it does not,
   both rules can say "all of them".

## Notes

6. Whitespace: the rule normalises runs of spaces (21100). A tab is refused by the token rule (`q2_whitespace`), two
   spaces around `-` are clean in the full lint (`spaces_only.vpr`): same tokens, harmless.
7. The havoc rule of decision 0038 item 9 is untouched: a snapshot (657 text or plain) assigned inside the loop is refused
   ("assigned inside the loop of line N, whose invariant uses it as an amount"), also with blanks in the header.
8. Two loops that name one snapshot: the rule takes the first in head order (21109). My decoy loops were refused for
   other reasons (no `decreases`, no map entry), so a well-formed decoy is not determined; by item 1's reasoning it could
   only drop terms (plain text), which Silicon refuses at entry.
9. `method_formals` reads the first parenthesis only (2967-2973): a `returns` variable is no formal. Read in code.

## The briefing's questions

1. Where the form may not stand: after the loop, inside the loop (kl, kv), for the local `v_p__0` (kl, kv), for a
   compound place, with the loop's group rows gone, with the liveness row gone, in a method that holds no group: 11
   variants, all refused (`X/t1.py`).
2. A wrong term: share in the term only (`write / 3`, `write`), share in row and term (`write / 3`, `write / 1`), another
   literal in row and term, `+`, the term twice, missing, extra parentheses, `- none`, `+ write`, `* 2`, a second statement
   after `;`, the condition's `X` changed, `!=`, the else arm `write`, kv bounds dropped, lower bound `true`, upper bound
   `+ 1`, kd over the value field, kv plain; with two groups: swapped, either term alone, one term twice, flat, a sum,
   right-nested, three terms, the loop's second group dropped or doubled with the snapshot following, the liveness rows
   swapped; entry with a read-only block and a literal: swapped, either alone, the read-only share, `block_of(GB)`, plain,
   the local `v_argv__1`: all refused (`X/t1.py`, `X/t8.py`). Accepted: items 3 and 5 above.
3. Companions: items 1, 2, 4.
4. Stray clauses of `program_start` on real programs with globals, literals and the entry together, controls clean (0
   problems): main_args_loop_const_array_and_literal.c (c++20 and c23) and `mb_entry_lit_ro`. `ensures false`,
   `ensures 0 == 1`, `ensures true`, `requires false` and a copy of the clause above, inserted before every line and after
   the last (map shifted), plus ` ensures false` and ` && false` appended to every line: 228 + 228 + 207 = 663 variants,
   0 accepted (`X/t4.py`).
5. Real output, full lint with the pinned environment, single job: 869 files clean, 0 refused: all 72 `mb_*` files, the
   104 files of `l1reg/out`, every `heldgroup_loop_*`/`main_args_loop_*` file of `S/l1b/vpr`, every 40th file of
   `S/l1b/vpr`, every 60th of `S/base/vpr`, every 40th of `S/base/st` (`X/q5.list`, `X/q5.out`).

## Reproduced, and not

Reproduced: `phase3.diff` is `diff -ruN -x __pycache__ tree3/scripts.base tree3/scripts`; `scripts.base` equals
`refs/tmp/m4.6-s7-mlint`, HEAD and the worktree for `lint_viper.py`, `lint_mutate.py`, `test_lint_viper.py`,
`test_lint_mutate.py`, `lintcmp.py` (blob hashes); `test_lint_viper.HeldSnapshotTests`: 9 tests OK in 7.6 s; the 104
regenerated L1 files and the 72 `mb_*` files clean; Silicon verifies the two controls I used
(heldgroup_loop_callee_keeps.c.c++20, main_args_loop_const_array_and_literal.c.c++20) and reports the expected `assert
false` on negative/main_args_loop_literal_free_heap.c.c++20.
Not reproduced (outside the box): the 2764-test run, the 178-mutant battery and its ablated run, `lintcmp`, the token
corpus test, the whole-corpus counts (4626, 4701, 12100, 12208).
Caveat on my own method: the hand-written variants were judged by `lint_vpr` (the rules, without the token check); every
variant reported as accepted above (51 files, the 25 `neg_*_none` among them) was then run through `scripts/lint_viper.py`
with the pinned environment and is clean there. The refusals were not re-run through the full lint (it can only add
problems). The scratch directory does not survive a reboot.
