# T-A for loops, `check`s and `old` (il-analyst-l, M4.5e3 session 3, phase 1; read only, lower.cpp of f4327da6cd)

Lines are lower.cpp's at f4327da6cd (they move after the base merge; find by name). By reading only: nothing built or run in phase 1.

## 1. The kinds of place an invariant read can be framed by (`inv_framing_any` 7646 reads `inv_places_`, `inv_ranges_`, `inv_arrays_`, `inv_harrs_`)

`S` = the element slot `loc(block_of(bv), q)`; `pi` = the read's leaf path; `T` = the read's structure.

| Kind (container) | Built at | Structure type of its slots today | Base / interval | What frames a leaf read with `pi`, `T` |
|---|---|---|---|---|
| Cell place, struct local's leaf (`inv_places_`, `cell`) | `loop_places`, push lambda ~30650 | none stored; `cell->type.struct_type`, root `v_<o>`, `c.path` | object `v_o`, one slot | NEW `obj_st/obj/obj_path`: object at the steps before `pi` has type `T`, path ends in `pi`: `block_of(S)==block_of(B) && offset_of(S)==offset_of(B)`, under `wg` and amount positive |
| Cell place, parameter's / struct global's leaf (atom cells) | `loop_places` `add_place` 30495 | none; `key_pointee(k).struct_type`, `rootref`, `v.full` | same | same |
| Cell place, heap pointer variable's object | `loop_places` ~30843 | none; `pt.struct_type`, `hb`, `c.path` | same | same |
| Cell place, written atom `owns(*q)`/`reads(*q)` | loop() 33640 (`wp`, from `WAtom` lq/lpt/lpath) | none; `lpt` pointee, `a.lq`, `a.lpath` | same | same |
| Cell place, full owner's block | loop() 33665 (`op`) | none; owner pointee, `ov`, `c.path` | same | same |
| Cell place, written `owns_block` block | `resolve_blocks` 35875 (`block_places`, `chain_places`) | none; `b.pt.pointee`, `b.epg`, `c.path` | same | same |
| Range place, range atom over a structure (`inv_ranges_`) | `range_places` 29466, the `site_pointee().is_struct()` loop | leaf type only (`element`); NEW `st` = `site_pointee(site).struct_type` | `rp.base`, `[rp.lo, rp.hi)` | `st==T && rp.leaf==pi && rp.cells==0`: `rp.guard && in_range(S, rp.base, rp.count, rp.off)` |
| Range place, `owns(g)`/`reads(g)` of a global array of structures | the same loop (`site_array`, base `array_global_local`) | same | same | same |
| Range place, array part of structures of a held struct (`s->v`, `gs.v`) | `range_places`, `site_has_arrays` loop | leaf type only; NEW `st` = `al.element.struct_type` | bound local `t`, `[offset_of(t), +count)` | same test with the bound local |
| Array place, local array of structures (`inv_arrays_`, `agg`) | loop() ~32290 | leaf only; NEW `st` = `cell->type.element->struct_type` | `v_v`, `[0, count)` | `st==T && leaf==pi && cells==0`: `block_of(S)==block_of(v_v) && 0<=offset_of(S) && offset_of(S)<count` |
| Array place, member array of structures of a struct local / struct global | loop() ~32400, ~32440 | NEW `st` = `al.element.struct_type` | bound local | same |
| Array place, `main`'s global array of structures | loop() ~32500 | NEW `st` = `g.type.element->struct_type` | `ga_<g>` | same |
| Array places of rows / matrices / scalars | same sites | `st` = null | | never (no `T`) |

The structure type is stored nowhere today (survey and T-A s1 agree): the fields are set at the construction sites above.

**Kinds item 4 does not name; they frame no leaf read (limits, all fail closed):**
1. `HeapArr` (`inv_harrs_`): the array part of a heap structure's block (scalars only, `struct` parts skipped) and the whole block of an array-allocated type (integers): no element of a structure.
2. The written array parts `WArr` (`owns(p->a)` as an invariant): `inv_framing_any` does not read them for scalars either.
3. Read-only groups (`held_group_rows`): named reads only; a class read's base is no `GlobalAddr`.
4. Holders (`heap_holders_`): case splits, not places.
5. `inv_interval_frame` (applications): not for a leaf read.
6. Phase 3 only (entry places): cell atoms, `owns_block`, array parts, global atoms (as for scalars today).

`cell atom or block atom` = every row "Cell place" above; I read item 4's "a cell place" as all of them (the written, owner and block places are `Place`s too). The nested object (`p = &o.t`, cell of `o.t.x`, read `p[i].x`) is framed where code can state it: record item 4 excludes it only "in a contract" (question 1979). If the orchestrator wants the loop side to match session 2's narrower contract test, the prefix walk goes (one line).

## 2. A `check` (CMode::None): 0061 item 10 per leaf read

