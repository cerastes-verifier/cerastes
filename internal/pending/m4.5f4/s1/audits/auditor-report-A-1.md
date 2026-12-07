# Audit A, round 1 (soundness-auditor) — M4.5f4 session 1, Part A, diff 5a779e7e..849fb429

Snapshot root S = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4/build/m4.5f4/s1/audit-A (every `src/...:line` below is under S). Frozen binaries: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4/build/m4.5f4/s1/a/bin. Advisor not called. One verifier at a time throughout (the coordinator's correction), no `xargs -P`. Scratch: /tmp/claude-1000/auditA/ (probes in `p/`, marker runs in `feas/`). No process of mine is running.

**Verdict: no blocking finding.** No wrong program verified in about 50 probes. Five should-fix, eight nits. Check 3 FAILS, check 2 FAILS in part; both fail closed.

**One incident of mine, repaired.** I ran `cerastes-vir-selftest --help` with the snapshot as working directory. The binary takes its argument as an output directory and wrote 8490 files into `S/--help/`. I moved that directory to /tmp/claude-1000/auditA/selftest-out; `git -C S status --short` is empty again. Nothing else in the tree was touched (checked by mtime). Its output is the selftest result quoted under check 9.

## Checks

**1. Vacuity of the unit beside its site — HOLDS.**
- I inserted `if (fz_k) { assert false }` behind a fresh Bool at every method entry, after every call, after every `fold acc(PL_…)` and at `l_end`, in the emitted Viper of all 12 positive tests (c23), and ran Silicon with the harness's options plus `--exhaleMode=2`.
- Every entry, after-call and `l_end` marker fails (is reachable). The only silent markers are after `f_abort__N()` and inside fold-on-demand branches that are dead in that function. Example: `own_list_push.c.c23.vpr markers 37 failing 23 silent 14`.
- Same result on three more contract shapes from my probes: a node site, two list leaves in one header, two stacks.
- S58 (c): `s58_c_feasible_a_fail.vpr` gives 19 failing markers and `s58_c_feasible_m_fail.vpr` gives 5, as claimed. I did not reconcile the denominators (23 and 5): the files hold 32 and 6 `assert false` statements, some of them the style's own rows.
- Not run: the same markers in c++20 mode.

**2. No source but item 4's reaches a list leaf; no traversal meets one — FAILS in part (SF2, SF3).**
- The lift is exactly `vir::self_owning_member`'s shape (src/backend/encode.cpp:35216, `list_shape_refusal` at :7183). Eleven shape probes: owning `int *` payload, `owning(n)`, `const` member, `double`, function pointer, `*const next`, pointer to const, bit-field, flexible array, `struct node **` are all refused. A non-owning link to a structure that owns a list of this node is accepted and verifies, which is legitimate.
- Refused as intended: a list in a by-value member, an array of nodes, a depth-2 holder local, a global site, a site through a load, C++ references and classes.
- **Hole:** a list leaf that is also `ref_to_uninit` is covered by any source with no instance and no refusal (SF2). A non-list owning sibling under an unwritten site is refused only by check.cpp's backstop (SF3).
- Named objects of the marked-leaf holder are refused (`unsupported_declaration`), so the traversal guards are not reached.

**3. Rows complete against Viper's own exhale and fold — FAILS (SF1).**
- A node handed over both as the list of `s` and as a block site of the same clause list is reported only as a Silicon-internal error, exit 3, at a return (both clause orders) and at a call.
- Clean on the other mistakes probed: a call holding nothing (one `permission`), a freed header at return (one `permission`), a list aliased from two owning fields (pair row), an uninitialised leaf at a call (`uninitialized` plus `permission`, no internal), all 58 negative tests.

**4. The null exemption hides no token and no block — HOLDS.**
- `PL_…(null)` has the body `(p != null) ==> …`, so it holds nothing. The leak row is `forperm x [PL(x)] :: x == null || x == exm_L…` (src/vir/lower.cpp:21788); the token row beside it is unchanged.
- The snapshot is a guarded read, taken after the site's rows (lower.cpp:10270).
- The null fold of question 563 consumes nothing; its guard reads the link only under `perm(cell) > none`.
- Leaks are still caught: `own_list_forget_head_leak`, `own_list_push_drops_rest`, `own_list_release_leak`, `own_list_two_null_instances_leak` reproduce, and my probes that free a node while its list is held, or store NULL in a loop, both report `leak`.

**5. No fold on demand in an ordinary loop — HOLDS.**
- `stmt_holds_fold` (src/vir/vir.cpp:2587) tests `s->expr` and `s->addr`. `is_predicate_loop` (vir.cpp:2620) reads only the body and the step, not the loop's own condition. That gap is closed by the stand-alone rule (src/vir/check.cpp:2029, `mark_alone` at :2015): a call in a condition is refused.
- Probes: `while (pushed(s))` gives `unsupported_expression` ("not a statement of its own"); a `do … while (k > 0)` body call gives `unsupported_statement`; a `do { pushed(s); } while (0)` is straight-line and accepted; the shipped `own_list_reject_loop_calls_push.c` reproduces.
- A `return` inside an ordinary loop of a function with a list `ensures` does run the fold on demand in the loop body, but fails closed at the site row. That false alarm predates Part A: the base binary gives the same error for a plain `struct box` block.
- A loop that calls `create_stack()` with no pointer argument ends in an internal inconsistency (SF4).

**6. The value rule — HOLDS for a direct store.**
- Emitted row (lower.cpp:5554): `if (!((t != null) ==> (((offset_of(t) == 0) && (perm(loc(block_of(t), (-1)).tok) == write)) || (perm(PL_node__0(t)) >= write)))) { assert false }`.
- `own_list_store_unheld.c` reproduces (`permission` and `lifetime` at L22).
- My probe v1.c gives the value row as the only error: `v1.c:8: error: permission: owning field `n->next` receives a pointer that is neither the start of a block the function holds nor a list it holds`. The test-mutator's report 7 says no single-reason twin was found; this is one (SF5).
- A store through an alias (`struct node **pp = &s->head; *pp = m;`) gets no value row, as record 0055 item 4 states for every owning field. It fails at the return instead (`permission`, "returns without owning the whole allocation `s->head` points to"). See nit N6.

**7. Trap 6 table and Audit A1's items — HOLDS.**
- Seven readers: `contract_instances_of` callers at encode.cpp:8432, 8504, 11328, 11405, 11520, 11971, and `invariant_holds_instance` at :11354 (called at :11230). They match edg-backend report 6's table, shifted by 24 lines. Pins exist and reproduce: `own_list_reject_pure_site.c`, `own_list_reject_instance_under_old.c`, `own_list_reject_getter_over_list_param.c`.
- SF1 fixed: guard in `param_leaf_owners`, case `listpl_lower_param_by_value_that_holds_a_list`.
- SF3 fixed: cases `listpl_lower_global_that_holds_a_list`, `…_owning_global_exemption`, `…_loop_owner_leaf_to_a_list`, `…_loop_owner_is_a_list_node`; `PL_node__3` and `PL_` in selftest_cases48.inc:860 and :878.
- SF4 is argued in il-analyst report 5 section 4; I read it and agree except for the back-edge case (my SF4).
- N1, N2, N3, N5, N8 are in the diff as described. N6 is confirmed by the shape probes.

**8. Commit T's fix diff — HOLDS, one nit (N2).**
- F1: the `@silicon_gate` decorator is back on `SiliconTests` and `ExhaleModeTests` is undecorated.
- N1: comment reworded and pinned by `test_a_line_inside_a_block_comment_counts_known_behaviour`.
- N2: `newline="\n"` in `vpr_declares_predicate`, with `test_a_bare_carriage_return_is_not_a_line_start`.
- N5: `pred_two_chunks_unfold.c` and `negative/pred_two_chunks_unfold_unheld.c` added.
- N4: re-pointed, but one of the three the wrong way (nit N2 below).

**9. Behaviour-neutral — HOLDS.**
- `vprdiff.py base/vpr a8/vpr`: `compared 8944 entries (8854 in both): 8854 identical, 0 differences`, 90 only in new.
- Rejection record: the only base lines gone are `reject_owning_field_recursive.c` in both modes (F1); 79 new lines, all `own_list_*` or `pred_two_chunks_*`. F2 (`reject_owning_field_mutual.c`) still matches its `expect:` line on the frozen binary.
- Frozen selftest: `4245 lowering cases written …, 939 rejection cases checked, 0 problems`; its output is byte-identical to `base/vir-selftest` for all 8484 base files, plus 6 new files (three `listpl_*` cases).
- Spot check with the frozen binary itself: I regenerated 60 existing tests (119 entries, `-j 1`, no Silicon); 119 identical to base.
- No `inhale` or `assume` line in any `own_list_*` Viper; the diff adds no inhale, assume or axiom in `src/`.

**10. A contract read below the first node — HOLDS (fail closed); answer to the question.**
- The lowering replaces the unowned read by the default value `0` and adds a well-formedness row in `f__wf` (`assert (… && hv_0_m0_pre != null) ==> false`), which is the `permission` error at the clause.
- `requires(… && s->head->value == 5)` is emitted as `… && (0 == 5)`. The callee is vacuous: a `CERASTES_CHECK(0 == 1)` in its body is not reported. Every caller gets `precondition`.
- `requires(… && s->head->value == 0)` is emitted as `0 == 0`. A caller that does not hold the value meets it; no `precondition` error appears.
- In both cases the `permission` error at the clause is reported and the exit status is 1, so nothing verifies. This is record 0037's existing mechanism, not new. Only the `ensures` form is pinned.

**11. Changes since the plan — HOLDS, with SF5.**
- D8: `own_list_reject_written_clause_beside_list.c` reproduces, and `list_site_rules` (check.cpp:2065) is live: it is the only thing that refuses my probe m1.c.
- `NULL == v`: `own_list_reject_site_spelling.c` reproduces at L19.
- Item 7's row is still right. Its `offset_of(x) == 0` conjunct has no must-fail at any level I found (SF5).
- Other rows with no C route today: the nested and held liveness rows of the fold on demand, the `perm(PL(null)) < write` hygiene conjunct, `fold.failed`. The separation row does have a C route, contrary to the record (SF1).

## Findings

**Blocking:** none.

**Should-fix**

1. **SF1 — the fold on demand runs before the separation rows, so a node handed over twice is a tool failure.**
   - Where: src/vir/lower.cpp:10137-10149 (the call's folds) before :10151-10169 (sites and `instance_rows`); :10204-10211 (the return's folds) before :10213-10254. The separation rows are written last inside `instance_rows` (:10050).
   - What happens: the first fold's own rows pass (the node is legitimately open), the fold consumes the block a site of the same clause list covers, and the next instance's guard or held row reads a cell of that block.
   - Probe ht1.c (`s->head = n;` with `ensures(cerastes_owns_block(s) && cerastes_owns_block(n))`): `cerastes: error: Silicon reported if.failed at line 104 of the program, which the position map does not explain: Conditional statement might fail. There might be insufficient permission to access loc(member(p_n__1, 0), 0).v_ptr_struct_0_node`, exit 3.
   - Probe ht2.c (clauses swapped): `assert.failed … for the reason "insufficient.permission"`, exit 3. Probe ht3.c (the same at a call): `if.failed`, exit 3.
   - Record 0071 item 4's sentence "In C the fold's own rows fail before a separation row can" (internal/decisions/0071-recursive-owning-fields.md:83) is false for this program.
   - Fix: write each list instance's separation rows before its fold on demand; they read only the leaf, which the site's rows have already secured. Tested on the Viper: with the four separation asserts of ht1.vpr moved before the first `if (perm(PL…) < write)`, Silicon reports one error, the separation row, and no `if.failed` (/tmp/claude-1000/auditA/feas/ht1_sepfirst.vpr).
   - Then ht1.c and ht3.c are the C must-fail tests of the separation row; correct the record's sentence. The lint's order rule for the unit (Audit AL) must follow.

2. **SF2 — a `ref_to_uninit` list leaf is covered by any source, with no instance and no refusal.**
   - Where: src/backend/encode.cpp:7657 (`cv.list = cv.marked ? nullptr : list_node_of(cv.ptype)`) and :7659 (`!cv.marked`); a marked leaf then takes `close_leaf`'s non-descending path.
   - With `struct stack { CERASTES_OWNING CERASTES_REF_TO_UNINIT struct node *head; };`: a guarded site (m2.c, whose body frees `s->head` and `s`), `cerastes_owns(*s)` (m3.c) and a site through a load (m4.c) are all accepted and **verify**. The unguarded plain site (m1.c) is refused only by `list_site_rules`.
   - Record item 4 says any other source that covers a list leaf is `unsupported_annotation` (M8).
   - Not unsound as far as I could push it: the leaf's block is handed over raw, no `PL` instance is made or lost, and a list left behind is still caught by the leak row. But it is a silently accepted construct with no pin.
   - Fix: refuse `ref_to_uninit` on an owning member whose pointee holds a list, at the field in `struct_info` (`unsupported_annotation`, M8), with a pin. The same applies to a marked owning member that points to a list holder.

3. **SF3 — a non-list owning sibling beside a list leaf, under an unwritten site, is refused only by check.cpp.**
   - `struct s2 { CERASTES_OWNING struct node *list; CERASTES_OWNING int *x; };` with `requires(cerastes_owns_block(s))` gives `unsupported_expression: a block atom beside an instance in the contract of 'f' (record 0069 item 4 …)` from `instance_rules` (src/vir/check.cpp:2154).
   - The user wrote no such atom, the message names no home, and no test pins it. D8 covers the written clause only (encode.cpp:7792).
   - Fix: in `close_source`, when `lists` is set and another cover is a non-list owning leaf, reject at the atom naming M4.8, as the written-clause branch does; add a pin.

4. **SF4 — a predicate loop in a file that declares a list node is an internal inconsistency, exit 3.**
   - Where: src/vir/lower.cpp:21790-21794 (`env == nullptr`).
   - Probe mix.c is the shipped, verifying `tests/memory/pred_two_chunks_disjunct.c` plus an unrelated list node and one function over it: `error #cerastes-internal_inconsistency: … the leak row of a list predicate at a loop's back edge (record 0071 item 12) is built in Part C`, exit 3. Probe l3.c (a loop that calls `create_stack()`) gives the same.
   - The record's "Inside the row" rule says such a form is refused with a message that names the part; a tool failure is not a refusal.
   - Fix if Commit 1 lands before Part C: reject at the loop in the reader (`unsupported_statement`, naming Part C) whenever the program has a list predicate, with a pin. Otherwise state it in the handoff as closed by Part C.

5. **SF5 — two must-fail gaps in item 7.**
   - The `offset_of(x) == 0` conjunct has no C route (`own_list_store_offset.c` is now a pin of 0064 item 2), and `listpl_store_neither_block_nor_list` stores an unowned pointer, not an offset one. A mutant that drops the conjunct survives every test I know of. Fix: a VIR self-test lowering case that stores an element address into a list leaf, run through Silicon and expected to fail at the value row; or name the mutant in the `viper_mutate.py` evidence.
   - The second disjunct's only C must-fail carries a `lifetime` error beside it. A single-reason test exists: a function with `requires(cerastes_live(m))` and no site, a fresh `malloc` node `n`, then `n->value = 0; n->next = m; free(n);` gives exactly one `permission` at the store (/tmp/claude-1000/auditA/p/v1.c).

**Nits**

- N1. Check 10: pin the `requires` form too, and say in the listed limit that the read is lowered as the default value, so `== 0` holds trivially for a caller.
- N2. Commit T, audit item N4: `tests/memory/negative/pred_two_chunks_loop_entry.c:3` now names `pred_two_chunks_alias.c` as its twin. Its exact twin is `pred_two_chunks_disjunct.c` (the same loop over `nodes(p)` with the disjunct), which it named before the fix. `pred_two_chunks_disjunct.c`'s header now calls `call_held` and `fold_nested` "the same shapes", but they are a call and a fold, not a loop.
- N3. Three definitions of "holds a list" with different depth: encode.cpp:7127 (recursive through owning leaves), vir.cpp:2445 and :2469 (one level plus by-value members), lower.cpp:4119 (one level). A depth-2 holder (`holder` owns `stack` owns `node`) is refused by the reader alone; the check.cpp backstop does not see it. Unify or say so in the comments.
- N4. At a call with an uninitialised leaf, the fold on demand runs after the "has a value" row has failed, giving `uninitialized` and a `permission` about an indeterminate pointer for one cause.
- N5. check.cpp:2063's comment calls `list_site_rules` "an internal refusal, never a verdict". It is user-reachable (m1.c) and surfaces as `unsupported_expression`, exit 2.
- N6. Record 0071 item 7 does not restate 0055 item 4's exemption of a store through an alias for a list leaf, and no list test pins it.
- N7. The "two empty lists" false alarm also hits a return: a function with an empty body, `requires` and `ensures` both `cerastes_owns_block(s) && cerastes_owns_block(n)`, fails with "promises `the list `s->head` owns` and `the list `n->next` owns` on return, but they may be for the same object". The record's listed limit says "at one call".
- N8. The fold on demand's obligation at a call carries the message "folds the list `…` owns on demand" on a `true` condition (lower.cpp:10139-10141). It can never be shown; harmless.

## Reproduced

- All 71 files (12 positive and 58 negative `own_list_*` tests, plus `reject_owning_field_mutual.c`) match their `expect:` lines in c23 mode on the frozen binary, one run at a time; no output contains `internal`.
- The frozen binary's Viper for `own_list_push.c` (c23) is byte-identical to `a8/vpr`.
- The vprdiff, rejection-record and selftest comparisons of check 9, and the 119-entry spot regeneration.
- S58 (c)'s failing-marker counts (19 and 5).
- The seven trap 6 readers, and each A1 item named in check 7, by reading the code.

## Not reproduced / not determined

- The full regeneration and rejection record with the frozen binary: not re-run (a batch; the lane was running). The orchestrator's regeneration at the commit settles it.
- Whether `a/bin` is built from exactly 849fb429: the binary's mtime (14:38) precedes the commit (14:43). A rebuild from the snapshot would settle it.
- c++20 mode: no test or marker run of mine; the trees compared in check 9 hold both modes.
- The `viper_mutate.py` evidence (test-mutator reports 6 and 7): read in part, not re-run.
- SF2: I found no wrong program in five probes, but did not try a marked list leaf inside a loop or under `--strict-init`.
- The lint (Audit AL's) was not read.