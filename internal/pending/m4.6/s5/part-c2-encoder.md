# Part C2, the encoder's side: `const` arrays (record 0075 item 11; edg-backend-c2d), design only

Written 2026-12-17 against the C1 encoder as built (`src/backend/encode.cpp`, worktree = `frozen/c1`; line numbers below are that file's). Probes: `build/m4.6/s5/edg-backend-c2d/p/*`
run through `frozen/c1/cerastes` with the `silicon_timeout` hook (`run.sh`); nothing built, nothing under `src/` touched. [R] = read in code or output I produced; [I] = inferred.
The VIR side is il-analyst-c2d's `part-c2-vir.md`; section 8 lists what I need of it and what I assumed from `part-c-vir.md` section 5 (reconcile when it lands).

## 0. Outcome, the one finding that shapes the design, and the decisions needed

1. **Everything in the scope sentence is buildable in `encode.cpp` (about 450 lines)** plus the VIR fields of section 8. The three gates become one classifier (section 2); a `const` array of integers or
   characters with a constant bound and a constant initializer is a **local** (ordinary array), a **global** or a **`static` local** (a `Global` with `read_only`, section 3); every other `const` array form is S15 with its own text.
2. **FINDING (not in the plan): the front end folds reads of a `const` array at a constant index.** In C (`--c23`) `int x = K[1];` for `const int K[3] = {1,2,3};` is `dik_constant` 2 whose
   `a_constant::expr` is the written `subscript(array_to_pointer(K), 1)` (probe `p/h6.c.il`: constant@...7858 `expr: ...7570 eok_subscript`, `kind ck_integer`, `integer_value 2`); in C++ only `constexpr` arrays fold
   (`p/h5.cpp.il`: `K[1]` is `dik_constant 2` with `expr` the subscript; `K[i]` stays `dik_expression`; non-`constexpr` `const` arrays do not fold: `h6.cpp.il` `dik_expression` for both) [R]. `constant_value`
   (14827) reads such a constant's written tree under `++cx_.const_depth` (14966), and `element_base` refuses every array element read there ("the value of the variable ... in a constant expression (a mutable
   variable is never one)", 2356 and 2414; the decay 3087). So **without a rule, the most natural program, `return K[1];`, is refused in C**. Section 5.2 is rule E: an element read of a read-only array at a literal
   constant index, reached under `const_depth`, is the literal of the initializer's cell (no memory read, no holder). It is also what makes a local `const` array's folded read work.
3. The cast-away family is already closed by existing rules that do not depend on where the pointer came from (probes `p/b1..b3`, `c1..c6`, section 10): so no new conversion rule is needed.
4. **Decisions for the orchestrator** (all fail closed either way; defaults stated):
   - **D1 `bool` and enumeration elements:** the record says "integers or characters". Default: refuse with its own S15 text and pin (section 2). Cost to accept: about 25 lines in the gate plus the VIR's `v_bool` cell text for the rows; say so and I add them.
   - **D2 `constexpr` arrays (C++; C23 `constexpr` is a front-end error in this EDG, probe `g10.c`: `error #65`):** default **accept** (same gate: a `constexpr` array is a `const`-typed array; `is_const_object` already includes `is_constexpr`, 15933), reads fold under rule E.
     Fallback if you want the smaller surface: refuse with "a `constexpr` array (M8)", two lines, one pin. [I: not probed end to end; nothing can be before the build.]
   - **D3 optional, not in the plan: a `const` array as the source of a byte-range routine** (`memcpy(d, K, n)`). Refused today for a *mutable* global array too (probe `p/d2.c`: tag `byte_range`, "is not a pointer to plain `char` converted to `void *`")
     because the front end folds the decay into a `ck_address` constant that `byte_argument` (20947) peels only for a literal. Default: **not built**; K as source keeps that refusal (a pin names it, home M8). Cost to build: about 25 lines in
     `byte_argument` (peel `is_array_decay_constant(c)` the way the literal branch does) plus tests; it widens a mutable-array refusal too, so it is yours to decide.
   - **D4 `&K[i]` at a constant `i` as a global pointer's initializer** is refused as today for every global array (`&g[k]`: M4.5e2); no decision, listed for the pins.

## 1. What C1 left, as read [R]

- `array_vtype` (831): the one place a local, a member, a row, a compound literal, a computed type and a global's array are typed; its first test is `q = quals(type) | quals(elem)`: volatile and `_Atomic` refused (tag `unsupported_type`), then **any
  `const` refused with the text "(a `const` array of integers or characters: M4.6; any other: S15, decision 0059 item 2)" (852)**. Callers (grep): 746 (row parameter, `DepthSite::RowParam`), 898 (a row, recursive), 1224
  (`array_type_reason`: typedefs and `typeof`), 1277 (`global_array_vtype`, `Static`), 26353 (array compound literal, `Literal`), 34138 (`declaration`, the local, `Local`), 42585 (`struct_info`'s member, `Member`).
- `global_array_vtype` (1256): tests `!mutable_obj || (q & TQ_CONST)` first and returns the text "(... M4.6; ... decision 0063 item 2)" (1267), tag `unsupported_type`. Reached from `global_vtype` (776) from `encode_named_variable` (16056; `mutable_obj = !is_const_object(v)`, 15933).
- `static_local_decl` (18128): **any** `is_const_object(v)` (scalar or array) is refused first with `unsupported_declaration` and the text at 18134 (names M4.6 for the array), before `global_vtype`.
- A rejected const global is `rejected_globals_.insert(v)` (uses are silent); a rejected local is `cx_.rejected_vars`. Same bookkeeping after C2.
- Today's outcomes of the forms (probes `g1..g17`, `h1..h4`, `frozen/c1`): every `const` array in every storage (`const int[3]`, `const char[4]`, typedef'd, 2-D, `int *const[2]`, `bool`, enum, `const volatile`, struct elements,
  `unsigned char`, `long long`, constexpr C++) is `unsupported_type` at its declaration with that one text (a typedef: `unsupported_declaration` at the typedef first); a 2-D one names "a row that this version cannot read";
  `static const` of any kind in a function is `unsupported_declaration` (18134); `const int *K[2]` (an array of pointers *to* const; not a `const` array) is accepted today (`g6.c`: reaches the hook) and stays accepted.
