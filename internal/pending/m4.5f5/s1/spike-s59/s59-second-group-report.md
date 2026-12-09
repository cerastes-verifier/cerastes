# il-analyst-s59b report 1: S59 second group ((m), (n), (p), (l), their rows of (c)), 19:33 to about 20:05 UTC 2026-12-08

OUTCOME: every row of the table holds; (m) is inside its row (mutual cycles verify), so no stop. 31 fixtures, all as expected,
under 25 s each (largest 24.3 s), Silicon pinned jar + z3 4.16.0, `--exhaleMode=2` via `s59/run1.sh`, 3 at once through xargs.
Three findings for the record (F1 to F3 below), one of them changes the emitted shape of item 14's call row (F3).
Not committed. No process left (checked `ps`: 0 silicon.jar). Evidence = `python3 s59/check.py <files>` (the harness's own parser,
header vs `.out`) and `s59/cdiff.py` for (c); generators `s59/lib2.py` (parametric), `gen_m.py gen_n.py gen_p.py gen_l.py`.
All [R] (output of this session). Body comments never start with `twin:`, `expect:` or `mode:` (the filing note).

## Table (each: header expectation vs Silicon; every FAIL twin has exactly the one error listed)
| Fixture | Expected | Actual [R] | s |
|---|---|---|---|
| s59_m_folders.vpr (F: PL_folder/PL_item nest each other; folder_new, folder_add by site, folder_wrap with the written fold, items_dispose/folder_dispose in one recursion cycle, implied measures `decreases PL_item__1(p_i)` :416, `PL_folder__0(p_f)` :532, main) | verified | verified, no `import` | 14 |
| s59_m_self_items_fail.vpr (items_dispose calls itself on the unfolded instance) | termination @458 | termination:tuple.false @458, one error | 14 |
| s59_m_self_folder_fail.vpr (same for folder_dispose) | termination @564 | same, one error | 12 |
| s59_m_fresh_fail.vpr (items_dispose calls folder_dispose on a fresh folder_new() result: a call into the cycle not on a smaller instance) | termination @460 | same, one error | 19 |
| s59_m_leak_fail.vpr (no items_dispose(i->next)) | leak row @493 | assert:assertion.false @493 (PL_item forperm row), one error | 14 |
| s59_m_wrap_nofold_fail.vpr (folder_wrap without the written fold) | held row @368 | assert:assertion.false @368, one error (the fold's own failure does not follow) | 9 |
| s59_n_shelves.vpr ((n): entry_push, entries_dispose loop, shelf_push with two instances of two predicates (pair row between them, no null fold: different predicates), shelves_dispose loop handing each shelf's `entries` (a body variable) to entries_dispose; main with shelf over no entries, two shelves) | verified | verified | 12 |
| s59_n_shelf_entries_leak_fail.vpr (shelf freed with its entries still owned) | leak row at the back edge @459 | assert:assertion.false @459 (PL_entry forperm at the back edge), one error | 21 |
| s59_n_main_drops_entries_fail.vpr (an entry list never put on a shelf) | leak row @729 | same, one error | 21 |
| s59_p_records.vpr ((p): PL_entry with the payload clause, entry_push, entry_pop, entries_dispose loop frees record then entry, main) | verified | verified (the loop works: no recursion needed) | 16 |
| s59_p_record_not_freed_fail.vpr | back-edge token row @447 | assert:assertion.false @447 (`forperm t [t.tok] :: false`), one error | 16 |
| s59_p_pop_leaks_record_fail.vpr | end token row @295 | same, one error | 16 |
| s59_p_record_unwritten_fail.vpr (score never written) | payload "every cell has a value" row @178 | assert:assertion.false @178, one error | 16 |
| s59_p_shared_record_fail.vpr (e2->rec = e1->rec after e1's unfold, both disposed) | payload tok row at the 2nd hand-over @669 | assert:assertion.false @669, one error | 24 |
| s59_p_two_payloads.vpr (node with two payloads of one pointee type, distinct records) | verified | verified | 9 |
| s59_p_two_payloads_shared_fail.vpr (b = a) | payload sibling row @211 | assert:assertion.false @211, one error | 8 |
| s59_p_two_payloads_shared_nosib_fail.vpr (contrast, sibling row left out) | Viper's own fold failure | fold:insufficient.permission @211 (the `fold` line), one error | 8 |
| s59_l_item13_loop.vpr (item 13: ordinary loop loading `s->head` of a requires site, place `eb`) | verified | verified | 9 |
| s59_l_item13_alias_local.vpr (same, plus a local copy n = s->head used in the loop; n gets no place) | verified | verified | 9 |
| s59_l_item13_free_head_fail.vpr (`free(s->head)` in the loop) | free's first row @152 | assert:assertion.false @152 (the tok row of free's call), one error | 9 |
| s59_l_item13_local_copy_fail.vpr (local copy used in a loop that does not load the leaf: no place) | liveness use @135 | assert:assertion.false @135 (`v_n != null ==> perm(lv(block_of(v_n))) > none`), one error: the `lifetime` limit is still there for that form | 8 |
| s59_l_item14_holder_loop.vpr (loop creates, fills, disposes a holder per iteration; includes stack_dispose and nodes_dispose) | verified | verified | 10 |
| s59_l_item14_not_disposed_fail.vpr | back-edge token row @336 | assert:assertion.false @336, one error | 6 |
| s59_l_item14_node_site_loop.vpr (node variable the loop holds handed to `node_free` by its block site; detach `n->next = NULL` first; see F3) | verified | verified | 10 |
| s59_l_item14_node_site_loop_nonullfold_fail.vpr (contrast, F3) | termination @272 | termination:tuple.false @272 "Loop might not terminate. Termination measure might not decrease or might not be bounded." | 10 |
| s59_l_item14_node_site_loop_fail.vpr (no detach: the callee's closure takes the tail) | liveness use of `next` @334 | assert:assertion.false @334 (`v_next != null ==> perm(lv(block_of(v_next))) > none`), one error | 10 |
| s59_c_m_feasible_fail.vpr | every marker fails | 29 markers fail, 0 extra; 2 controls verify (a `folder_new`/`folder_wrap` result null, excluded by `res != null`) | 14 |
| s59_c_n_feasible_fail.vpr | every marker fails | 31 fail; controls (loop body with the guard's null, after the loop non-null, results null) verify | 8 |
| s59_c_p_feasible_fail.vpr | every marker fails | 23 fail; controls verify (payload null in entry_pop and non-null `p_e`/results) | 15 |
| s59_c_l13_feasible_fail.vpr | every marker fails | 4 fail | 9 |
| s59_c_l14_feasible_fail.vpr | every marker fails | 19 fail | 10 |
(c) construction as group 1: each marker `if (fz__N [&& expr ==/!= null]) { assert false }` on a fresh Bool; the controls are the cases the
contract or a guard excludes (they are not markers: a marker that must not fail would hide a vacuity). Every link and payload (and each
holder leaf, loop variable) is marked null and non-null where both are feasible.

## Findings
F1 (shape, not a failure of a row). A block site over a structure (Plain mode) states EVERY cell's flag `d`, not only the links' (src/vir/lower.cpp
block_conj, the `Plain` loop: `for c in cells: r = and_(r, cell_flag)`). My first (m) (copied from group 1's site over a tree, where only the links' `d` were
asserted) failed at main: after `folder_add`'s ensures `folder.id`'s flag was unknown, and `folder_dispose(b)`'s fold on demand failed at the `d` row
("Assertion v_b != null ==> loc(member(v_b, 1), 0).d_int might not hold"). With every flag asserted in the site's clause (as lowering emits) it verifies. Group 1's
s59_t_site.vpr asserts only the links' `d` for the tree's `value` cell: it is not the emitted shape for a tree with a scalar member and should
be re-checked by the owner of the tree site rows (its verdicts are about pair rows and are not affected). The record's text for a site (item 4) should say "every cell's flag, as 0055".

F2 (item 14, node held by the loop). See F3.

F3 (item 14, the call's fold on demand over a loaded leaf in a loop over the list). A predicate loop over the list that hands the node it holds to a callee by
its block site (`node_free(n)`, `requires(cerastes_owns_block(n))`; detach first: `next = n->next; n->next = NULL; node_free(n); n = next`) FAILS with Silicon's
`Loop might not terminate. Termination measure might not decrease or might not be bounded.` at the loop's `decreases PL_node(v_n)`
(s59_l_item14_node_site_loop_nonullfold_fail.vpr:272) if the call's fold on demand over the leaf `n->next` (null) is the first-instance form
`if (perm(PL(a)) < write) {... fold acc(PL(a))}`: when the next node is null, the loop already holds PL(null) (the child), the guard skips the fold, the callee's site
consumes THAT instance, and the back edge's fold on demand makes a new one: the measure's nested fact is about the old snapshot. [I: the cause; R: the contrast below]
It verifies when the call's fold over the leaf first makes its own empty instance UNCONDITIONALLY, item 6's form `if (a == null) { fold acc(PL(null), write) }`
(s59_l_item14_node_site_loop.vpr, line of the call: `if (cell == null) { fold acc(PL_node__0(null), write) }` before the `if (perm(...) < write)` block), i.e. one
fresh empty instance per hand-over of a loaded leaf in a loop; the exp files `s59/exp14/x_store_free.vpr` (free inline, no call: verifies),
`x_rows_only.vpr` (rows without the call: no termination error) and `x_force_second.vpr` (verifies) isolate it. So: for item 14, a call row in a loop must use the
"second instance" null fold also for a single instance (the record's item 14/item 6 should say: the fold on demand over a loaded leaf in a loop makes its own empty instance first).
The holder form (`s59_l_item14_holder_loop.vpr`, a fresh holder per iteration, loaded leaf null, instance never in the loop's invariant) does not need it and verifies with the
first-instance form. Twin `..._node_site_loop_fail.vpr` (no detach) fails at the liveness use `n = next` (one error, `lifetime`-like), not at a fold row.

## Exact Viper for the record (line numbers in the named file)
- Two mutual predicates: `s59_m_folders.vpr:36` (PL_folder__0: block atom, `acc(PL_item__1(items), write) && (items != null ==> acc(lv(block_of(items)), write))` as its one unit)
  and `:41` (PL_item__1: block atom, then the unit of `next` over PL_item__1 and the unit of `sub` over PL_folder__0, in member order). Each is `(p != null) ==> ( ... )`, nullable.
- Mutual measures: `:416` `decreases PL_item__1(p_i)` and `:532` `decreases PL_folder__0(p_f)` on methods that call each other; no `import`.
- One fold on demand over an item (two links of two predicates): `s59_m_folders.vpr:486-491` (per link: null fold guarded by `a != null && perm(cell) > none && cell == null`, held row, liveness row; no sibling row: the two links are of two predicates).
- Payload clause: `s59_p_records.vpr:37` PL_entry__1: after the block atom and the d flags, `(acc(PL_entry__1(next), write) && (next != null ==> acc(lv(...), write)))`, then
  `(rec != null) ==> ( block atom of record with its liveness at write, its cells, and every d )` (the last line of the predicate text). Fold rows of the payload: in the
  fold on demand at `entry_push`'s return, the rows `assert (res != null) ==> ((rec != null) ==> (wfp, tok row, offset 0, lvloc ==, perm(lv) == write, lens, per cell perm row / d / range))`
  after the link's rows and before the `fold` (s59_p_records.vpr, the `res` fold on demand in f_entry_push__1); payload sibling row (`a.m1 == null || a.m1 != a.m2`): `s59_p_two_payloads_shared_fail.vpr:211` area.
- Item 13's place: `s59_l_item13_loop.vpr:122-128` entry (`eb := null; if (kv_s > none) { eb := cell }`, the alias assert, `kl_eb := perm(lvloc(block_of(eb)).lv)`), `:139` invariant
  `((eb != null) && ((v_s != null) ==> (lvloc(block_of(eb)) != lvloc(block_of(v_s))))) ==> acc(lvloc(block_of(eb)).lv, kl_eb)`, `:168` the not-lost row at the back edge (an `assert`, as the baseline's
  eb rows). The holder's own places are the baseline's (own_list_loop_ordinary_header). The local copy needs no place of its own (alias_local verifies).
- Item 14's fold over a loaded leaf in a loop: `s59_l_item14_holder_loop.vpr` (g's loop body: site rows over the body's holder, the separation row, the fold on demand over `loc(member(v_s,0),0).v_ptr_...`
  (null), the call), and `s59_l_item14_node_site_loop.vpr` (the unconditional empty-instance fold first, F3).

## Deviations from the baseline's emitted style (same list as group 1 plus)
Hand-written `f_malloc_<struct>`/`f_free_<struct>`/`f_abort` methods; no `__wf` methods; comments kept; payload rows and the sibling rows as item 8 words them (not emitted by any build yet).
The loop shapes are copied from s58_m_dispose.vpr (predicate loops) and the baseline's own_list_loop_ordinary_header / owning_field_loop_read (item 13's place, `eb`'s alias guard form).

## Not run / limits
Not run: `import` variants; `lint_viper.py` over these fixtures; (E)'s recursive disposal (not needed: the loop verified); mutual-measure with a cycle of three; a payload under a block site (M4.8, refused).
Item 13's twin "a local copy held by a heap place" was read as: a local copy used in a loop that does not load the leaf (fails, `lifetime`), and one used beside the load (verifies); say if another reading was meant.
Files changed: only under build/m4.5f5/s1/s59/ (lib2.py, gen_m.py, gen_n.py, gen_p.py, gen_l.py, cdiff.py, exp14.py, exp14/, the s59_[mnpl]_* and s59_c_[mnpl]* fixtures and .out files; times.log appended, times.log.bak is a copy) and the state file/this report.
