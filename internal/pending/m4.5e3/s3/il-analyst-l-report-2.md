# il-analyst-l report 2 (M4.5e3 session 3, phase 2: Part F1b in the lowering)

Only `src/vir/lower.cpp` changed (+ about 360/-50 over the merge's sources); `lowered.h` and `emit.cpp` untouched. No commit, no counsel call, nothing unsound found. Phase 3 (A2) not started.

## Built
- `inv_leaf_hits` / `inv_leaf_read` / `inv_framing_any`'s leaf branch: a leaf read in a loop invariant is framed only by (ruling 1) a cell place of a parameter's or global structure's atom whose object is the element, an array place of a local array of structures or of `main`'s global array, a range place of a range atom over the structure (parameter, offset; `owns(g)`/`reads(g)`). Fields `elem_st` on `Place`, `ArrayPlace`, `RangePlace` mark them.
- `fq_loop_read`: index from the element address below the member steps; receiver; named-array bound and flag lines; `check` reads; binder-free member reads record their structure. Internal errors (no silent fall-back): no element structure, a pointer leaf in a `check`, an entry read of a member (stays in `old_in_invariant` until phase 3).
- `forall_expr` (`sets_of`, shared by rows and framing rows): a leaf row's own leaf first, then each other leaf whose receiver its text reads; a binder-free read's framing row one set per leaf. A scalar class: the old code path.
- `fq_check_rows`: receiver per leaf read; null and liveness dropped only where base and reach are equal. Bound and flag stay one row per read.
- Head line: `cerastes:struct-leaves` also for loops and `check`s, with `v_q__N:struct_..` for pointer-local roots (lint-owner's ROOT TYPES).

## Seen
| Check | Result |
|---|---|
| `-Werror` build; clang-format on lower.cpp | ok; conform |
| self-test, final build | 5916 lowering / 1849 rejections, 0 problems; the base's 11734 files 0 differ |
| regeneration sample (717 files; against frozen base1, s15 include paths normalised) | 0 differ (34 files only in mine: vlibc fixtures base1 cannot read from here) |
| Silicon on 44 `fqm_loop_*`/`fqm_check_*` files (V's set at 19:47Z) | 39 pass, 5 fail on the expectation list only (below) |
| mutator-f1b's drafts, c23 | 7 of 8 verified; `check_writes` see below (`old_loop` is phase 3: encoder refuses) |
| ruling 9: `q == p && owns(*q) && owns_range(p + 1, n - 1)` | verified; without `owns(*q)` `permission` at the invariant (L25) and at the write: the cell place stays |

## For il-analyst-v
The 5 failing files (`local_far`, `local_outside`, `other_place`, `other_type`, `cell_and_range_other_type`; same bodies as in `il-analyst-v/sil/`) report the expected entry row AND the same rows at the back edge, which their `// expect:` headers lack; `cell_and_range_other_type` also L244, an `n - 1` overflow of the case's own `owns_range(p + 1, n - 1)` in `__wf`. Not lowering faults (each extra row is the same framing assert in the body, or a true out-of-bounds).

## For the orchestrator
1. A limit that a user meets: a `check` over `!R(k) || !p[k].used || p[k].v >= 0` reports `out-of-bounds`: the conjunct `!(!R || !used)` reads memory and is dropped from the row's reach, range and all. Scalars do the same today (frozen base1: `!R || a[k] == 5 || a[k] >= 0` gives `out-of-bounds`, probe/scalar_guard.c). Writing `!R || (!p[k].used || p[k].v >= 0)` verifies, as the test in tests/memory now does. Worth a line on the page; not repaired (V-0, and ruling: keep).
2. The cell places marked include atoms reached through a load and a `requires` `owns_block`'s cells of a parameter (same code path, no test of their own). Not marked: `main`'s atomless global structure.
3. Limits (frame nothing, fail closed): the nested object, array parts of structures, struct locals, heap objects, written atoms, owner blocks, written `owns_block`s.
4. Literal `false` as emitted (probe/unheld.vpr, an assigned parameter): the second read's framing assert has `&& false` in its antecedent and `false` as consequent; both flag lines too. Written in the state file for lint-owner.