- `read_global_init` (16497) -> `read_array_global_init` (17900-18090: braced list through `collect_array_elems`, `ck_string` through `string_array_elems` 4257, element values through `read_array_element` 17598 and
  `constant_initializer`; the zero rest is implicit: `g->elems` holds the listed prefix); its tail `make_unknown(g)` for external linkage in C++ or C without a constant (18082, 16603, ...). `string_array_elems`
  already applies C1's shared written-literal predicate (`initializer_is_written_literals`, `macro_body_is_literals`) and the `char`/`signed char`/`unsigned char` element test (`edg_array_of_character`, 20822; looks through qualifiers, as `const char *` params show [R: `edg_character_type` on `const char` works for string atoms today]).
- `add_static_local_atoms` (18236) gives **every** `Global` with `owner != nullptr` an implicit `owns(s)` in the owner's and its callers' `requires`/`ensures` (18326, 18339).
- Pointer conversion (24459): the target's pointee is the source's with qualifiers **added** only (`(fq & ~tq) == 0`); every drop of `const` falls through to the generic refusal. `owns`/`owns_range` of a `const` pointee: refused (20414, 20481, 20617). `free` of `const`: refused (31597).

## 2. The three gates, split

One new function, `const_array_gate(a_variable_ptr v /* null for a type only */, a_type_ptr type, ConstSite site) -> ConstGate { bool ok; Diag diag; std::string why; }`, `enum class ConstSite { Local, Global, StaticLocal }`, called by
`declaration` (before `array_vtype`, 34138), by `global_array_vtype` (1256) for a `Global`, and by `static_local_decl` (18128) for a `StaticLocal`. `array_vtype` gets a defaulted `bool const_ok = false`: the three callers above pass `true`
only when the gate said ok; every other caller (746, 898, 1224, 26353, 42585) keeps `false`, so a `const` array stays refused there, with the text keyed on `site` (the table). `ok` is the conjunction of **positive** identifications, each its own test (the first that fails gives the
text, in this order, which is today's order: volatile, `_Atomic`, then const):

| # | test (all must hold) | on failure: tag and text (each ends "..., record 0075 item 11") |
|---|---|---|
| 0 | volatile / `_Atomic` element (existing, first, unchanged) | unchanged: `unsupported_type`, "(a `volatile` element type: M8, ...)" / "(an `_Atomic` ...)" |
| 1 | `skip_typerefs(type)->kind == tk_array`, `written_as_array_declarator(v->type)` (1356: no named typedef, alias, `typeof`, `decltype` on the chain) | `unsupported_type`: "a `const` array reached through a typedef, an alias, `typeof` or `decltype` (S15: write the array declarator)" |
| 2 | not variable-length, not template-dependent, a bound of at least 1 or from the list (`arr.is_vla`, `is_variable_size_array`, `bound_is_zero`, `number_of_elements == 0`) | `unsupported_type`: "a variable-length or zero-length `const` array (M8, decision 0059 items 1 and 2)" (today's tag kept) |
| 3 | one dimension: `skip_typerefs(elem)->kind != tk_array` | "a `const` array of arrays (a matrix; S15, ruling 352)" |
| 4 | element is not a structure/union/class (`is_struct_kind`) | "a `const` array of structures (S15)" |
| 5 | element is not a pointer (also `int *const a[2]`, `const char *const names[]`) | "a `const` array of pointers (S15: its elements would be addresses; `const char *names[] = {...}` is an array of pointers to `const`, not a `const` array)" |
| 6 | element: EDG `tk_integer`, `!enum_type`, `!is_bool_type` (the C1/Part A helpers' style; wide `char*_t` allowed as for non-const arrays: `vtype_object(elem)` ok and `is_int()`) -- **D1 decides bool/enum** | "a `const` array of `bool` or of an enumeration (S15: the elements are integers or characters)" |
| 7 | `v != nullptr` and an initializer: Global/StaticLocal `v->init_kind == initk_static` (a constant `ck_aggregate` or `ck_string`); Local `initk_static` or `initk_dynamic` (a dynamic local list is an ordinary local list: the cells are stores) | `unsupported_declaration`: "a `const` array without an initializer (S15: a `const` array of integers or characters is built from its list or string)" (a local without one keeps today's separate text 34255, "a const local variable without an initializer") |
| 8 | Global/StaticLocal only: not `thread_local`, not weak, not a class member, not a template variable, defined in the unit (these stay `make_global`'s existing texts, 16208ff; the gate does not duplicate them) | existing |

Outcomes by gate (every row: the form, then what happens). Texts for the non-ok cases are the table's; `ok` forms continue into the ordinary path with `read_only` set (global, static local) or none (local).

**Local** (`declaration`, 34138; `array_vtype(v->type, true, true, Local, const_ok)`):
- `const int a[3] = {1,2,3};` `const char s[] = "abc";` `const unsigned char t[4] = {1,2}` (zero rest by `array_initializer` as for any local): **accepted**, an ordinary local array (its VIR Var is writable; the front end's #137 makes any write an error, and every laundering conversion is refused by 24459).
- `const int a[3];` (no initializer): the existing "a const local variable without an initializer" (34255), unchanged text and tag.
- the table's rows 1 to 6: refused, tag `unsupported_type` (array_vtype's), at the declaration; `cx_.rejected_vars`.
- `constexpr` (C++): accepted if D2 default; `static` is the third gate.

**Global** (`encode_named_variable`, 16056, then `global_vtype`, 776, `global_array_vtype`, 1256): the order "const rule before the array rule" stays (0063 item 2): `is_const_object(v)` true for an array -> `const_array_gate(v, v->type, Global)`;
ok -> **`encode_read_only_global(v, c_mode, vt)`** (section 3); not ok -> `reject_type` (tag in the table), `rejected_globals_`. A `const` global that is not an array keeps its named-constant path (unchanged). `extern const int K[3];` with no definition in the unit:
`make_global`'s "a global variable defined in another translation unit (M8)" (16214; today the const text came first).

**`static` local** (`static_local_decl`, 18128): the first test splits: an array type -> `const_array_gate(v, v->type, StaticLocal)` -> ok: continue as the existing body with `global_vtype` through the const path and `make_global(v, vt, cx_.fn)` then `read_only`; not ok: the table's text
with tag `unsupported_declaration` (as today). A **scalar** `static const int k` / `static constexpr`: refused with `unsupported_declaration` and "a `static const` or `static constexpr` local variable that is not an array (a `const` object as a cell: S15, decision 0041 item 2; a `const` array of integers or characters is built, record 0075 item 11)" (pin `static_local_const.c`: tag and line unchanged).

**Text changes with no verdict change** (every one keeps tag and line of its pin; the test-mutator's `rejtexts.py` reads each as a text-only change): the `array_vtype` const text now by site: `RowParam` "a `const` row parameter (S15, ruling 352, decision 0064 item 13)"; `Member` "a `const` array member (S15, decision 0063 item 2)";
`Literal` "a `const` array compound literal (S15, decision 0063 item 12)"; the typedef declaration of a `const` array (`array_type_reason`, 1224, `const_ok` false): row 1's text; any other site: row 1's text.

## 3. The read-only flag: when the encoder sets it, and what else it must do

`vir::Global::read_only` (new, section 8). Set exactly once, in `encode_read_only_global` / `static_local_decl`, **after** `make_global` succeeded and `const_array_gate` said ok for a variable of **integer or character elements, one dimension, a constant bound,
a constant initializer that read_array_global_init accepts**, i.e. `g->read_only = true` is the last statement before the initializer is read, and is cleared by nothing. If the initializer is then refused (`read_global_init` false), the variable is in `rejected_globals_` and nothing names it.
`volatile` and `_Atomic` never reach it (row 0). Consequences the encoder owns:

1. **`make_unknown` is never called on it.** Today's tail (18082) makes the values unknown for external linkage in C++ and for C without a constant: a `const` object cannot be written before `main` (another unit's dynamic initializer writing it is undefined), so its initial values are **always known**
   (C: external linkage with an initializer is known by 0041 item 3; C++: `const` implies internal linkage, and `extern const T K[N] = {...}` is a write of a `const` object elsewhere only by undefined behavior). The tail becomes `if (!g->read_only && ...)`; `resolve_global_inits`' escape propagation (`addr_init_`, 18100ff) can never reach it, because
   **no pointer initializer may name it** (item 4 below). check.cpp backs it: an `Unknown` read-only global is refused (section 8).
2. **No implicit write atom.** `add_static_local_atoms` (18243) skips `g.read_only` (`if (g.owner != nullptr && !g.read_only)`): a read-only static local is held by the VIR's computed holders, never by an `owns(s)` atom (that atom would be a *write* permission that nothing could supply, and would make its function's body vacuous).
3. **No named-global atom**: a written `cerastes_owns(K)` / `reads(K)` of it is refused (section 5.1, row A).
4. **No address escapes into an initializer**: `address_target` (16303; the `g != nullptr` branch at 16327): `if (g->read_only)` -> "the address of a `const` array as the initial value of a global or `static` pointer, or as an element's or a member's (S15, record 0075 item 11: the pointer would be read back from memory, where no holder knows what it points to)" tag `unsupported_expression`.
5. **A pure, predicate or lemma function that names it is refused**: `spec_scan_expr` (18404, wired at 18574 as the traversal's `process_expr`) refuses any `enk_variable` that `global_of` knows ("a pure or predicate function that reads or writes a global variable", decision 0041 item 12). Keep the tag; for a read-only global the
   text becomes "a `pure`, predicate or lemma function that names a read-only block (a `const` array or a string literal: M8, record 0075 item 9)". [I] Whether the traversal descends into a folded constant's `expr` (a `pure` body whose only use is the folded `K[1]`) is not probed (nothing runs before the build): if it does, that folded read is refused too (fail closed); if not,
   rule E gives the literal and the function is accepted, which is also right (a pure function of a constant). Either is sound; the pin `const_array_pure_*` records which, at the first run.
6. `static const` in a recursive function and the **owner**: `Global::owner` stays set (messages "the `static` local `K` of `f`", the holders' closure is the VIR's over call nodes). `Program::entry`'s own static const local is held from `program_start` like every group.

## 4. The initializer's cells

No new reader: C2 reuses `read_array_global_init` (and, for a local, `array_initializer`) unchanged.
- **Braced list**: `collect_array_elems` then `read_array_element` per listed element; each element through `constant_initializer` with its `expr` checked in the prologue as a scalar global's is (0041 item 5); enumerators, `sizeof`, negative values, `'x'`, casts and constant folds as 0063 item 9 and Part A read them
  (the 1,002-element `orig_type` loss: refused as today, 17625). The zero rest is the VIR's (`Global::elems` holds the listed prefix; the global's rows print the quantifier for `[written, N)`; 0063 item 9). In C, `names_object` still refuses "an initializer that names another object" (a `const` array whose list names another `const` array's element is refused in C; in C++ a folded one goes through rule E, which reads that element as its literal).
- **String literal** (`const char K[] = "abc"`, `static const unsigned char u[4] = "ab"`): `string_array_elems` (4257), which is C1's shared predicate already (an ordinary non-raw literal, in a verified file, bytes equal to the front end's; `char`/`signed char`/`unsigned char` elements; longer than the array refused; the terminator is the first zero cell when `length < count`, exact fit has none). A `const char K[N] = "abc"` with `N == 3` is an exact fit (no terminator cell), which is valid C and means `K` is **not** a string: a `strlen(K)` on it is the callee's `str_fz` precondition's failure (`out-of-bounds`), the ordinary array rule; no new row.
- **The value rows are the initializer's**: the same `GlobalLeaf::value` text `program_start` prints today for a mutable global (a negative `char` is `(-87)`; `>= 128` for plain `char`/`signed char` is `b - 256`, as `string_array_elems` computes). For a read-only global the **same text** is what every holder's group prints (section 8): one source, `Global::elems`.
- **Linkage** never makes the values unknown (3.1). **A `const` array with `initk_zero`/`initk_none`** is refused at gate row 7.
- A **local** const array's cells are stores at its declaration, as today (`array_initializer(v, var, ...)`, 34313); nothing else.

## 5. The sites that name the array

### 5.1 One table: every site of `global_of` / `named_global_array` / `decayed_array_variable` and what a read-only global does there (grep: 27 `global_of` calls)

| site (function, line) | what it reads today for a mutable global array | for a **read-only** global (`ag->read_only`) |
|---|---|---|
| `element_base` code branch (2351) | `g[i]`: `ElemAddr(GlobalAddr)`, the bound row against `len`; refuses under `const_depth > addr_const` | **same** outside constant context (a read of `K[i]`, constant or variable index, with the permission and flag rows; the holder's group supplies them). Under constant context: rule E (5.2) else refused with the T-FOLD text |
| contract element read (1758) | `g[e]` in `requires`/`ensures`/`decreases`, `contract_element_finish` | **same** (item 11: "a read of K[i] in an invariant or contract is the same read as code's"); the holder is the VIR's (the annotation names K) |
| decay in code (3085) | `ElemAddr(GlobalAddr, 0)`; refuses under constant context | same; the folded decay (`ck_address`) is read from its `expr` (3476) as for a mutable one |
| argument of a quantifier / `pure` function (13294, 23419; `reject_named_array_in_contract` 1428) | named array in a `check` or loop invariant: `GlobalAddr`; in a contract refused | **same refusals**; the `check`/loop-invariant forms are accepted (the element reads need the group, which the VIR gives; the lowering frames the read-only place as a fixed share, section 8) -- if il-analyst-c2d cannot lower a quantifier over a read-only place, say so and I refuse it ("a `const` array in a quantifier: M8") |
| `sizeof(K)`, `sizeof K / sizeof K[0]` (`named_global_array` 1396, `sizeof_row_operand_ok` 15063) | folded constant; bound checked as written | same; **no node, no holder**; operand unevaluated |
| `old(K[i])`, `cerastes_old(K[0])` (19278, 21975) | `Old(Deref(ElemAddr))`; whole array refused (19284) | same (the value never changes: `old(K[i]) == K[i]`) |
| `&K[i]` in code (27177 path for subscripts via `element_base`) | `ElemAddr(GlobalAddr, i)` | same: a pointer to `const T`; passed to a `reads_range` parameter it lends half of the holder's share |
| **`&K`** (27177: `g->type.is_array()`) | "the address of the array `K`, `&K` (a pointer to an array: M8; ...)" | **new text, S15**: "the address of the `const` array `K`, `&K` (S15, record 0075 item 11: `K` and `&K[i]` are accepted)"; same tag |
| **A: `owns(K)`, `reads(K)`, `cerastes_owns(K)`** (20360: `global_place(a)` then `b_.global_atom`) | an `Atom` on the global (`Owns`/`Reads`) | **refused**: `unsupported_annotation`, "\"owns\" / \"reads\" of the `const` array `K` (a read-only block holds an implicit read atom wherever it is named, record 0075 item 9; an explicit atom on a `const` place: S15)"; the check `g->read_only` stands in `global_place`'s caller, not in `global_place` (other callers use it to *recognise* the place) |
| invariant atoms (21686) | any global in a loop invariant refused | unchanged (refused; K's group is carried by the loop anyway) |
| store: assignment lhs (36579), `K[i] = x`, `++`, `+=` | `Store` through `GlobalAddr` | **never reached**: the front end's #137 (probe `c3.c`); `lvalue_var`/`assign_place` also refuse a `const_cast` lvalue ("an assignment to anything but a local variable", probe `c1.cpp`); backstop: check.cpp (section 8) |
| pointer-valued uses: `const T *p = K;`, `f(K)`, `return K;`, `p == K` | decay to `ElemAddr(GlobalAddr,0)`; conversion `T*` to `const T*` only adds a qualifier | the decay's type is already `const T *`; a drop is refused (24459). A pointer local tied to K by an initializer is a string-root candidate (5.3) |
| `address_target` (global pointer initializers, 16303) | `int *gp = g;` accepted (decay) | **refused** (3.4) |
| `named_.count(gv)` (27177) | const scalar's `&k`: S15 | unchanged (scalars) |
| `spec_scan_expr` (18405) | refuses any global in a pure/predicate function | text for a read-only global (3.5) |
| `static_local_decl` + `add_static_local_atoms` | implicit `owns` | skipped (3.2) |
| `check_array_type_bound` / `check_array_bound` | bound as written is a prologue constant | same, for local, global and static local |

### 5.2 Rule E: a folded read of a read-only element is the literal of its initializer cell (the finding, section 0.2)

Where: the value read of `K[idx]` -- the callers of `element_base` that build `Deref(ElemAddr(base, ix))` for a *subscript* node (and only that form; `*K`, `*(K + 1)` under `const_depth` stay refused with the T-FOLD text) -- when
`cx_.const_depth > cx_.addr_const`. Positive identification, all of:
(1) the subscript node's base peels to `array_to_pointer(enk_variable v)` with `v` a **read-only global** (`global_of(v)->read_only`, its initializer already read: `read_only_ready_` set, else an internal error) **or a local `const` array** the encoder registered at its declaration (`Ctx::const_cells`, below);
(2) the index, after `peel_generated_conversions`, is an `enk_constant` `ck_integer` of non-pointer type, value `0 <= c < N` (a constant outside is the front end's #175, already an error);
(3) the cell `c` is listed (`c < g->elems.size()`: its text is `elems[c].value`) or in the zero rest (text `"0"`), and its element type's value is an integer (not an `Addr` or unknown leaf: a read-only array has only `Value` leaves; check.cpp backs this).
Result: `value_literal(elem, text, pos)` -- an ordinary literal `Expr`, **no `GlobalAddr` node, no permission or flag row, no holder.** Anything else under `const_depth` (a non-literal index, a `Deref` form, an array whose initializer is not static) is refused with
T-FOLD: `unsupported_expression`, "an element of a `const` array in a constant expression whose index is not a literal constant, or a pointer form of one (the front end folded it: M8, record 0075 item 11)". The value is the *initializer's*, so it needs no comparison with EDG's `integer_value`; the existing
guard (`x->type != t.t`, 14972) and `maybe_perturb` apply to the literal as to any.
Local const arrays: at the declaration (34313) a `const` local array registers `Ctx::const_cells[v] = {elem type, N, texts of the listed prefix}` from the same `ArrElem` list `array_initializer` builds (`elems[k].text`); only when `v->init_kind == initk_static`. A folded read of a local with a dynamic list is refused (T-FOLD). Soundness of using the initializer for a local: a `goto` or `case` past the
declaration is refused already (38168, 39003), so the folded use is after the initialization, and nothing can change the cell (the front end refuses a write, 24459 refuses the laundering casts, `owns_range` of a `const` pointee is refused).
Why not read the cell instead (`const_depth` relaxed): a constant context (a bound, `static_assert`, a global initializer, a `case` label) has no heap to read; the literal is correct there and cheaper everywhere.
Pins: C `int x = K[1]` global, static local and local; C++ `constexpr` (D2); `static_assert(K[2] == 3)` (C++ `constexpr`); a bound `int a[K[1]]` (C++ `constexpr`); must-fail twins: `K[1]` with a wrong asserted value fails `check`; `*(K + 1)` in C refused T-FOLD.

### 5.3 Decay for a read range or a string parameter

- **Read range** (`int sum(const int *p, int n) requires reads_range(p, n)` called with `sum(K, 4)`): the argument is the folded decay constant (`ck_address`, offset 0) read from its `expr` as for a mutable global (13294, 3085) -> `ElemAddr(GlobalAddr(K), 0)`; the callee's `reads_range` is exhaled from the holder's `write / 2` share by the existing lend (half of the minimum of the first cell's permissions): no encoder change.
  `sum(&K[1], 2)`: `ElemAddr(GlobalAddr, 1)`, the callee's range `[1, 3)` inside the array; the row `offset + count <= len` as for any array.
- **String parameter** (`strlen(K)` with `const char K[] = "abc"`): `string_shape` (21456) reaches the existing branch `a->kind == ElemAddr && base->kind == GlobalAddr && base->global->type.is_array()` (21582) and returns `StrRoot::Array`, `root = GlobalAddr`. **No encoder change is needed for the root.** What differs is only the *share* the holder has (`write / 2`): the
  lowering's wildcard read row and lend work on "what the holder holds" (part-c-vir 2.5: "a call lends half of the minimum of the first cell's permissions of what the holder holds"), so it lends `write / 4`. If il-analyst-c2d prefers a distinct root kind (`StrRoot::ReadOnlyArray`, which `part-c-encoder.md` 7.4 proposed) I add it in the same branch, tested on `base->global->read_only` first: 6 lines; I have no need of it.
  A pointer local tied to K (`const char *p = K; strlen(p)`) is item 6 (iv)'s existing tie (`initializer` 34404): `StrRoot::Array` through `cx_.str_roots`; unchanged. `element_ok` compares VIR types, which ignore qualifiers (`const char` = `char`): a `const char *` parameter and `K` agree.
- **Not an argument for an `owns` / `owns_string` parameter**: the front end refuses the qualifier drop (#144/#167, probes `b1`, `b2`); the string atom of a `char *` parameter has no `const` to receive K.

## 6. Every refusal, with its text (all end with ", record 0075 item 11" unless the record named is another; S15 = `internal/notes/s15.md`)

| form | tag | text (core) | pin |
|---|---|---|---|
| `const` array of arrays, of structures, of pointers, of `bool`/enum (D1), through a typedef/alias/`typeof`/`decltype`, with no initializer, a variable-length or zero-length one | `unsupported_type` (declaration: `unsupported_declaration` for "no initializer" and static local) | section 2's table | one file per row (S15 pins) |
| `const` row parameter (`const int a[][3]`, `const int (*a)[3]`, `const row *a`) | `unsupported_type` (unchanged) | "a `const` row parameter (S15, ruling 352, decision 0064 item 13)" | `array_rows_reject_const.c` keeps lines and tag; text only |
| `const` array member; `const` array compound literal | unchanged tags (`unsupported_declaration` member, `unsupported_expression` literal) | S15 texts of section 2 | `struct_array_reject_members.c` L26; `array_literal_reject_const.c`: text only |
| `static const` / `static constexpr` scalar local | `unsupported_declaration` (unchanged) | 2's static-local text | `static_local_const.c` |
| `const` struct local / global (`const struct S k`) | unchanged | unchanged ("const objects: S15, decision 0043 item 2/8") | `reject_struct_*_const.c` |
| `&K` of a read-only global | `unsupported_expression` | 5.1 | new |
| `owns(K)` / `reads(K)` / `cerastes_owns(K)` | `unsupported_annotation` | 5.1 row A | new |
| `K` (decay) or `&K[i]` as the initial value of a global/`static` pointer, an element or a member | `unsupported_expression` | 3.4 | new (4 forms) |
| `K` in a `pure` / predicate / lemma | `unsupported_expression` | 3.5 | new |
| a folded read under constant context that rule E does not cover | `unsupported_expression` | T-FOLD (5.2) | new (2 forms) |
| `memcpy(d, K, n)` (D3 default) | `byte_range` (unchanged) | unchanged | new pin naming M8 |
| a write: `K[i] = x`, `K[i]++`, `memset(K, ...)`, `strcpy(K, ...)` | front end (#137 / #167 / #144) | not ours | new twins (the verified twin reads) |
| cast away `const`: `(int *)K`, `const_cast<int *>(K)`, `(char *)K`, `(uintptr_t)K` and back, `const_cast<int &>(K[0]) = 5` | `unsupported_expression` | existing "a conversion to or from a pointer type" / "an assignment to anything but a local variable" | new pins (the probes `b3`, `c1`, `c2`, `c4` are their bodies) |
| `free((void *)K)`, `owns_range` on a `const` pointee, `owning` on K | existing texts (31597, 20617, 25373) | unchanged | new pins |

## 7. `string_shape` and `byte_argument`

- `string_shape` (21456): as 5.3, **no change**: the `GlobalAddr` branch (21582) already returns `StrRoot::Array` for a read-only global's decay, and the lowering reads `Global::read_only` off `root->global` if it needs it. (If a distinct root is wanted, 6 lines: test `base->global->read_only` first in that branch and return the new kind.)
- `byte_argument` (20947): D3. If built: after the literal peel (20955), `else if (arg is enk_constant && ck_address && is_array_decay_constant(c) && c->expr/local_expr_ref) arg = peel_value(expr_node_from_constant(c))`, then the existing `eok_cast`, `byte_char_pointer` (plain `char` only, so `const unsigned char K[]` is refused: M8) and qualifier tests (`const` source for a `const void *` parameter only: the existing drop test makes `memcpy(K, ...)` impossible; `memcpy(d, K, n)` has `K` as the `const void *` source and **no** write).
  Without D3 the form keeps the refusal of probe `d2.c`.

## 8. What the VIR needs (to agree with `part-c2-vir.md`; assumed from `part-c-vir.md` section 5)

N1 `Global::read_only` (bool, default false), plain data the encoder sets (3). N2 `check_program` backstops, each an internal-error-class refusal: a `Store`, `StoreE`, `ArrayZero`, `ArrayCopy` or `AssignE` whose destination root is a `GlobalAddr` of a read-only global (or an `ElemAddr` over one); an `Atom` (`Owns`, `Reads`, a range atom) whose base root is one;
a read-only `Global` whose `init_kind` is not `Known`/`Value` leaves only (no `Unknown`, no `Addr`, no pointer or struct element); `read_only` with a non-array type or an element that is not an integer; `GlobalAddr(read_only)` in a `pure` function, predicate, lemma (a `pure`/lemma/predicate holds nothing, item 9). N3 `literal_holders` generalized to read-only blocks:
the set a function names = the `LiteralAddr` nodes and the `GlobalAddr(g)` nodes with `g->read_only`, **anywhere in the function: body statements and its contract clauses and loop clauses** (item 9: "body or annotations"), dead code included; closure over `Call` nodes; the entry holds all; a bodyless, `pure`, predicate, lemma function holds none.
**Rule E leaves no node, so a function that reads only folded constants holds nothing** (a function using both holds exactly what its remaining nodes name). N4 the group of a read-only global in `program_start`, in each holder's `requires`/`ensures` and in each loop it carries: today's array rows of that global (`array_start_rows`, the quantified `v_T` and `d_T` over `[0, N)`, the flags, the value rows with the zero-rest quantifier, `acc(lvloc(GB_g()).lv)`) with **`write / 2`** in the three permission rows; the global facts row (`len(GB_g()) == N && lvloc(GB_g()) == loc(GB_g(), -2)`) stays in the global-facts clause as now; **no ghost amount, no `Perm` formal, no atom** (3.2).
N5 `__wf`: a method of a function whose **contract** names K (`requires K[i] > 0`) is checked by `f__wf`, which reads K's cells: it must get the group (`part-c-vir.md` 2 says `__wf` gets no literal row *because a contract cannot name a literal*; a contract can name K, so this differs). N6 the `StrRoot::Array` call over a `GlobalAddr` of a read-only global (5.3), no new root unless you want one. N7 the lint: one group per read-only global in `program_start` (a duplicate would hold two `write / 2` = a full write permission and could make main write: the share is **exactly** `write / 2`, once), holders' rows byte-identical to `program_start`'s of the same global, no `owns` atom on it, loops carry whole groups, closure over calls (R2/R3 of part-c-vir 4 with a block kind).
N8 message: a failing store whose root is a read-only global: "writes to a `const` array: no program may write one (record 0075 item 11)" (a store through a pointer elsewhere gets the existing text plus the suffix part-c-vir 2.8 adds for literals, "or a read-only block").

## 9. The pins of F3 and the new tests, by rule

**Existing pins that change** (the others of `f3-const-array-files.txt` keep every `expect:` line and, with section 2's site-keyed texts, change text only where listed):
- `tests/memory/negative/array_reject_const_array.c` (a local `const int a[3] = {1,2,3};`, `rejected unsupported_type @ L10`): **lifted** (record 0075 item 11 (a)); it becomes a verifying twin pair `const_array_local_*` (the test-mutator deletes the file with `rm`; the orchestrator's word per question 580 / F3). By rule: "a `const` array that is local".
- `tests/memory/negative/global_array_reject_qualifiers.c`: **the `const` line only** (L11 `const int table[3] = {1, 2, 3};`) is lifted: its `expect:` row is removed and the line becomes a valid declaration (a comment says "lifted by C2: tests/memory/const_array_global_*"); L12 (volatile) and L13 (`_Atomic`) keep tag and line.
- `static_local_const.c` (scalar `static const int k = 9`): same tag and line, text changes (section 2): it is **not** the "array case of a `static const` pin": there is no existing `static const` *array* pin; the test-mutator adds `const_array_static_local_*` for the array case.
- Text only (tag and line unchanged): `array_rows_reject_const.c` (three lines), `array_literal_reject_const.c`, `struct_array_reject_members.c` L26, `static_local_const.c`; the 17-file list's other 11 files are `const T *` parameters, or front-end-only goldens and range-for tests, and do not reach these gates [R: `grep` of each `const` line, section 1].
- Not changed: every other existing pin's tag, line or text (anything else changing is a STOP).

**New tests (each rule: one must-verify, one must-fail):**
1. local: read at constant and variable index, `sum` over it as a `reads_range`, as a string (`strlen`), `sizeof`; twin: a wrong `check` value; refusals: matrix, array of pointers, array of structures, bool/enum (D1), typedef'd.
2. global and static local, C and C++: braced list with zero rest; `[] = {...}`; string initializer (exact fit, shorter, macro of the program, `__FILE__` refused by Part A's text); negative and `>= 128` values; enumerators and `sizeof` in the list; `unsigned char`/`long long`; read at constant (rule E) and variable index; in a contract and a loop invariant; three calls deep (holders); a function never called; no `main`; a recursive function with a `static const` local; two read-only blocks plus a literal in one function; `main` holding both.
3. the write family (must-fail each): `K[0] = 1`-style forms are front-end errors; cast-away forms; `memset`/`strcpy`/`memcpy` into K (front end or `byte_range`); a callee's `owns_range` on the decayed pointer (refused); `owns(K)`/`reads(K)`; `&K`; K as a pointer global's initializer; K in a `pure` function.
4. rule E: section 5.2's list.
5. `rejtexts` check: only the texts of section 2's last paragraph change; no verdict outside the lifted forms.

## 10. Soundness: where each Audit C2 attack stops, and what is [I]

| attack (part-c2-common) | blocked by |
|---|---|
| a store, atom or `owns` on a read-only block via a cast away of `const`, a pointer local tied to the array, a callee's `owns_range` on the decayed pointer, `memcpy`/`memset`/`strcpy` into it | 1 front end: assignment to a `const` lvalue #137, implicit qualifier drops #144/#167 (probes `b1`, `b2`, `c3`) [R]; 2 encoder: explicit and `const_cast` pointer conversions (24459), `const_cast<T&>` store (`c1.cpp`), `uintptr_t` round trip (`c4.c`), `free` (`c5.c`), `owns_range` of a `const` pointee (`c1.cpp`) all refused [R]; 3 check.cpp N2 backstop (the VIR can never hold a store whose root is a read-only global) [I]; 4 Viper: the cells are held at `write / 2` everywhere, a store's `perm == write` row is unprovable in every model, and `main` holds exactly one group (N7) [I]; no `owns` atom exists for it (3.2, 5.1 row A) |
| `write / 2` against a literal group and another read-only block, under every aliasing assumption | two read-only `GB_` blocks are `unique` functions of the `Block` domain, distinct; a literal group is `write / (L + 1)` of a block the facts say nothing about: if Silicon takes a literal's block to be a read-only block's, the sum at a cell is `write / 2 + write / (L + 1) <= write` for every `L >= 1`, which is allowed (no contradiction) and still not provably `write` (the quantified chunks of different receivers are not summed unless their receivers are provably equal) [I: part-c-vir 2.3, `c1_overlap.vpr`; the il-analyst's fixture is the evidence]. In reality the objects are distinct. |
| the value rows against the initializer (zero rest, string terminator and fit, negative or `>= 128`, enumerator, `sizeof`) | one source (`Global::elems`) for `program_start`, every holder group and rule E's literal (4); `string_array_elems` unchanged and audited (Part A); a short list leaves a quantifier row for the rest (0063 item 9) |
| a holder edge | VIR closure over call nodes + contract/loop names (N3); a missed edge is `permission` at the call, never a proof |
| `program_start` vacuity | N7: one group per global, exactly `write / 2`, facts as now; `assert false` after `program_start` in a fixture (il-analyst) |
| a `static const` local in a recursive function | 3.2/3.6 + N3: no implicit atom; the group is exhaled and returned at each call |
| a folded read of K returning a value that is not the cell's (rule E) | the literal is the initializer's cell; the same `elems` as the rows; a constant index outside `[0, N)` is a front-end error; a local registers its cells only from `initk_static` |
| two `const` globals with equal names in C++ namespaces; templates instantiating a `static const` local | `Global` per `a_variable_ptr`; names `GB_<fn>__<name>__<id>` |

## 11. Size and order of the build (all in `src/backend/encode.cpp` unless stated; about 450 lines)

| piece | lines |
|---|---|
| `const_array_gate`, `ConstSite`, texts, `array_vtype` `const_ok` + site-keyed texts | 130 |
| `encode_read_only_global`, `global_array_vtype`/`static_local_decl` splits, `read_only` set, `make_unknown` guard, `add_static_local_atoms` skip, `address_target` refusal, `spec_scan_expr` text | 110 |
| rule E (`const_element_literal`, `Ctx::const_cells`, `read_only_ready_`, T-FOLD) | 90 |
| site refusals: `&K`, `owns`/`reads` of K (5.1 row A), the byte-range source text (D3 off) | 40 |
| local declaration: registering cells, the `declaration` call | 30 |
| format, comments, record text | 50 |

Order, after the VIR's `Global::read_only` and check.cpp are in (the il-analyst's types are needed to compile): (1) the gate and every refusal (hook probes only: no Silicon), including the text-only changes, with `rejections.py --base` and `rejtexts.py` against `frozen/c1`; (2) global and static-local read-only globals,
their initializer cells, `program_start`'s rows and holders (needs the lowering) with `regen_vpr.py` against `frozen/c1/vpr` (every existing program identical: C2 prints rows only for a program with a read-only global); (3) rule E (hook probes first); (4) the local declaration; (5) Silicon over the new `const_array_*` tests; (6) Audit C2.
The Viper of an existing program must not change: no new row is printed unless a read-only global exists (N4), and the gate's only effect on existing programs is the text of refusals.

## 12. Facts for the record text (item 11 as it stands is enough; additions I would make)

(a) `constexpr` arrays follow `const` (D2). (b) A folded constant-index read of a `const` array is its initializer's cell (rule E); a pointer form (`*(K + 1)`) under a folded constant is refused. (c) `static const` scalars stay S15; `static const` arrays are built.
(d) `owns`, `reads` and `&K` of a read-only block are refused (S15); the implicit atom (item 9) is the only atom. (e) A `pure`, predicate or lemma function that names K (also through a folded `K[1]`) is refused (M8, item 9).