| Root of the argument | null | liveness | bound | marked `v_T`,`d_T` wildcard | flag |
|---|---|---|---|---|---|
| pointer (formal, local copy, pointer local) | once per root | once per root (`kq := perm(lvloc(..).lv)`) | none | per leaf read, on the leaf receiver | per leaf read |
| named local array of structures | none | none | per leaf read, `0<=q0 && q0 < len(block_of(v))` | per leaf read | per leaf read |
| named global array of structures | none | none | same | same | same |

"Once per root": a row is dropped only when the same base AND the same reach were already written (two reads whose non-memory path guards differ keep two rows: dropping would lose an obligation). Scalar classes keep today's per-read rows (V-0).
Trigger of each row: the read's own leaf receiver `loc(member(loc(block_of(B), q0), k), 0)` (one set: the reach drops every conjunct that reads memory, so no row reads another leaf). Order: null, liveness, bound, marked v, marked d, flag; then E's obligations (`rows()`), then the fact. The guard `p[i].used` does not narrow the rows of `p[i].v` (kept: pinned false alarm).

## 3. A2: entry sites that have the leaf (phase 3)
`entry_range_places` (17027) excludes every structure range. Per leaf: the `requires` `owns_range`/`reads_range` atoms of a formal (assigned or not) whose element is `T` and has leaf `pi` (offset atoms included): one entry place per such site with `st`, `leaf`; hit `guard && in_range(S, base, count, off)`. No cell atom, `owns_block`, array part or global atom (as for scalars: listed false alarm). `old_in_invariant` and `inv_entry_read` take the leaf receiver; value `ite(hit, old(cell_value(receiver)), dummy)`, framing row against these places only.

## 4. Edits of phase 2, by function
- **Structs:** `Place` += `obj_st`, `obj`, `obj_path`; `ArrayPlace`, `RangePlace` += `const StructType* st`; `InvRead` += `leaf_st`, `leaf`, `slot`; `FqRead` += `leaf`; `OblCore` += `int fq_leaf{-1}`; `Fq` += `cur_leaf`.
- **Construction:** `range_places` (2), loop() array places (4), `loop_places` (3 sites), `wp`, `op`, `resolve_blocks`.
- **`fq_loop_read`:** the two internal errors on a member leaf go; index from `fq_element_address(e.a)->b`; `T` from a new `fq_elem_struct(root)` (formal/local pointer pointee; `AddrOf` array / `GlobalAddr` array element); receiver `chain_ref(S, pi)`; `check`: `FqRead` with the leaf; named array: bound row, flag line, `InvRead`; pointer: new `inv_leaf_read` (value chain over the hits of section 1, flag obligation, `frame_flag_line`). A binder-free member read records `T` in `fq_leaf_types_` too (lint's head word). New internal errors: no `T`, a pointer leaf in a `check`; `old_in_invariant`'s stays.
- **New:** `inv_leaf_hits(S, T, pi, sfx)`, `inv_leaf_read`; `inv_framing_any` branches on `r.leaf_st` first (a class read with a path is framed by nothing else). The scalar exclusions (`binder && ap.agg`, `!rp.leaf.empty()`) stay as they are.
- **`forall_expr`:** `obl()` tags `fq_leaf`; `quantify_reads`: a class with leaf paths gets item 3's sets (own leaf first, then each other leaf whose receiver `leaf_slot(base, q_j, path)` the row's text reads; a binder-free read: one set per leaf); `rows()`: own leaf from `o.fq_leaf` in Inv/check, `reads_leaf` also matches receivers. A scalar class: today's text, byte for byte. Leaf-table insert uses `fq_elem_struct` (a named array's root).
- **`fq_check_rows`:** receiver per read; the dedup of section 2.
- **Unchanged:** `lowered.h`, `emit.cpp` (nothing needed).

## 5. Emitted text (for mutator-ts and lint-owner; a row written otherwise is told here)
- Invariant, pointer `p`, read `p[i].x`, leaf 0: framing `assert` (entry, back edge) `prior && guard ==> forall q0 :: { <receiver x> } range(i) && <E's path> ==> OR hits`; flag line `invariant forall q0 :: { <receiver> } range(i) && (<path> && <OR hits>) ==> <value chain of the flag>`; the clause itself one `forall` with a set per leaf.
- Named array `v`: bound line `range(i) && path ==> !(q0 < 0 || len(block_of(v)) <= q0)`, flag line with `&& in`, framing `assert` over the array place.
- **Literal `false` (`inv_dummy`):** a read with no hit lowers to the literal `false` for a `bool` leaf; where it guards a second read (`p[i].used && p[i].v >= 0`, unheld) the literal stands in the ANTECEDENT of the second read's framing `assert`, its bound line and its flag line (`range(i) && false` or the `&&` of it); the first read's framing consequent is the literal `false` too (as for a scalar today). Exact text from a lowered probe in phase 2.
- Heads: `cerastes:struct-leaves` on a method with a leaf class or a binder-free member read under a quantifier, in loops and `check`s too.
