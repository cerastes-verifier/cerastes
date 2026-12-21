<!-- The planning of M4.7 (2026-12-21). A read-only survey: arrays of pointers, `const` arrays, enumerations, quantifiers, the callee expression. Tree: cerastes `main` at `6e27aaf7`, the fork at `f60b5cabed`. Nothing was built or run. Kept as the agent wrote it, for the briefings (`.claude/plans/m4-7-function-pointers.md`, section 0). -->

# Survey: pointer-element arrays and enumerations as precedents for M4.7

Line numbers are main at `6e27aaf7`. Nothing was built or run. "enc" = `src/backend/encode.cpp`, "low" = `src/vir/lower.cpp`, "chk" = `src/vir/check.cpp`, "lint" = `scripts/lint_viper.py`.

**Main result:** arrays of object pointers are already accepted almost everywhere, not only for `argv`. The exceptions are `const` arrays and counted `malloc`. The enumeration machinery (an `IntType` carrying its own `lo`/`hi`) fits a "0..N id" kind almost unchanged in lowering. The cost is in the refusals, the lint, and typedef identity.

## 1. Element types per storage

The shared gate is `array_vtype` (enc:941-1095), and its final test is `vtype_object(elem)` (enc:1077). The refusal reads "(an element type that is not a bool, an integer, an enumeration or a pointer to an object type)" (enc:1089). The backstop is `array_local_type` (chk:1610): `e.is_ptr() ? accepted_pointer(e) : scalar_type(e)`.

| Storage | Object-pointer elements | Evidence |
|---|---|---|
| automatic local | yes | 0059 items 1-2; `array_type_ptr.c`, `array_type_ptr_ptr.c`, `array_type_struct_ptr.c`, `array_loop_ptr_elem.c` |
| global, `static` local | yes | `global_array_vtype` (enc:1377); `global_array_values.c:16` `static int *ptrs[2] = {&x, 0};` |
| structure member | yes | `struct_info` (enc:43720); `struct_array_ptr_elems_owns.c`, `struct_pointer_array_member.c` |
| range atom pointee (`int **p`) | yes | `range_pointee_ok` (enc:21365) accepts bool, int, ptr, struct, array; `forall_pointer_elements.c` |
| `malloc(n * sizeof(T *))` | **no** | enc:32111 "a counted allocation of pointers (a heap array of owning pointers: M4.8, decision 0065 item 1)"; `unsupported_expression`, pin `reject_malloc_count_pointer.c` |
| `const` array | **no** | `const_array_gate`, enc:918 "a `const` array of pointers (S15: its elements would be addresses…)"; `unsupported_type`, pin `const_array_reject_pointer_elem.c` |
| `owning` on an array | **no** | M4.8; pin `array_reject_owning_array.c` |

Counted heap blocks take only integers and characters. `bool` and enumerations are refused too (enc:32121).

Function pointers today:
- As a type they fail in `vtype`'s `tk_pointer` case (enc:6334-6354): "a pointer to a type other than bool, an integer, an enumeration or a verified struct". That is `unsupported_type`; pins `reject_function_pointer.c`, `range_reject_function_pointer.c`.
- Members have their own text, enc:43781 ("function pointers come with M4.7"), `unsupported_declaration`; pin `reject_struct_function_pointer_member.c`.
- Arithmetic is refused by `pointer_pointee_ok` (enc:3052, "on a function pointer (M8…)").

**Trap [inferred]:** `vtype` strips typedefs first (`skip_typerefs`). A contract attached to the typedef must be read from the unstripped type. `array_vtype` does pass `elem` unstripped to `vtype_object`.

## 2. `argv`

- **Type:** an ordinary `Ptr(Ptr(Int 8 signed))`; cells are `v_ptr_schar`/`d_ptr_schar`.
- **Atom:** one synthetic clause `reads_range(argv, argc + 1)` (`Builder::give_entry_args`; enc:6764-6767), flagged `Clause::entry_args`. The form is checked at chk:2335-2375 and low:2142.
- **Facts:** `argv_start_rows` (low:2153-2185) gives 13 rows:
  - `argc`'s range and `0 <= argc`
  - `argv != null`, WF, and the length bound
  - value and flag permissions at `write/2`, flags, and per-element WF
  - liveness, and `argv[argc] == NULL`
  - every `argv[i]` below `argc` non-null, and `ARGV_LIVE(block_of(argv[k]))`
- **Read:** the ordinary `subscript_read` → `ElemAddr` → `Deref`.

