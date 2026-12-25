Read-only survey, by grep and reading; nothing was built or run. W = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15`, N = `W/tests/memory/negative`.

**Bottom line:** no form F1..F12 has a consumer under the rule as written. The nearest are the owner's answer 580 (all S15 forms) and a note on an unmerged vlibc branch (F9).

## 1. Pins

Tags: decl, type, expr, annot = `cerastes-unsupported_declaration`, `_type`, `_expression`, `_annotation`. All files are in N unless said.

| Form | Files | Pins (expect line) |
|---|---|---|
| F1 | 6 | `reject_struct_const_object.c` decl L14; `reject_struct_global_const.c` decl L12; `reject_struct_value_const_param.c` decl L12; `reject_struct_static_const_local.c` decl L14; `fnptr_cell_reject_const_struct_global.c` decl L20; `fnptr_cell_reject_const_struct_local.c` decl L23, L29. No pin found for a `const` structure result |
| F2 | 4 | `reject_struct_const_member.c` decl L8; `struct_array_reject_members.c` decl L26 (its other lines are other forms); `fnptr_cell_reject_const_member.c` decl L16; `fnptr_node_reject_const.c` decl L13 |
| F3 | 2 | `array_literal_reject_const.c` expr L10; `reject_struct_literal_const_address.c` expr L9 |
| F4 | 10 | `array_rows_reject_const.c` type L12, L17, L22; `const_array_reject_matrix.c` type L9; `_struct_elem.c` type L12; `_pointer_elem.c` type L9; `_bool.c` type L9; `_enum.c` type L10; `_typedef.c` decl L10, type L11; `_no_initializer.c` decl L10; `fnptr_const_tab_reject_struct.c` type L28, expr L32; `fnptr_const_tab_reject_matrix.c` type L22 |
| F5 | 5 | `reject_address_of_const_global.c` expr L8; `reject_case_const_address_taken.cpp` expr L12; `const_array_reject_address_of.c` expr L12; `_ptr_global_init.c` expr L9; `_struct_member_init.c` expr L12. I found no pin for a scalar `&K` as a global's initializer |
| F6 | 1 | `static_local_const.c` decl L9. Neighbour: `static_local_from_local_const.cpp` decl L10 (its own rule) |
| F7 | 21 | see below |
| F8 | 36 | see below |
| F9 | 0 | no test calls `strchr`, `memchr` or their kind |
| F10 | 1 | `W/tests/scalar/negative/reject_sizeof_string.c` type L9 (header: "UNCONFIRMED tag") |
| F11 | 12 | `fnptr_cell_reject_const_global.c` type L15; `_const_param_address.c` type L19, L23; `_const_static_local.c` decl L17; `_pointer_to_const_cell.c` type L23; `fnptr_const_address_taken.c` type L16; `fnptr_kconst_reject_global.c` type L12; `_static_local.c` type L27; `_member.c` decl L14; `_result.c` type L12; `_array_elem.c` type L27; `_more_levels.c` type L26, L31; `_address_taken.c` type L26 |
| F12 | 2 | `const_array_reject_memcpy_source.c` byte_range L14 (its header says M8); `const_array_reject_memset_into.c` incompatible_param L13 (front end). No pin found for a mutable global array |

**F7:**
- `owns`, 5 files, all annot: `reject_owns_const_int.c` L10, L11; `_inner.c` L9, L10; `_cell_inner.c` L9, L10; `_pointer_cell.c` L10, L11; `reject_owns_block_const.c` L8.
- `owning`, 6 files, all annot: `reject_owning_const_int.c` L8; `_const_local.c` L11; `_const_result.c` L9; `_field_const_pointee.c` L9; `_global_const.c` L9; `_static_local_const.c` L11.
- Other atoms, 6 files: `reject_struct_const_pointee_contract.c` annot L13; `const_array_reject_owns_atom.c` annot L11; `_reads_atom.c` annot L11; `_owns_range_param.c` annot L9; `fnptr_kconst_reject_owns.c` annot L14, L15; `str_reject_owns_atom_const.c` `cerastes-string` L10.
- `free` and allocation, 4 files, all expr: `reject_free_const.c` L11; `const_array_reject_free_cast.c` L13; `char_reject_malloc_const_cast.c` L12; `heap_char_reject_const.c` L13.

**F8:**
- Contracts, all expr: `reject_contract_qualifier_*` (10 files, L9 or L10); `ptr_spec_reject_diff_qualifiers.c` L11; `reject_pure_pointer_qualification_implicit.cpp` L16.
- Code, expr: `reject_const_cast_launder.c` L13; `reject_qualified_pointer_init.c` L13, `_arg.c` L18, `_both.cpp` L13; `lit_reject_cast_away_const.c` L11; `const_array_reject_cast_away_c.c`, `_const_cast.cpp`, `_const_cast_store.cpp` L12.
- Code, front-end errors: `reject_const_laundering_arg.cpp` incompatible_param L18, `_init.cpp` bad_initializer_type L13; `reject_drops_const_init.c` bad_initializer_type L11.
- byte_range, in `W/tests/vlibc/negative`: `string_reject_byte_range_const_cast.c` L14; `string_src_memcpy_drop_const.c` L14, `_return_const.c` L27.
- `forall_reject_argument_const.c` forall_argument_mismatch L15.
- Nine `fnptr_kconst_reject_*`: `cast`, `const_cast`, `contract_mixed`, `void`, `drop_const` and its four `_return*` variants.

**Message texts.** No golden stores them. "S15" appears in 41 test files, only in comments, and in `W/src/backend/encode.cpp`; nowhere in `W/scripts` or `W/doc`. `W/scripts/rejections.py` compares runs. One scratch file holds a text: `W/internal/pending/s17/expect-corrections.txt:214`.

## 2. VeriFast ports

- **State:** of 13 owed, 11 are in; `insertion_sort.c` has the array sort in its place; `push_all.c` waits for S14 (`W/internal/notes/m4.8-triage.md:132`).
- **Originals** (`/home/matt/Documents/verifast`, branch `generic2`): grep for `const`, `strchr`, `strrchr`, `memchr`, `strstr` finds **nothing** in the 13 owed files, nor in `quicksort.c`, `mergesort_and_binarysearch.c`, `array_of_struct.c`. No existing port worked around a `const` form; the `const` in the ports is `const T *` parameters.

Hits elsewhere, all **out of scope** (neither owed nor ported):

| File:line | Form |
|---|---|
| `tests/const_vars.c:21-22`, `:29-34` (run at `testsuite.mysh:487`) | F8, over `const` locals whose address is taken |
| `tests/typedef_pointers.c:7-10` | qualified pointer locals, none of F1..F12 |
| `examples/stringBuffers.c:226`, `examples/sockets.c:158`; `examples/MockKernel/stringBuffers.c:234`, `sockets.c:159` | F9, `memchr` |
| `examples/usbkbd/src/usbkbd_{unpatched,patched}.c:48`, `usbkbd_keycodes.c:19` | `static const unsigned char[256]`: already built |
| `examples/usbkbd`, `crypto_ccs`, `sancus` | pointers to `const` as parameters only |

`bin/string.h:50,55` declares `memchr` and `strchr`.

## 3. Acceptance

`W/plan.md:282-292` lists swap, a field update, a linked list, array sum and maximum, an aliasing trap, the ports, the mutation run, lint, error categories, diagnostics and the security evaluation. **None needs F1..F12.** "Every construct" means what M4 builds (`plan.md:291`). M4.8's row (in the scope table after `plan.md:226`) names no `const` form.

## 4. vlibc

`W/third_party/vlibc` is empty (submodule not checked out; pin `3e4d20f`). I read `/home/matt/Documents/cerastes/vlibc` (`3e4dd7b`) and the unmerged `/home/matt/Documents/cerastes/vlibc-more` (`3d992b4`).

- **`<string.h>`:** none of `strchr`, `strrchr`, `memchr`, `strstr`, `strpbrk`, `strtok` is declared by the shim. They come from the platform by `#include_next`, so a call is `call_without_contract`. A program may not define them either (`encode.cpp:36069-36073`, question 839).
- **`src/`:** no `const` object, no `static const` table, no qualifier-dropping cast. `const` appears only on pointees.
- **Record 0075 item 14:** six contracts only. Its S15 list is at `W/internal/decisions/0075-chars-and-strings.md:1015-1018`.
- **`m5b.md` items 19 and 22 (lines 323, 328):** `abs`, `labs`, `llabs`, `strncpy`, `strncmp`, then `<ctype.h>` twins. No `const` form is named. `standard-contracts.md` has only C++26's rule on `const` parameters.
- **Nearest thing to a stated input:** `/home/matt/Documents/cerastes/vlibc-more/CLAUDE.md:257-258`: "the functions whose result points into an argument (`strchr`, `memchr`, `strstr`) for S15". I found no scheduled session that adds them.

