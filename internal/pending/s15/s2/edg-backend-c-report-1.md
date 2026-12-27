# edg-backend-c, report 1: the three small fixes of Part G2 in the encoder

**Outcome: all three built in `g2-wt` (`src/backend/encode.cpp`, `internal/encoding.md`; nothing committed, `$W/src` untouched).** Build clean, `encode.cpp` format-clean [R]. No counsel call. None of the pin move's functions touched.

## What changed
1. **C++ namespace-scope constant expression over a member** (`static_assert(P.x == 3)`, `constexpr int n = P.x;`, an enumerator, a bound). The cause was the order of passes: structure initializers are read after all globals exist. `read_struct_init_early` (called from `ro_struct_leaf`) reads that one initializer at the first such use (same `read_global_init`, same `Global::leaves`); `resolve_global_inits` skips it. C is unchanged. Only a `constexpr` structure can be named there: for a plain `const` one the front end itself says #28 (standard C++) [R].
2. **C function-pointer member as a value.** `fn_source` records the folded member read (`FnSource::member`; positive identification: a dot chain to a variable of static storage whose structure type is `const`, the constant itself a function pointer, C only). Code, not a contract, `pure` function or quantifier, reads it from the block (`expr_node`, `is_fn_untyped`, `automatic_fn_initial` for automatic initializers). Now accepted: local, array and structure initializer, assignment, argument, `==`, `if`, `!`, and the same forms over a null member (by the block's read) [R probe matrix, `matrix.{base,new}.txt`]. A global or `static` initializer `= T.f` stays refused, as for the scalar.
3. **Refusal texts** (`const_struct_refusal`): tag and line unchanged.

## Texts that change (only programs with a `const` structure of static storage)
Old: `the type "S (a `const` struct global: const objects: S15, decision 0044 item 8)"` (global), and `a `static const` or `static constexpr` local variable that is not an array (...)` (`static` local struct, ordinary function).
New, `a `const` struct of static storage ...` (in the type's parentheses for a global, alone for a `static` local):
- `whose member `m` is an array of `bool` | of an enumeration | of pointers | of function pointers | of structures or of rows`, or `is `owning` or marked` ... `(M8, decision 0078 item 5)`
- `whose initializer is missing or is not a braced list of constants (M8, decision 0078 item 5)`
- `that is `thread_local`, weak, a static data member or a variable template` / `that is `volatile` or `_Atomic`` / `without a member` / `has a type this version does not hold at the const share` (same suffix)
- `that holds a list, a tree or other nodes (M8, record 0071 item 3)`
Unchanged: empty struct, a `float` member, a `volatile` global, a specification function's `static` local (other readers' texts).

## Evidence [R]
- **Base Viper** (`base-regen.log`, `vlibc.log`): 34478 files 0 differ, plus the 38 vlibc fixture files 0 differ.
- **G1's and G2's Viper:** g2a against my binary over `gl2-wt/tests` gives 240 files that differ (`g.log`). The cause is not my change: `src/vir/lower.cpp` in g2-wt was edited by another agent after g2a was frozen (the cell-split lines; `diff g2a-wt g2-wt`). So I linked two binaries from one snapshot of the current objects, differing only in `encode.cpp.o` (before = g2a's `encode.cpp`, sha equal; `refbuild.py`): **35098 files, 0 differ** (`rn.log`). The 240 are for the owner of that `lower.cpp` edit.
- **Rejections:** the 6174 current rejected runs that have a base output: 0 differ (`rej.log`). The 133 rejected runs the base lacks, g2a against new: 0 differ in exit, tag or line; 17 differ in text only, all `negative/const_stat_struct_reject_{bool_array,compound_literal,enum_array,extern,matrix,owning,pointer_array,struct_array,tentative}.c` (`newrej.log`).
- **Silicon:** my 4 probe tests as expected (2 verified, 2 `error check` twins at their line); the positives also run natively under GCC 16 and clang 21 with `-Werror`. A loop probe (`probe/loop.c` and `loop_wrong.c`): verified / `check` fails. The Viper of the 4 tests and of 12 other probes is clean under `gl2-wt`'s lint (16 files; taken before the tests got their `(void)` lines).

## For test-mutator
`edg-backend-c/tests/const_stat_struct_static_assert.cpp`, `const_stat_struct_fn_value.c` and `negative/*_wrong.*` (move to `tests/memory/`; `twin:` lines already point there). Headers are mine, not pre-registered from the record.

## Forms found, not built (each fails closed; yours to decide)
- **C++ `constexpr` structure, function-pointer member as a value** (`unop f = T.f;`, `f = T.f;`, argument, `return`, `==`, `if`, direct call `T.f(1)` with the refusal "a constant that is not an integer or a bool"): refused as before; a `const` (not `constexpr`) one is accepted. This is the same gap as point 2 in the other language (`cx.base.txt`, `cx.new.txt`). Likely the same hook without the C test, but I did not try it. I would fix it: a `constexpr` ops table is ordinary C++.
- Namespace scope, a structure that **holds a function pointer** (`constexpr Cfg C = {2, f}; static_assert(C.n == 2);`): still "before its initializer is read" (its functions do not exist yet at that pass). The same in a function body is accepted.
- Namespace scope, a pointer member naming a variable defined **below** the structure (`extern int h; ... {2, &h}; static_assert; int h;`): same text as before, on purpose (reading early would give a wrong reason).
- C `1 ? T.f : inc` stays refused, as the scalar's is in both languages (C++ accepts it for a `const` member).

## Process
Scratch: `$S/edg-backend-c/` (`bin/` holds my binary; the large outputs are removed). No process of mine is running. One file backup: `edg-backend-c/encode.cpp.before`.

## Addendum: C++ `constexpr` structure, function pointer member used as a value or called (built on request)
- The C-only test in `fn_source` is gone, and `reads_folded_member` now excludes a `static_assert` and a `case` value (`cx_.case_value`): without that a refused `static_assert` moved its line. `internal/encoding.md` updated, with the listed limits you named and `if (T.f)` / `!T.f` over a `constexpr` structure (refused, as a `constexpr` function pointer is; a `const` one is accepted). [R]
- Accepted [R probes]: initializer, assignment, argument, `return`, `==`, `T.f(1)`, a local `constexpr` initializer from the member (also `constexpr bool b = T.f != nullptr;`). Unchanged: contracts, `pure`, `static_assert`, global and `static` initializers. Another function type: refused in 8 forms with the same tag, line and text as for `const` (`probe/k/`). [R]
- Tests: `tests/const_stat_struct_fn_value_constexpr.cpp` (verified, native GCC 16 and clang 21 `-Werror`) and `negative/..._wrong.cpp` (`error precondition @ L49`), Silicon [R]; lint clean.
- Comparisons [R]: `gl2-wt/tests`, binaries differing only in `encode.cpp.o` (ref = the audited report-1 `encode.cpp`, saved as `encode.cpp.r1`): 35098 files, 0 differ (`rn2.log`). Rejections: 6174 base runs 0 differ (`rej2.log`); 133 new runs 0 differ in exit, tag or line, the same 17 texts (`newrej2.log`).
- Correction to "Process": `encode.cpp.before` now holds the report-1 version (a copy of `encode.cpp.r1`), not the original.
