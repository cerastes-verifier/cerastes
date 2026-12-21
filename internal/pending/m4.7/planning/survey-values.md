<!-- The planning of M4.7 (2026-12-21). A read-only survey: how value kinds are plumbed (types, sorts, typing facts, comparisons, parameters, locals). Tree: cerastes `main` at `6e27aaf7`, the fork at `f60b5cabed`. Nothing was built or run. Kept as the agent wrote it, for the briefings (`.claude/plans/m4-7-function-pointers.md`, section 0). -->

# How VIR value kinds are plumbed today, for the function-pointer milestone

Read-only survey. The tree is clean except for `internal/handoff.md`. Short paths: `vir.h`, `check.cpp`, `lower.cpp` are in `src/vir/`; `encode.cpp` is in `src/backend/`.

**Two traps to know first**
- `cerastes_seq(T)` is itself a C function-pointer type, `T (*)(struct cerastes_seq_tag_ *)`. `seq_shape` (encode.cpp:5956-6033) recognises it. Every reader of function pointers must test `seq_shape`/`is_seq_typed` first. The comment at 5949 says "Any other pointer to a function stays what it was".
- `ltype()` falls through to `Int` for unknown kinds (lower.cpp:199-207). Many other type dispatches end in `*t.int_type`, a null dereference for a new kind.

## 1. Value types
`vir::Type::Kind` is `Void, Bool, Int, Ptr, Struct, Array, Seq` (vir.h:89-100). `operator==` is at 158-189. It ends in `if (kind != Int) return true`, so a new kind needs its own comparison line.

| VIR kind | Viper sort (`ltype`, lower.cpp:199) |
|---|---|
| Int, enum | `Int`; the range is always a separate fact |
| Bool | `Bool` |
| Ptr | `Ref`, not a pointer domain |
| Struct | `Ref` of the slot; by value it is one variable per leaf (`param_vars`, 33323) |
| Seq | `Seq[Int]` |

- **Sort enum:** `low::LType {Int, Bool, Ref, Perm, SeqInt}` (lowered.h:51-59), printed by `type_name` (emit.cpp:247-263, throws on an unknown value).
- **Pointer structure:** `domain Block` (prelude.cpp:205-223) has `loc, len, block_of, offset_of, member, parent_of, index_of, lvloc` and four axioms. It also has `unique function GB_<g>(): Block` per global (234) and `LIT_<k>(): Ref`, not unique (240).
- **Null:** `Expr::Kind::Null` with a pointer type, built by `Builder::null_const` (vir.cpp:1232) and lowered to Viper `null` (lower.cpp:17096).
  - encode.cpp:15520-15538 and 25247-25252 create it.
  - check.cpp:7487 refuses a `Null` whose type is not `Ptr`.
  - `Builder::cond` (vir.cpp:982) and check.cpp:7474 let a null arm take the other arm's type only if that is a `Ptr`.

## 2. How `cerastes_seq` was added
Commit 796165d7 was the neutral plumbing: 9 files, +559, of which the self-test is 226. Commit 1a9b4eee turned it on. Its message says "every exhaustive switch… has an explicit arm; the silent fallbacks… branch or report an internal error".

- **vir.h / vir.cpp:** kind, `is_seq`, `==`, `Type::str` (vir.cpp:40), `Program::seq_of` (724), builders (1611 on).
- **check.cpp:** `function()` result 3756 and parameter 3812; pure result 3888; `declare()` 6083; `expr()` 7240, which calls `seq_type_gate`; `seq_type_ok` 10674.
- **lower.cpp, neutral arms:** `ltype` 202, `dummy_value` 3560, `cell_suffix` 3654, `use_cell_type` 3718, `element_range` 6196, `inv_dummy` 6506, `fkey` 15611.
- **lower.cpp, facts:** `call` 19733, `loop` 28430, `function` 33523 (parameter) and 33593 (result), `pf_lines` 34134, `pure` 35382, `wf_method` 36687-36752.
- **encode.cpp:** `seq_shape`, `seq_vtype` 6040, `routine_vtype` 6119, `reject_type` 6140, `vtype` refusals 6248 and 6299, `clause_bool` 10427, `expr_node` constant 19577, `seq_equality` (called at 29312), `struct_info` 43557.
- **Prelude and lint:** `sequence_prelude_text` (prelude.cpp:251). `lint_viper.py` pins the block and every `Seq[Int]` position.