## 5. Later sessions

**Deferred to S15 after its list was written** (all from M4.7, missing from `s15.md`):
- `W/internal/notes/m8.md:904`: "For S15: a `const` function-pointer object that is not an array."
- `m8.md:889`: "a `const` table of structures, of `K **`, of two dimensions (S15)".
- `W/internal/decisions/0076-function-pointers.md:302` and `:442`: every other `const` cell, and "`K *const *` anywhere but as item 10's last point has it".

**Other mentions:**
- `m4.8-triage.md:9`: S15 comes before M4.8 "and will change some entries".
- `m8.md:739`: F12, listed as an M8 entry.
- `W/internal/notes/standing.md:102-104`: the F7 and F8 contract rules were "not re-audited".
- `m5b.md:276` (item 2): the pin move changes `reject_qualified_pointer_init.c` and `_arg.c`, both F8 pins.
- `W/internal/notes/references.md:63`, `:164`: BRiCk's `const.v`, ideas only. `:115`: CH2O does **not** cover `const`. Section 10 (Safe C) names no `const` form.

`s10.md`, `m6-m7.md`, `side-sessions.md` and `s14.md` have nothing. `m5.md` has only C++ template cases. The other local branches add no newer S15 deferral that I saw (I compared counts, not texts).

## 6. Tutorial and pages

