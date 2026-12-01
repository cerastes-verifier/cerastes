## B. The per-shape code (for M4.5e4's planning)

**Vocabulary.** General, in `vir.h`: `ValueStep` (221–232; `elem_array` is the member-0 hop into a row's
block), `StructLeaf` (241–271), `LeafStep` and `LeafPath` (289–317; **no row-block flag**), `ValueCell` and
`value_cells` (326–338), `RowBase` (1392–1408). `lower.cpp` never calls `object_leaf_paths`, `value_cells`
or `type_index_depth`; its only general consumers are `leaf_place` (3696), `value_suffix` (98–111) and
`param_vars`/`result_vars` (27905, 27924). Its own types: `ArrLeaf` (1066), `ArrayAlloc` (1076), `ElemLeaf`
(2878), `MatLeaf` (3005; "a type of its own, never an ElemLeaf", the poison rule at 3002–3004), `ElemMat`
and `ElemEntry` (3073–3084), `RLeaf` (3180), `RangeLeaf` (10227), `ArrayPlace` (19944–19974), `RangePlace`
(20072–20097), `Acc::Atom` with `leaf_cells` and `leaf_cells2` (12265–12281). `cells2` occurs 53 times.
`check.cpp` has one predicate per shape and position (569–719) and calls `object_leaf_paths` once (1650).
`encode.cpp`: `DepthSite` (649), `kMaxIndexDepth = 3` (10502), the switches `kOpenDepth3*` and
`kOpenValueDepth2` (10515–10521), parallel functions per shape for initializers (2820, 3075, 3250, 3376),
global initial values (11158–11635) and decays (2203–2327).

**Slots are nested blocks**, not flattened offsets: a row cell is `loc(member(loc(block_of(b),k),0),j)`
(2970–2974), a matrix cell `loc(member(loc(member(loc(B,k),0),j),0),l)` (3022–3032). `deep_slot` (3029)
fixes the step order Index, Member*, Index, Member 0, Index; a matrix of structures needs Index, Member 0,
Index, Member*, which `(leaf, cells, cells2)` cannot say (inferred).

**Sites in `lower.cpp` by role** (about 49, in about 65 functions; about 40 branch on the shape):

| Role | Sites | Functions and lines |
|---|---|---|
| Allocation, initialization | 7 | `array_alloc_method` 1536–1681, `agg_array_alloc_method` 1152–1313, `row_array_alloc_method` 1320–1412, `mat_array_alloc_method` 1419–1529, `alloc_struct_method` 1686–1844, `alloc_struct_site` 3520, `array_alloc_site` 3569; the suffixes at 3250, 2991, 3056 |
| Scope exit | 2 | `array_scope_exit` 5807–5917 (four branches), `scope_exit` 5918–6037 |
| `program_start`, globals | 8 | `program_start_method` 1849–1998, `array_global_start_rows` 2004, `array_leaf_start_rows` 2024, `agg_array_start_rows` 2055–2185, `matrix_start_rows` 2192–2277, `array_start_rows` 2279–2341, `global_facts` 10901, `prologue` 27547 |
| Loops, invariants | 9 | `loop()`'s array-place block 22776–23007 (nine branches), `range_places` 20269–20409, the `ap_*` accessors 19978–20049, the `rp_*` accessors 20101–20250, `array_place_hit` 6510, `inv_row_elem` 6239–6397, `inv_member_elem` 6403, `split_candidates` 17974, `loop_places` 21232 |
| Contract atoms | 10 | `range_atom_value` 10203–10360, `site_fields` 9465, `memory_fields` 12466, `overlap_pairs` 9549, `part_leaves` 9600/9618, `arr_disjoint` 9626, `arr_quant` 9436, `contract_read` 11817, the row-key family 7624–7907, `elem_addr` 13924 |
| Calls, returns, sequencing | 5 | `call_atoms` 14451–15417, `call` 15418, `atom_returns` 18406, `range_returns` 19096, the pairwise family 12768–12977. The length facts by shape are written three times (10269–10302, 15130–15160, 19240–19262) |
| Copies, values | 5 | `leaf_place` 3696, `value_suffix`, `param_vars`/`result_vars`, `struct_lens` 3880, `array_copy_stmt` 7282 |
| `f__wf` | 3 | `wf_keep_facts` 29485, `apply_frame` 28580, `wf_method` 30304 |

**Rejection sites a new shape lifts.** `encode.cpp`: 588–594 and 712–739 (a matrix of structures, question
363; text at 10625–10628), 595–603 and 742–782 (depth; text at 10548–10562), 1098, 17937, 29396 (static,
literal, member positions), 1801–1832 (a range over structures), 512–516, 18227, 22941 (value depth),
17640, 22946 (question 396), 15661–15690 (question 397). `check.cpp`: 660, 664, 728, 1719, 2051,
3183–3184, 3705–3712, 4847, 5044–5046.

**The lint** reads only the Viper text and the map; its tables are keyed by member-index path
(`struct_array_counts` 1407, `scalar_array_members` 1435–1464, `element_array_members` 7195,
`matrix_member_shapes` 5970), and two types are separated by re-running per allocation table (11053–11193).
About 76 functions and 2,900 lines (25%) are shape-named; `parse_index_receiver` (5750–5790) is already
path-general but capped at three binders.

**Obstacles to a behaviour-neutral refactor:** (1) no usable path type (above); (2) emission depends on the
shape of built terms (`elem_slot` 7851, `off_of` 5710, `arr_quant` 9436); (3) binder names and clause
packing differ by site (1199–1225 against 1744–1801 and `length_binder` 3863) and the lint pins them (5630,
5070); (4) the poison types and about 28 shape-worded internal errors are deliberate; (5) names depend on
traversal order (`kl_…_e<i>` from `arrays.size()`, 22809, 22906). **Largely repetition, so absorbable:**
the clause lambda copied four times (1163, 1334, 1434, 1555), the four scope-exit branches, the three loops
of `range_places`, the nine `ArrayPlace` constructors, the `cells`/`cells2` ladders in about 12 helpers.
**Tools:** `regen_vpr.py` with `vprdiff.py` prove byte identity for verified and error tests; rejection
tests, the VIR self-tests and the other platform's tests are outside that pair.

