# S15 session 5, table T-M

## Verdict (il-analyst-l): BUILD ITEM 10 AS WRITTEN (whole-object atoms give the const share), not "atoms ask `write`"
- `lower.cpp`: **13 places of code to change (rows 1-13 below), about 30 statements, plus one `is_const` field carried by `Cell`, `ArrLeaf`,
  `ElemLeaf`, `ElemEntry`, `RLeaf`**. Under the plan's 40. No site found without a fail-closed answer. Hand rows: `row-shapes.md` (all
  wrong twins fail at their row; `check(false)` fails).
- **One `obj_cells`/`object_leaves` change does not answer it:** it only carries the flag. Every amount is written at its own site.
- "Atoms ask `write`" would need rows 1-4 and 10 only, but [I] then `owns(g)` of a `static` struct with a `const` member can be passed by no
  function (`main` holds the half from `program_start`), and in C++ (no heap) `owns(*p)` of such a type never holds. Not recommended.
- **Smallest first commit:** a structure local, flat and nested; a by-value parameter's copy; a one-dimensional `const` array member of
  scalars (the existing `fz_arr_<t>`); a mutable struct global and `static` local; whole-object `owns`/`reads` atoms, calls, returns.
  **Pinned (M8):** `const` leaves inside an array of structures that is not wholly `const` (needs a second freeze method kind and rows 5,
  8, 12); a written loop atom `owns(*p)` over such a type (rows 11 and 13 left alone: fail closed for automatic objects); `owning`/marked
  beside `const`, node and payload structs, compound-literal objects, C++ heap (as `interface-notes.md`).
- **Three things the record does not say** (decide before code):
  (1) caller rows of `owns` over a `const` leaf must be `perm >= write / 2`, never `== write / 2`: a C heap caller holds `write`
      (b_w_heaprows_eqhalf rejects a correct program);
  (2) over a type whose EVERY leaf is `const`, `owns(*p) && owns(*q)` no longer gives `p != q`: a correct callee fails its own row "two
      places the contract of `f` owns are different" (category `internal`, `lower.cpp` 28320-28327). Leave that row out where all shared
      cells are `const` leaves (the call rows keep rejecting `f(p, p)`), or state `p != q` in the `requires` (tried: the callee verifies);
  (3) limits for the page: a caller that lends `owns(*p)` of an automatic or static object gives its whole half and forgets the `const`
      member unless the callee restates it (a heap caller keeps half and remembers it); a C callee with `owns(*p)` cannot write
      `*(int *)&p->id` or `memset` the object (with `owns_block(p)` it can).
- **Not tried:** any loop (places, written atoms) over such a type; arrays of structures under atoms, ranges or as globals; a `static`
  local; C++; the list node in Silicon (unchanged by the rule).

## lower.cpp (il-analyst-l)
Lines of base + Part P. [R] read; [I] inferred. "Silent" = a wrong program verifies if the refusal is lifted and the site is left.
Objects: A automatic, S static, P pointee (A, S or heap), H heap.

