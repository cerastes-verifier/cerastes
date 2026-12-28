**Questions: 6 answered, none sent back. Take (a), narrowed to a written step over a NODE predicate. Four changes block Commit 3 (B1 to B4).** Everything fails closed. By reading only; I ran nothing.

**Blocking Commit 3**
- **B1. Eight drafts and two functions lose their `C` under (a)**, because they hold no written step:
  - `negative/own_via_cond_limit_address_passed.c` and `_stored.c` should now verify, as on w0; their two errors came from `C`.
  - `negative/own_via_cond_{negated,negated_null,twice_negated,case_negated,ghost_negated,root_null_link}.c` may keep their lines but no longer test item 19.
  - `in_return` in `own_via_cond_statements.c`, and `read_return_in_a_case` in `own_via_cond_case.c` (U-1's own regression test).
  - Fix: put a written `CERASTES_UNFOLD(..o)`/`CERASTES_FOLD(..o)` pair (or a `FOLD` of an open node) BEFORE the read; behind a failing read it could add a line. Keep the two address forms without a fold as must-verify tests. Proof: every draft function meant to have a `C` still has it on u2 (compare with u1's `.vpr`). Expect lines move, so register them again.
- **B2. The `s18u_*` self-test cases** built by `s18u_fn` hold only inserted steps, so the new checker rule refuses them: give each a written node step (`s18u_unset_link` has one).
- **B3. Record 0073 item 19 first, then the code** (invariant 6). Correct "What can newly fail" too: "each is `permission`" is wrong (`null-dereference`, `pointer-comparison`, `lifetime`), and the list lacks loop invariants, calls and lemmas whose contract reads the node, comparisons, and a pointer loaded before a written fold (`k1.c`). Same for `encoding.md`, `memory.adoc`, `m8.md`, table T-U2 (two programs change, not three) and `commit3.msg`.
- **B4. The page text proposed for U-4 is wrong:** `b == 1`, `u > -1` and `fp != NULL` ARE comparisons, and they are dropped (point 5).

**1. Question 1738. Fails closed. Settled: (a), logged for the owner's review; not his decision first.** Log: "1738: `C` stands only in a function whose body holds a written `CERASTES_FOLD` or `CERASTES_UNFOLD` of a node (`cerastes_owns_block`); every other function keeps item 18's text."
- Authority: plan §2 (line 166) and item 19's header both say "revised only by the tables and the audits". (a) keeps what he chose: 1210's program and the 1703 flip hold a written step. It only removes cost he was not told of.
- No new Viper text: a function's method is either w0's or the audited u1's.
- Tell him at the close what is left: in a function WITH such a step, U-2's later uses still fail, and several flags still cost time (U-3).
- (b) refuses programs that verify today, for no gain. (c) needs a flow analysis with loops and mends little more than `k1.c`: M8.

**2. The premise holds, with one exception. Fails closed, as today.** I followed every use of a list instance's permission in `lower.cpp`:
- These fold on demand first: call and lemma call (12098, `ghost_call`), `return` (12210), loop entry and back edge (39918), a walk's step and give-back (26168, 26222). A walk's entry goes through `loop_unit_rows` (34963).
- The store rule accepts an open node or a closed list (6014). Leak rows ask that nothing is left over, never that a list is closed (26311, 29061). `free`, comparisons and liveness gain from an open node. A recursion or loop measure is read after the folds.
- Refused over a list: a getter (0071, "Not built") and an ownership atom in a `check` (`reject_atom_in_check.c`).
- Only `fold_stmt` (12708, 12762) asks without folding: the written steps.
- **The exception, inferred from `fold_depth` (11358 to 11395):** the fold on demand stops at 8 open nodes on a path (4 with two links, 3 with three, 2 with more). If the function already has that many open, a wrong opening one level below makes the next hand-over `permission` without any written fold. Add one sentence to the record and to the page's limit on open nodes. No run needed.

**3. Only a node predicate. No soundness content. Settled.** Test: `!inserted && is_list_predicate(*callee)`. A user's predicate nests no node predicate (`check.cpp` 4335; 0073 item 2) and cannot stand over a structure with a list link (0071 item 3), so its fold never needs a closed list.

**4. Post-pass and checker rule: agreed.** Traps:
- Clear `when`, `when_extent` and `when_head_only` together: `check.cpp` refuses a range without a condition.
- Do it in a `Builder` method (as for `at_head`, `vir.cpp` 1987), beside `settle_kept_loops` (`encode.cpp` 53995). Walk `then_body`, `else_body`, `body`, `step` and `stmts`, `switch` bodies included.
- Share one `vir::` predicate between encoder and checker. The other body builder (35932, dispatchers) makes no chain step.
- The lint need not know the rule: `C` assumes nothing.

**5.** U-4: leave the code; the page should say: "or is more than plain variables and constants under `!`, `&&`, `||` and comparisons: arithmetic (`have + 1 == 2`), a `bool` compared with a number (`b == 1`), an unsigned variable with a negative constant, a function pointer with `NULL`". U-5: agreed, a line in `m8.md`. U-6: agreed, plus two for the new rule: `when` in a function with inserted steps only, and in one whose only written step is over a user's predicate.

**6. The re-read is enough** (post-pass, checker rule, B1's tests). Before the commit, on u2:
- regeneration against the base: exactly two programs differ (four `.vpr`), `own_via_unset_link_guarded.c` byte for byte the base's; `uncond.py`; the self-test; the rejection comparison;
- all drafts in both modes, with the owed `case` and `fold_above` pairs;
- must-verify tests for U-2's class without a fold: `h2.c`, `h5.c`, and `compare` of `f5.c`. Avoid `h1.c`: by U-7 `lint_viper.py` reports its loop on w0's text too, so it could turn the lint stage red. Log U-7 in `m8.md`.

**Checked:** the brief, plan §1, §2, §3 and §6, items 17 to 19, 0071 items 3 to 12, the working-tree diff, the code cited, the audit's report and nine probes with their outputs, the drafts' written steps. **From reports, not verified:** U-3's times, U-5, U-7, T-U2's count. **Needs:** nothing.
