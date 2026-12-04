# edg-backend report 8 (Task 9) - M4.5e2 session 3, instance 7, everything "local"

Edited nothing under src/ or tests/ (worktree encode.cpp is still blob a25401c1 = e2-edg50's). New files: build/m4.5e2/edg/{snap50.sh, run50.sh, cmp50.py, probe50/ (77 test-mutator files, copied unedited), probe50-out/ (+ .json), probe50-sum.txt, probe50-table.md, probe50-detail2.txt, probe50k/ (kept Viper + INDEX.md)}. Not committed. No background job left. Lane /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local: LOCAL LANE FREE at e2-edg50 (HEAD f5f140df, built, git status empty).

## FIRST
1. NOTHING VERIFIES AGAINST A REGISTERED ERROR ROW. No file whose registered rows contain an error or a rejection printed "verified". Checked by program (cmp50.py verdict VERIFIES-AGAINST-ERROR-ROW: 0).
2. NO EXIT 3 OUTSIDE THE NAMED LOUD SITES. 20 runs (10 files x 2 modes) exit 3, every one a loud "record 0065 ... Part C3/C4 builds it" internal error:
   - callers of an offset range: "a range permission atom at an offset reached call (the interval of a call beside an access)", "... reached call_atoms", "... reached site_root (a reader of the range atom's base)" (each "record 0065 item 8: Part C3 builds it"), at the callee's `requires` line: ptr_spec_range_offset_get_set.c (L9, L17), ptr_spec_range_offset_var.c (L10, 18, 26, 44), ptr_spec_elem_atom_get_set.c (L9, 16, 32, 39), ptr_spec_elem_atom_caller_wrong.c (L9), ptr_spec_offset_struct.c (L14, 22, 39, 46), ptr_spec_offset_struct_range_short_wrong.c (L15, 23), ptr_spec_range_offset_caller_short_wrong.c (L17), ptr_spec_range_offset_neg_k_wrong.c (L9);
   - the application's offset argument: "an element address as the pointer argument of a `pure` application (apply_node) reached lowering (record 0065 item 10: Part C4 builds it)": ptr_spec_apply_noread.c (L16, 24, 35, 36, 53, 54, 55, 56), ptr_spec_apply_noread_wrong.c (L19, 25, 43).
   No loop-place site (C3 B3) was reached by any file, and no `internal` row of any other text.
3. Pre-existing false alarm, unchanged: ptr_spec_elem_atom_zero.c (registered `verified`) fails `L28 postcondition: the postcondition of `use_first` may not hold` in both modes (same as report 6 finding 3: reproduced on the base commit, the value link `r == 7` through a lent one-element range; not an offset rule). ptr_spec_elem_atom_zero_wrong.c (its twin, matches its row `error permission @ L20`: "calls `set_first`, which needs to own `q[0..1)`, without owning it").
4. The still-refused quantifier and application bases are the ENCODER's old texts, and they still say "`&p[c]` and `p + c` are record 0065 item 10's, built by M4.5e2's Part C" (stale: the refusal is Part C4's, not built; the loud "apply_node" site is reached where the callee's `reads` does not name the pointer: `pick(p + 1, 0)` in ptr_spec_apply_noread*.c, where the encoder accepts the argument and the lowering stops). 11 files (forall_*, global_const_offset*, check_base_offsets, apply_offset_check_wrong) are rejected, fail closed, instead of verifying: see the table.

## (a) Composition and proof
Script build/m4.5e2/edg/snap50.sh (copy of snap49.sh on BASE refs/tmp/e2-il60). Names never used before.
| ref | commit | content |
|---|---|---|
| refs/tmp/e2-edg50 | f5f140df | e2-il60's tree + the worktree's encode.cpp (blob a25401c1): BOTH constants false |
| refs/tmp/e2-edg50p | 3108f242 | the same with kPointerArithmeticAnnotations {true} and kOffsetAtomsLowered {true} (blob 1ff1449f). PROBE ONLY; `git diff e2-edg50 e2-edg50p` is exactly the two constant lines |
`git diff --stat e2-il60 e2-edg50` is src/backend/encode.cpp only. (e2-il60's own encode.cpp blob is f47b2434, a different one; the il-analyst's snapshot carries the base encoder.)
Proof of e2-edg50 (closed): `bash build/m4.5e2/edg/proof-local.sh e2-edg50 e50` -> build/m4.5e2/logs/e50-proof.done (1 m 53 s wall, local); outputs <lane>/build/e2s3-e50/{vir,rej.txt,regen}:
- VIR self-test: "3838 lowering cases written, 691 rejection cases checked, 0 problems" (10 s local, load 1.1). The baseline's files: 7476 base files, 0 missing, 0 differ (all 3,738 baseline cases byte-identical, .vpr and .map); 200 new files (100 new .vpr = the il-analyst's new cases, 27 more than e2-il58's 73).
- rejections.py --base: 2758 runs, 4221 lines, "identical to build/e2s3-rejected-base.txt" (17 s local).
- regen_vpr.py: 7832 written, 0 missing (33 s in the tool, 47 s wall, load 2.7); vprdiff.py against build/e2s3-base/regen: "compared 7832 entries (7832 in both): 7832 identical, 0 differences".
- status lines 0; constants: kPointerArithmeticAnnotations {false} once, kOffsetAtomsLowered {false} once.
Result: no finding; neutral.

## (b) The second end-to-end probe (e2-edg50p, local lane; built 20:09, `cmake --build build/cmake -j 8`)
Runner `bash build/m4.5e2/edg/run50.sh <lane> <dir> <kdir> <out>` (the modes of each file's `// mode:` line; a .cpp c++20 only; 8 runs at a time under flock local-run.lock): 147 runs, 77 files (74 `.c`/`.cpp` of the set + 3 doc-examples), all in build/m4.5e2/edg/probe50/ (names are unique), wall 173 s; uptime at the start `20:11:23 load average: 3.92, 2.93, 5.29`. Per-run local times (8 in parallel): 9 to 20 s for a run that verifies or reports Silicon errors, 0 s for a front-end/encoder rejection or a loud internal error; the longest 20 s, so no test is near 60 s.
Comparison: `python3 build/m4.5e2/edg/cmp50.py build/m4.5e2/edg/probe50-out build/m4.5e2/edg/probe50` (a MATCH means the set of (outcome, category, line) equals the registered rows; a registered `native-ok` line is ignored). Counts: 47 MATCH, 20 MISMATCH, 10 WAITS (files; the verdict is the same in both modes except where a single mode is listed).
Exit codes of the 147 runs: rc=0 20, rc=1 56, rc=2 51, rc=3 20.
Whole table: build/m4.5e2/edg/probe50-table.md (below); full message texts of every MISMATCH and WAITS file: build/m4.5e2/edg/probe50-detail2.txt (and quoted in part (b2)).

### (b1) The table (`rej:` = rejected cerastes-unsupported_..., `err` = error; "both" = c23 and c++20 identical)
| file | mode | registered rows | outcome | verdict (local time of the run) |
|---|---|---|---|---|
| pointer_arithmetic_contract.c | both | verified | verified | MATCH (20s) |
| pointer_arithmetic_contract_error.c | both | err out-of-bounds @ L9 | err out-of-bounds @ L9 | MATCH (16s) |
| pointer_order_statement_error.c | both | err check @ L14 | err check @ L14 | MATCH (17s) |
| ptr_spec_apply_noread.c | both | verified | exit 3 at lowering (L16,24,35,36,53,54,55,56) | WAITS (0s) |
| ptr_spec_apply_noread_wrong.c | both | err check @ L19, err precondition @ L35, err invariant-entry @ L43 | exit 3 at lowering (L19,25,43) | WAITS (0s) |
| ptr_spec_apply_offset_check_wrong.c | both | err check @ L20, err check @ L32 | rej:expression @ L20, rej:expression @ L26 | MISMATCH (0s) |
| ptr_spec_check_add.c | both | verified | verified | MATCH (14s) |
| ptr_spec_check_add_wrong.c | both | err out-of-bounds @ L13 | err out-of-bounds @ L13 | MATCH (14s) |
| ptr_spec_check_base_offsets.c | both | verified | rej:expression @ L10, rej:expression @ L40, rej:expression @ L41, rej:expression @ L42, rej:expression @ L50, rej:expression @ L51, rej:expression @ L52, rej:expression @ L52, rej:expression @ L58, rej:expression @ L64 | MISMATCH (1s) |
| ptr_spec_diff_compare.c | both | verified | verified | MATCH (11s) |
| ptr_spec_diff_compare_wrong.c | both | err overflow @ L9 | err overflow @ L9, err overflow @ L9 | MATCH (13s) |
| ptr_spec_diff_no_order.c | both | err pointer-comparison @ L10 | err pointer-comparison @ L10 | MATCH (15s) |
| ptr_spec_diff_operations.c | both | verified | verified | MATCH (16s) |
| ptr_spec_diff_operations_wrong.c | both | err check @ L20, err check @ L30, err check @ L40 | err check @ L20, err check @ L30, err check @ L40 | MATCH (16s) |
| ptr_spec_diff_unsigned_wrong.c | both | err overflow @ L9 | err overflow @ L9 | MATCH (13s) |
| ptr_spec_diff_value_wrong.c | both | err postcondition @ L14 | err postcondition @ L14 | MATCH (15s) |
| ptr_spec_elem_atom_caller_wrong.c | both | err permission @ L19 | exit 3 at call/call_atoms/site_root (L9) | WAITS (0s) |
| ptr_spec_elem_atom_get_set.c | both | verified | exit 3 at call/call_atoms/site_root (L9,16,32,39) | WAITS (0s) |
| ptr_spec_elem_atom_other_element_wrong.c | both | err permission @ L12 | err permission @ L12 | MATCH (15s) |
| ptr_spec_elem_atom_zero.c | both | verified | err postcondition @ L28 | MISMATCH (18s) |
| ptr_spec_elem_atom_zero_wrong.c | both | err permission @ L20 | err permission @ L20 | MATCH (16s) |
| ptr_spec_forall_addr_deref.c | c23 | verified | rej:expression @ L11, rej:expression @ L15 | MISMATCH (0s) |
| ptr_spec_forall_addr_deref_wrong.c | c23 | err precondition @ L25 | rej:expression @ L11, rej:expression @ L15 | MISMATCH (0s) |
| ptr_spec_forall_offset_args.c | both | verified | rej:expression @ L10, rej:expression @ L14, rej:expression @ L22 | MISMATCH (0s) |
| ptr_spec_forall_offset_caller_wrong.c | both | err precondition @ L24 | rej:expression @ L10, rej:expression @ L14 | MISMATCH (0s) |
| ptr_spec_forall_offset_check_wrong.c | both | err check @ L16 | rej:expression @ L10, rej:expression @ L16 | MISMATCH (0s) |
| ptr_spec_forall_offset_index_wrong.c | both | err postcondition @ L18 | rej:expression @ L10, rej:expression @ L14 | MISMATCH (0s) |
| ptr_spec_forall_two_args_caller_wrong.c | both | err precondition @ L24 | rej:expression @ L10 | MISMATCH (0s) |
| ptr_spec_forall_two_args_one_root.c | both | verified | rej:expression @ L10 | MISMATCH (0s) |
| ptr_spec_forall_two_args_wrong.c | both | err postcondition @ L18 | rej:expression @ L10 | MISMATCH (0s) |
| ptr_spec_global_const_offset.c | both | verified | rej:expression @ L10, rej:expression @ L34, rej:expression @ L35, rej:expression @ L36 | MISMATCH (0s) |
| ptr_spec_global_const_offset_wrong.c | both | err check @ L20 | rej:expression @ L20 | MISMATCH (0s) |
| ptr_spec_invariant_preserved_wrong.c | both | err invariant-preserved @ L15 | err invariant-preserved @ L15 | MATCH (19s) |
| ptr_spec_invariant_unbounded_wrong.c | both | err out-of-bounds @ L15 | err out-of-bounds @ L15 | MATCH (20s) |
| ptr_spec_invariant_walk.c | both | verified | verified | MATCH (18s) |
| ptr_spec_local_array_pairs.cpp | c++20 | verified | rej:expression @ L11, rej:expression @ L18, rej:expression @ L25, rej:expression @ L33 | MISMATCH (0s) |
| ptr_spec_local_array_pairs_c.c | c23 | rej:expression @ L15, rej:expression @ L22, rej:expression @ L29, rej:expression @ L36 | rej:expression @ L15, rej:expression @ L22, rej:expression @ L29, rej:expression @ L36 | MATCH (0s) |
| ptr_spec_local_array_pairs_wrong.cpp | c++20 | err check @ L11 | rej:expression @ L11 | MISMATCH (0s) |
| ptr_spec_offset_struct.c | both | verified | exit 3 at call/call_atoms/site_root (L14,22,39,46) | WAITS (0s) |
| ptr_spec_offset_struct_addr_bound_wrong.c | both | err out-of-bounds @ L15 | err out-of-bounds @ L15 | MATCH (20s) |
| ptr_spec_offset_struct_range_short_wrong.c | both | err permission @ L33, err permission @ L42 | exit 3 at call/call_atoms/site_root (L15,23) | WAITS (0s) |
| ptr_spec_order_check_no_leak_wrong.c | both | err pointer-comparison @ L16, err pointer-comparison @ L29 | err pointer-comparison @ L16, err pointer-comparison @ L29 | MATCH (15s) |
| ptr_spec_order_do_once.c | both | verified | verified | MATCH (15s) |
| ptr_spec_order_do_once_wrong.c | both | err invariant-entry @ L15 | err invariant-entry @ L15 | MATCH (17s) |
| ptr_spec_order_members_wrong.c | both | err check @ L19 | err check @ L19 | MATCH (11s) |
| ptr_spec_order_negation_wrong.c | both | err check @ L12 | err check @ L12 | MATCH (11s) |
| ptr_spec_order_statement.c | both | verified | verified | MATCH (10s) |
| ptr_spec_range_offset_caller_short_wrong.c | both | err permission @ L29 | exit 3 at call/call_atoms/site_root (L17) | WAITS (0s) |
| ptr_spec_range_offset_get_set.c | both | verified | exit 3 at call/call_atoms/site_root (L9,17) | WAITS (0s) |
| ptr_spec_range_offset_neg_k_wrong.c | both | err permission @ L21 | exit 3 at call/call_atoms/site_root (L9) | WAITS (0s) |
| ptr_spec_range_offset_read_below_wrong.c | both | err permission @ L14 | err permission @ L14 | MATCH (14s) |
| ptr_spec_range_offset_var.c | both | verified | exit 3 at call/call_atoms/site_root (L10,18,26,44) | WAITS (0s) |
| ptr_spec_range_offset_write_wrong.c | both | err postcondition @ L15, err postcondition @ L23 | err postcondition @ L15, err postcondition @ L23 | MATCH (17s) |
| ptr_spec_range_result_wrong.c | both | err postcondition @ L13 | err postcondition @ L13 | MATCH (15s) |
| ptr_spec_reject_addr_value_positions.c | both | rej:expression @ L17, rej:expression @ L24, rej:expression @ L31, rej:expression @ L38 | rej:expression @ L17, rej:expression @ L24, rej:expression @ L31, rej:expression @ L38 | MATCH (0s) |
| ptr_spec_reject_diff_operands.c | both | rej:annotation @ L17, rej:annotation @ L25, rej:expression @ L33, rej:expression @ L40, rej:expression @ L51 | rej:expression @ L17, rej:expression @ L25, rej:expression @ L33, rej:forall_argument_mismatch @ L40, rej:expression @ L51 | MISMATCH (0s) |
| ptr_spec_reject_diff_qualifiers.c | both | rej:expression @ L10 |  | MISMATCH (0s) |
| ptr_spec_reject_elem_forms.c | both | rej:annotation @ L23, rej:annotation @ L30, rej:annotation @ L37, rej:annotation @ L45, rej:annotation @ L52, rej:annotation @ L60, rej:annotation @ L67, rej:annotation @ L74, rej:annotation @ L81, rej:annotation @ L88 | rej:annotation @ L23, rej:annotation @ L30, rej:annotation @ L37, rej:annotation @ L45, rej:annotation @ L52, rej:annotation @ L60, rej:annotation @ L67, rej:annotation @ L74, rej:annotation @ L81, rej:annotation @ L88 | MATCH (0s) |
| ptr_spec_reject_forall_addr_deref.cpp | c++20 | rej:annotation @ L16, rej:array_address_null_test @ L26 | rej:annotation @ L16, rej:array_address_null_test @ L26 | MATCH (0s) |
| ptr_spec_reject_global_null_c.c | c23 | rej:array_address_null_test @ L14 | rej:array_address_null_test @ L14 | MATCH (0s) |
| ptr_spec_reject_negative_constants.c | both | rej:annotation @ L26, rej:annotation @ L33, rej:annotation @ L40, rej:annotation @ L47, rej:annotation @ L54 | rej:annotation @ L26, rej:annotation @ L33, rej:annotation @ L40, rej:annotation @ L47, rej:annotation @ L54 | MATCH (1s) |
| ptr_spec_reject_new_forms.c | both | rej:expression @ L23, rej:expression @ L30, rej:expression @ L39, rej:expression @ L46, rej:expression @ L53, rej:expression @ L60, rej:expression @ L72, rej:annotation @ L80 | rej:expression @ L23, rej:expression @ L30, rej:expression @ L39, rej:expression @ L46, rej:expression @ L53, rej:expression @ L60, rej:expression @ L72, rej:annotation @ L80 | MATCH (0s) |
| ptr_spec_reject_partner_offsets.c | both | rej:annotation @ L14, rej:annotation @ L22, rej:annotation @ L30, rej:annotation @ L39, rej:annotation @ L47 | rej:annotation @ L14, rej:annotation @ L22, rej:annotation @ L30, rej:annotation @ L39, rej:annotation @ L47 | MATCH (0s) |
| ptr_spec_reject_pure_forms.c | both | rej:annotation @ L15, rej:annotation @ L21, rej:expression @ L27, rej:expression @ L33, rej:expression @ L39, rej:expression @ L47, rej:expression @ L52 | rej:annotation @ L15, rej:annotation @ L21, rej:expression @ L27, rej:expression @ L33, rej:expression @ L39, rej:expression @ L47, rej:expression @ L52 | MATCH (0s) |
| ptr_spec_reject_quantifier_bases.c | both | rej:expression @ L29, rej:expression @ L36, rej:expression @ L43, rej:expression @ L51, rej:expression @ L57, rej:annotation @ L66, rej:expression @ L79, rej:expression @ L87, rej:annotation @ L95, rej:annotation @ L102, rej:expression @ L110, rej:expression @ L117, rej:annotation @ L124, rej:expression @ L130 | rej:expression @ L29, rej:expression @ L36, rej:expression @ L43, rej:expression @ L51, rej:expression @ L57, rej:annotation @ L66, rej:expression @ L79, rej:expression @ L87, rej:annotation @ L95, rej:annotation @ L102, rej:expression @ L110, rej:expression @ L117, rej:annotation @ L124, rej:expression @ L130 | MATCH (0s) |
| ptr_spec_reject_range_forms.c | both | rej:annotation @ L21, rej:annotation @ L28, rej:annotation @ L35, rej:annotation @ L42, rej:expression @ L49, rej:expression @ L56, rej:expression @ L65, rej:expression @ L71, rej:annotation @ L83, rej:expression @ L90, rej:annotation @ L97, rej:annotation @ L104, rej:annotation @ L111 | rej:annotation @ L21, rej:annotation @ L28, rej:annotation @ L35, rej:annotation @ L42, rej:expression @ L49, rej:expression @ L51, rej:expression @ L56, rej:expression @ L58, rej:expression @ L65, rej:expression @ L71, rej:annotation @ L83, rej:expression @ L90, rej:annotation @ L97, rej:annotation @ L104, rej:annotation @ L111 | MISMATCH (0s) |
| ptr_spec_reject_static_pairs.c | both | rej:expression @ L20, rej:expression @ L26, rej:expression @ L32, rej:expression @ L38, rej:expression @ L44, rej:expression @ L50, rej:expression @ L57, rej:expression @ L68, rej:expression @ L79 | rej:expression @ L20, rej:expression @ L26, rej:expression @ L32, rej:expression @ L38, rej:expression @ L44, rej:expression @ L50, rej:expression @ L57, rej:expression @ L68, rej:expression @ L79 | MATCH (0s) |
| ptr_spec_result_add.c | both | verified | verified | MATCH (22s) |
| ptr_spec_result_add_bound_wrong.c | both | err out-of-bounds @ L13, err out-of-bounds @ L17, err out-of-bounds @ L20 | err out-of-bounds @ L13, err out-of-bounds @ L17, err out-of-bounds @ L20 | MATCH (20s) |
| ptr_spec_result_add_caller_wrong.c | both | err check @ L20 | err check @ L20 | MATCH (17s) |
| ptr_spec_result_add_wrong.c | both | err postcondition @ L14 | err postcondition @ L14 | MATCH (17s) |
| ptr_spec_result_order.c | both | verified | verified | MATCH (20s) |
| ptr_spec_static_neighbours.c | both | verified | verified | MATCH (13s) |
| ptr_spec_static_neighbours_vars_wrong.c | both | err check @ L14 | err check @ L14 | MATCH (14s) |
| ptr_spec_static_neighbours_wrong.c | both | err check @ L13 | err check @ L13 | MATCH (14s) |
| ptr_spec_struct_values.c | both | verified | err permission @ L18, err permission @ L49 | MISMATCH (12s) |
| ptr_spec_struct_values_wrong.c | both | err postcondition @ L19 | err postcondition @ L19 | MATCH (9s) |

### (b2) What each MISMATCH and WAITS is, with the full texts for the test-mutator
WAITS (10 files): see FIRST item 2. Nothing else to fix in the files: the rows wait on C3 B2 (callers) and C4 (apply_node).

MISMATCH, cause in the PROGRAM or the ROW (the test-mutator corrects):
- ptr_spec_struct_values.c (registered `verified`, both modes): extra `L18 permission: returns `&p[i]`, which may point outside the structures this function holds` (function `addr`: `0 <= i && i <= n`, the result may be `&p[n]`, one past the end) and `L49 permission: returns `q`, which may point outside the structures this function holds` (function `seek`: `r == p + n`, `q` ends at `p + n`). Part X's explicit `permission` row, correct for one-past-the-end results; `step` and `last` verify. Fix: the program (`i < n`; `r == p + n - 1` or `n` > 0 with the last element) or the registered rows. (Its twin ptr_spec_struct_values_wrong.c matches.)
- ptr_spec_reject_diff_qualifiers.c (registered `rejected cerastes-unsupported_expression @ L10`): `cerastes: error: ...: nothing to verify (no function with a body, and none called through a contract, in this file or its user headers)`, rc 2, no row at all: the file has only a bodiless declaration `int *unconst(const int *p) requires/ensures ...;`. Fix: give `unconst` a body, or call it from a function with a body (then the encoder's refusal of `r - p` over `const int *` is reached; not measured here).
- ptr_spec_reject_diff_operands.c (5 registered rows): missing `rejected cerastes-unsupported_annotation @ L17` and `@ L25` (the encoder reports them as `unsupported_expression`: "a difference of pointers, `p - q` in an atom's count, an atom's offset, an element's index (in a `check` and in a loop invariant too: `check(a[q - p] == 0)`; write the value as a local first) or a trailing argument of a quantifier (a position that reads no memory takes parameters and constants: M8, decision 0065 items 1 and 7, question 515) is not supported by "cerastes verify" (decision 0012)"), and L33 and L51 with the same text as registered (`unsupported_expression`); missing `rejected cerastes-unsupported_expression @ L40`: instead `L40 rejected cerastes-forall_argument_mismatch: the arguments of "cerastes_forall" for "nonneg" do not match its parameters: argument 2 has type "long", but the parameter "n" has type "int" (decision 0061)`, a program fault (the difference `q - p` is `long`, the pure function's parameter `int`).
- ptr_spec_reject_range_forms.c (registered 13+ rows; none missing): extra `L51` and `L58` (`unsupported_expression`: "a pointer to a row (a parameter `int a[][3]`) used as a value ... is not supported" at the `(void)m;` of the BODIES of `row_add`/`row_addr`: the older rule; the registered L49 and L56 `requires` rows are also reported. Fix: drop `(void)m;` or add L51/L58 rows (as in report 6).
- ptr_spec_elem_atom_zero.c: FIRST item 3 (a false alarm of the value link; a test row or a fix, the orchestrator's).
- ptr_spec_local_array_pairs.cpp (registered `verified`, c++20) and ptr_spec_local_array_pairs_wrong.cpp (`error check @ L11`): rejected, `L11` and `L25` "a difference of pointers, `p - q`, of two addresses inside one global, `static` or local-array object at constant offsets (`&g[1] < &g[2]`, `g + 1 < g + 2`, `&a[3] - &a[1]`, `&s.x < &s.y`) in an annotation: the front end may fold it to an integer constant, so it is refused in every position and mode (item 1, question 478; M8, decision 0065 items 1 and 7) is not supported by "cerastes verify" (decision 0012)", `L18` and `L33` the same for "an ordering comparison of pointers of two addresses inside ...". The file's own program writes exactly the refused folded forms in C++ (the `_c.c` twin, c23, matches because C does not fold them). Fix: the program, or a pin.
- ptr_spec_apply_offset_check_wrong.c (`error check @ L20, @ L32`): `L20 unsupported_expression: argument 1 of the application of 'sum_to' is a pointer the callee's `reads` names, and is not a pointer variable that is not address-taken or a named array (record 0062 item 4; `p + c` and `&p[c]` as such an argument are record 0065 item 10's, built by M4.5e2's Part C; any other argument: M8) is not supported by "cerastes verify" (decision 0012)` and `L26 unsupported_expression: argument 1 of the application of 'sum_to' is a pointer the callee's `reads` names, and is not a parameter of the function (record 0062 item 4; `p + c` and `&p[c]` as such an argument are M4.5f1's, record 0065 item 1; any other argument: M8) is not supported by "cerastes verify" (decision 0012)`. L26 is the `ensures` of `tail_sum` (`r == sum_to(&a[1], n - 1)`; not a registered row: the registered rows are L20 and L32) and is the encoder's refusal of a `reads`-naming callee's application at an offset in a contract (C4's, by item 10); the registered L32 is never reached (the run stops at the encoder's rejections).
MISMATCH, fail closed, C4's (the encoder refuses the new base forms in quantifiers and applications; nothing in these files is wrong; they wait for C4): ptr_spec_check_base_offsets.c (L10, 40, 41, 42, 50, 51, 52 x2, 58, 64), ptr_spec_forall_addr_deref.c and _wrong.c (c23 only: L11, L15), ptr_spec_forall_offset_args.c (L10, 14, 22), ptr_spec_forall_offset_caller_wrong.c (L10, 14), ptr_spec_forall_offset_check_wrong.c (L10, 16), ptr_spec_forall_offset_index_wrong.c (L10, 14), ptr_spec_forall_two_args_one_root.c, _wrong.c and _caller_wrong.c (L10), ptr_spec_global_const_offset.c (L10, 34, 35, 36) and _wrong.c (L20). The texts, each once:
  - "an element read under a quantifier whose pointer argument is not a pointer parameter (record 0061 item 1: `&p[c]` and `p + c` are record 0065 item 10's, built by M4.5e2's Part C; any other base that is not a bare pointer parameter is M8's, item 1) is not supported by "cerastes verify" (decision 0012)"
  - "an element read under a quantifier whose pointer argument is not a pointer variable or a named local array (record 0061 item 3: `&a[1]` and `p + 1` are record 0065 item 10's, built by M4.5e2's Part C; a loaded pointer is M8's, item 1) is not supported by "cerastes verify" (decision 0012)"
  - "a quantifier whose body has no element read indexed by the bound variable (record 0061 item 6; M8) is not supported by "cerastes verify" (decision 0012)" (a second row after the first: the same quantifier's body is not classified once its pointer argument is refused)
  - "argument 1 of the application of 'sum_to' is a pointer the callee's `reads` names, and is not a pointer variable that is not address-taken or a named array (record 0062 item 4; ...)" (above)
These are the only texts that still say "built by Part C"; they are the encoder's and stay until C4 builds them (or they are re-pointed when the il-analyst's C4 lands; the orchestrator's choice).

MATCH (47 files; both modes): pointer_arithmetic_contract.c, pointer_arithmetic_contract_error.c, pointer_order_statement_error.c, ptr_spec_check_add.c, ptr_spec_check_add_wrong.c, ptr_spec_diff_compare.c, _compare_wrong.c, ptr_spec_diff_no_order.c, _operations.c, _operations_wrong.c, _unsigned_wrong.c, _value_wrong.c, ptr_spec_elem_atom_other_element_wrong.c, _zero_wrong.c, ptr_spec_invariant_preserved_wrong.c, _unbounded_wrong.c, ptr_spec_invariant_walk.c, ptr_spec_local_array_pairs_c.c (c23), ptr_spec_offset_struct_addr_bound_wrong.c, ptr_spec_order_check_no_leak_wrong.c, _do_once.c, _do_once_wrong.c, _members_wrong.c, _negation_wrong.c, _statement.c, ptr_spec_range_offset_read_below_wrong.c, _write_wrong.c, ptr_spec_range_result_wrong.c, ptr_spec_reject_addr_value_positions.c, _elem_forms.c, _forall_addr_deref.cpp (c++20), _global_null_c.c (c23), _negative_constants.c, _new_forms.c, _partner_offsets.c, _pure_forms.c, _quantifier_bases.c, _static_pairs.c, ptr_spec_result_add.c, _add_bound_wrong.c, _add_caller_wrong.c, _add_wrong.c, ptr_spec_result_order.c, ptr_spec_static_neighbours.c, _neighbours_vars_wrong.c, _neighbours_wrong.c, ptr_spec_struct_values_wrong.c. (The file ptr_spec_diff_no_order.c matches now: the overflow row of the annotation difference of report 4 finding 1 is gone with e2-il60's change; ptr_spec_check_add_wrong.c matches in c++20 too: the test-mutator corrected `(void)a;`.) Whether a MATCH on an error row is the right reason is judged by category and line only.

## (c) Distinct NEW message texts printed (error rows, quoted in full; "[category]")
Offsets, element atoms and the element read:
- [permission] `calls `set_first`, which needs to own `q[0..1)`, without owning it` (ptr_spec_elem_atom_zero_wrong.c:L20: the element atom `owns(p[0])` as a one-element range; the place is spelled `q[0..1)`, the same spelling as a range `q[lo..hi)`).
- [permission] `reads `p[0]` without owning it: the object it points to may have ended` (ptr_spec_range_offset_read_below_wrong.c:L14: a read of `p[0]` below a range atom at `p + 1`; the callee's own body).
- [permission] `reads `p[i - 1]` without owning it: the object it points to may have ended` (ptr_spec_elem_atom_other_element_wrong.c:L12: the element atom of `p[i]` and a read of `p[i - 1]`).
- [postcondition] `the postcondition of `wrong` may not hold`, `... `bump_wrong` ...`, `... `at` ...`, `... `advance` ...`, `... `last` ...`, `... `step` ...`, `... `use_first` ...` (the usual text).
- NOT printed by any run, because callers of an offset range wait on C3 B2: the place's spelling in "... returns without owning ..." and in "the contract of f reads ... without owning it", and a "needs to own" text with an offset place (`p[1..n+1)` or similar): nothing to quote yet.
The element read `*(p + i)` and the value form: [out-of-bounds] `forms `p + i` before the start or beyond one past the end of the object `p` points into` (pointer_arithmetic_contract_error.c:L9; 4 rows), `forms `p + -1` before the start or beyond one past the end of the object `p` points into` (ptr_spec_result_add_bound_wrong.c:L17), `forms `&p[1]` beyond one past the end of the object `p` points into` (ptr_spec_result_add_bound_wrong.c:L20), `forms `&p[i]` beyond one past the end of the object `p` points into` (ptr_spec_offset_struct_addr_bound_wrong.c:L15), `forms `a + k` before the start or beyond one past the end of `a`` (ptr_spec_check_add_wrong.c:L13), `this loop invariant forms `p + m` before the start or beyond one past the end of the object `p` points into` (ptr_spec_invariant_unbounded_wrong.c:L15).
The difference's rows: [pointer-comparison] `subtracts `p` from `q`, which may not point into one object` (ptr_spec_diff_no_order.c:L10); [pointer-comparison] `compares `p` and `q` for order, which may not point into one object` (ptr_spec_order_check_no_leak_wrong.c:L16 and L30); [overflow] `the difference `q - p` may not fit in `long`` (ptr_spec_diff_compare_wrong.c:L9, 4 rows over both modes) and `signed `long` addition may overflow` (ptr_spec_diff_compare_wrong.c:L9); [check] `this `check` may not hold` (18 rows); [invariant-entry] `this loop invariant may not hold on entry` (ptr_spec_order_do_once_wrong.c:L15); [invariant-preserved] `this loop invariant may not be preserved by an iteration` (ptr_spec_invariant_preserved_wrong.c:L15); [permission] `returns `&p[i]`, which may point outside the structures this function holds` and `returns `q`, which may point outside the structures this function holds` (Part X, ptr_spec_struct_values.c:L18, L49).
(ptr_spec_diff_compare_wrong.c matches its registered row set at `L9 overflow` in both modes; the row's two overflow texts are one `q - p` row and one addition row.)

## (d) The lane, the kept Viper
LOCAL LANE FREE at e2-edg50: HEAD f5f140df detached, built (`cmake --build` linked cerastes, cerastes-fe), `git status --short` empty, constants {false} each once. Kept Viper: build/m4.5e2/edg/probe50k/ (76 .vpr + 76 .vpr.map; INDEX.md with a verdict per file and mode; rejected runs and loud internal errors keep nothing).

## Every run ("local")
- `bash build/m4.5e2/edg/snap50.sh` (no run; git commit-tree on a temporary index).
- `bash build/m4.5e2/edg/proof-local.sh e2-edg50 e50` (checkout, build, selftest, rejections --base, regen + vprdiff): 1 m 53 s wall.
- `git -C <lane> checkout -q -f --detach refs/tmp/e2-edg50p`; `flock build/m4.5e2/build.lock cmake --build build/cmake -j 8` (in the lane).
- `flock build/m4.5e2/local-run.lock bash build/m4.5e2/edg/run50.sh <lane> build/m4.5e2/edg/probe50 build/m4.5e2/edg/probe50k build/m4.5e2/edg/probe50-out`: 147 `<lane>/build/cerastes verify <file> --std=c23|c++20 --keep-vpr=...`, 8 at a time; wall 173 s; uptime at the start 20:11:23 load 3.92, 2.93, 5.29.
- `python3 build/m4.5e2/edg/cmp50.py ...` (reads only); lane back to e2-edg50 and rebuilt.
State file: build/m4.5e2/edg-backend-state.md.