General: the range atom over pointer elements, the cells, and WF as "range". Special to `main`: the synthetic clause, the rows, and `ARGV_LIVE`. The last exists because using a loaded object pointer demands liveness, `perm(lvloc(block_of(t)).lv) > none` (`ptr_use`, low:7497). An integer-backed function value never reaches `ptr_use` [inferred], so it needs no such device.

## 3. Initializers

**Locals:** `array_initializer` (enc:4614 ff.) runs `collect_array_elems` → `array_element_value` → `element_store`.
- Partial lists set `var->zero_filled`, which calls the trusted `zero_arr_<t>` (low:1720; every element 0/false/null, every flag set).
- C evaluates dynamic elements into temporaries first. Two dynamic elements, one with an effect, are `unsequenced_calls`.
- The element's type must equal the array's (enc:4585).

**Globals:** `read_array_global_init` → `read_array_element` (enc:18332) fills `GlobalLeaf` with Value, Null, Addr or Unknown. The rest is Zero.
- `array_start_rows` (low:2457) emits these as `ensures` of `program_start`: two permission quantifiers, flags, one conjunct per listed element, one quantifier for the zero rest, liveness.
- Unknown values (C++ external linkage, C tentative definitions; `make_unknown`) get only the range quantifier.
- Designators are refused.

**A function element needs [inferred]:**
- A branch in `read_array_element` before `et.is_ptr()` (enc:18366). The `ck_address` case calls `address_target`, which refuses `abk_routine`: "the address of a function (M4.7)" (enc:17034).
- A leaf `kind = Value, value = <id>`. `literal_of` and the row builders then work as they are, and null as 0 matches the zero fill.
- A null-constant case for this kind, since that is currently inside the `is_ptr` branch.
- A path for locals: `constant_initializer`/`address_constant` for `f`, and `enk_routine` in `expr_node`.

## 4. `const` arrays (0075 item 11)

- **Elements:** plain integers and characters only. `bool`, enumeration, pointer, structure and row are refused (enc:907-922), and again at `ro_k1` (chk:10078) and `is_known_scalar_elems` (low:13563).
- **Model:** a local is an ordinary array. A global or `static` local is a `GB_` block with `Global::read_only`; `LIT_` blocks are for string literals only.
- **Permissions:** `program_start` gives `write/2`. Every function that names it, or calls one that does, holds the same rows as an implicit group (`read_only_group_rows`, low:13536).
- **Symbolic `K[i]`:** per-index ground value rows only, with no quantified value fact, no function and no range row. The solver splits on `i`. `const_array_table.c` pins this for 8 cells; 0075's facts table reports 2.5 s, and 256 cells about 25 s. In C, a literal `K[1]` is folded to the literal by `folded_const_element` (enc:3481).

**Would `static handler_t *const table[] = {f, g}` fit?** Yes, if the kind is `Type::Int`: values are known literals and `make_unknown` is never applied. Edits: the gate, `ro_k1`, `is_known_scalar_elems`, and possibly `folded_const_element`.

Item 11 also refuses `K[i]` under `old`, in quantifiers, in measures and as a `pure` argument.

A mutable table is weaker. Through `reads(table)` a callee learns only the range plus its contract. A `const` table's holders get the values.

## 5. Element ranges

Yes, it is a separate quantified conjunct. `atom` builds it (low:12843) with `range_quant` (low:6120) and `element_range` (low:6182). Emitted (`scripts/testdata/part_c/e2c3b1_reads_ok.vpr:48`, offset shortened):

```
requires forall k: Int :: { loc(block_of(p), k) }
  (lo <= k && k < lo + n) ==>
  (-2147483648 <= loc(block_of(p), k).v_int && loc(block_of(p), k).v_int <= 2147483647)
```

The trigger is the slot `loc(block_of(p), k)`. Pointer elements get WF; `bool` gets none.

`element_range`, `leaf_range` (low:9219), `cell_range` (low:11488) and `cell_range_inv` (low:32646) all go through `range_check`/`range_obligation` → `dec::range_of` (`dec.h:132`). That returns `lo`/`hi` **only if `is_enum`**. So 0..N works unchanged once `range_of` covers the new flag.

N must be final before lowering. `Program::enum_type` (vir.cpp:786) copies the bounds into a `const IntType`, so a late N needs a setter [inferred].

## 6. Enumerations: every place they differ

**Representation:** `Type::Int` with a non-interned `IntType{is_enum, is_scoped, lo, hi}` (vir.h:55-67), created by `enum_info` (enc:43042). Identity is pointer equality (vir.h:183).

