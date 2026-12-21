# test-mutator-663b, report 3 (2026-12-21): Audit P's null twins, pins, rewrites; every 663 file on frozen/p4

M = build/m4.6/s9/test-mutator-663b (logs: run4.log, run4.time, files4.txt, outcomes.md for run 1).

**Outcome.** On frozen/p4 (`-j 3`, 7m16s) all 169 files pass in every mode, 484 PASS lines, after one correction of my own pin (`reject_trusted_ptr_cmp_order_bridge.c`, section 4). No pre-registered refusal verifies, no existing test changes outcome, and **no atom kind accepts a null pointer** (item 1). The p3 run was stopped on your order (its log is void; its process group and java were killed, `ps` clean). A first p4 start at `-j 4` was stopped at once for `-j 3` and restarted. Run 4's list (`M/files4.txt`) is the earlier 149 files (without the two parked `ni_guard` files) plus every `trusted_ptr_cmp_*` test now in the tree.

## 1. The fact the ordering rule rests on [R]
Run on frozen/p2 first (atoms are not the rule's code), then again inside run 4 on p4, same results. Files: `negative/trusted_ptr_cmp_ord_null_{owns,reads,string,owns_range0,reads_range0}.c` and the positive `trusted_ptr_cmp_ord_atom_nonnull.c` (all five declarations called with non-null pointers: verified + native-ok). Each negative calls a bodiless `use` whose `requires` holds the atom, with `char *p = NULL;` (a variable) and `use(p)` or `use(p, 0)`, both modes:
- `owns(*p)`, `reads(*p)`, `owns_range(p, n)` and `reads_range(p, n)` with `n == 0`: **`error permission` at the call** ("calls `use`, which needs to own `*p` / own `p[0..0)` / read ..., without owning it"). A null pointer owns or reads nothing, even an empty range.
- `cerastes_string(p)`: **`rejected cerastes-string` at the call** ("cerastes cannot tell which buffer holds this string: the pointer `p` has no declared root"). Pre-registered as `error permission`; corrected after the first run (question 160), the reason is in the header.
- My first draft counted the marker line wrong (L17 instead of L18 after I added the `ensures`); fixed before any kept result.
- The positive first failed `lifetime` (a `requires` with no `ensures` consumes the array); the declarations now restate their atoms, reason in its header.

## 2. Pins of Audit P's shapes [R: all PASS on p4]
`negative/reject_trusted_ptr_cmp_<x>.c`, each `rejected cerastes-unsupported_expression` at the marked comparison, both modes unless C++ only:
- `tie_alias_idx` (t1: `pp[0] == old(pp[0])`), `tie_alias_plus0` (t1b: `*(pp + 0)`), `tie_param_idx` (t4: `pp[i]`, `i == 0`), `tie_alias_member` (t1c: `b[0].q`), `tie_load_alias` (t3: `**ppp == old(**ppp)` beside `*pp == q`), `tie_repoint` (t6b), `tie_ord_null` (o2: `old(*pp) <= *pp`), `tie_dominance` (`(c || a->b == old(a->b)) && a->b->x == old(a->b->x)`, owning members, with a caller).
- `desig_null.cpp` (n2: `p <= r` with no atom) and `le_null_old.cpp` (n1c: `r == (p <= cerastes::old(p))`): C++ only.
- Each pin's header says the form was accepted on p2 (checked: run on p2, 16 results "the program verified"; the dominance pin is accepted by the rule on p2 and then fails `permission` in Silicon, so on p4 the refusal comes first). Each pin's `twin:` is an accepted neighbour (`trusted_ptr_cmp_tie_reads.c`, `order_chain`, `order_weak`, `owning_field_bodiless_chain`).
- **Global's cell (your p4 addition):** `trusted_ptr_cmp_tie_global.c` (`owns(g)`, `g == old(g)`, caller `CHECK(g == &buf[0])`: verified + native-ok), its twin `negative/trusted_ptr_cmp_tie_global_claim.c` (`g != &buf[0]`: `error check @ L20`) and the pin `negative/reject_trusted_ptr_cmp_tie_global_desig.c` (`g == old(g) && g == q`, refused). All PASS on p4. On p2 the positive and the twin pass too, and the pin is **also refused on p2** by the chain rule (the header says so). The suite's other `owns(g)` tie tests (`block_guard_global.c`, `global_owns_call.c`, `owns_block_global_bodiless*.c`) pass on p4 too.

## 3. Rewrites [R]
- `trusted_ptr_cmp_tie_reads.c` (expect `verified`, unchanged) now holds only the owned `keep` half (`owns(*pp) && *pp == old(*pp)`), with the header saying it was rewritten after Audit P. It stays the positive twin of `negative/trusted_ptr_cmp_tie_reads_claim.c` (owns only, unchanged) and keeps its name because the claim twin names it. The `look` half (`reads(*pp)`, a tie of a cell the function does not own) is the new pin `negative/reject_trusted_ptr_cmp_tie_reads.c`.
- Checked against the narrowing, nothing else needed rewriting: `order_chain` (the ordering input `p` has `owns_range`) and `ptr_spec_result_order` stay accepted on p4; `order_weak`, `order_req`, `same_root` (`&p[1] != p`, `r == (p + 1 == p + i)`) and `stated_*` pass unchanged. The parked `ni_guard` pair was not rerun.

## 4. The one correction after the first p4 run [R]
`negative/reject_trusted_ptr_cmp_order_bridge.c` (`a <= r && r <= b`) printed **two** `unsupported_expression` at its one line (the narrowed rule refuses each ordering on its own, neither input having an atom), where the pre-registration said one. Corrected under question 160 with the reason in the header's Pre-registered line: a second `expect:` line, both at L12 (the marker moved by one line). Re-run on p4: PASS in both modes. It is a new test of this session, not an existing one.

## 5. Existing tests the rule must keep, on p4 [R]
All PASS: `owning_field_bodiless_chain.c` (and `_untied`), `not_invalidating_bodiless_chain.c` (and `_vacuity`), `ptr_spec_result_add.c` and `_bound_wrong`, `ptr_spec_result_order.c` and `ptr_spec_diff_no_order.c`, `vlibc_alloc_pick.c`, `negative/restrict_body_callee_{arg,pointer}.c`, every `*bodiless*` test (including `owns_block_global_bodiless_pathpartner.c`, which p3 refused), the two rewritten `old_loop_entry` tests, and the doc example.

## 6. Not done / open
- The mutation lane was not rerun on the new twins (`ord_null_*`, `tie_global_claim`, the claim twins): not asked.
- The 7 failing `pe_ok_*` self-test cases of report 1 were not rerun (il-analyst-663b's file). The p4 README says 4748 lowering cases, 0 problems [R: its text].
- Generators are in `M/p3gen/`; the dominance pin and the `ord_null_string` header were edited by hand afterwards, so the files are authoritative.
- Created under tests/memory/: `trusted_ptr_cmp_ord_atom_nonnull.c`, `trusted_ptr_cmp_tie_global.c`; under negative/: `trusted_ptr_cmp_ord_null_*.c` (5), `trusted_ptr_cmp_tie_global_claim.c`, `reject_trusted_ptr_cmp_{tie_alias_idx,tie_alias_plus0,tie_param_idx,tie_alias_member,tie_load_alias,tie_repoint,tie_ord_null,tie_dominance,tie_reads,tie_global_desig}.c`, `reject_trusted_ptr_cmp_desig_null.cpp`, `reject_trusted_ptr_cmp_le_null_old.cpp`. Changed: `trusted_ptr_cmp_tie_reads.c`, `negative/reject_trusted_ptr_cmp_order_bridge.c`. No process of mine is running.
