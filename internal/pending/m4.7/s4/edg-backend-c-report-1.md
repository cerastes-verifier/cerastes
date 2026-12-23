# edg-backend-c report 1 (M4.7 s4, step 1: 722 (b), the encoder's half, D1 to D5)

**Outcome: built in `s4/side722`, nothing in `$W`.** [R] With il-analyst-b's VIR half, a user predicate over a structure with a function-pointer member works end to end (C23 and C++20), and list/tree nodes and node payload structures may hold one.
`src/vir` needs no further change (the order rule does not trip with contract types; nothing for "asks"). Not run: `run_tests.py`, `check.sh`, any lint (lint-owner's half: `lint_viper.py` reports these programs until it lands, per il-analyst-b).

## What changed (`src/backend/encode.cpp` only; +127/-35 with the two notes files)
- D2: `reads_fn_member` + `read_member_clause` in `judge_shape`. Accepted: `eok_ne` of exactly one `eok_points_to_field(param, m)`, `m` a K member, and one null constant of a function-pointer type (`fn_source`, the reader of `q != NULL` in code), either side first, after the block atom, one per member. A nested instance after a member clause is refused.
- D5: the two "whose predicate cerastes writes" refusals are gone (node member, node payload structure); `list_shape_refusal` now passes an unmarked function-pointer member. **The il-analyst's "only the refusal goes" was not enough**: without this the node was refused as "a pointer that is not a pointer to a structure".
- D4: no change needed. [R] a body-less function taking `const struct ops *` beside a predicate over it, and one taking a `struct stack *` that owns K nodes, are both `function_pointer_recursion`; the five `fnptr_cell_reject_recursion_bodiless_*` tests are as expected.
- D1: no change needed in the encoder.
- Notes: `internal/encoding.md` (one bullet; the node clause dropped from "Refused"), `internal/il-inventory.md` (one fact).

## No existing program's Viper changes
[R] 1198 kept files of the `pred_`, `own_list_` and `own_nodes_` tests (837 test files), the `$W` build against the side build: 1198 identical (`edg-backend-c/cmp.log`). The full `regen_vpr.py` is not run.

## Apply to `$W` (after Commit 5)
`s4/edg-backend-c/src722-backend.diff` and `notes722.diff`; [R] `git -C $W apply --check` passes for both now. `format.sh --check`: 145 files conform.

## Accepted and refused (all by probe, no-Silicon unless said)
- Accepted (Silicon verifies, C23): `!= NULL`, `!= 0`, `0 !=`, `!= nullptr`, `!= (fn_t *)0`, parenthesized, two members.
- Refused with tag `predicate`, naming the accepted form (C23 and C++20): bare, `!`, `!!`, `== NULL`, `== f`, `!= f`, `!= &f`, two members compared, `||`, `?:`, a call through the member, `(bool)`, `(void *)`, `(..) == 1`, `h[0].cb`, **`(*h).cb != NULL`** (another node, `eok_dot_field`), a second clause on one member. A clause before the block atom gets today's generic text.
- A nested structure's member cannot occur (`judge_signature` refuses a structure member).
- Still refused on a node: `K **`, an array of K, a nested structure by value, `const`, `owning`/`ref_to_uninit` on a K member (arrays, `owning` and `ref_to_uninit` report twice: at the link and at the member).

## Silicon (side build, one at a time)
- The 13 pre-written must-verify and `expect: error` pred-722b tests, C23: all as predicted **but one** (below). `fnptr_pred_list.c` also C++20.
- Recursive list with BOTH clause kinds and a recursive count getter (the missing test), either order: verified; `check` of a false fact after the `unfold` and `call`: fails.
- Guarded `fold(box(NULL))`; direct form `cerastes_unfolding(box(b), b->k)`; a call while folded (`permission`); a contract type's callback behind a user predicate; a predicate in a loop invariant: all as they should be.
- Nodes: handler list (run with the test verifies; untested, and `calloc`ed untested, are `null-dereference`; unwritten member is `uninitialized`); contract type callback (verified; precondition and false `check` fail); tree; payload structure with K (verified; untested `null-dereference`).

## For the test-mutator and the orchestrator
1. **Existing tests that are this commit's flips** (not edited):
   - `tests/memory/negative/fnptr_cell_reject_node.c` (C9.5): the node is now accepted; the run is still rejected, but at **L14** (a named object holding a list, record 0071 item 3), not `@ L10`. **It fails as it stands**; retire or rewrite it.
   - `fnptr_cell_reject_predicate_member.c`: still passes, but for another reason (its guard is not parenthesized), so it pins nothing. It should be retired, as its own header says.
2. Predictions in `internal/pending/.../pred-722b` that are wrong:
   - `fnptr_pred_call_uninit.c`: the `fold` of an unwritten cell reports **both** `fold` and `uninitialized` @ L33 (il-analyst-b's cases expect both).
   - `fnptr_pred_reject_getter_reads_callback.c`: C23 is `cerastes-pure_function` (a `bool` getter returning a comparison, existing rule), C++20 three `unsupported_expression`; not `unsupported_annotation`.
3. `MemberClause::null_text` is left empty (messages print `NULL` for `0` and `nullptr` too): the IL has no spelling, and today's `fold p(NULL)` text does the same.
4. Probe sources usable for tests: `s4/edg-backend-c/gen.py` (refusals), `gen3.py` (nodes), `gen4.py` (order), `gen5.py` (clause kinds and boundaries), `t3/loop.c`; `ver.sh` runs a test file in its modes.
5. A limit for the docs (D5): no fact about a node's callback can be stated, so every call through a node tests it first.

## Audit points
The member-clause reader's shape; that nothing states a fact about a node's cell; item 7/8's walk through `owning` members; [I] the order rule: a node structure first read lazily, after a contract type's two routines exist (not reachable by any verified-file struct I tried: all are read before the first contract type is), would end in `check.cpp`'s error, fail-closed.