**No tutorial example had to avoid a refused `const` form.** `tutorial/pointers.adoc:77-79` takes `int *` only so that the compiler does not refuse the write first. `tutorial/strings.adoc:72` and `tutorial/function-pointers.adoc:113` use `const` tables that are built.

Sentences S15 would change, under `W/doc/modules/ROOT/pages/`:

| Page:line | Says | Form |
|---|---|---|
| `memory.adoc:2038-2045` | the main list, "and the rest of `const`: …" | F1, F2, F4 to F8 |
| `memory.adoc:646-647`, `:654-656` | `const` members; structure parameters and globals; address of a `const` compound literal | F1 to F3 |
| `memory.adoc:69`, `:125-130`, `:3706` | only adding `const` at the pointee is supported | F8 |
| `memory.adoc:259-266`, `:1603` | contracts may not compare or convert across `const`, nor own; "takes `cerastes_reads(*v)`" | F7, F8 |
| `memory.adoc:997`, `:1378-1379`, `:3600-3602` | `const` matrix, row parameter, other arrays | F1, F4, F6 |
| `memory.adoc:1736-1738` | "a `static const` scalar is not supported yet" | F6 |
| `memory.adoc:1913-1914`, `:1945-1946` | `const` function-pointer objects | F11 |
| `memory.adoc:1994`, `verifying.adoc:1918` | `sizeof("abc")` | F10 |
| `memory.adoc:2030-2032`, `verifying.adoc:315` | byte arguments | F12 |
| `verifying.adoc:1843-1844`, `:1858`, `:1868`, `:1897` | the "not verified" lists | F1, F6, F8, F11 |
| `annotations.adoc:657`, `:680` | `owning` on a pointer to `const` | F7 |

