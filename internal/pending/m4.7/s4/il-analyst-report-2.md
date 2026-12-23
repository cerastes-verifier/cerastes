# il-analyst report 2 (M4.7 s4): Part C in src/vir and src/viper (2026-12-23T02:34:39Z)

**Outcome: my half stands. Self-test 4944 lowering / 1510 rejection cases, 0 problems; every earlier self-test file byte-identical to `base1/st`; 42 `fnptr_cell_*` cases pass Silicon;
the Viper of the existing `fnptr*` tests is unchanged.** Files (formatted): `src/vir/check.cpp`, `lower.cpp`, `vir.cpp`, `src/viper/selftest_cases80.inc`. No new node, field or Builder function.

## Decisions for you
1. **A heap block of ONE function pointer** (`K *q = malloc(sizeof *q)` in C terms, an uncounted view): `check.cpp` accepts it (the enumeration's path; verified in `fnptr_cell_loop_beside_array`). Record item 9 names "a member of a heap
   structure" and "the pointee of a pointer" but not this form. If it is meant to be refused it is the encoder's refusal, or one line in `FnRules`. I would keep it (C1's model sentence).
2. **Arrays of POINTERS** (`K **tab[4]`, `struct box *tab[4]`): `check.cpp` refuses only an element that holds K by value, so it lets these through. C6 says "an array anywhere on the way to the cell"; its two examples are by value. What the
   encoder accepts decides; **no case of mine covers them**. Tell me which and I add the case or the refusal (must not be stricter than the encoder, or a user sees an internal error).
3. **A `K **` as a result** (`return &s->cb;`, with or without a body) is now accepted by `check.cpp` (a pointer result, as for an enumeration). Only a K value as a result stays refused (Part R). No case of mine covers it.

## What changed
- `check.cpp` `FnRules`: the member, global, address-taken, pointee and `Store` refusals are replaced by positive rules: `array_rule` (no array or sequence, at any pointer depth, whose element holds K by value: members, globals,
  variables, parameters, results, expression types); `fn_initial` (a global's and a leaf's value: `Value` with a `fn_value`/`fn_null` constant of exactly its K and `value` equal, or nothing and "0"; or `Unknown`; never `Null`/`Addr`);
  loads (`Deref`, `Field`, `StoreE`) of exactly the cell's type; `StoreE` values and `Aggregate` leaves as operands. Refused: range atoms and counted blocks over K or a struct holding K; K values, and anything whose type leads to K, in
  `pure`/predicate/lemma; a user predicate over a struct holding K. Store/declaration/assignment/argument identity is the generic rules' (`Type::!=` is identity for `is_fn`): I added a second check and removed it, it only replaced their messages.
  `global_value` no longer asks a range of a K value (`dec::range_of` would have thrown).
- `lower.cpp`: `cell_suffix` names `fn_<n>_<c>`; `no_range` (bool or K) replaces `is_bool()` at the six sites that emit a range for a scalar cell or ghost value. `fkey`, `dummy_value` and the zero fills were already right.
- `vir.cpp`: `same_for_output` reads two K as one where their results are one (743 (c)). `static_handed_out`, `static_can_hide_block`, the covers and `type_clauses` need nothing: they compare by exact type or by path.

## The sites (`lower.cpp`, every `int_type` read in this tree; line numbers after the change)
| lines | what | answer |
|---|---|---|
| 3711 | `cell_suffix` | **new arm** `fn_<n>_<c>` (was an internal error) |
| 9278 `leaf_range`, 11549 `cell_range`, 32922 `cell_range_inv` | range of a cell (blocks, reads, invariants, `program_start` unknowns, loops incl. S11's one-cell places) | **`no_range`** |
| 13233 | cells of a contract atom | **`no_range`** |
| 36844, 37081 | `__wf`: ghost functions and ghost formals of values a contract reads | **`no_range`** |
| 3602 | `dummy_value` | had its K arm |
| 15745 `fkey` | field key | K already by identity |
| 28717, 33818, 33901, 37018, 37040 | loop auto range invariant, method params and results, `__wf` params | already excluded `is_fn` |
| 974 (counted atoms), 2932 `array_allocated`, 9348, 9744 (counted and whole blocks) | array-allocated types | K never: counted views over K refused in `check.cpp`; reaching them would throw |
| 6250 `element_range` (array parts, `pure` lines) | | left strict on purpose: every caller is an array or a `pure` path, both refused; a slip throws, never a range |
| 34451, 35686, 36023 | `pure`/getter parameter and result ranges | K refused there |
| 2166, 2187 (`argc`), 7624 (ptr diff), 12925 (8 bits), 13643 (array global), 16942-16982 (seq), 17724-18050 (arithmetic, convert), 18487, 22714, 35377, 35544, 28694 (counts, ghost) | integers only | K refused before |
Must not apply (survey 5 (c): `wf_expr`, `ptr_use`, liveness, block case splits): all keyed on `is_ptr()`, a K is an `Int`; and Silicon would reject a WF over an `Int` (42 cases pass).

## Cases (`selftest_cases80.inc`)
- The four flips (`fnptr_rej_member`, `_global`, `_address_taken`, `_pointer_to`) are removed. 39 lowering cases, each rule with a failing twin: member (local, contract, loop, by value), global (initialized, zero, unknown, initializer-only
  conversion), struct global, `static` local, address-taken local and parameter, `owns`/`reads` of `*pp`, `calloc`/`malloc`, loop beside an array-allocated pointer with two `K **` places and its vacuity twin (Audit M's site), lemma,
  rule (C) apart. A text check (`sel_no_range`) on each: no order comparison on a `v_fn_` value. 21 rejections per C6, `fn_initial` and rule (C).
- A `pure` function: in C it takes no structure pointer at all (probe: `#cerastes-pure_function ... a structure by value, or a pointer to one that is no instance's argument: M8`), so the orchestrator's "holds it and reads another member" is real for lemmas only.

## Evidence ([R])
- `il-analyst/st-c13` vs `base1/st`: 0 files differ, 0 only in base, 78 only new (39 cases).
- Silicon (`run_tests.py -j 2`): `il-analyst/sil-c12.log` 42 passed, 0 failed (39 new and 3 older `fnptr_cell_*`); `st-c13` is byte-identical to what ran.
- `regen_vpr.py --only` over the 349 `fnptr*` files of `tests/` and `doc/` with a `cerastes` built from the tree (edg-backend's edits of that moment included), `vprdiff.py` against `base1/vpr`: 486 compared, 486 identical
  (its "only in base" lines are the tests outside the subset).
- `lint_viper.py` over `st-c12/fnptr_*.vpr` (same bytes as `st-c13`), lint-owner's tree of that moment: 106 files clean.
- `format.sh --check`: only `src/backend/encode.cpp` differs (edg-backend's).

## Not done / not mine
- Not run: `rejections.py`, `test_lint_viper.py`, the lint over the whole self-test output, any C test of Part C end to end.
- **Untested end to end:** a node predicate of an `owning` structure with a callback member (accepted by `check.cpp`, lowered through `leaf_range`): wants a C program once the reader stands (an owning list whose node has `void (*cb)(void)`).
- C4's must-fail programs in `rule-c/` are C tests (test-mutator / edg-backend); the VIR half is pinned here by four `fnptr_rej_decl_unclear_fn_*` cases and the apart case.
- `const` objects, casts and byte copies: VIR cannot see them (the encoder's alone).
- `encoding.md` text for edg-backend: `il-analyst/encoding-text.md`. Both of its asks are answered in `interface-notes.md`.
