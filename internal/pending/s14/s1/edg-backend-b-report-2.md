# edg-backend-b report 2: Step 2, Part C (2026-12-25)

Outcome: Part C's reader is built in my side tree (`S/edg-backend-b-wt` = HEAD 97d618213d + il-analyst-v-b's four patches + `edg-backend/partk-driver.patch` + Step 1 + Part C). It accepts the forms of record 0077 item 10 and refuses the rest with the old text. **Not run end to end:** every kept walk still stops at lowering ("a give-back reached lowering before it is built", `internal_inconsistency`), which is il-analyst-l-b's; no Silicon run. Nothing in W is touched. `S` = `build/s14/s1`. [R] = read or run by me; [I] = inferred.

## Patches, against HEAD-with-Part-K, in this order (series applies and reproduces my side tree) [R]
| Commit | File in `S/edg-backend-b/` | Holds |
|---|---|---|
| 2 | `partc.patch` | `src/backend/encode.cpp` only; compiles without the reader (syntax check with the build's flags) |
| 2 | `encoding-partc.patch` | `internal/encoding.md`, one section |
| 2b | `reader-on-partc.patch` | the clause's reader (8 files); needs partc-vir.patch's `KeepsClause` |
| 2b | `encoding-keeps.patch`, `test_run_contracts.patch` | its section; one line in `scripts/test_run_contracts.py` (test-mutator's file, goes with the headers) |
`reader.patch` and `keeps-vir.patch` of report 1 are superseded. State file lists the hunks.

## What Part C does [R]
- The three loop arms build the loop first; `loop_dereferences_list_node` collects the dereferences as before and, where there are any, asks `vir::kept_walk`. Accepted: a kept walk whose dereferenced node pointers are ALL the cursor; its `unfold`s (the cursor, chains from it; never a holder's chain) go on the loop by `with_head_unfolds` / `with_step_unfolds`.
- Every other loop: the same refusal, byte for byte. Where a kept walk also dereferences another node pointer, the text names that one.
- `goto`: `kept_walk` at build time has no function body, so accepted loops are asked again after the body (`settle_kept_loops`) and get the same refusal (else `check_program` would have reported it as `unsupported_expression`).
- A holder's chain in the condition is as before: not opened, not refused at the loop, `permission` at the read (pin `own_via_limit_loop_cond_holder_chain.c`).

## Runs [R]
- Build clean (`-Werror`), `format.sh --check` clean.
- Whole-corpus regeneration (no Silicon) against `base0/vpr`: 32152 files compared, **0 differences**; 16076 of 16082 `.vpr` written. Missing: exactly the three K1 loops of T-K in both modes (`own_list_loop_walk_keeps.c`, `own_list_loop_dispose_drop_node.c`, `pred_place_loop_owning_framed_leak.c`), at lowering's placeholder. So the baseline comparison for Commit 2 waits on il-analyst-l-b.
- Probes (`edg-backend-b/partc/`): accepted `n->next != NULL`, search, `for` step, chain `n->next->value`, nested walk; refused: other node pointer, cursor not advanced by a link, call with an instance, `do ... while`, `goto` after the loop.
- The four reject pins of item 6 give the same bytes as base0's binary. The test-mutator's 10 Part C drafts all pass the reader.
- His 26 KEEPS drafts, both modes: 20 files match tag and line; 3 do not, and the draft is what wants changing [I]:
  - `pred_keeps_reject_whole_check.c`, `..._whole_contract.c`: they also carry the good clause, so two errors (its "not built" at L56 beside the `whole` one). Drop the good clause from them.
  - `..._address_cursor.c`: expects L58 (the clause); the invariant's own refusal at L56 comes first and the clause is not read. Expect L56.

## Not run
`run_tests.py`, self-tests, the lint, `rejections.py`, any Silicon.

## Counsel calls
None.

## To clean at the close
Git worktree `S/edg-backend-b-wt` (1.1 GB). No process of mine is running.
