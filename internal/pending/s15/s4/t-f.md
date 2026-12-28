# Table T-F: existing pins that Parts S and P can change (S15 session 4, test-mutator, 2026-12-28; base 5ce420dd50)

Tags and lines are the test headers' [R]. "Text today" is the refusal printed by `build/cerastes verify --cerastes_verify_selftest=silicon_timeout`
on the base build (ab01fb86...) [R]. "Makes of it" is from record 0078 items 11 and 12 only, before any run of the built code [I].
No existing `expect:` line was touched.

## Flips (the owner decides)

| File (`tests/memory/negative/`) | Today | Program | Record makes of it | Sure |
|---|---|---|---|---|
| `const_array_reject_ptr_global_init.c` | unsupported_expression L9 ("the address of the `const` array `K` as the initial value ...") | `static const int *gp = K;`, `f` returns `gp == 0 ? K[0] : 1` | item 11 (b): `verified` (both modes). The plan expects this one. A test under `negative/` must fail, so the flip is a delete plus a positive (as session 1 did) | high |
| `const_stat_scalar_reject_ptr_global_init.c` | unsupported_expression L11 (const-object text) | `static const int *gp = &K;` (scalar block), `main` returns `gp == NULL` | item 11 (b) over item 4's scalar block: `verified`. Its pin says "Part P (session 4) lifts it" | high |

## Questions (the rule text does not settle them)