Workarounds named: `reads` instead of `owns` (`memory.adoc:263`), and a plain number as index (`memory.adoc:2028`). `error-messages.adoc` does not mention `const`.

## 7. Owner questions (`W/internal/questions.md`)

- **580** (line 2415): told that "no port, acceptance item or vlibc function needs them". **"arrays here, the rest S15."**
- **592** (2478): `sizeof("abc")`, `static const` scalars and results into an argument go to S15 (a planning ruling, not a quoted owner answer).
- **584** (2440): the owner took the four functions plus `strcpy` and `memset`; `strchr` "cannot in this row".
- **644** (2836): `bool` and enumeration elements refused, S15 (orchestrator).
- **710** (3485): a `const` structure of function pointers is S15; a narrowing he "may reopen".
- **711** (3489): `const` arrays of function pointers built; every other `const` function-pointer object is S15's.
- **722** (3545): a `const` local or parameter that is a function pointer: accepted, (a).
- **743 (b)** (3662): one whose address is taken stays refused (default).
- **749** (3828): **yes**, a `const` table may be passed (`K *const *` parameter or local); every other cell stays S15's.
- **352** (71): a `const` row parameter: M4.6, now S15.

Question 78's own text is not in this file; it is quoted only through 580.

## Form → consumer

| Form | Consumer |
|---|---|
| F1 | none (710 invites the owner to reopen the callback structure) |
| F2 | none |
| F3 | none |
| F4 | none |
| F5 | none |
| F6 | none |
| F7 | none |
| F8 | none |
| F9 | none scheduled; nearest: the vlibc-more note above |
| F10 | none |
| F11 | none beyond what 749 already built |
| F12 | none; recorded home is M8, not S15 |

## Surprises

1. **The precedent cuts the other way.** M4.6's plan counted the owner's answer alone as consumer: "`const` arrays … | O (580)" (`W/.claude/plans/m4-6-chars-and-strings.md:110`). By that reading, 580's "the rest S15" covers most forms. The rule's text (`plan.md:177-181`) names only "an example the owner named". This looks like the first question to ask.
2. **F9 has two homes.** `s15.md:32-33` takes "a string atom on a result"; `m8.md:646` and the M4.6 plan send it to M8. For a function without a body, `annotations.adoc:229` already allows `p <= r && r < p + n`.
3. **Part of F7 is marked permanent.** `reject_owning_const_local.c` pins "0052 item 3 (permanent, 0047 N1)", yet `s15.md` lists it as a form to build.
4. **Not every message names S15,** though `s15.md:12` says so. The `owns`/`owning` texts (`encode.cpp:24879`, `32305`, `39106`, `50995`) and the F8 texts (`28905`, `28930`) name no session.
5. **`s15.md` is stale.** Its `encode.cpp` line numbers have moved (the structure local is now 42328, the member 50942, the `static const` scalar 21743), and the missing `(const int *)malloc` pin now exists. It also omits forms whose messages or pins name S15: `bool`, enumeration and typedef arrays, a missing initializer, explicit atoms on a `const` array, and K in a static initializer.
6. **The lint may block S15's tests.** It refuses "a structure global beside a `const char` array" and a `const` array beside many `static` locals (`m4.8.md:412`, `:422`).
7. **Order matters for F8.** Landing before the pin move means two F8 pins could change twice.

**Rule slips:** several commands used `2>/dev/null`, and one held a stray `cd /dev/null`, which cannot succeed. I created no files; the harness saved three oversized outputs in its own `tool-results` folder.
