# il-analyst report 3 (M4.5f3 session 2, Part B): fixes (A) and (B) done; proof green; no Silicon run

Outcome: (A) item 10's back-edge leak rows now carry the counted pair; (B) the nine case defects are corrected (6 getter, 1 refold,
1 one-error, 1 expectation) and two new cases added. VIR self-test 4384 lowering / 1086 rejection cases, 0 problems; every old
output byte-identical to `base/selftest`; regeneration against `base/vpr` differs only in F3's programs; `format.sh --check` green.
Verifier runs used: 0 of 3 (nothing of mine ran Silicon; the verdicts below are the test-mutator's to decide). Nothing running.
Binaries at hand-back (live, not frozen; rebuilt after the formatter): `build/cerastes` 118adeb99f9c, `cerastes-fe` 1f7de41daf83,
`cerastes-vir-selftest` 804d9a8638b1. (One compiler segfault of `selftest.cpp.o` in the first build after formatting; the same build
repeated clean, [R] `ninja: no work to do`, memory was fine: transient.)

## (A) The back edge's leak rows [R]
Where the bound is written: **one place**, `src/vir/lower.cpp` `predicate_leak_rows`, the `env == nullptr && loop_carried != nullptr`
branch (record 0070 item 11), the `pf.pbody.nullable` row `perm(P(c.ptr)) <= write` per carried instance. **Changed**: when the instance
belongs to `counted_pair(*loop_carried, i, j)` (the same predicate as the held rows' pair: user predicate, nullable, exactly two instances
in the invariants), the row is `perm(P(x)) <= ((a == b) ? (2 * write) : write)`, `a` the earlier, `b` the later instance, for each of
`a` and `b`, with the existing `low::ite`/`perm_twice`; its map text is new: "...still holds more `P` over the pointer that the loop's
invariant carries than the invariant does (twice when its two instances are for the same pointer; an instance of a null pointer too:
unfold it)". Every other instance keeps the old row and the old text. **Not changed, and why**: (1) the loop's entry: `loop_unit_rows(...LoopEntry...)`
emits no leak row [R: lower.cpp ~27880, only unit rows and framings]; (2) the loop's exit: no row bounds an instance of the
invariant after the loop (the post-loop state is the invariant's exhale; the next row there is the function end's leak row, whose bound
`perm <= write` at lower.cpp:22661 is for the `ensures` instances of the function, a different set, `env != nullptr`); (3) the
`forperm x [P(x)] :: x == a || x == b` row after the two bounds: unchanged (it frees every unit of those pointers, as before). No row I
am unsure of; no question.
Evidence: regenerated Viper, `build/m4.5f3/s2/il-analyst/regen3/tests/memory/pred_seq_pair_two_nulls.c.c23.vpr:192-193`:
`assert perm(P_nodes__1(v_a__1)) <= ((v_a__1 == v_b__2) ? (2 * write) : write)` and the same for `v_b__2`; likewise in
`negative/pred_seq_pair_check_after_loop.c.c23.vpr:192-193` and `negative/pred_loop_pair_back_edge.c.c23.vpr:249-250`
(`v_a__0`, `v_c__3`); `negative/pred_seq_pair_three_instances.c.c23.vpr:210-212` keeps `perm(P(v_a__1)) <= write` x3 (three instances:
strict). Predicted outcomes (not run): `pred_seq_pair_two_nulls.c` verified; `pred_seq_pair_check_after_loop.c` the one `check @ L65`;
`pred_loop_pair_back_edge.c`: the pair row `assert (v_a__0 != v_c__3) || (v_a__0 == null)` fails at L76 (a is held non-null, c may alias it);
the leak bounds then follow from the assumed row. [I: depends on Silicon's assume-after-failed-assert, which the earlier outputs show:
only the first of two identical rows fails, `run1.out` line 111 shows one failing row of two].
Self-test cases (new, `src/viper/selftest_cases62.inc`): `seqb_pair_two_nulls_back_edge_leak_rows` (positive, mode 3's program: text checks of the two
leak rows with `(2 * write)`, `<= write` absent) and its twin `seqb_pair_two_nulls_third_instance_carried_leaks` (new mode 6: as mode 3 and the
loop body folds a third empty `cell(NULL)`; expectation `k.fail_only("leak", <the body's closing brace>, 2U, 0U, "more `cell`")`: the two
bound rows match, the first fails, the second is then assumed [I]; **this expectation is unverified: the test-mutator's first run decides**,
and may correct it with the reason beside it). Text counts of `) ? (2 * write) : write)` in `seqb_pair_two_instances`, `seqb_stack_reverse`
and `seqb_pair_call_and_contract_keep_the_strict_rows` went from 2 to 4 (held rows x2 + leak rows x2): read from the emitted files, the
strict-rows case still has none.

## (B) The nine case defects [R: st4 files; no Silicon]
1. The six `seqb_pair_*` cases reaching `__wf` (`two_instances`, `alias_fails_at_the_pair_row`, `two_nulls_one_held_fails_at_the_counted_row`,
   `two_nulls_verifies`, `three_instances_keep_the_strict_rows`, `call_and_contract_keep_the_strict_rows`): case bug, not the lowering. `seqb_pair_program`
   used `cell_kit`'s getter `unfolding cell(c) in c->x` (an integer getter written for a NON-nullable predicate) over a predicate made nullable
   afterwards; it now reads the leaf under the body's guard, as `nodes_count`/`node_values` are written (`c == NULL ? 0 : c->x`). The `__wf` method is now
   `assert (!(p_c__0 == null)) ==> (p_c__0 != null)` [R: `st4/seqb_pair_two_instances.vpr`, `pg_cell_value__1__wf`]. (The lowering is right to refuse the unguarded read.)
2. `seqb_len_measure_function_not_descending_fails`: mode 1 now refolds `nodes(n)` before the recursive call and unfolds it after (for the closing `fold`); [R]
   `st4/..not_descending_fails.vpr` lines 150-157 (`fold`, call, `unfold`), the termination row `nodes_walk` at map line 155.
3. `seqb_loop_invariant_false_at_entry_fails`: mode 3 keeps the entry-value conjunct and adds the false `len == 5` beside it, so the `ensures` follows from
   the invariant and the entry is the one error; expectation unchanged (`invariant-entry`, `fail_only` count 1); description updated.
4. `seqb_stack_reverse_swapped_invariant_fails`: expectation `invariant-preserved` (as the C twin's), descriptions and the `reverse_program` comment corrected.
Corrected expectations: only (4); new expectations: the twin of (A). Side effect: the source-line numbering of `seqb_len_measure_function`'s map differs from
the previous build (a line counter in the kit moved); verdict-neutral.

## Proof
- VIR self-test: `build/cerastes-vir-selftest build/m4.5f3/s2/il-analyst/st4`: "4384 lowering cases written ..., 1086 rejection cases checked, 0 problems";
  `diff -rq base/selftest st4` shows only `Only in ...st4: seqb_*` (old outputs identical).
- `regen_vpr.py --out il-analyst/regen3 -j 4` (10272 files, 0 missing, 127 s, run with the pre-format binary: whitespace-only difference to the final) vs `base/vpr` by
  `vprdiff.py`: 10164 identical, 10 differences = F3 only (`pred_loop_pair`, `pred_loop_pair_alias`, `pred_loop_back_edge_two_chunks_dropped`,
  `pred_loop_pair_back_edge` x 2 modes: vpr and map; `pred_loop_pair_two_nulls` x 2: only in base, retired); 100 entries only in new (new tests).
- `scripts/format.sh --check`: 119 files conform (ran `format.sh` once on `selftest_cases62.inc`).
- Not run: Silicon on anything; `lint_viper.py`; `run_tests.py`.

## Files changed this run
`src/vir/lower.cpp` (`predicate_leak_rows`), `src/viper/selftest_cases62.inc`. State: `build/m4.5f3/s2/il-analyst-state.md`. Scratch: `il-analyst/{st3,st4,regen3,regen3.log}`.