**It is only a partial template.** A sequence parameter is refused outside `pure` functions and lemmas (check.cpp:3815), and a sequence local outside lemmas and ghost code (6083). Ordinary parameters, code locals and call arguments should follow the `Ptr`/`Int` paths instead.

**Size indicator:** `is_ptr()` appears on 126 lines of check.cpp, 113 of lower.cpp, 25 of vir.cpp and 145 of encode.cpp. A separate kind skips all of these by default. Reusing `Ptr` would inherit them all [inferred].

## 3. Typing facts
Lowering emits no `inhale` at all: there is no such statement kind (lowered.h, `LStmt::Kind`; only `Exhale`). `inhale-ok` exists only in the lint (lint_viper.py:427). Record 0028 item 17 forbids it outside trusted methods.

- **Parameter:** a `requires lo <= p && p <= hi` from `function()` (lower.cpp:33544, `range_check` 228).
  - Pointers get `requires WF(p)` (`wf_expr`, 11467).
  - The clause carries only a `not.wellformed` map check (`clause_checks`, 33206).
  - I found no explicit call-site row for an int argument's range. It is covered by conversion rows, with `call.precondition` as an internal backstop [inferred]. Sequences do get an explicit row (19725-19750).
- **(a) Loop:** yes, an automatic invariant per assigned outer local, from `loop()` 28415-28475, with failures `internal`.
  - A second invariant keeps the initialised flag (28478-28500).
  - Pointers get `WF` only in heap programs (28504-28540).
- **(b) Memory cell:** the field is plain `Int`. The range is a conjunct beside `acc` in the atom, from `atom()` (13135-13155).
  - The caller proves it in `call_atoms` (18725, 18730) and the callee in `atom_returns` (23355, 23389).
  - Loops carry it at 28988 (`cell_range_inv`, 32646).
  - `mem_read` (16432) emits no range fact.
- **(c) Call result:** an `ensures` range on the callee's method (33600; pointer `WF` right after). The caller receives it in a `t__<n>` temporary (19944).

**Consequence:** a kind with no range needs no fact in any of these places. "Null or a known function" would be a contract clause, not a typing fact [inferred].

## 4. Pointer comparison
**Encoder**
- `comparison()` (19745) requires both sides `is_ptr()` with equal types, or a `Null` side.
- `!p` is `eok_not` → `as_bool` → `clause_bool` (10411), which gives `to_bool` for Int and Ptr only. `if (p)` takes the same route; C++ adds `eok_bool_cast` (29520).

**check.cpp**
- `binary()` Eq/Ne accepts Ptr/Ptr, or equal Int or Bool types (9463-9477).
- `ToBool` accepts Int or Ptr (8096).

**lower.cpp**
- `binary()` (17739-17749) emits `ptr_use` on each operand, then `one_past_end`. `ToBool` (17051-17060) emits `ptr_use`, then `!= null`.
- `ptr_use` (7497) is the liveness row `p != null ==> perm(lvloc(block_of(p)).lv) > none` (`lifetime`). `address_or_null` (7475) exempts `&x`, null, global and literal addresses.
- `one_past_end` (7545) is the `pointer-comparison` row, skipped when either side is `Null`.
- In contracts neither is drawn (7500, 17745).
- `==`/`!=` have no same-block row. Only `<` and `-` use `one_object`.

**Function pointers must bypass**
- `ptr_use` and `one_past_end`: automatic if the type is not `is_ptr()`.
- `Expr::Kind::Null`, currently tied to `Ptr` and `Ref`.
- `pointer_node` (check.cpp:256), which flags `Null` whatever its type and is refused wherever `no_ptr_` is set (measures, constants).
- `TrustedPointerEq` (check.cpp:285), which restricts pointer `==` in bodiless contracts. Its `is_occurrence` (363) needs `is_ptr()`, so a new kind escapes it. That looks right, since function pointers have no one-past-the-end [inferred].

**Function designators today**
- `&f` as a constant: "the address of a function (M4.7)" (`address_target`, 17034-17036).
- `enk_routine`: refused by the default of `expr_node`.
- Indirect calls: refused in `call()` (25449).