- **`ltype`:** no distinction, `Int` (low:195).
- **`cell_suffix`:** `enum_<n>_<name>`, numbered on first use (low:3682). `fkey`: `enum@<ptr>` (low:15624).
- **Conversion in:** always a `conversion` obligation against `lo..hi` (low:17932).
- **Lowering guards:** bitwise (low:17622, 17885); string and sequence elements (low:12853, 16820, 28435); the `pure` result-range fact is **omitted** for enumerations (low:35366, 35703).
- **vir.cpp:** 15 (`view_name`), 726 (`seq_of`), 2040 and 2071 (compound operations).
- **chk, main refusals:** unary (7444), `bool_to_int` (8120), index and offset (8378, 8429, 8440), arithmetic/shift/bitwise (9386), range count and offset (4692, 4758), bound variable (5923), named-constant value (4061).
- **enc, main refusals:** arithmetic (19633), comparison (19823), unary (29431), `?:` (29479), index (2164, 2448, 3457), counts (20949, 21539), quantified variable (23744), conversions (25388, 25400), compound and `++` (37828-37891), switch (40015, 40060), zero fill without 0 (4693, 4901, 5070, 18805, 35615, 37193-37259).
- **Lint, keyed on the prefix `enum_`** (accepts any `lo <= 0 <= hi`): 1754, 4825, 5694, 6204, 8749, 8772, 11697, 14096; unit-wide consistency at 17305. A new prefix would fall to "a standard range" and be refused, so these need edits.

**Two holes for a function kind:**
- `check_program` **accepts ordering** (`<`, `<=`, …) when both sides are one integer type, enumerations included (`a != b` is its only test). The encoder accepts it too (0019 item 10). It needs its own refusal in both.
- Conversions to and from integers are accepted for enumerations and must be refused here.

Equality needs `a == b` in type and lowers to integer `==`.

If you reuse `is_enum = true`, most refusals come free, with messages that say "enumeration". A separate flag gives better text but every site above must be revisited.

## 7. Quantifiers and `pure` functions

- **0061 item 3:** the bound variable is an integer type "other than `bool` and the enumerations"; every other parameter is "a `bool`, an integer, an enumeration, or a pointer to one of those or to a pointer". The code tests the innermost pointee with `is_bool() || is_int()` (enc:23744-23765).
- **0062 item 3:** a read `pure` function returns `bool`, an integer or an enumeration (enc:12907), or a sequence (0074). A pointer result is M8. Parameters follow the same rule.
- **Pointer elements:** `a[k] == NULL` is **accepted in contracts** (`forall_pointer_elements.c`). In a `check` it is refused: "a quantifier in a `check` over pointer elements … the check's rows read integers and booleans; M8" (chk:5664; enc:23880; question 259). A `pure` application over `T **` is refused in a `check` or loop invariant (enc:13870).

An `Int`-backed kind passes the leaf tests and avoids the `is_ptr` refusals [inferred]. The bound-variable test must exclude it.

## 8. The callee expression

- **`call()`** (enc:25437) takes `direct_callee`, which needs operand 0 to be `enk_routine` (`il_query.cpp:37`). Otherwise: "a call that does not name a function (through a pointer, or a member)".
- **Readers**, all reached from `expr()` (enc:19514) → `operation()` (enc:29359):
  - `a[i]`: `subscript_read` (enc:3553) → `subscript_address` (2693) → `b_.deref`
  - `s->f`, `s.f`: `member_read` (enc:27914) → `place_address` (27653) → `b_.deref`
  - `*p`: `indirect_read` (enc:28148)
  - in contracts: `contract_element_address` (1852) and `contract_member_read` (27881)

  So `expr(ops[0])` reads the callee with the same code. `member_read` refuses a node marked `is_lvalue`.
- **IL gap:** I found no recorded probe of an indirect call. Whether operand 0 is the pointer value or an `eok_indirect` over it needs a Step 0 probe, for `fp(x)`, `(*fp)(x)`, `table[i](x)` and `s->cb(x)`.
- **Sequencing:** no rule names the callee position.
  - 0021's context says there is "a sequence point after the evaluation of the function designator and the arguments, before the call".
  - 0020 item 4 makes "the arguments of a call among themselves" unsequenced; the code is chk:12493-12512.
  - 0039 item 2 leaves a read that is an argument of the memory call inline.

  Passing the callee value as an **extra argument** of a dispatcher `Call` inherits all three: `table[i++](i)` becomes `unsequenced_modification`, and the read happens before the call [inferred].
- **`e->callee`:** many walkers assume it is a non-null `Function*` (e.g. low:15898, 24661, 25467). A dispatcher modelled as a real `Function` fits; a null callee would be skipped silently.
