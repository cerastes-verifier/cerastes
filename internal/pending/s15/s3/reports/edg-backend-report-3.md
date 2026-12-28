# edg-backend report 3: orchestrator's decisions applied; proof against $S/base on frozen/s3d

**Outcome: base Viper identical (35818 of 35818 files; 0 differ), self-test base files identical, and the only base refusal texts that change are the 21 files of question 1532. But 10 of those 21 do not measure their listed outcome on frozen/s3d** (see "Questions"; 3 wait for il-analyst-L's point 6, 7 are yours). The proof is against $S/base (fceea164a0); HEAD is now e43d993730 (tests and lint only).

## Questions for you (1532 allows only the listed outcome)
1. `const_array_reject_{bool,enum,typedef,struct_elem,matrix,no_initializer}.c` (6): the declarations are now accepted, but the files have NO function, so the run ends "nothing to verify" (exit 2), not "verified". "verified" needs a changed program (e.g. a function that reads the array): the owner's word.
2. `array_rows_reject_const.c`: measures `lifetime` + `null-dereference` at L14, L19, L24, not the listed `permission` (the functions have no contract; the mutable form `int plain(int a[][3])` gives the same two on the base).
3. `const_obj_reject_{matrix_local,struct_array_of_structs,struct_rows}.c`: exit 3, "a freeze of ... reached lowering": point 6 (frozen aggregates) is not in s3d; their listed `verified` is to be measured on the final tree.
Context: well past 300k tokens: **replace me** (state: S/edg-backend-state.md). No counsel call. No process of mine is left but the watchdog.

## Since report 2 (all in src/backend/encode.cpp, internal/encoding.md)
- Your item 2 texts: folded pointer-cell comparison ("... read the cell into a local first", `const_pointer_cell_read`); C `struct S c = T[1];` with an array member ("declare the variable first and assign it", `struct_initializer`); namespace-scope expression over a pointer array ("use the expression in a function body"); `static_assert(sizeof("abc"))` ("write the size, or take the sizeof in a function body or a bound"). Listed under "Limits" in internal/encoding.md. All verified on probes; the pointer-comparison text also reaches the drafts.
- Item 3: clang-format run over the hunk; `scripts/format.sh --check` passes on the whole tree (178 files). The formatted tail the other branch must take:
      return fixed && !v->is_parameter && (f_get_type_qualifiers(v->type, TRUE) & TQ_VOLATILE) == 0U && integers &&
             in_verified_file(v->source_corresp.decl_position) && rejected_globals_.count(v) == 0U;
- Item 4: nothing (M8).

## Proof [R] (frozen/s3d: W as of 15:11Z, lower.cpp with il-analyst-L's points 1 to 5 ONLY; point 6 (frozen aggregates) is not in it, so **the proof must be repeated on the final tree**)
- Regeneration (`S/s3d`): 17884 files by base-wt's tests (0 differ) + 25 `vlibc_source_fixture` runs from W (`S/s3d-vl`, 50 files with maps, 0 differ) = all 17909 runs (35818 files with maps); 0 differ; nothing extra.
- Self-test (`S/s3d/st`): 11382 base files 0 differ, 192 new (ro7_*), 0 problems; 5787 lowering / 1826 rejection cases.
- Refusals (6720 runs, `S/s3d-rej`, `edg-backend/cmpraw.py`): front-end runs 296 compared with a wrapper for the frozen front end, 0 differ (`edg-backend/refe.py`); 32 vlibc-fixture refusals 0 differ (`tools/vlrej.py`); the rest differ in exactly 21 files (41 runs; `edg-backend/remaining.txt`), the 21 of question 1532.
- Outcomes of the 21: verified as listed (10 files): const_stat_struct_reject_{bool_array,enum_array,matrix,pointer_array,struct_array}.c (5), const_obj_reject_struct_{bool,enum,pointer}_array.c (3), fnptr_const_tab_reject_struct.c, reject_sizeof_string.c. `error out-of-bounds @ L26` as listed: fnptr_const_tab_reject_matrix.c (1). The other 10: see Questions.

## Self-test exit 1 in S/s3a
21 problems, all `(lowering) ro7_*` (bool/enum/ptr/struct/matrix/members: keeps_at_call, keeps_at_return, wrong_ensures; matrix/members/struct index_invariant_fail). **cof_raw_matrix_member is NOT among them.** They were il-analyst-L's then-unfinished lowering: frozen/s3d's run has 0 problems (5787 lowering, 1826 rejection cases), base files 0 of 11382 differ, 192 new files.

## kept_constant (briefing 2, Step B): NO new call site; every value of a new shape goes through an existing reader that calls it (lines of the frozen encode.cpp)
- `read_array_element`: L22791 (cells of 1-D arrays, rows, element-structure leaves via `read_aggregate_elems`/`build_value_tree`, member arrays of `const` structures); a string's bytes (`el.lit`) return before it (record 0020).
- `read_struct_global_init`, scalar leaf: L22471.  `constant_value` (automatic locals' initializers, the bound): L19197.  `fn_initial_constant` (function-pointer cells): L45161.
- `decimal_value`: L53024 (the literal index of `folded_const_path`; the null-pointer tests).
- Read no constant value: zero/rest, `pointer_cells_only` (kinds only; the values are read by `read_array_element`), `sizeof_literal_ok`/`parenthesized_macro_is_literal` (string bytes), `folded_const_path` (leaves only, never the constant).

## Drafts on frozen/s3d (S/edg-backend/drafts/out-s3d.txt): 162 runs ok, the rest
- frozen aggregates: internal "a freeze ... reached lowering" (point 6, il-analyst-L).
- the points of report 2 (header htab[1].hi; folded `&x` comparisons, now with the new text; local row pointer; element tags; second errors; `free((void *)M)`; `sizeof(MSG)` accepted).

## Notes for the successor
- `S/tools/vlrej.py` fixed (base's command is relative `build/cerastes`). A rejtexts run with a frozen binary needs `frozen/<name>/cerastes-fe.sh` with `<cerastes.h>` from W/include: `edg-backend/rej.sh <frozen> <out> [jobs]` writes it.
- Watchdog pid 1266631 (mine, 50400 s from 14:07Z) left running for the session. `S/base-wt` and `S/frozen/{base,s3d}` stay.