## 5. Parameters
- **Representation:** `vir::Param {name, type, loc, c_type_name, is_restrict, init, not_invalidating}` (vir.h:1077). `Function::add_param` also creates a local copy, assigned at entry (lower.cpp:33802).
- **Reader:** `check_signature` (7093) and `function_of` (10155) call `routine_vtype` (6119) → `signature_vtype` (647) → `vtype(…, allow_ptr)` (6177).
- **Today's refusal:** in `vtype`'s `tk_pointer` arm the pointee is a routine, so the text is "a pointer to a type other than bool, an integer, an enumeration or a verified struct" (6349-6357), `unsupported_type`.
- **Backstop:** check.cpp `function()` 3776-3829, ending in `value_type`.

| Where | Refusal |
|---|---|
| `pure` | `pure_function_rules`, encode.cpp:12934-12966: leaf must be bool or int |
| predicate | `predicate_signature` 11511: exactly one parameter, an object pointer (11620) |
| lemma | `lemma_vtype` 33768: excludes `tk_routine` at 33811; check.cpp `lemma_type_ok` 6245 |
| `main` | `check_main_parameters` 6599: only `int, char **` |

The first three already fail closed if `vtype` starts accepting the type, provided the new kind is not `Ptr`. A `Ptr` with a new pointee is also stopped in `pure` by the leaf test [inferred].

Annotation markers on function pointers already have their own M4.7 texts: parameters 7635, locals 26162, fields 43607 and 43657.

## 6. Locals
- **Classification:** the front end's `address_taken` bit.
  - Locals: `declaration()` 35380. Parameters: `encode_body` 40804. Both call `mark_address_taken`. Structs and arrays are always cells.
- **Viper form:** `function()` 33917-33921 declares `v->address_taken ? Ref : ltype(type)`. A cell is allocated by `alloc_<t>` (`alloc_cell`, 5951).

**A non-address-taken local of a new kind needs**
- `ltype`.
- `dummy_value` (3560): without an arm, `T f;` without an initializer is an internal error. The `d_` flag itself is type-neutral (`find_flagged`, 3481).
- `inv_dummy` (6506), if it can be a conditional default.
- `declare()` and `expr()` in check.cpp.
- An encoder refusal when `address_taken` is set. Otherwise it reaches `cell_suffix` and fails.

**Loops:** the `while` havocs assigned locals. The range pass skips non-Int types (28460) and the flag invariant applies unchanged. No new automatic invariant is required, but a value reassigned in a loop is unknown afterwards unless the user states an invariant [inferred].

## 7. Struct fields and globals
- **Fields:** the member loop of `struct_info` refuses `tk_routine` at encode.cpp:43779: "a pointer-to-function member (…; function pointers come with M4.7…)".
- **Globals:** `global_vtype` (778) → `vtype`, called by `encode_named_variable` (16739). check.cpp `global()` (from about 1805) is the backstop.
- **Cell fields** (`cell_suffix`, 3652; `use_cell_type`, 3716): each suffix has `v_<s>` and `d_<s>: Bool`.
  - Suffixes: `bool`, `schar`, `uchar`, `short`, `ushort`, `int`, `uint`, `long`, `ulong`, `i128`, `u128`, `enum_<n>_<name>`, `ptr_<suffix>` (nested; `ptr_struct_<n>_<tag>`).
  - Program-wide: `lv: Bool`, and `tok: Bool` in heap programs (prelude.cpp:190-203).

**Cost of allowing a cell**
- `cell_suffix`, `fkey`, `cell_range` (11488), `cell_range_inv` (32646), `leaf_range` (9219), `atom` 13150, `element_range`: all fall through to `*t.int_type`.
- About 14 zero-value sites of the form `is_ptr() ? null_() : literal_of/int_lit("0")` (for example 1351, 1734, 2345, 2418), including those in `program_start_method`.
- `global_value` and `address_target` for `= f` initializers.
- check.cpp member rules (`accepted_pointer`/`value_type`).
- The lint's `zero_literal` (~line 1712: a `Ref` field counts as null only with a `ptr_` suffix) and its allocation pins.

**Refusing** costs nothing in lowering. The field text already exists; globals need only a specific message.

**My judgement [inferred]:** refuse both in the first slice.

**Sort choice**
- A new Viper `domain` is refused by the lint: only `Block` tagged 0028 and the ghost domains tagged 0061 pass (`lint_domain`, 889).
- A cheaper route is constants inside `Block`, as `LIT_<k>` and `GB_<g>` do. `is_domain_function` (lowered.cpp:305) and the lint need extending.
- `unique` on `Ref`-valued functions, and distinctness from `null`, would need checking. Nothing today does it.
