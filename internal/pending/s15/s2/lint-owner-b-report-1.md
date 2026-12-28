# lint-owner-b report 1 (S15 session 2): the lint of Part G2, and Audit GL's should-fix items

`S=$W/build/s15/s2`, `G=$S/g2-wt`, `L=$S/lint-owner-b`. Texts: the frozen build `$S/frozen/g2a/`.

## Outcome
The lint knows the `const` structure block, and Audit GL's S1 to S4, N1, N2, N4, N5 are in it. All in `$G/scripts`; nothing touched in `$W`. Proof: see "Proof" (0 reports over the base and over all emitted Viper except four expected ones).

## Files (sha256)
- `scripts/lint_viper.py` 79024d94df61eee7085acaeafa8f73e76a4499cfc79d8f65282fbfc0772afbc7
- `scripts/lint_mutate.py` 5bc7aff417c9741865097747379bda9dc8814149de48203a8d2cba6bba6c6612
- `scripts/test_lint_viper.py` 8c9f91789435d368af809b5e24b6c6b37fe025d47fcb288bbd2e47d7ab46556b
- `scripts/test_lint_mutate.py` a3dba27366dd1ff19d366bc08f1a6f6dfc351790290669df7b396c198dfe3333
- NEW, untracked: `scripts/testdata/part_g2/` (10 fixtures with maps, 900 KB; add to the commit). The source paths in their maps are rewritten to `part_g2/<file>`.
- Part G1's files before my first edit: `L/bak/`.

## What the new rules accept (positive identification) [R]
- **Group** (`ro_parse_struct_group`): per leaf, in member order, each once and none inside another: a cell's two permissions at `write / 2`, flag, value; or an array member's quantified permissions, flags, listed values, zero rest. Then ONE liveness row. Values: `true`/`false`, a literal in the field's range, `null`, or `loc(GB_h(), 0)` of a declared global that is not read-only. Array members: integer and character fields only.
- **Return and call rows:** every leaf's two `assert acc`, then the one liveness row.
- **Facts row and pointer targets:** the block goes to `lint_globals` as a structure global of its leaves. A mutable global holding the address of a structure block is refused.
- **Held rows** (snapshots, lends): one cell row per leaf, on its member block.
- **A holder's clause:** reads of VALUES of its cells and elements; the bounds terms of the framed element read; `(p == A) ? ..` as a conditional's test; in a loop's invariant also `? A.d_T : false` (the lowering's uninitialized check).
- **A statement:** the scalar's forms over any address of the block (`loc(GB(),0)`, member cells, nested members, array elements).
- **`__wf`:** a value row `hv_g.. == v` only for a cell leaf with that leaf's value, once, in EVERY file (also one with no block); other rows naming a structure ghost: its tie, a range holding the value, the exact pointer well-formedness row, `(A == B) ==> (h == h')` with `A`, `B` different and one a `loc(..)`, or the element guard; a structure's name only in those guards.
- **Empty split naming a block:** `if (A == B) { }`, one equality, each side a name, `loc(..)` or `lvloc(..)`.

## Audit GL
- **S1:** a clause reads `L.v_T` only (scalar and leaf). `vacuous-holder-flag.vpr` refused. Classes `ro-cell-clause-flag`, `ro-st-clause-flag`.
- **S2:** a holder's `requires` row `L.v_T == lit` (either order) with another value is refused (scalar, leaf, element at a literal index; function pointers left alone). `vacuous-holder-value.vpr`, `cl-req-other.vpr` refused. `ro-clause-value-added` covers scalars and leaves in `requires`; in an `ensures` the row is proved, so no mutant there (docstring).
- **S3:** the null test is gone from loop invariants (nothing writes it, for a scalar or a structure). Classes `*-clause-null`.
- **S4:** `res := loc(block_of(L), offset_of(L))` refused. A LOCAL holding the address may be returned or stored into a field: accepted programs do both (item 2 below), so the rule text is corrected and nothing else refused.
- **N1, N2** as said. **N4:** every `refused(.., "")` of `ReadOnlyScalarBlockTests` names its fragment; the loop null-test test is flipped to a refusal (S3). **N5:** the value row is the one in front of the liveness row.

## Proof [R]
- Base regeneration and self-test files: 22,755 files, 0 reports (`L/base-lint2.txt`; one MANIFEST notice for `base/st`).
- `g2a` self-tests (all), Part G1's Viper (`lint-owner/g1a_vpr`, `g1a_st`), the `g2` drafts, il-analyst-l-b's e2e, the three audit probes, my probes: 11,311 files, 4 reports, all expected (`L/new-lint2.txt`): `contra_req.vpr` (S2, item 1), `retarr.vpr` and `wit.vpr` x2 (older, item 3).
- Mutation over `part_g1` + `part_g2`, every `ro-*` class, both scopes, unsampled: the only clean mutants are the two listed `ro-value-changed` of G1 (`emitted_ro_cell_mixed.vpr:49,50`: initial values of an array no method holds) (`L/mut-full.txt`, `mut-trusted.txt`).
- Tests: `ReadOnlyStructTests` (new) and the six older read-only/held classes of `test_lint_viper.py`: 123 OK. `test_lint_mutate.py` `RoStClassTests` (new), `RoCellClassTests`, `RoClassTests`: 17 OK.
- NOT RUN: the whole `test_lint_viper.py` and `test_lint_mutate.py` on these files (waiting for your word).
- Predecessor's detached whole `test_lint_mutate.py` (G1 files, in `$W`): finished, 186 tests OK, rc=0 at 19:50:14Z. No process left from it.

## For the orchestrator
1. **S2 makes the lint refuse a legitimate failing program.** A test whose `requires` states a wrong value of a `const` scalar or member (il-analyst-l-b's `e2e/contra_req.c`: fails `precondition` at the call) now draws a lint report, so `check.sh` would be red if one were added. No file of the base, of the self-tests or of the drafts has it. test-mutator should not write one; if the tree should have such a test, S2 must narrow (e.g. to holders nothing calls).
2. **Record 0078 item 9 against the encoder** (for edg-backend or Audit G): "a pointer to a read-only block stored into memory by code or returned" is listed as not built, but through a LOCAL the `g2a` binary accepts both (`L/probes/ret.c`, `store.c`: `res := v_p`, `t.v_ptr_int := v_p`), as the base does for a `const` array (`retarr.c`, base binary). I see no unsoundness (a store through the loaded pointer needs `write`) [I]. Either the record's sentence or the encoder.
3. **Older lint false refusals, both on the base, not fixed:** (a) `witness` rule: a mutable structure global with an array member + an `int` global declared first + a structure allocation + a holder: "the rows of `GB_h` are read under a structure type's table" (`L/probes/wit.c`). I exempt the global facts row ONLY in a file with a read-only tag, so no existing file changes. (b) a `const` array's case split `if (t == loc(GB_A(), 0)) { }` (known since M4.7 S4).
4. **Fixtures snapshot `g2a`.** An audit fix that changes the lowering's text needs them refreshed.

## Counsel calls
None.

## Processes
None of mine is left.
