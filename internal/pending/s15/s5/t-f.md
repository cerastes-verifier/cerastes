# Table T-F, Part M: the survey (test-mutator, S15 session 5, 2026-12-28; NO run; rule: record 0078 item 10 as filed, not yet amended)

Base: `9a8af61c23` with Part P applied. "Stays / flips" is read from the rule; it is a prediction until a run. Nothing was changed.

## The pins (every test file that has a structure with a `const`-qualified member; all others have none, see "Searched")

| # | File (tests/memory/negative/) | Today [R: header] | What the program does | Item 10 makes of it [I] | How sure |
|---|---|---|---|---|---|
| 1 | `reject_struct_const_member.c` | `rejected unsupported_declaration @ L8` (c23, c++20) | declares `struct C { const int c; int d; };`, uses no object; `ident(a)` returns `a` | flips to `verified` in both modes | high. It then sits in `negative/` with a `verified` header: it has to move to `tests/memory/` with an `error` twin (or `twin-exempt:`) |
| 2 | `struct_array_reject_members.c` | L26 (`const int a[4]`), L31, L46, L51, L56 | structures read as pointee parameters of a body that does nothing | the L26 line goes (the file stays `rejected` with L31, L46, L51, L56) | high for C; medium for C++ (see "C++"). **The plan's §2 and briefing say "L31": that is the `volatile` member; the `const` one is L26** [R: `grep -n "const int a\[4\]"` = 26] |
| 3 | `fnptr_cell_reject_const_member.c` | `decl L16` | automatic `struct ops a = {inc, 0};` with `int (*const cb)(int)`; `return a.cb(1) + a.k;` | flips to `verified` in both modes (the call's result is unconstrained; adding `a.k == 0` does not overflow) | medium-high; depends on Part M taking a `const` function-pointer member |
| 4 | `fnptr_node_reject_const.c` | `decl L13` | list node: `owning` `next` and `int (*const cb)(int)`; `use(n)` with `owns_block(n)` required and ensured, returns 0 | C: flips to `verified`. C++: open (heap), may stay `rejected` | medium: record 0076 item 9 kept it "S15"; a node type with a `const` member has to be accepted by the list readers too |
| 5 | `const_arr_reject_element_leaves.c` **(not in the plan's §2 list of Part M's pins)** | 11 rows, among them L39 (`const int x` in `struct fixed`) | element structures with refused leaves, in `static const` arrays; `F[1] = {{1}}` (L62) uses `fixed` | L39 goes (the other rows stay). If Part M refuses a `const` member in an element structure, the row moves to F's declaration (L62) instead | medium-high that L39 changes; the header comment says "a `volatile` or `const` member ... stays refused", so either way it needs a decision and the owner's word (an `expect:` line) |

## C++ (both-mode pins 2, 4; maybe 3)
Item 10: in C++ a member declared `const` is a `const` object in any storage, so a structure type with a `const` member "stays refused in a heap block there until Part M's amendment decides its form". Today's refusal is at the member's declaration; if the amended rule keeps refusing at a heap use only, pins 2 and 4 get a different C++ outcome (2: a pointer parameter is not known to be heap; 4: `owns_block` says heap). The amendment decides; a file may need split modes.

## Stay, no `const`-qualified member in the program [R: scan below]
- `const_obj_reject_*`, `const_stat_struct_*reject*` (an `owning` or marked member of a `const` structure included), `const_arr_reject_*` other than pin 5: unchanged.
- `reject_struct_constructor.cpp` (C++ class feature, M7): unchanged.
- `null_const_member_*` (positives and `_wrong`): "const member" there means a member of a `const` object: unchanged.
- The copies and lends of `struct_*`, `const_arr_member_*`, `const_arr_local_*`: unchanged.
- Doc examples and `tests/long/`: none has such a member.
- VIR self-test cases: none. `vir::StructMember` and `vir::StructLeaf` have no `const` flag today (`src/vir/vir.h`, `grep -n "const_member\|const member" src/vir src/viper` finds nothing), so no case can refuse a structure for one; Part M's new flag is off in every existing case. [R]
- vlibc's shim headers: no `const` member. [R: scan of `third_party/vlibc/include`]

## Texts (no `expect:` line, but `rejections.py` compares them)
`encode.cpp` near 60455 ("a `const` member (...; const objects: S15, decision 0043 item 2)") and near 60587 (the array member) and near 1030 ("a `const` array member (S15, decision 0063 item 2)") name S15; for the forms Part M leaves refused they want their new home.

## Order in `struct_info`, for edg-backend
Today `TQ_CONST` is tested before `volatile`/`_Atomic` (60453 to 60462), and for an array member before `volatile` (60585 to 60595). When the `const` branch goes, `const volatile` and `const _Atomic` members must still be refused by the next branch; drafts `const_mem_reject_volatile.c` pins it.

## Searched
A scan of `tests/` and `doc/modules/ROOT/examples/` for members of a `struct`, `class` or `union` whose own type is `const` (`const T m`, `T *const m`, `const T m[N]`, `R (*const m)(..)`): 5 files, the 5 rows above (`$S/test-mutator/scan.py`). Typedef-carried `const` members: the `typedef const` names of the tests are not used as member types (`grep`). `verified` tests have none, so no positive's outcome or Viper is touched by the rule.
