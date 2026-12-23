# edg-backend report 0 (M4.7 s5, Part R, phase 0: read and probe)

Outcome: nothing under src/ edited. The arrays of enumerations and of object pointers agree on almost every form, so the
gates open mostly by removing the "M4.7" refusals and reading K at the element. Two things need more than that: the C
front end folds `const` table elements into function and null constants, and four points need your decision.

Evidence: frozen base0 (58d8bcb6), no-Silicon hook. Probes `edg-backend/models.py` (+ `models.txt` `models2.txt`
`models3.txt`), IL dumps `edg-backend/il/{a.c,b.cpp,c.c}`. Line numbers are base0's `encode.cpp` (same length as the merge tree's).

## Decisions needed

- **D1 matrices `K *t[2][3]`.** [R] both models accept a matrix: automatic, global, member, row parameter `T t[][3]`.
  By R1 that opens them. Cost: K compared at two levels for a row parameter and its redeclarations; leaves on the VIR
  side. A quantifier over an array member and a `const` matrix are refused already. Recommendation: open.
- **D2 array compound literals `(K *[2]){f, g}`.** [R] both models accept them, same path; record item 10 names only
  automatic, global, `static`, member. No pin (the existing `fnptr_cell_reject_compound_literal.c` is a scalar literal).
  Recommendation: open (an automatic array; about 5 lines, 2 tests). Refusing is the fail-closed choice.
- **O1** (quantifier in invariant / `check`). [R] pointer elements are ALREADY accepted in a loop invariant; only a
  `check` refuses them (`forall_loop_body_ok`, `in_check && type.is_ptr()`, :24416). Enumeration elements pass both.
  A K element is `Int`, so the encoder lets it through both with 0 lines; refusing in a `check` would be 3 lines. The
  work and the risk are the check rows and the loop havoc of array cells (il-analyst). [I] Recommendation: open both.
- **O2** (`K *const *`). [R] `T const *t` under `reads_range`/`reads` is accepted in both models; only K is refused
  (question 743, `fn_type_of` :26705). A `const` table cannot be passed to any function without it (its users can only be
  functions that name it). Encoder: allow the `const` level for a parameter and local (the VIR type is the `K **` one), and
  let the decay of a `const` table take record 0075 item 11's path: about 50 lines, 6 to 10 tests, plus il-analyst's
  lending of a read-only block of non-integer cells. Risk: a write reaching a `const` cell (front end refuses without a
  cast; every cast of `K **` is refused today) [I]. Recommendation: open, if the owner's "completeness" applies; else pin.
- **O3** (predicate over a structure with a table member). [R] refused today for enum and pointer arrays ("a block atom
  on a structure with an array member ... M8", 0069). So K is refused: 0 lines, one pin with that text. Same for a node.

## 1. IL facts (C23 unless said) [R]

- Element `f`, `(f)`, `&g` in any initializer (static and automatic): one `ck_address`/`abk_routine` constant in a
  `ck_aggregate`; automatic arrays are `dik_constant`. `NULL` is `ck_integer` of pointer type (`orig_type int`). `{0}` or a
  short list: the list alone, `is_partially_initialized`. `[2] = f`: a `ck_designator` entry; both models refuse designators
  today (decision 0059 item 3), so K refuses them too: no work.
- **The C front end folds `const` table elements**, global and static tables, keeping `expr` = the `eok_subscript`:
  `d = ct[1]`, the callee of `ct[1](i)`, static initializers `g1 = ct[1]`, `{ct[1]}` in a struct or local array are
  `ck_address` of the routine; `g2 = ct[2]`, `x = ct[2]` are the null `ck_integer` with that tree. `*ct` folds to `&f` with
  tree `eok_indirect`. `ct[3 - 1] != NULL` folds whole to the integer 0. A local `const` table is not folded.
- C++ (`b.cpp`): a `const` table is not folded; a `constexpr` table is folded in initializers (`e = cx[0]`, subscript tree),
  not in the callee `cx[1](i)`. `constexpr fp_t cx1 = g` folds to `&g` with a variable tree (already read).
- Today's `fn_source` (:26965): the routine constants with a subscript tree are `refused` (nothing mistakes an element for a
  designator). The null constants with a tree are read as `null` without looking at it: the value is right (the front end
  folded the cell), but R7's "index written as an expression is refused" is not applied to them. `ct[5]`: not probed as folded.
- Types: the typedef survives in `declared_type` at every array level (`fn_t *[4]`, `fp_t [3]`, `kref [2]`, `tab_t`).
  `fn_t *d[3]; fp_t d[3];`: the composite `type` is the SECOND spelling (`fp_t [3]`), `declared_type` the definition's. So K
  must come from each declaration (`variable_secondary_types`), never from `type`.
- `return f;` in a function with a typedef result is `enk_routine`; `return &g` is `eok_address_of`. `pick(k)(x)` is a call
  whose callee is a call of type `fp_t`; `auto p = pick(k)` deduces `fp_t`. `(*pick(k))(x)` not looked at (P94 (b) [I]).

## 2. The two models today [R]

"both" = accepted by enum and `int *` elements alike.

