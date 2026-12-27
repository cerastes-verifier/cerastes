# T-A: the lowering's sites, contexts and placement; the self-test cases that move (il-analyst, 2026-12-26)

Read only, W at 57ece29be0; `lower.cpp` lines are of W now. The case lists are derived from the frozen baseline's
self-test Viper (`S/base/st`, 5497 cases) by scripts in `il-analyst/ta/` (`scan.py`, `reidx.py`, `keep.py`; outputs
`od.txt`, `reidx.txt`, `final.txt`, `keep.json`). Row indexes are the harness's (`selftest.cpp` 1826-1878: the rows of
one category and C line in line order, the struct-pointer rows left out when there is no message filter). Not run through
Silicon (T-A is read only): which row fails under order D is argued from each program, so Part D's self-test run is the
check.

## 0. The lint's three questions (S/t-l.md 2, 7)

1. **Is the base or count ever something else than a `__<n>` name or a literal at the statement? No.**
   - Base: every range site's `x.root` is rebound to a fresh temp at 19887 (`x.root = bind(x.root, Ref)`), whatever it
     was: `loc(GB_g(), 0)` of a whole global array, a literal's `LIT_k()`, `ARGV`, a parameter. Array parts: `y.root =
     bind(al.first, Ref)` (19950). `str_block` takes `const S&` and cannot rebind it. So `B = t__<n>`.
   - Count: `x.count = bind(cnt.e, Int)` (19893), except a whole global array, where it is the literal `N`
     (`Builder::global_atom`, vir.cpp 1288-1291: an int `Const`); array parts: `int_lit(N)` (19951). So `C` is `t__<n>`
     or a positive literal.
   - Offset: `x.off = bind(ov.e, Int)` (19901) or absent. So `X` is `offset_of(B)` or `(offset_of(B) + t__<n>)`.
   - Copy (`array_copy_stmt`): the base is `src_name`, a temp (8382-8383); the count the literal `N`; no offset.
2. **Receivers.** Every leaf receiver is `loc(block_of(B), k)` under `member_ref` steps and `elem_slot`s:
   `leaf_slot` = `chain_ref(loc(block_of(B), k), path)`, `member_ref` = `loc(member(R, NUM), 0)` (4044);
   `elem_slot(member_ref(..), j)` = `loc(member(R, NUM), j)` (8944, `first_slot_block` 18965); rows and matrices are
   these twice (`rleaf_recv` 3501, `deep_slot` 3327, `row_leaf` 3257 has path `{0}`, so no `elem_slot` over a bare
   `loc(block_of(B), k)`). All fit `R := loc(block_of(B), k) | loc(member(R, NUM), 0|j|l)`. The trigger is the
   receiver (`range_perm`). No other leaf form.
3. The first-slot receiver `F` is `R` with `k := offset_of(B)[ + t__<n>]`, `j := 0`, `l := 0` (`first_leaf`, 19991,
   with `RLeaf::first`), as the lint's view assumes.

## 1. Every first-slot stand-in for a range

| Site | What | Part |
|---|---|---|
| `call_atoms` "4.", 20527-20553 (`first_leaf` 20534) | `reads_range` amount `least` (not from a literal) | A |
| `call_atoms` "4.", 20608-20633 (`first_leaf` 20619) | the array parts of a `reads` site (cell atom) | A |
| `call_atoms` "1.", 20096-20108 | first-slot row: tests only `== none`, not an amount | stays |
| `array_copy_stmt`, 8396 (`rd`) | the copy's amount over `[0, N)` | C |
| `loop()` heap array parts, about 32130 (survey 2; `heap_arr_first` about 33280) | `perm` of slot 0 | session 2 |

No other: `min_perm` (408) and `first_leaf` have no further uses for a range; `literal_lend_cap` (14489) only caps what
it is given; a literal lend computes no `least` (`lent_from_literal`, 19534).

## 2. Every context `call_atoms` runs in

Called only from `call` (21189), itself only from `lower` for `Expr::Kind::Call` (18488).

| Context | Reaches `call_atoms` | Treatment |
|---|---|---|
| plain statement, `if` arm, `&&`/`?:` arm (own `Full`, inside `if`) | yes | the statement |
| loop condition (top of body 32853; `do` at the end 32887), body (32875), step (32882), do-once (35946) | yes | the statement |
| kept-walk loop body (the same `stmt(*s.body)`, `kept != nullptr`) | yes: a walk may hold calls (`kept_calls_ok`, vir.cpp 6206) | first slot (1909). **The lowering has no flag for it: Part A adds one (round 32848-32895 when `kept != nullptr`)** |
| dispatcher body (`fn_.f->fn_dispatch`) | yes (ordinary calls) | never (`fn_keeps` false) |
| lemma body, ghost statement (`annot_`, lemma calls) | yes | as any call |
| `pure`, `__wf`, contracts, invariants, `old` | no (`Apply`; `__wf` holds no call) | none |
| `noreturn`, `main`, C++ members | yes | as any |

A base tied to a read-only block is named by item 3 (first slot), but the lowering has no predicate for it (section 7).

## 3. Placement: the statement cannot be separated

- `bind` (19522-19529): one obligation item (`obl` 3735) whose `stmts` get one `assign`.
- `emit_full` copies a non-empty `o.stmts` whole, at one slot (22781-22787): nothing comes between an item's statements.
- **The build:** the least statement(s) are pushed into the same item's `stmts` before the `assign`: a `bind` variant
  taking leading `LStmt`s. For a literal holder the "next binding" is the dividend's (`literal_lend_cap` 14496 calls
  `bind(m)`, and `bind` is its template parameter): the variant is what `literal_lend_cap` must receive.
- `array_copy_stmt` writes straight into `out` (8395-8397): `out.push_back` directly before `assign(rd)`.
- Smaller-set placement (`flush`, 22596-22614): all of a call's items have the same sets (`adep`, `pre.ex`), so they
  share a slot in creation order. An unsequenced other call between a call's rows and the call is possible only as
  today (a stale amount, then checked by Silicon's precondition: fail closed).
- The lint's "consecutive lines, one indent": the statements are one `LStmt` each, printed by one printer at the
  item's indent; a `drop_assert` self-test hook drops a marked row only (never the least statement).

T-A's first row holds: one lowered statement in the item of the next binding; a pass over calls exists.

## 4. The pass over a function's calls (item 2)

`vir::calls_in_stmt(f.body, callees, false, true)` (vir.h 1920, vir.cpp 5643), the walk of the recursion check: every
`Call` node, dead code included. Once per method, beside `kept_setup(f)` (about 36710), into a `bool` of `Fn`.

## 5. Order D: the self-test cases whose rows move

354 cases have an owned range's marked rows behind a shape row (text changes); **87** have an expected failure in the
moved rows; the other 267 verify or fail elsewhere (text and header lines only). No category and no C line changes (a
preempted shape row gives way to a marked row of the same category, line and message): **only index, count, header line
and reason (`assertion.false` to `insufficient.permission`). None is a stop under section 2**; section 2's named four
are in it. Descriptions saying "the shape row fails" become stale (comments).

A. shape row preempted by the marked row (the failing row is now the first marked value row; index 0 stays 0, so the source's `fail_only` is unchanged; only the header's line and reason):
   `e1e2c1_call_local_array_too_long_fail` (c36.inc:314), `e1e2c1_owning_caller_too_long_fail` (c36.inc:1853), `e1e2e_matrix_row_range_past_the_row_fail` (c37.inc:372), `e1e2e_srange_call_local_array_too_long_fail` (c37.inc:5317), `e1e2f_cube_row_range_past_the_row_fail` (c38.inc:339), `e1e2f_wmat_row_range_past_the_row_fail` (c38.inc:1201), `e2c3b2_call_derived_base_fail` (c43.inc:2723), `e2c3b2_call_elem_one_short_fail` (c43.inc:2854), `e2c3b2_call_negative_k_fail` (c43.inc:2669), `e2c3b2_call_null_fail` (c43.inc:2729), `e2c3b2_call_one_short_fail` (c43.inc:2643), `e2c3b2_call_symbolic_k_long_fail` (c43.inc:2711), `e2c3b2_call_symbolic_k_negative_fail` (c43.inc:2705), `e2c3b2_const_offset_one_short_fail` (c43.inc:2777), `garr_range_call_too_long` (c34.inc:689), `marr_range_call_too_long` (c34.inc:1492), `rngc_guard_null_positive` (c30.inc:3029), `rngc_guard_too_long` (c30.inc:3034), `rngc_null_positive` (c30.inc:2754), `rngc_too_long` (c30.inc:2738)
B. marked rows vacuous (count <= 0): the shape row stays the failing one, index 0 -> 2 (source edit):
| `rngc_negative_count` | cases30.inc:2744 | fail_only 0U -> 2U |
| `rngc_null_zero` | cases30.inc:2749 | fail_only 0U -> 2U |
C. two or three errors become one (the first marked row; source edit: drop the other lines, index 0):
| `rngc_fwd_one_more` | cases30.inc:2990 | {0U, 4U} -> {0U} |
| `e2c3b2_own_offset_short_fail` | cases43.inc:2970 | {0U, 4U} -> {0U} |
| `e2c3b2_recursion_past_fail` | cases43.inc:3212 | {0U, 4U} -> {0U} |
| `e1e2c1_owning_forward_one_more_fail` | cases36.inc:1878 | {0U, 4U, 5U} -> {0U} |
| `e1e2e_rowrange_call_forward_past_fail` | cases37.inc:1260 | {0U, 4U, 5U} -> {0U} |
| `e1e2f_mprange_call_forward_past_fail` | cases38.inc:3214 | {0U, 4U, 5U} -> {0U} |
D. the failing row is a marked row (index lower by shape, liveness, amounts; source edit):
| `e1e2c1_call_owns_needed_reads_held_fail` | cases36.inc:280 | 5U -> 0U |
| `e1e2e_mmember_to_row_param_under_reads_owns_needed_fail` | cases37.inc:3779 | 5U -> 0U |
| `e1e2e_rowrange_call_reads_given_owns_needed_fail` | cases37.inc:1279 | 5U -> 0U |
| `e1e2e_srange_call_owns_needed_reads_held_fail` | cases37.inc:5277 | 5U -> 0U |
| `e1e2f_mprange_call_reads_given_owns_needed_fail` | cases38.inc:3229 | 5U -> 0U |
| `e2c3b2_own_offset_below_fail` | cases43.inc:2983 | 4U -> 0U |
| `e2c3b2_two_lends_overlap_fail` | cases43.inc:2947 | 4U -> 0U |
| `e2c3b2_two_lends_upper_fail` | cases43.inc:2953 | 4U -> 0U |
| `e2c3b3_msg_call_element_fail` | cases43.inc:4251 | 4U -> 0U |
| `e2c3b3_msg_call_range_symbolic_fail` | cases43.inc:4227 | 4U -> 0U |
| `e2c3b3_msg_call_range_two_numbers_fail` | cases43.inc:4205 | 4U -> 0U |
| `e2c3b5_msg_struct_element_fail` | cases43.inc:4905 | msg-filtered 3U,0U: unchanged |
| `e2c3b5_msg_struct_range_fail` | cases43.inc:4911 | msg-filtered 3U,0U: unchanged |
| `e2cb_msg_deref_call_fail` | cases43.inc:6789 | 4U -> 0U |
| `ma_call_owns_fail` | cases71.inc:263 | 4U -> 0U |
| `ro_local_own` | cases69.inc:704 | 4U -> 0U |
E. separation rows: index shifts up by the marked rows now before them. `unchanged` = the case filters by message (its count is the message's), so no edit:
| `e1e2c1_pair_cell_alias_fail` | cases36.inc:509 | msg-filtered 2U,0U: unchanged |
| `e1e2c1_pair_cell_alias_other_leaf_fail` | cases36.inc:516 | msg-filtered 2U,1U: unchanged |
| `e1e2c1_pair_nested_range_alias_fail` | cases36.inc:728 | msg-filtered 6U,2U: unchanged |
| `e1e2c1_pair_nested_s_ranges_overlap_fail` | cases36.inc:1683 | msg-filtered 7U,0U: unchanged |
| `e1e2c1_pair_reads_over_owns_overlap_fail` | cases36.inc:652 | msg-filtered 2U,0U: unchanged |
| `e1e2c1_pair_struct_atom_alias_fail` | cases36.inc:598 | msg-filtered 4U,0U: unchanged |
| `e1e2c1_pair_two_ranges_overlap_fail` | cases36.inc:645 | msg-filtered 2U,0U: unchanged |
| `e1e2c1_pair_via_cell_alias_fail` | cases36.inc:1730 | msg-filtered 2U,0U: unchanged |
| `e1e2e_gmat_pair_overlapping_cell_fail` | cases37.inc:3595 | 20U,9U -> 20U,11U |
| `e1e2e_gumatrix_pair_overlapping_cell_fail` | cases37.inc:3728 | 20U,9U -> 20U,11U |
| `e1e2e_mmember_pair_overlapping_cell_fail` | cases37.inc:3665 | 20U,9U -> 20U,11U |
| `e1e2e_rowbody_forward_one_range_twice_fail` | cases37.inc:1678 | msg-filtered 1U,0U: unchanged |
| `e1e2e_rowpair_cell_alias_fail` | cases37.inc:1405 | msg-filtered 1U,0U: unchanged |
| `e1e2e_rowpair_cell_alias_first_column_fail` | cases37.inc:1412 | msg-filtered 1U,0U: unchanged |
| `e1e2e_rowpair_range_row_inside_fail` | cases37.inc:1452 | msg-filtered 1U,0U: unchanged |
| `e1e2e_rowpair_two_ranges_overlap_fail` | cases37.inc:1484 | msg-filtered 1U,0U: unchanged |
| `e1e2e_srange_pair_array_cell_alias_fail` | cases37.inc:5415 | msg-filtered 2U,1U: unchanged |
| `e1e2e_srange_pair_member_cell_alias_fail` | cases37.inc:5421 | msg-filtered 2U,0U: unchanged |
| `e1e2f_mpair_call_cell_inside_the_matrices_fail` | cases38.inc:4366 | msg-filtered 1U,0U: unchanged |
| `e1e2f_mpair_call_matrices_overlap_fail` | cases38.inc:4409 | msg-filtered 1U,0U: unchanged |
| `e1e2f_mpair_call_matrices_same_fail` | cases38.inc:4402 | msg-filtered 1U,0U: unchanged |
| `e1e2f_mpair_call_scalars_in_a_row_fail` | cases38.inc:4384 | msg-filtered 1U,0U: unchanged |
| `e1e2f_mpair_forward_cell_inside_fail` | cases38.inc:4607 | msg-filtered 1U,0U: unchanged |
| `e1e2f_mpair_forward_one_range_twice_fail` | cases38.inc:4447 | msg-filtered 1U,0U: unchanged |
| `e1e2f_mrows_call_all_matrices_and_rows_of_the_second_fail` | cases38.inc:4840 | msg-filtered 1U,0U: unchanged |
| `e1e2f_mrows_call_both_matrices_and_one_row_fail` | cases38.inc:4851 | msg-filtered 1U,0U: unchanged |
| `e1e2f_mrows_call_first_matrix_and_its_rows_fail` | cases38.inc:4846 | msg-filtered 1U,0U: unchanged |
| `e1e2f_mrows_call_symbolic_fail` | cases38.inc:4857 | msg-filtered 1U,0U: unchanged |
| `e2c3b2_sep_cell_first_fail` | cases43.inc:3090 | 19U,9U -> 19U,11U |
| `e2c3b2_sep_cell_last_fail` | cases43.inc:3096 | 19U,9U -> 19U,11U |
| `e2c3b2_sep_ranges_one_offset_fail` | cases43.inc:3041 | 17U,4U -> 17U,8U |
| `e2c3b2_sep_ranges_two_offsets_fail` | cases43.inc:3053 | 17U,4U -> 17U,8U |
| `e2c3b2_struct_sep_cell_first_fail` | cases43.inc:3372 | 29U,12U -> 29U,17U |
| `e2c3b2_struct_sep_cell_last_fail` | cases43.inc:3378 | 29U,12U -> 29U,17U |
| `e2c3b2_struct_sep_ranges_fail` | cases43.inc:3331 | 26U,4U -> 26U,14U |
| `e2c3g1_owns_cell_inside_range_caller_fail` | cases43.inc:3571 | 19U,9U -> 19U,11U |
| `rngc_cell_inside_owned` | cases30.inc:3152 | 19U,9U -> 19U,11U |
| `rngc_global_inside_owned` | cases30.inc:3358 | 19U,9U -> 19U,11U |
| `rngc_global_read_inside_owned` | cases30.inc:3370 | 21U,9U -> 21U,11U |
| `rngc_loaded_inside` | cases30.inc:3415 | 29U,16U -> 29U,18U |
| `rngc_two_overlap` | cases30.inc:2836 | 17U,4U -> 17U,8U |
F. header only (uninitialized flag rows, index unchanged): `e1e2c1_call_local_array_unset_fail`, `e1e2e_srange_call_local_array_unset_fail`
unclassified: []

## 6. Part A: the cases with a keeping callee, and what each expects

34 cases have a method that calls a keeping method (the Viper rule of `t-k-predicate.md` 3; guarded pairs included).
**Only these gain a least statement** (a range lend, or the array parts of a `reads` site, in an uneven method):

| Case (file:line) | Today | After Part A |
|---|---|---|
| `rngc_reads_meet_kept` (30:3281) | `permission`, sum-form row | **flips (section 2 of the plan): verified** |
| `rngc_reads_meet_kept_local` (30:3296) | `permission` at call 2 | **flips: `lifetime` at the scope exit** |
| `e1e2e_rrcall_u_meet_kept_fail`, `..._u2_...` (37:10218-10250) | `permission` at call 2 | **flips: `lifetime` at `u`'s scope exit** |
| `e2c3b2_reads_cell_inside_ok`, `e2c3b2_reads_two_ranges_ok` (43:3101, 3221) | verified | verified (text only) |
| `e2c3b5_kept_two_reads_meet_ok`, `e2c3b5_kept_outside_ok` (43:4856, 4864) | verified | verified (text only) |
| `rngd_two_reads_eat_entry` (30:1900), `e2c3b3_loop_two_reads_eat_entry_fail` (43:4294) | `permission` at the loop entry | unchanged (text only: the `eat` call's lend; loops are session 2) |
| `mb_range_lit_consume` (72:358) | `check` + `permission` at the loop end | unchanged (text only: a lend before the dividend, inside a loop) |
| `ro_call_after_keep`, `ro_holder_keeps` (69:913, 943) | `permission` | unchanged verdict; **text unchanged only if `K`'s base keeps the first slot** (section 7) |

The other keeping cases lend no range at a call (cell lends, literal lends), so their text is unchanged: `lit_*`,
`s16c_*`, `rng_keep_*`, `cof_*`, `po_reads_given`, `ptr_reads_returns_less`, `seq_conditional_partners_swapped`, and the
loop cases `e1e2f_mploop_keep_entry/body`, `e2c3b3_loop_keep_entry_fail`, `e2c3b3_loop_two_reads_keep_entry_fail`,
`rngd_two_reads_keep_*`. **No case outside the plan's four changes category or C line in Part A.**

**A new shape of failure (index only; for il-analyst-T and the test-mutator).** In an uneven function, where some slot
of a lent range (not only the first) is held with no permission, `lm` is `none`, so the failing row is `0 < amount`
(`assert none < t__n`: same category, C line and message), not the marked row as today. No existing case does this; an
"element given away whole before the lend" twin will fail at that row.

## 7. Open: how the lowering knows "a base tied to a read-only block"

Item 3 keeps the first slot there, but `lower.cpp` has no such predicate (the tie is the lint's textual taint, RO4,
`lint_viper.py` 24540-24575). The statement is pure and `lint_least`'s view blanks it before RO4 runs, so nothing
unsound rests on this. Recommendation (fail closed): first slot when the argument, peeled of `ReportAt`/`ElemAddr`/
`MemberAddr`, is a read-only global or a literal; or a pointer local (not a parameter) in a function that holds a group
(`held_globals(f)` or `held_literals(f)` non-empty). `counsel` in Part A if that is not enough; the pin "a `const`
array lent after a keeping call" needs the first clause.

## 8. The soundness attack of item 1 (no path found on which it fails)

- **Met twice with the same locals:** every VIR statement is lowered once (one `stmt()` per body at 24459-24569,
  32875, 32882, 35946; no re-lowering, no rollback of the counters); an obligation is emitted at exactly one slot
  (`place.obl`); movable and fixed effects are disjoint (`fx.fixed`). The only vector copies of statements are case
  splits (32830-33139, `held_back` 34998-35105) and `c.after` once (22847): no call rows. A duplicated `var lm__n`
  would be a Viper consistency error (fail closed). Landings are moved, not copied. Backward `goto` and jumps into a
  block are refused; `while` bodies are braces, so Silver's `var` hoisting gives fresh locals per iteration.
- **Copies of a call:** `&&`/`||`/`?:` arms, loop conditions, `do` and steps lower each call once.
- **Operands are locals:** section 0.
- **The amount's state:** one call's rows are contiguous; nothing between the statement and its binding.
- **For the auditor:** `poison_in` (1063) and `lstmts_mention` (38956) read `expr`/`args`/bodies only: the new kind
  keeps its parts there (item 1); a part kept in a new field would escape them.
