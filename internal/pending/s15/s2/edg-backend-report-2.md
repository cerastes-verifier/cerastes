# edg-backend report 2: Step B (Part G1 in the encoder) is built

**Outcome.** `const` scalars whose address the code takes, `static const` scalar locals and `const` function pointers of static storage are read-only blocks. Build clean, `encode.cpp` format-clean. Nothing committed. My files: `src/backend/encode.cpp`, `internal/encoding.md` (new subsection at the end).

## Evidence [R]
- **Viper of the base unchanged.** Base tests regenerated (no Silicon): 34478 files with `edg-backend/cerastes-g1c`, the 19 `vlibc_source_fixture` runs (38 files, they read only the binary's own checkout) from the worktree with the final `cerastes-g1d`: 34516 compared, 0 differ (`edg-backend/regen-cmp.sh`, `vlibc-cmp.sh`). g1c and g1d differ only in `contract_variable`, which emits no Viper. Built with the other agents' `src/vir` as it stood about 18:16Z to 18:22Z: the final proof still has to be run on the final tree.
- **Rejection corpus** (6190 `rejected` runs of the base with g1d, raw text, `edg-backend/rejcmp.py`): 8 differ, all `exit 0, verified`, both modes: the approved flips `reject_address_of_const_global.c`, `static_local_const.c`; the survey pins `fnptr_cell_reject_const_global.c`, `_const_static_local.c`. Unchanged survey pins: `fnptr_cell_reject_const_struct_global.c` (G2), `fnptr_kconst_reject_{global,static_local,address_taken,array_elem}.c`. The 293 `frontend-error` runs were not compared.
- **The new tests:** `const_stat_scalar_*`, `const_stat_fn_*` positives and non-`reject_` twins verified with Silicon (`edg-backend/sil-g1c.txt`, header tests again with g1d): all as their headers say but the two positives in "Tests to correct".

## GlobalAddr of a read-only scalar (for Audit G1)
1. `address_of` (`&K`), only where a site registered the node (`ro_sites_`, `literal_context_ok`: code of an ordinary function, never a contract, loop clause, `check`, `pure`, predicate, lemma, quantifier): (a) an argument of pointer type of a call (the loop that calls `register_ro_address`); (b) the initial value of a pointer local (`initializer`; not a parameter copy, `owning`, `ref_to_uninit`, compound literal; `ro_local_value_ok` refuses a local whose address is taken); (c) its assigned value (`assignment_parts`); (d) `*&K` (`indirect_read`); (e) `&K == NULL` / `!= NULL`, the folded C form too (`comparison`).
2. `global_read`: a `const` FUNCTION POINTER's block read by name, in code, contracts and clauses (`Deref(GlobalAddr)`), as a mutable function-pointer global is read. A use the C front end folded (`none == NULL`) yields the block's initial value, no address: only in code (not a contract, `pure`, quantifier), only once the initializer is read (`read_only_ready_`).
3. Older paths that reach a function pointer's block (in `gmap_`) and are refused after: `cerastes_old(hook)` builds `Old(Deref(GlobalAddr))`, `check_program` refuses it ("a read-only block under `old`..."); `*&hook` in a contract reads it (`global_of_address_of`), a header's is refused by question 841. A named scalar's block is never in `gmap_`, so no other `global_of` reader reaches it.
`address_constant` reaches `address_of` through the constant's `expr`; a `&K` constant without one goes to `address_target`, which refuses (static pointer initializers: Part P).

## `&K` with `address_taken` not set
Only `requires`, `ensures`, `check`, a loop clause or an unevaluated operand can name it then. `address_of` refuses: `unsupported_expression`, "the address of a `const` object (const objects as cells: S15, decision 0041 item 2)" (today's). The same text for every unlisted place of a flagged `&K` (arithmetic, return, store, compare, `?:`, static pointer initializer, `live(&K)`, `*&K` in a contract). `sizeof(&K)` encodes nothing. Atoms (`owns`/`reads` over a local holding it) keep their place texts; an `owns` lend is `check_program`'s refusal.

## One change of shape against the briefing
**The block is made at the first registered `&K`, not from the flag alone** (`const_cells_` then `const_cell`). An unapplied `pure` body's `&base` sets `address_taken`: with the block made at the declaration, `tests/memory/static_local_ext_pure_constant_local{,_wrong}.cpp` (verified on the base, "a constant's address included") were refused by the mention scan and their Viper would have changed. The first comparison caught it.

## Passes, and why the order does not matter (orchestrator's point 2)
1. File variables: constants recorded in `const_cells_`; `const` function-pointer blocks made.
2. Signatures and contracts (an applied `pure` body is read here: `address_of` refuses its `&K`, block or not).
3. `resolve_fn_global_inits`.
4. Function bodies: `&K` makes blocks; `static const` locals are recorded.
5. ... `add_static_local_atoms`, measures, loops.
6. `reject_mentions_in_spec_bodies`: every body done, so every block exists; refuses an unapplied specification function's `&K` of a block.
7. `reject_private_names_in_contracts` (`contract_variable`).
[R] `pure` written first, `&K` in code after: refused in C and C++; no `&K` in code: accepted, as on the base.

## Question 841 (orchestrator's answer a, point 1)
`contract_variable` is back to the base's condition (comment only changed): a header contract naming a header's `static const` by value is accepted, `&K` taken in the file or not. **The reader cannot see value against object:** its two callers are the walker's `enk_variable` (value use or operand of `&`, no parent passed) and `contract_constant`'s `abk_variable`. It does not need to: every `&K` / `*&K` in a contract is refused by `address_of` first, and this scan returns when anything was reported. So the header's refusal carries the address text, not 841's. I built nothing more.

## Tests to correct (test-mutator's files)
- `const_stat_fn_pointer.c:44` `(void)dec;`: refused on the base (you have this).
- `const_stat_scalar_no_atom_param.c`: `lifetime` at L14; the base says the same for the twin with a mutable `static int` (`p != NULL` in a contract without an atom needs liveness). The test is wrong, not the encoder.
- Refusals: `reject_{check,contract,header_address}` are `unsupported_expression`; `reject_lemma` is `unsupported_annotation`; `reject_old` is EDG's #158; `reject_predicate` is refused at L17 for its value parameter (another shape needed).
- `reject_pure.c` is ACCEPTED, as on the base: its `pure` function is never applied and no code takes `&K`. It needs one `&K` in code (then `unsupported_expression` at L19; [R] probe) or an application (refused, `unsupported_annotation`).

## Left refused (agreed, d)
`K *const *` of static storage and an address-taken local of that type: `fn_type_of` untouched. No gate in `encode_body` needed changing (session 1 did the parameter).

## Functions touched
`global_of` (helpers after it: `const_block_of`, `has_const_cell`, the maps), `global_vtype`, `address_of_variable`, `is_const_cell_address`, `register_ro_address`, `register_const_cell_address`, `ro_local_value_ok`, `contract_names_no_read_only` (text "`const` object" for a non-array), `contract_variable` (comment), `global_read`, `encode_named_variable`, `const_cell`, `const_static_initializer`, `plain_const_object`, `const_fn_object_listed`, `address_target`, `read_global_init` (never unknown; ready set), `static_local_decl`, `static_const_scalar_local`, `refuse_handed_out_static`, `spec_global_text`, `spec_scan_expr`, `mention_use`, `mention_constant`, `mention_expr`, `comparison`, `spec_atom` (text), `address_of`, `indirect_read`. None of the pin move's functions.

counsel calls: none. Watchdog pid 1952426 stays (50400 s); it killed nothing. No other process of mine runs.
