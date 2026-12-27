# edg-backend-b, report 1: Part G2 in the encoder

**Outcome: built in `g2-wt` (`src/backend/encode.cpp`, `internal/encoding.md`; nothing committed, `$W/src` untouched).** `const` structures of static storage (global and `static` local) are read-only blocks. Build clean, `encode.cpp` format-clean (`selftest_cases106.inc`, not mine, fails `format.sh --check` [R]). No counsel call.

## Evidence [R] (binary `edg-backend-b/cerastes-g2c`, built 13:47; `lower.cpp` changed again at 14:05, so rerun on the final tree)
- **Base Viper:** 34478 files regenerated (`edg-backend-b/regen-cmp.sh`) + 38 `vlibc_source_fixture` files from `g2-wt` (`vlibc-cmp.sh`): 34516 compared, 0 differ.
- **Rejection runs** (`rejcmp.py`, `rej-g2c.txt`): 6190 compared, 16 differ, all now `exit 0`, both modes:
  - G1's: `reject_address_of_const_global.c`, `static_local_const.c`, `fnptr_cell_reject_const_{global,static_local}.c`.
  - G2 approved flips: `reject_struct_global_const.c`, `reject_struct_static_const_local.c`.
  - G2 briefing item 6: `fnptr_cell_reject_const_struct_global.c`.
  - **`fnptr_cell_reject_const_struct_local.c`** (a `static const struct ops` local; listed in the plan as a Part L survey pin): verified now. A survey pin of static storage, so the owner's question before the commit covers it.
- **Drafts** (`test-mutator/drafts-g2`, with the draft faults below patched in `probes/d/`): the accepted ones verify and the 11 `error` twins fail at their category and line with Silicon; the `rejected` ones give their tag and line (one exception below).
- **Probes:** 40 refused forms each at its line (`probes/r.txt`); accepted forms `probes/acc/acc.{c,cpp}` verify.

## Where a `GlobalAddr` of a read-only structure is made
1. `place_address`, variable case: member reads and places in code, `check`, loop clauses; copy and by-value sources (no address value).
2. `address_of`, variable case (`&g`): only a node in `ro_sites_`.
3. `contract_place_address_raw`, variable case: contract member and element reads (and atom subjects, refused after).
4. `address_constant` goes through 2 by the recorded expression; `address_target` (no expression, static initializers) refuses with the old words.
5. Old paths build one and are refused after (`no_old_read_only_struct`).
Address values over 1 (`&g.x`, `&g.a[i]`, `g.a`) are tested on the result (`ro_struct_address_ok`): registered sites only; `pointer_offset` refuses arithmetic. Sites: call argument, pointer local's value, `*&`, `(&g)->x`, `*g.a`, null test.

**`make_global` calls on the way:** `encode_named_variable` (the `const_fn || const_struct` branch) and `static_local_decl`; `read_only` set once in each. (`const_cell` is scalars only.)

## Functions touched
`global_vtype`, `encode_named_variable`, `static_local_decl`, `read_struct_global_init`, `spread_unknown_globals`, `element_base`, `contract_element_address`, `member_array_decay`, `address_of`, `place_address`, `member_read`, `subscript_read`, `pointer_offset`, `ro_block_of_address`, `register_const_cell_address`, `ro_local_value_ok`, `ro_address_site_ok`, `old_call`, `old_c` (now wrappers), the atom dispatch in `call`, `contract_variable`, `contract_expr`, `struct ContractClause`. New: `const_static_struct_reason`, `const_struct_listed`, `ro_struct_of_address`, `ro_struct_root`, `ro_struct_address_ok`, `ro_element_base`, `ro_struct_of_members`, `ro_struct_leaf`, `ro_leaf_value`, `folded_const_member{,_element}`, `no_old_read_only_struct`, `read_only_struct_atom_subject`, `no_read_only_struct_atom`, `read_member_name`, member `exposed_read_only_`. None of the pin move's functions.

## Orchestrator's two notes
1. **Empty structure** (`struct E {}; const E e{};`, global and `static` local): already refused by the structure reader ("an empty struct (decision 0043 item 2)"), output identical to the base's; I also added a "without a member" test to the gate.
2. **Escape through a pointer leaf:**
   - C++ `static int h; extern const T g = {&h};`: `CERASTES_CHECK(h == 0)` in `main` fails (`check`): `h` is unknown. With `static const T g` it verifies.
   - `static const T g = {&h};`, `&g` to a function without a body: with no contract `call_without_contract`; with `reads(*t)` in and out, `h == 0` still holds after the call, as for the mutable `static T g` on the base (the trusted contract's frame).

## Behaviour to know (each fail-closed)
- **Folded reads:** not only C++ `constexpr` (T-A point 3): C folds member reads and element reads too, inside comparisons and zero-fill elements, and folds the decay of a `const` member array to an address constant (`ro_element_base`). The value is the leaf; before the initializer is read it is refused (in a contract of a structure that holds a function pointer).
- **Question 841:** a member of integer type (not `bool`, not an enumeration) read by value is treated as an element of a `const` integer array; `g.a[i]` of a header's structure is not (stays "variable"). **Bodiless contract:** a member read is refused (`unsupported_annotation`); one the front end folded (C++ `constexpr`) is a literal and accepted.
- **`weak`/`alias`** (record item 5, "session 2 confirms"): neither is on the attribute allow-list (`allowed_attribute_name`) and `plain_const_object` refuses `is_weak`/`is_weakref`; `#pragma weak` is off the pragma list [R code].
- **Refused, not built (M8):** `g.to == &cell` in a condition the C front end folds ("taking an address ..."; read the leaf into a local); `&g.x != NULL`, `g.a == NULL` when folded (the mutable global's `&m.x != 0` is refused the same on the base); a `char` array member initialized by a string (0063 item 6, as mutable); string argument from a member array (0075 item 6, as mutable).
- **Contract values:** `ensures(r == Q.x + Q.y)` is `overflow`: the contract's well-formedness method knows nothing of the block's values. A `const` array does the same on the base (`K[i] + K[i]`). For il-analyst-L if wanted otherwise.
- **Front end:** `cerastes_old(O.arr[1])` of a `const` structure's member array is "internal error #2656, interpret.c line 36219" (exit 3) on the base binary too. An EDG fault, not recorded or reduced by me.

## Tests to correct (test-mutator's files)
- `const_stat_struct_{copy,copy_wrong,copy_array_wrong,nested}.c`: `(void)q;`, `(void)c;`, `(void)d;` of a structure is refused on the base.
- `const_stat_struct_nested.c`: `"ab"` for `char name[4]` is refused; `{97, 98}` verifies.
- `const_stat_struct_leaves.c` L33: `T.to == &cell` is refused; `const int *t = T.to;` then `t == &cell` verifies.
- `const_stat_struct_reject_const_target.c`: the tag is `unsupported_expression` (the address text), not `unsupported_declaration`; a second error at L18 (the base prints it too).

## Process notes
- One 2-run Silicon batch of mine started with 7 `java` processes already on the machine (all under `s15`), so up to 9 for the session, over the 8 allowed.
- `--keep-vpr` on two probes wrote `e1.vpr(.map)`, `e2.vpr(.map)` into `$W`'s root; moved to `edg-backend-b/probes/acc/`.
- No process of mine is running.