| File | Today | Program | From the rule alone | Sure |
|---|---|---|---|---|
| `const_stat_struct_reject_static_init.c` | unsupported_expression L16 (const-object text) | `static const int *gp = &P.x;` | **stays** (item 11 says "the address of a read-only block"; `&P.x` is a member's address, and `&h.x` of a mutable global is M8, record 0044 item 8). The pin says "Part P (session 4): `&g.x` in a static initializer" | low: **owner** |
| `const_stat_struct_reject_const_target.c` | unsupported_expression L14 (const-object text) | `static const struct ref R = {&K};` (a pointer MEMBER) | **stays**: item 11 names a pointer of static storage (a named constant, or a mutable pointer global), not a leaf. But item 5 lists "a pointer leaf that holds a read-only block's address (Part P)" among refused leaves, and the pin says "Part P (session 4)" | low: **owner** |
| `const_arr_reject_pointer_const_target.c` | unsupported_expression L10 (const-object text) | `static const int *const Q[2] = {&K};` (an ELEMENT) | **stays**, same reason; item 7 says "(a read-only one: item 11)", and item 11 has no element form | low: **owner** |

The three have one root: items 5 and 7 point forward to Part P for leaves and elements; item 11's two forms name pointer objects only.
Recommended: keep all three refused (M8, fail closed: a leaf's address is read back from memory), say so in "As built", and reword the pins' `Pins:` lines.

## Stays

| File | Today (tag, line) | Why |
|---|---|---|
| `str_reject_atom_result.c` | string L11 | `dup`'s `ensures` holds no ordering. The text today is "of a pointer to something other than "char"..." (misleading for a result); it may change, tag and line must not. High |
| `str_reject_arg_call_result.c` | string L30 | `pick` has no atom; a call's result as the argument itself, no local. High |
| `str_reject_arg_local_no_root.c`, `_untied_local.c`, `_pointer_in_memory.c`, `_struct_member.c`, `_local_chain.c`, `_local_chain_stepped.c`, `_local_address_passed.c`, `_local_address_taken.c`, `_local_address_taken_ancestor.c`, `_range_param_assigned.c`, `_range_param_assigned_local.c` | string | no local here is initialized by a call with a result atom. High |
| `str_reject_atom_ensures_only.c`, `_guarded_ensures.c`, `_conditional_ensures.c`, `_guarded_requires.c`, `_conditional_requires.c`, `_global.c` and the other `str_reject_atom_*` | string | atoms on parameters or globals. Part S's guard support must be for a RESULT atom only: `_guarded_ensures.c` (`c == 0 \|\| cerastes_string(s)` on a parameter) is the pin that a too wide guard reader breaks. High |
| `str_reject_strlen_*` (9 files) | string | `cerastes_strlen` of a local or an expression in a `check` etc.; item 12 reads `cerastes_strlen(r)` in the `ensures` only. High/medium (`_local.c`: a tied local's length in a `check` is not in item 12) |
| `const_conv_reject_strchr.c` | call_without_contract L12 | vlibc unchanged (1510). High |
| `tests/memory/const_conv_find_*` (positive and twins) | verified / error | `find` states the ordering and NO atom on the result, and `char *p = find(...)` is a call-initialized local: must stay byte for byte. **At risk if the caller's tie keys on the ordering instead of the atom.** |
| `tests/memory/heap_char_*` with `p = (char *)malloc(..)` then `strlen(p)` (16 files in tests/memory), `tests/vlibc/*string*` with `p = strcpy/memset(..)` | as today | call-initialized locals whose root must not change. **At risk if the root reader treats any call-initialized local as tied.** |
| `lit_reject_global_pointer.c`, `lit_reject_static_local_pointer.c`, `char_reject_global_string_pointer.c` | unsupported_expression L8 / L10 / L8 (literal text, M8) | a literal block is not named by item 11; "Not built" keeps literal addresses refused. High that they stay; watch that no reader takes "read-only block" to include `LIT_<k>` |
| `const_array_reject_pointer_elem.c` | unsupported_type L9 | string table, M8. Its text still says "(S15: its elements would be addresses...)": the text may be reworded (orchestrator's list), tag and line not |
| `const_array_reject_struct_member_init.c` | unsupported_expression L12 | a member of a mutable structure global. High |
| `const_array_reject_compare_decay.c`, `const_stat_scalar_reject_compare.c`, `const_stat_struct_reject_compare.c`, `const_stat_scalar_reject_check.c`, `_contract.c` | unsupported_expression | `p == K` / `p == &K` where `p` is a parameter or a local, not the pointer global of item 11 (b). High; **at risk if the designation is accepted for any pointer** |
| `const_array_reject_store_pointer.c`, `const_stat_scalar_reject_store_pointer.c`, `const_stat_struct_reject_store_global.c`, `_store_pointer.c`, `const_array_reject_return_decay.c`, `const_stat_*_reject_return*.c`, `const_array_reject_ptr_local_address.c`, `const_stat_scalar_reject_ptr_local_address.c`, `const_array_reject_address_of.c`, `const_arr_reject_address.c` | unsupported_expression | stored by code, returned, or a local's own address taken: "Not built". High; **the store-by-code pins are the ones a lifted `address_target` could leak into** |

Not in the tree: a pin of a `const` pointer of static storage (`int *const gp = &x;`; "a pointer global variable", no pin); a `static` local pointer with a read-only block; `gp == K` in a contract.

## VIR self-test and other suites
No `.inc` case has a string atom on a result or a pointer global whose target is a read-only block (cases with string atoms or `read_only`: `selftest_cases{12,16,34,36,66,68,69,70,71,72,74,80,82,83,84,90,106,107,108}.inc`) [R: grep]. All stay byte for byte: the baseline's `st` files are the check [I].
Doc examples and `tests/run_contracts/`: no program of these forms (`doc/modules/ROOT/examples/memory/pointer_global_target.c` is mutable to mutable) [R: scan of every file-scope and `static` pointer initializer].

## Beside il-analyst-v's interface notes (read after this table was written; `$S/interface-notes.md` P9, Q1, Q5)
- P9 recommends the same default as "Questions" above (leaves and elements unchanged, the texts that say Part P reworded).
- Its Q1 (`int *gp = (int *)&K`, a cast that drops `const`): default refuse; record item 3 reads "the address of a read-only block ... behind such a written cast is its address". No existing pin. Drafts `const_ptr_init_cast*.c` follow item 3 (verified / `permission`): **owner or orchestrator**, before they run.
- Its Q5 (a `static` local mutable pointer `= K`): refuse; the drafts pin it (`const_ptr_init_reject_static_local.c`).