### Sites that write an amount
| # | function, line | states today | object | must state for a `const` leaf | if unchanged |
|---|---|---|---|---|---|
| 1 | `freeze` 6344, `freeze_rows` 6375-6527; call sites `stmt` 27252, `function` 39771/39781 | freezes every cell and array leaf of a `frozen` var | A | only the `const` leaves and `const` member arrays; `fn_.frozen` must answer per LEAF | **SILENT** (no freeze: `write`; a_silent) |
| 2 | `scope_exit` 6968-7110 (`share` 6982, from `frozen_here(&x)` for the whole var) | every leaf at one share | A | per leaf and per array member: `== write / 2` or `write` | fail closed: `lifetime` on a correct program |
| 3 | `program_start_method` 2233-2285 (struct cells), with `array_leaf_start_rows` 2419 (a share parameter exists) | `acc` whole for every leaf | S | `write / 2` on `const` leaves | **SILENT** (f_ps_write_mainstore verifies) |
| 4 | `ap_perm` 30544 (`frozen_here`, per var) | a frozen var's array place at the half | A | per leaf: a non-`const` array member of the same var stays whole | [I] fail closed (loop entry) |
| 5 | `array_scope_exit` 6830-6956, `agg_array_start_rows` 2449, a new method beside `agg_freeze_method` 1694 | element leaves at one share | A, S | per element leaf | exit fail closed; start rows [I] **SILENT**; pinned with arrays of structures |
| 6 | `atom` 15207-15299 (the clauses of `requires`, `ensures`, `__wf`, and what else calls it) | `owns`: `acc` whole per `site_cells`/`site_arrays` leaf | P | `acc(.., write / 2)` on `const` leaves; `reads` unchanged (an amount) | fail closed for A and S (`permission` at the call: the caller holds half); H unchanged. Both sides of a contract come from this one function: no asymmetry [R] |
| 7 | `call_atoms` 22582/22584 (cell rows, `Eq write`) | `perm == write` under `owns` | P | `perm >= write / 2` | fail closed |
| 8 | `call_atoms`, `leaf_marked_rows` near 22505 (ranges; null amount = `write`) | `owns_range` over element leaves | P | share per element leaf | fail closed; pinned |
| 9 | `atom_returns` 28547 (the sum's term `Owns ? write : amt`), 28687/28688 (`Eq write`), distinctness 28320-28327 | `owns` promised whole | P | `>= write / 2`; the term at the share; verdict (2) | fail closed; the distinctness row rejects a correct all-`const` callee |
| 10 | `freeze`'s guard 6346 (a freeze of a var that is no frozen cell is `internal`), `frozen_here` 6282 | one bit per var | A | accept `frozen_members` (il-analyst-v), answer per leaf | internal error |
| 11 | `written_amounts` 33200/33201, `written_checks` 33346/33347, `written_rows` 33253-33294 (`hold`: the place holds `write`), `written_array_*` 32955, 33035 | a loop's `owns` atom takes and asks `write` | P | share per leaf, `>=` | fail closed for A, S (loop entry); H right as it is |
| 12 | `range_atom_value` 14856-14863, `range_returns` 29150-29170, `range_places` 30843 (`RangePlace.amount` null = `write`) | `owns_range` whole | P | share per element leaf | fail closed; pinned |
| 13 | `written_atoms` 32655-32668 (cells of a struct pointee) | builds the cells row 11 reads | P | carry the flag | fail closed |
(`acc_share`, `range_perm`, `row_perm`, `elem_leaf_perm`, `array_start_rows` already take a share.)

### Count of the readers
[R] `il-analyst-l/readers.py`: 193 call lines of `obj_cells`, `object_leaves`, `leaf_cells`, `value_leaves` and their kin in 100 functions.
| group | needs a change? |
|---|---|
| builders (`leaf_cells`, `obj_cells`, `leaf_arrays`, `elem_leaves*`, `range_leaves`, `site_cells`, `site_arrays`, `block_cells`, `block_arrays`, `checked_*`, `object_leaves`) | carry `is_const` only |
| write an amount (rows 1-13) | yes |
| trusted allocation (`alloc_struct_method`, `agg_array_alloc_method`, `*_alloc_site`): `write`, then the freeze | no |
| heap at `write` (`block_conj`, `block_atom`, `block_rows`, `member_leaf`, `link_cell`, `member_cell`, `wblock_*`, `resolve_blocks`, `owner_*`, `holder_arrays`, `flags_kept_entry`) | no in C (`owns_block`, `free`, predicates ask `write`); C++ refused by the encoder |
| read-only blocks, already at the share (`read_only_*`, `held_*`, `is_known_elements`) | no |
| values, flags, field names, presence (`> none`), sequencing (`call`'s access records), owners (`owning` beside `const` pinned), quantifier and contract reads (wildcard), `full_exprs`, `ret`, `param_vars`, `writes_in*`, `split_candidates` | no |
| stores (`struct_cell_write`, `struct_store`, `array_copy_stmt`, `store`, `write_cell`, `cell_write`) ask `write` | no: that row is what refuses a write through a cast |

### Lends and amounts that need nothing
[R] A struct `reads` lend's amount is the minimum over every cell of the atom and the liveness, halved (`il-analyst-l/vpr/g_reads.vpr`), so
a `const` leaf at the half only makes it smaller. [I] `gp_lend` and `own_cell_perm` (22957, 16384) subtract read-only GROUPS; a `const`
member of a mutable object is in none, so its `perm` is the half and the amount follows. [R] `loop_places` snapshots `perm(..)` (34712-34722).

## check.cpp, vir.cpp and encode.cpp (il-analyst-v)

"Today" = the refusal at `struct_info` (member/array member) keeps the site from ever seeing a `const` member of a structure that is not itself
`const`. Lines of `encode.cpp`/`check.cpp` on base + Part P. **[R]** read in code; **[I]** inferred. "Silent" = accepts a wrong program.
Every member test must be `f_get_type_qualifiers(f->type, FALSE) & TQ_CONST` (any depth; `il-evidence.md` E1).

### encode.cpp
| site | today | if only the refusal goes | fail-closed answer |
|---|---|---|---|
| `struct_info` member loop ~60453, array branch ~60580 (`aq` one level; `array_vtype(.., const_ok=false)` ~60609, rows recurse) | refuses | the two tests must be replaced, not dropped: set `StructMember::is_const` from the FALSE test; array members need `const_ok` for a `const` array/row/element struct, or a `const int m[2][2]` stays refused by the row recursion | positive list of member forms (interface notes); every other stays refused |
| `class_implicit_` (`collect_class_features` ~60165, used ~60828) | refuses every C++ struct with a deleted copy assignment | C++ still refused by this second gate | accept only a `compiler_generated`, `is_deleted`, `sfk_operator` assignment of a class that holds a `const` member at some depth; anything else deleted or non-trivial stays refused |
| `declaration()` `frozen` ~50413 (`is_const_object(v) \|\| is_const_array_any_depth(v)`) | a struct local is frozen only if `const` itself | **SILENT**: a non-`const` struct with a `const` member stays at `write`; `*(int*)&s.id = 3` verifies | frozen when the type has a `const` leaf: `mark_frozen(var, members_only)`; `check.cpp` default deny (below) |
| `struct_initializer`, `array_initializer`, `initializer` + `place_freeze` ~23405 | last write into `var` or the declaration | right end (`il-evidence.md` E2) once `frozen` is set | no change; the freeze follows the last leaf store |
| parameter copy ~11590 (`is_const_object(var_params[pk])`) | only a `const` parameter | **SILENT**: a by-value `struct item p` is at `write` | same: type has a `const` leaf |
| compound-literal hidden locals ~40737 (arrays), ~40881 (values as objects) | `&(struct item){1,2}` builds an object | **SILENT**: object with `const` member at `write` (the checker refuses a frozen compound literal) | refuse a literal OBJECT whose type has a `const` leaf (M8); values stay |
| copies: `copy_struct`, `value_from_init`, by-value arguments and results, `take(f())` | values only | no permission | nothing; a whole-struct store to a `const`-membered place outside initialization is a front-end error (E3) |
| `has_new_pointer_cells` ~23277 / `base_held_const_struct` ~23280 | `false` for a mutable struct; `base_held..` `true` for scalar pointer members | **SILENT** for folded pointer constants (`(sizeof(std::string)==24) ? &g : &h` into `int *const p`) of mutable globals/locals and `const` structures: the old reader takes the front end's pick (record 0078 item 7, question 2018) | true for every struct with a `const` member; `base_held_const_struct` false for one |
| `const_struct_reason`, `const_static_struct_reason`, `const_element_struct_reason`, `const_array_element_reason`, `const_aggregate_member_ok`, `const_struct_refusal` | `const` objects | see `const` members inside a whole-`const` object: every leaf at half already, no double half | unchanged (whole object wins); only their member-kind lists |
| static storage: `read_struct_global_init` 25320, `static_local_decl` 26332, `collect_init_elems`, `make_global` | mutable struct global blocks | values of `const` leaves as other leaves (no new reader of a constant: E4); PERMISSION: `program_start` and atoms give `write` (lowering) | lowering: see lower.cpp section; encoder: nothing but `has_new_pointer_cells` |
| `make_unknown` 24727 (C++ external linkage) | unknown values | a `const` member stays unknown | **keep**: C++20 lets another file's initializer replace a whole non-`const` object with `const` members (placement `new`, [basic.life]); do not exempt `const` leaves |
| escape rule `spread_unknown_globals` 26296 (`addr_init_`) | pointer leaves of unknown globals spread | `T *const next` is a pointer leaf like any other; unknown global, unknown target; `exposed_read_only_` covers `const` K | nothing; no new carrier.  A pointer member holding a read-only K's address stays refused (record 0078 item 11 "Not built"), whether `const` or not |
| `allocation_view` 46187, `heap_call` 46382 (free/realloc), `spec_block_atom` 46518, `owning` on params/results/locals/fields | C heap at `write`; C++ `std::malloc` view works today (E6) | **SILENT in C++** (a `const` member in a heap block is a `const` object there: record item 10) | C++: refuse (M8) view, `free`, `owns_block`, `owning` of a struct with a `const` leaf; C: unchanged |
| node/predicate readers: `list_shape_refusal` 10554 (a scalar member of any kind passes), `edg_payload_struct` (integer or pointer members, qualifiers not read), `link_node_predicate`, `read_member_clause`, `read_nested_instance` | never saw a `const` member | a `const`-valued node or payload gets the predicate at `write`; an `owns(*n)` half then cannot fold (lowering) | refuse a node or payload with a `const` member (M8, pinned) in the first commit |
| `owning`/`ref_to_uninit` member or struct beside a `const` member | - | `frozen_type_problem` refuses `owning` leaves | refuse a struct with both (M8, pinned); an owning `const` pointer member too |
| quantifier / `pure` argument `p->a` with `const int a[4]` (~1998, ~2486) | all member arrays refused (M4.5e1e2) | still refused today | pin now; M4.5e3's F2 (its branch, not in this tree) must test `const` when it lands: record 0082 item 6 |
| `sizeof(s.a)`, `member_array_operand_ok` | bound only | no permission | nothing |
| `const_copy_source`, `vir_has_enum_without_zero`, calloc zero clause, `vir_holds_pointer` | value shapes | unaffected | nothing |

### check.cpp and vir.cpp
| site | today | if only the refusal goes | fail-closed answer |
|---|---|---|---|
| `frozen_rules` 5884 | checks locals marked `frozen`; `frozen_type_problem` on the whole type | **SILENT**: nothing requires a local with a `const` leaf to be frozen | default deny: every local (and by-value parameter copy of a function with a body) whose type has a `const` leaf is `frozen`; a `compound_literal` or ghost with one is an error; `frozen_members` only with `frozen`, a type with a `const` leaf, and the shapes of the table |
| `frozen_type_problem`/`frozen_element_problem` 5713 | every leaf must be a shape (no `owning`) | with `frozen_members`, only the `const` leaves need a freeze shape | judge the `const` leaves; keep refusing `owning` beside them (above) |
| `goto_problems` 16241; switch `case` rule in `frozen_rules` | `var->frozen` | right once the encoder marks the local (it reads `frozen`, which is set for members-only too) | no change (this is why `frozen` is widened, not a second flag alone) |
| write-by-name rule in `frozen_rules` (`Assign`/`Decl`/`AssignE`) | no write by name of a frozen var | a `count` store is a `Store` (member address), not an `Assign`: accepted, right | no new rule: a `Store` through a cast to a `const` leaf is that very node, the lowering row refuses it |
| `global_rule` 1705-1772, `read_only_rules` (K1..K13) | values / `read_only` globals | a mutable struct global with a `const` member is not `read_only` | nothing in the checker; the share is lowering's |
| `held_leaf_types` 6664, `struct_range_neighbours` | types only | unaffected | nothing |
| node/predicate rules (`list_node` 4119, `predicate_rules` 4268, `member_clause_rules` 4396) | never saw `const` | accept a `const` node member | error "a node or payload with a `const` member" behind the encoder's refusal |
| `vir.cpp` `plain_local` 4236 (`!v->frozen`) | cell locals are not plain | a `const`-member struct local is a cell anyway | nothing |
| `vir.cpp` `Function::mark_frozen` 651, `struct_leaves`/`object_leaf_paths` | - | the flag and the leaf field are new | interface notes |
| `vir.cpp` `AddressFlow`/`held_blocks`, `collect_local_uses` | names | unaffected | nothing |

Encoder/checker SILENT sites if the refusal is only lifted: 4 freeze decisions (local, parameter, compound literal, `frozen_rules` default deny),
the pointer-constant reader, and the C++ heap (all answered above); the rest of the silent ones are permission amounts in `lower.cpp`.
