# edg-backend-d, report 1: S15 joined with the pin move (join-wt)

**Outcome.** The soundness matter is closed: no S15 reader of a constant's value escapes `kept_constant`, and no probe verifies on the joined tree. No edit to `encode.cpp` was needed. **One STOP:** the pin move's closed list for array bounds refuses two of S15's verifying tests (and their twins), a form record 0078 names as accepted. Nothing changed; a decision is needed before the joint full check.

## STOP: array bounds over a member of a `constexpr` structure [R]
- Refused on the joined tree, "an array bound that is more than a constant built of literals, enumerators and named constants": `tests/memory/const_stat_struct_constexpr.cpp` (line 33, `int sizes[P.x]`), `tests/memory/const_stat_struct_static_assert.cpp` (line 29, `int sizes[P.y];`), and `tests/memory/negative/..._constexpr_wrong.cpp`, `..._static_assert_wrong.cpp`.
- The two rules conflict: record 0078 line 152 accepts "a namespace-scope `static_assert`, enumerator or array bound over a `constexpr` structure's member"; record 0020's amendment item 3 (question 1609; `bound_form`, encode.cpp, `case eok_dot_field` needs `operand`) does not list a member.
- Fail closed: a correct program is refused. Probes (`edg-backend-d/bound/`): refused on join and encoded on the s15 tree for `G.x`, `G.arr[1]`, `constexpr int n = G.x; int a[n]`, a namespace-scope `static int a[G.x]`, a `static constexpr` local's member. A local `constexpr` structure's member and a member bound of a class are refused on both. `sizeof(G)` is fine.
- With the bound line replaced by a literal, both verifying programs encode (`edg-backend-d/nobound/`, no Silicon).
- **Option A** (widens the list: rule text of record 0020): add "a member, or an element of a member array, of a `constexpr` structure of static storage" to `bound_form` (`eok_dot_field` when not `operand`) and `bound_constexpr_array` (a dot chain). Accept only: dot steps alone, root a variable that is `is_constexpr`, not a parameter, not volatile, declared in a verified file, not rejected, and whose block the encoder has read (`read_only`, `read_only_ready_`), so each leaf went through `kept_constant`. It is the same kind as "an element of a constant array", already on the list. About 20 lines, plus a must-fail for a dropped value in such a bound. [I] not built, not tested.
- **Option B:** keep the list; change the bound lines of the two tests and their twins (no `expect:` line changes, but the pinned form goes), and record 0078 line 152 and the m8 note say that an array bound over a member is refused.
- My recommendation: A (the owner has taken the wider option where the narrow one leaves a hole a user would meet).

## 1. Readers S15 added (lines of join-wt `encode.cpp`)
| reader | line | value from | covered by |
|---|---|---|---|
| `static_const_scalar_local` | 22822 | constant | `constant_initializer` -> `constant` -> `constant_value`, `kept_constant` 18747; `constant_text` reads after it |
| named constant at file scope, its `const_cells_` block (`const_cell`) | 20302 | constant | the same path; `ConstCellSpec` copies value and init |
| `read_struct_global_init` scalar, pointer, fn leaves | 21825 | constant | `kept_constant` there; then `constant_initializer` / `fn_initial_constant` |
| `read_array_element` (array members) | 22127 | constant | `kept_constant` there; a string literal's bytes (`el.lit`) need none (record 0020) |
| `const` fn pointer cells, `fn_initial_constant` | 44383 | constant | `kept_constant` there |
| `automatic_fn_initial` member path | 44442 | the written member read from the block, not the constant | the leaf's reader |
| `folded_const_member`, `..._element` value | 3886, 3910 | leaf | the leaf's reader |
| `folded_const_member_element` index | 3941 | constant | `decimal_value` -> `kept_constant` |
| `ro_leaf_value` | 3857 | leaf | the leaf's reader |
| `global_read`'s folded fn pointer | 19867 | block's `init` / "0" | the leaf's reader |
| `read_struct_init_early` | 3811 | calls `read_global_init` | as `read_struct_global_init` |
| `const_static_initializer`, `const_struct_listed`, `const_fn_object_listed` | 20388 | returns the constant; kinds only | every user above |
| `fn_source` member (`s.member = v`), `ro_element_base`, `ro_struct_of_*` | 31910, 5963 | no value read | - |
| `register_const_cell_address` after `is_zero_constant` | 24941 | registers a site only | the zero is encoded by `constant` |

## 2. Probes [R] (`edg-backend-d/probes*/`, `hook-join-all.txt, hook-join3..5.txt`)
- Joined tree, no-Silicon hook, 382 programs: none encodes but the 5 ordinary-constant controls. Refusals: "not as written", or an older rule that comes first (the call kept in the expression, brace elision, `constexpr` function).
- Shapes: `static const`/`constexpr` scalar by name and address; file-scope `const`/`constexpr int` with its address; `const`/`constexpr` structure global and `static` local, its members and array elements; `static_assert`, `case`, `constexpr int m = g.x`; a structure from `std::bit_cast` (scalar members, zero and non-zero; arrays refuse by brace elision); zero members computed by `(int)sizeof(char[DIFF]) - 2`.
- **The hole is real without the pin move's check:** on the s15 tree's binary (no `kept_constant`), Silicon reports `verified` for `sl_name_sz`, `sl_addr_sz`, `ls_sz`, `ls_szzero`, `ls_diff`, `tail_name`, `gs_diff`, `gs_zero`, `case_diff`, `fold_diff`, `sassert_diff` with the front end's value; g++ 16 and clang 21 at -O0 and -O2 print the other value (`native/m.cpp`: 1 -1 1 -1). The joined tree refuses all.

## 3. S15's tests [R] (`constcheck.sh`, `newcheck.sh`, `constcheck/`)
- 650 `const_stat_*`, `const_obj_*`, `const_conv_*`, `const_array_*` files: 952 of 956 Viper runs written, **0 differ** from `pg2b/vpr` (12 files newer than pg2b equal the s15 tree's); 273 rejection runs: 262 same text as `pg2b/rej-out`, 11 newer ones equal the s15 tree's.
- The 4 missing runs are the STOP above.

## 4. Pass order (join-wt `Encoder::run`, `verify_encode`) [R]
`run`: entities and declaration checks, named constants, per routine (the pin move adds `note_vla_bounds`); then `resolve_fn_global_inits`; bodies; `reject_vla_bounds` (m5b); contract types, fn types, static locals' atoms, measures, cycles, loops; block static assertions; dropped clauses; ghost sweep; `reject_mentions_in_spec_bodies`; `reject_private_names_in_contracts` (S15); `reject_unread_lambdas`, `reject_bounds` (m5b).
`verify_encode`: line directives, refused and diagnostic pragmas; `run`; `collect_constants_not_kept`; stop on any report; then the m5b gates (program macros, config macro reads, command-line ambiguities, evaluated otherwise, preprocessing events, attributes, type builtins); then the VIR program.
No pass of one row changes what the other accepts, but for the STOP. S15's two "only where nothing else was refused" passes now run before `reject_unread_lambdas`/`reject_bounds`: report sets only, no acceptance.

## 5. Drafts for test-mutator (`edg-backend-d/tests/`, generator `gen.py`)
- `negative/const_stat_reject_constant_dropped.cpp`: 13 shapes, 13 `expect:` lines; the hook reports exactly those 13 lines on the joined tree; the s15 binary says `verified`.
- `const_stat_constant_front_end_made.cpp` (its twin): `verified` on the joined tree (Silicon).

counsel calls: none. Processes: none left. Files changed in the trees: none.