| form | result |
|---|---|
| R1/R4: automatic, global (both linkages, with/without init), static local, member (automatic, heap, global, through `->`), element of structures (also nested, global, static, member), `K **` array, `*(t+i)`, typedef'd arrays (3 places), `extern T t[2];` then def, `extern T t[];` then def | both accepted |
| matrix (automatic, global, member, row parameter, call) | both accepted (D1) |
| compound literal array | both accepted (D2) |
| `[i] = v` designator; `extern T t[];` never completed; VLA; `owning` on an array; structure elements' heap predicate (O3) | both refused |
| R5: `reads_range`/`owns_range` over a parameter (also `T p[]`, `p + 1`, struct elements), `p[i]`, `p + i`, `p++`, difference, comparison, decay of local/global/member array to a parameter, `&t[1]`, `&s->tab[1]` to a parameter or local, `c ? a : b` of arrays | both accepted |
| range or `owns` atom naming a global array or a member array in a contract | both refused (M8) |
| counted `calloc`/`malloc` | both refused (M8) |
| R6: quantifier in a contract (two elements, `!t[k]`, `t[k]`, `cerastes_old(t[k])`, copy loop), in a loop invariant (parameter, local, global array) | both accepted |
| quantifier in a `check` | enum accepted, pointer refused (O1) |
| ordering `t[k] < t[0]` under a quantifier | enum accepted, pointer refused (K: refused) |
| quantifier over an array member, a global array in a contract, structure elements | both refused |
| `c ? t[0] : t[1]` | enum refused, pointer accepted (K: accepted since Part A) |
| R7: any `const` array of enum or pointers (local, global, static, typedef'd element), `const` struct array | both refused (S15): the model is the integer one (0075 item 11) |
| `memcpy`/`memset` over a table | both `byte_range` |
| `(void *)`-converting a table at a call | both refused |

A `pure` function with a `K **` parameter that nothing uses is accepted today; used in a quantifier it is refused
("a parameter has a type a contract cannot hold", :24253).

## 3. Plan (encoder; each positive, everything else as today)

1. **Element K** — `array_vtype` (:968): replace the `il_reaches_cell` refusal. An element with `il_fn_depth >= 0` is read by
   `fn_type_of(elem)` (K, `K **`, typedefs); a structure element with cells goes to `vtype_object` as any structure;
   rows recurse. `global_array_vtype` and `struct_info` call it unchanged. `il_fn_depth(array)` stays -1.
2. **K across declarations** — a sibling of `variable_fn_type` that peels array levels of each declaration's own type
   (typedefs of arrays included) and compares the element K (`annotation_mismatch`); global, static, block `extern`.
   Locals: `declared_type` against `type`. Parameters: `fn_type_of` accepts a level-0 array only for a parameter (the
   adjusted pointer: `K *t[]`, `K *t[3]`); row parameters compared the same way.
3. **Initializers** — `array_element_value` (:4632) and `read_array_element` (:18670, all global/static/struct elements):
   for a K element `fn_initial_constant` / `value_as`; so each `f` is a conversion site. Deferred read of globals already
   covers arrays (`vir_holds_cell`).
4. **Folded elements** — `fn_source` gains the kind `element`: the constant's tree, casts peeled, is `eok_subscript` over a
   decayed read-only K table. Read through `folded_const_element` (literal index in range), and the constant must AGREE with
   the cell (same routine's number, or null on "0"), else internal error. Used by `value_as`, `fn_initial_constant`, and
   for the null constants too. `*ct`, `*(ct + 1)`: stay refused. `folded_const_element` builds a K literal, not an integer.
5. **`const` tables** — `const_array_gate` (:932): accept a K element of depth 0; `K **`, structure and matrix elements
   fall to their S15 texts. `encode_read_only_global` (:17268) reads at once, before functions exist: a table of K must be
   deferred to `fn_pending_globals_`. Consequence to pin: a contract read before that point that folds `ct[i]` is refused
   ("cells not read yet").
6. **Gates** — remove the cell refusal and nothing else in `element_base` (:2691), `contract_element_address` (:2070),
   `range_pointee_ok` (:21898), `struct_element_pointee_reason` (:2397), `range_element_reason` (:2425),
   `pointer_pointee_ok` (:3115; `pe->kind == tk_routine` stays, so a range or step over `K *` itself stays refused).
7. **Results** — `result_vtype` (:11458): `is_fn_pointer && reads_fn_parameters`; the `return` compares K (`value_as`).
   Pure, predicate, lemma, ghost and library signatures keep their own refusals.
8. **Quantifiers** — `read_forall_function` (:24183): a parameter after the first with `il_fn_depth > 0` is read by
   `fn_type_of`; depth 0 stays refused. **`fn_designator` must refuse when `cx_.forall` is set** (else `t[k] == inc` is a
   constant that `forall_body_ok` accepts). Ordering and arithmetic are Part A's refusals.
9. **Grants** — `held_fn_types` / `granted_objects` need no change (the array arm and range pointees go live): tests only.
10. **Texts (R11)** — :932, :1011, :2397, :2425, :3120, :6416, :26142, :26724.
11. Unchanged refusals, to pin with their present text: byte copy, conversions of `K **`, list/tree/`owning` payload nodes
    (`il_holds_cell` covers arrays), by-value structure with a table in a function type (same), counted heap, designators,
    VLA, predicates, item 11's list for `const` tables (shared paths; each needs a K pin since K goes through `value_as`
    first).

Estimate of size: 250 to 350 lines in `encode.cpp` without O2.

Asks of the VIR side: in `interface-notes.md`, "asks of edg-backend (report 0)".
