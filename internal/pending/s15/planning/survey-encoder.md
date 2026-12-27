Abbreviations, all under `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/`: **E** = `src/backend/encode.cpp`, **L** = `src/vir/lower.cpp`, **C** = `src/vir/check.cpp`, **V** = `src/vir/vir.cpp`, **H** = `src/vir/vir.h`, **N/** = `tests/memory/negative/`. Tags: (r) = read, (i) = inferred. Nothing was run.

Root fact: VIR has no notion of `const`. `Var` (H:951), `StructMember` and pointer types carry no qualifier, and `pointer_conversion` returns the operand unchanged (E:28920) (r). The only read-only flag is `Global::read_only` (H:1109) (r).

## A. The forms

| Form | Refusal and text | Pin | Without `const` | Would have to change |
|---|---|---|---|---|
| Struct local | `declaration` E:42325: "a `const` struct local (const objects: S15, decision 0043 item 2)" (r) | N/reject_struct_const_object.c, unsupported_declaration L14 | `mark_address_taken` E:42461, a block at `write`; `struct_initializer` E:44313 stores the leaves (r) | Nothing if treated as M4.6 treats local arrays. Below `write`: a freeze after the initializer and a thaw at scope exit (i) |
| Struct global | `global_vtype` E:881: "(a `const` struct global: const objects: S15, decision 0044 item 8)" (r) | N/reject_struct_global_const.c L12 | `encode_mutable_global` E:19712, `read_struct_global_init` E:20764 (r) | Every reader in section C (r) |
| Struct by value, parameter or result | `signature_vtype` E:723-727: "(a `const` struct by value: const objects: S15, decision 0044 item 3)" (r) | N/reject_struct_value_const_param.c L12 (parameter only; I found no pin for a result) | Parameter copy is a block, E:10356-10360 (r) | Little: top-level `const` binds only the body (i) |
| `static const` struct or scalar local | `static_local_decl` E:21739-21743: "a `static const` or `static constexpr` local variable that is not an array (a `const` object as a cell: S15, ...)" (r) | N/reject_struct_static_const_local.c L14; N/static_local_const.c L9 | `make_global` with an owner; implicit `owns(s)` E:21851 (r) | E:21765 already sets `read_only` and E:21857 skips the atom (r); K1 and the rows need scalars and structs |
| `const` member | `struct_info` E:50942: "a `const` member (...; const objects: S15, decision 0043 item 2)" (r) | N/reject_struct_const_member.c L8 | An ordinary `StructMember` | A flag on `StructMember`, and every whole-struct atom, allocation, free and copy (i) |
| `const` array member | E:51072: "a `const` array member (...; const objects belong to S15, decision 0063 item 2)" (r) | N/struct_array_reject_members.c L31 | An array leaf | The same |
| `const` array literal | `array_literal_decay` E:33231-33235: "a `const`-qualified array compound literal (such literals may share one object: ...S15...)" (r) | N/array_literal_reject_const.c L10 | Hidden local E:33327-33331 (r) | Sharing: see trap 3 |
| `&(const T){}` | `literal_address` E:33424-33428, same wording (r) | N/reject_struct_literal_const_address.c L9 | Hidden local E:33471-33474 (r) | The same |
| `const` array of structs, pointers, rows | `const_array_gate` E:1000, 1004, 996 (r) | N/const_array_reject_struct_elem.c L12, _pointer_elem.c L9, _matrix.c L9 | Local block, or a global through `read_array_global_init` E:21571 (r) | K1, group rows, `HeldGroup` |
| `const` row parameter | E:923 through `row_pointer_vtype` E:805: "a `const` row parameter (S15, ruling 352, ...)" (r) | N/array_rows_reject_const.c L12, L17, L22 | A pointer to a row | Mostly the gate: `owns_range` over it is already refused at E:25008 (i) |
| `&K`, scalar global, in code | `address_of` E:34060-34063: "the address of a `const` object (const objects as cells: S15, decision 0041 item 2)" (r) | N/reject_address_of_const_global.c L8 | `GlobalAddr` E:34066 ff. (r) | K has no cell: create a `Global` as well as the `named_` entry |
| `&K` as an initializer | `address_target` E:19845-19848, same text (r) | none found | `Init::Addr` | Also K12 (C:12798) and no holder for a pointer read back from memory |
| C++ `case k`, address taken | `local_const_use` E:19317-19321: "a case value that names a constant whose address is taken" (r; no S15 in the text) | N/reject_case_const_address_taken.cpp L12 | A literal plus a prologue check E:19356 (r) | Sound once the cell cannot be written |
| `owns` of a `const` place | `spec_atom` E:24879 (cell), E:24827 (member); `range_pointee_ok` E:25008; string E:25459; `spec_block_atom` E:39101; `invariant_block_atom` E:39193 (r) | N/reject_owns_const_int.c L10-11, _inner.c L9-10, reject_struct_const_pointee_contract.c L13, reject_owns_block_const.c L8, str_reject_owns_atom_const.c L10 | An `Owns` atom | Callers must hold less than `write` first |
| `owning` of a pointer to `const` | Parameter E:7801; result E:8620; variable E:32301; field E:50995 (r) | N/reject_owning_const_local.c L11, _int.c, _result.c, _global_const.c | An owning variable | The pin calls the rule "permanent" (0052 item 3): probably should not lift |
| `free` of a pointer to `const` | `heap_call` E:38903: "...(decision 0047 item 2: `const` objects are in S15)" (r) | N/reject_free_const.c L11 | Deallocation view | Legal C for heap storage; the token already guards it (i) |
| Allocation cast | `allocation_view` E:38676-38681 (r) | N/char_reject_malloc_const_cast.c L12; N/heap_char_reject_const.c L13 | Typed view | Little (i) |
| Pointer conversions | Section D | Section D | | |
| `strchr` family | No refusal names S15. `ensures(r == s)` with mixed qualifiers meets E:23455; a string atom on a result meets E:25440, whose text says M8 (r) | none | | A contract form, plus lifting the qualifier rule |
| `sizeof("abc")` | `reject_computed_sizeof_operand` E:18560 ff., generic "an array type in sizeof..." (r) | `tests/scalar/negative/reject_sizeof_string.c` L9 | `sizeof(a)` returns early (r) | One positive branch; no `const` content |
| Function pointers (four sites, not three) | E:844 static storage; E:29916 "a pointer to a `const` function pointer"; E:42438 local and E:48171 parameter, address taken (r) | N/fnptr_cell_reject_const_global.c L15, fnptr_kconst_reject_global.c L12, fnptr_const_address_taken.c L16, fnptr_cell_reject_const_param_address.c L19 and L23 | A cell of the function type | The same as the scalar forms |

## B. `const` scalars today

- **Local, address not taken:** an ordinary `Var` with an initializer, no cell (E:42440-42497) (r). Without an initializer it is refused (E:42413) (r).
- **Local, address taken:** an ordinary cell at `write` (E:42461) (r). Pinned positive: `tests/memory/const_pointer.c`. Nothing in the model protects it. The protection is:
  - the front end (`expr_not_a_modifiable_lvalue`, `bad_initializer_type`);
  - `pointer_conversion` for casts (E:28966);
  - the contract rules (section D).
- **Scalar global:** `encode_named_variable` (E:19475) puts it in `named_` (E:19613). `variable()` returns a literal at each use (E:19147) (r). **There is no cell.**
  - `extern const int K;` is refused (E:19586), pin `tests/scalar/negative/reject_global_extern_const.c` (r).
  - C `const int z;` with external linkage is refused (E:19596); `static const int z;` is 0 (E:19591) (r).
- **`const` pointer global** (`int *const gp`): refused as "(a pointer global variable)" (E:19507-19509). The text does not name S15 (r). I found no pin for an object pointer.
- **Parameter:** top-level `const` is dropped and the copy is a `Var`, or a cell if its address is taken (E:48175) (r).
- **C and C++:** `named_` is the same in both. Case labels differ: C refuses them in the front end (#1901), C++ uses `local_const_use` (E:19315) (r).

## C. Read-only global arrays

`const_array_gate` (E:950) feeds `global_array_vtype` (E:1481), then `encode_read_only_global` (E:19726) or `static_local_decl` (E:21765). The values are in `Global::elems` (r). `src/viper` has only self-tests of the flag (r).

| Reader | What it does | Non-array or non-integer |
|---|---|---|
| E:2009, 2622, 16329, 27845, 24745 | Refuse `old`, `pure`, quantifier, atoms | 24745 is general; the others are array paths only |
| E:3610, 3644; 42616, 42638 | Folded `K[c]` | Array only; no equivalent for `k.x` |
| E:5602, 5630 | Address sites | Recognise only an array decay or `&K[i]` |
| E:10892 | Contracts that may not name K | General |
| E:11191, 11223 | Private-name exemption | Integers only (`array_of_integers`) |
| E:19858; 22292, 22374; 34068 | Refuse an address, a spec-body use, `&K` | 34068 tests `is_array()` first |
| E:21653, 21657 | Values always known; marks the block ready | Scalar-element path only |
| E:21857; V:5251 | No `owns` atom; no leak | General |
| V:5699, 5813 | Holders by `GlobalAddr` | General |
| C:2492, 12458, 12616-12711, 12801, 13935 | K2-K12 | `MemberAddr` over K falls to "No": refused, loud |
| C:12481 `ro_k1` | Array of integers (or functions) only | Refuses the rest |
| L:1971, 1998 | Texts and tags | General |
| L:2097 | Group at `write / 2` | **Tested after the struct branch (L:2039); a scalar falls through to full `acc`** |
| L:6653, 14759, 16389, 38492 | Reads and ties of `K[e]` | Array only |
| L:14236 | The one row builder | `internal_error` for anything else |
| L:14333-14342 | `HeldGroup`: one suffix, `*g.type.element` | Null dereference for a scalar or struct; one suffix cannot describe a struct |
| L:19045-19079, 19440, 26328 | Call and return rows; assume `rows[0]`, `rows[1]` are the two permissions | Wrong for several leaves |
| L:29949 | Skips K as a loop's array place | **Cell places (L:27766-27778) have no such skip** |

All rows (r); the consequences in the last column are (i).

## D. Record 0040 item 2

**Contracts** refuse:
- any conversion that changes the pointee's qualifiers (`pointer_conversion` E:28901-28906; for `K **`, E:29000-29007) (r);
- `==` and the other comparisons of pointers that differ in qualifiers at any level (`comparison` E:23455), and their difference (`pointer_difference` E:3317) (r);
- `owns` and `owning` of a `const` place (table A) (r).

**Code** (r):
- `(int *)cp` with `cp` a `const int *` is refused with the generic "a conversion to or from a pointer type" (E:28966). Pins: N/const_array_reject_cast_away_c.c L12, N/const_array_reject_const_cast.cpp L12, N/lit_reject_cast_away_const.c L11.
- An implicit or written `int *` to `const int *` is accepted, call arguments included (E:28893-28920).
- A qualifier added *below* the pointee is refused (E:28924-28938). This is what `reject_const_cast_launder.c` pins.
- Comparisons of mixed qualifiers in code and loop invariants are accepted.

**Pins**, all `rejected cerastes-unsupported_expression`:
- L9: `reject_contract_qualifier_{cast,cast_levels,cond,levels,result}.c`, `_const_cast.cpp`, `_static_cast.cpp`
- L10: `reject_contract_qualifier_{cast_cell,cond_cell,pointer_pointer}.c`
- L13: `reject_const_cast_launder.c`

## E. Traps

**Silent (no error if the upstream refusal is lifted):**
1. **`const` locals and parameters are held at `write`** (E:42461, E:48177) (r). If the contract rules go first, a trusted `ensures(r, r == v)` with `int *r` lets the caller write a `const` local, and it verifies (record 0040:98-101 says this happened) (r). `TrustedPointerEq` allows `r == p` as a designation (C:453) (r).
2. **`const` members under `owns(*p)`.** The checks read only the pointee's own qualifier (E:24872, E:25008, E:39101) (r). A trusted contract would hold and restate a `const` member at `write` (i).
3. **`const` compound literals.** C lets two share one object. The hidden-local path makes fresh blocks (E:33327, E:33471) (r), so "their addresses differ" would be provable and false in C (i).
4. **Private names.** `named_` variables are exempt because "its address is refused" (E:11189-11191) (r). With `&K` allowed, a header's `static const int K` gives each file another address (i).
5. **Spec bodies.** `mention_use` passes every `named_` variable (E:22366) (r), so a `pure` body could name `&K` unseen (i); K6 would catch it only if K is a `read_only` global.
6. **`program_start`** hands a read-only struct or scalar over at full `write` (L:2039, L:2097) (r). It is hidden today by K1 and by L:14238's `internal_error`.

**Loud (false alarm, exit 3 or crash):**
- Scope exit asserts full permission: L:6492 scalar, L:6403 and 6458 struct, L:6273-6373 array (r). A cell held below `write` fails `lifetime` unless it is thawed.
- A loop in `main` makes every non-array global a cell place, beside its group (L:27766-27778) (r); the share is counted twice (i). Snapshots subtract groups only for parameters (L:14444) (r).
- `make_unknown` runs for external C++ linkage with no `read_only` exemption in the struct, struct-array, deep and matrix readers (E:21058, 21111, 21468, 21564), and through `spread_unknown_globals` (E:21724) (r). Known `const` values would be lost.
- Only the scalar-element path fills `read_only_ready_` (E:21659) (r).
- `member_read` refuses under a folded constant (E:34020-34025) (r). If the front end folds `k.x` as it folds `K[c]`, `const` structs need their own folded read (i).
- `static const struct S k;` in C would reach the tentative branch and become a named constant "0" (E:19591, E:19613) (i); C:6171 then refuses it (r).
- K7 forbids a read-only block under `old` (C:12559) (r).

`memcpy` and the other byte routines looked safe: `byte_argument` refuses a `const char *` for a `void *` (E:25375) (r).

**`s15.md` out of date:**
- All its `encode.cpp` line numbers.
- "No pin yet" for the allocation cast: two pins exist.
- `reject_const_cast_launder.c` pins a qualifier added below the pointee, not one dropped.
- `owning` of a pointer to `const` is pinned as permanent.
- Texts with another home or none: the case value, `sizeof("abc")`, `(int *)cp`, a string atom on a result (M8), K as a pointer's initial value (M8 at E:19864, while its pins say S15).
- Missing from the list but naming S15:
  - `const` arrays of `bool` or enumerations (E:1009), through a typedef (E:983), without an initializer (E:1018);
  - `&K` of a `const` array (E:34072);
  - `owns`/`reads` atoms on one (E:24750);
  - the function-pointer cells.
- Missing and with no home: `const` pointer globals.
- E:19820's "(S15)" has no known program that reaches it (`internal/notes/m4.6.md`:141) (r).

## Surprises

- M4.6 did not follow question 78 for locals: a local `const` array is an ordinary block at `write` (0075 item 11 (a)). Only static storage is below `write`.
- So the cheap forms (struct local, by-value parameter) and the contract lift pull apart. The lift needs locals below `write`; the cheap forms do not.
- The `pure`-function route around the qualifier rule looks open, because one generated `T *` to `const T *` conversion is peeled at the call (E:16248-16258). For functions without a body it is closed by `pure_compares` (C:583, C:598) (r).
- The lift also covers `const` members, which have no storage design at all yet.
