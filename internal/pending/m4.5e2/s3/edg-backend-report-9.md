# edg-backend report 9 (instance 8, Task 10; local, box down)

## FIRST
- Anything that VERIFIES against a registered error or rejection row: **none** (cmp50.py's VERIFIES-AGAINST-ERROR-ROW verdict occurs 0 times in 150 runs).
- Exit 3 that is not a named loud site: **none**. The only exit 3 (rc=3) are 4 runs (2 files x 2 modes), all the lowering's loud site "an element address as the pointer argument of a `pure` application (apply_node) reached lowering (record 0065 item 10: Part C4 builds it)".
- Nothing differs between the two modes of any file except ptr_spec_forall_addr_deref*.c, which are C-only files (probed in c23 only).

## (a) Composition and neutral proof
- refs/tmp/e2-edg51 = 690d204a544215e302dcc46306e04c255de7b845 (closed): e2-il64's tree (6b1ad1dc) + the session worktree's src/backend/encode.cpp, blob a25401c1baafd4a66f5baa044830ae6f3a193fce (unchanged since e2-edg49/50; both constants false: kPointerArithmeticAnnotations {false}, kOffsetAtomsLowered {false}; checked in the lane's file). Made by build/m4.5e2/edg/snap51.sh (a copy of snap50.sh with e2-il64 / e2-edg51).
- refs/tmp/e2-edg51p = 4e612fc52a10e4dc134b675267615cd29027df46 (blob 1ff1449f; both constants true; PROBE ONLY, never a commit candidate).
- Proof with build/m4.5e2/edg/proof-local.sh e2-edg51 e51 (summary build/m4.5e2/logs/e51-proof.done; outputs lane build/e2s3-e51/{vir,rej.txt,regen}); all runs "local":
  - VIR self-test: rc 0, "3901 lowering cases written, 689 rejection cases checked, 0 problems" (129 s local; uptime in logs/e51-vir.uptime, load 5). Against the local baseline's vir: 7476 base files, **0 missing, 0 differ**, 326 new files (163 new .vpr: il-analyst's new cases).
  - rejections.py --base build/e2s3-rejected-base.txt -j 8: rc 0, 2758 runs, 4221 lines, **identical** (571 s local; a loaded machine, the earlier proofs took 25 to 51 s).
  - regen_vpr.py -j 8: 7832 written, 0 missing (36 s local); vprdiff.py: **7832 identical, 0 differences**.
  - lane status clean (0 lines); constants 1 gate-false, 1 lowered-false.
  - Build: flock build.lock cmake --build build/cmake -j 8 (in the lane).

## (b) The third end-to-end probe (local lane on e2-edg51p)
Command: `flock build/m4.5e2/local-run.lock bash build/m4.5e2/edg/run50.sh <lane> build/m4.5e2/edg/probe51 build/m4.5e2/edg/probe51k build/m4.5e2/edg/probe51-out` (8 parallel, --keep-vpr, every file in the modes of its `// mode:` line; 204 s wall local, uptime before the run: load 7.1; table by `python3 build/m4.5e2/edg/cmp50.py probe51-out probe51` -> probe51-sum.txt, detail probe51-detail.txt). The set: a fresh copy of the test-mutator's corrected set (74 files under partC-tests/memory + 3 under doc-examples), unedited, in build/m4.5e2/edg/probe51/ (77 files; not under tests/).

Result: 77 files, 150 runs: **122 MATCH, 24 MISMATCH, 4 WAITS** (file level: 62 MATCH, 13 MISMATCH, 2 WAITS). Slowest MATCH (local time): ptr_spec_offset_struct.c 30 s in both modes, ptr_spec_range_offset_var.c 24 s; none near 60 s.

Not MATCH (all of them are C4's: the quantifier and application forms; nothing in these files is wrong):
| ptr_spec_apply_noread.c | both | WAITS | verified | exit 3 (apply_node, record 0065 item 10: Part C4) at L16,24,35,36,53,54,55,56 | 0 s |
| ptr_spec_apply_noread_wrong.c | both | WAITS | error check @ L19, error precondition @ L35, error invariant-entry @ L43 | exit 3 (apply_node, record 0065 item 10: Part C4) at L19,25,43 | 0 s |
| ptr_spec_apply_offset_check_wrong.c | both | MISMATCH | error check @ L20, error check @ L32 | rejected cerastes-unsupported_expression @ L20, rejected cerastes-unsupported_expression @ L26 | 0 s |
| ptr_spec_check_base_offsets.c | both | MISMATCH | verified | rejected cerastes-unsupported_expression @ L10, rejected cerastes-unsupported_expression @ L40, rejected cerastes-unsupported_expression @ L41, rejected cerastes-unsupported_expression @ L42, rejected cerastes-unsupported_expression @ L50, rejected cerastes-unsupported_expression @ L51, rejected cerastes-unsupported_expression @ L52, rejected cerastes-unsupported_expression @ L52, rejected cerastes-unsupported_expression @ L58, rejected cerastes-unsupported_expression @ L64 | 0 s |
| ptr_spec_forall_addr_deref.c | c23 | MISMATCH | verified | rejected cerastes-unsupported_expression @ L11, rejected cerastes-unsupported_expression @ L15 | 0 s |
| ptr_spec_forall_addr_deref_wrong.c | c23 | MISMATCH | error precondition @ L25 | rejected cerastes-unsupported_expression @ L11, rejected cerastes-unsupported_expression @ L15 | 0 s |
| ptr_spec_forall_offset_args.c | both | MISMATCH | verified | rejected cerastes-unsupported_expression @ L10, rejected cerastes-unsupported_expression @ L14, rejected cerastes-unsupported_expression @ L22 | 0 s |
| ptr_spec_forall_offset_caller_wrong.c | both | MISMATCH | error precondition @ L24 | rejected cerastes-unsupported_expression @ L10, rejected cerastes-unsupported_expression @ L14 | 0 s |
| ptr_spec_forall_offset_check_wrong.c | both | MISMATCH | error check @ L16 | rejected cerastes-unsupported_expression @ L10, rejected cerastes-unsupported_expression @ L16 | 1 s |
| ptr_spec_forall_offset_index_wrong.c | both | MISMATCH | error postcondition @ L18 | rejected cerastes-unsupported_expression @ L10, rejected cerastes-unsupported_expression @ L14 | 0 s |
| ptr_spec_forall_two_args_caller_wrong.c | both | MISMATCH | error precondition @ L24 | rejected cerastes-unsupported_expression @ L10 | 0 s |
| ptr_spec_forall_two_args_one_root.c | both | MISMATCH | verified | rejected cerastes-unsupported_expression @ L10 | 0 s |
| ptr_spec_forall_two_args_wrong.c | both | MISMATCH | error postcondition @ L18 | rejected cerastes-unsupported_expression @ L10 | 0 s |
| ptr_spec_global_const_offset.c | both | MISMATCH | verified | rejected cerastes-unsupported_expression @ L10, rejected cerastes-unsupported_expression @ L34, rejected cerastes-unsupported_expression @ L35, rejected cerastes-unsupported_expression @ L36 | 0 s |
| ptr_spec_global_const_offset_wrong.c | both | MISMATCH | error check @ L20 | rejected cerastes-unsupported_expression @ L20 | 0 s |

The texts (each once; C4's), from probe51-detail.txt:
- "an element read under a quantifier whose pointer argument is not a pointer parameter (record 0061 item 1: `&p[c]` and `p + c` are record 0065 item 10's, built by M4.5e2's Part C; any other base ... is M8's, item 1) is not supported by "cerastes verify" (decision 0012)" (forall_*, 2 variants: "not a pointer variable or a named local array (record 0061 item 3 ...)" for the check/invariant positions)
- "a quantifier whose body has no element read indexed by the bound variable (record 0061 item 6; M8) is not supported by ..." (a second row after the first: the same quantifier's body is not classified once its pointer argument is refused)
- "argument 1 of the application of 'sum_to' is a pointer the callee's `reads` names, and is not a pointer variable that is not address-taken or a named array (record 0062 item 4; ...) / is not a parameter of the function (record 0062 item 4; `p + c` and `&p[c]` as such an argument are M4.5f1's, record 0065 item 1 ...)" (apply_offset_check_wrong L20, L26; check_base_offsets L50 to 52, 58, 64; global_const_offset L35, 36 and _wrong L20)
- WAITS: lowering "an element address as the pointer argument of a `pure` application (apply_node) reached lowering" (ptr_spec_apply_noread*.c: the application with a read-free callee; built by C4's lowering step).

## Against report 8's table (20 MISMATCH, 10 WAITS, 47 MATCH)
- The five MISMATCH files the test-mutator corrected (ptr_spec_elem_atom_zero.c, ptr_spec_struct_values.c, ptr_spec_reject_diff_operands.c, ptr_spec_reject_diff_qualifiers.c, ptr_spec_reject_range_forms.c) now MATCH, and the two deleted files (local_array_pairs.cpp, _wrong.cpp, plus _c.c) are replaced by ptr_spec_reject_local_array_pairs.c, and the new pins ptr_spec_reject_member_via_arith.c and ptr_spec_reject_pure_own_contract.c, all MATCH.
- The 8 WAITS files of callers (elem_atom_caller_wrong, elem_atom_get_set, offset_struct, offset_struct_range_short_wrong, range_offset_caller_short_wrong, range_offset_get_set, range_offset_neg_k_wrong, range_offset_var) now MATCH (verify or report the expected row at the expected line, both modes).
- Still differing: the 13 MISMATCH files (the quantifier and application forms: apply_offset_check_wrong, check_base_offsets, forall_addr_deref and _wrong (c23), forall_offset_args / _caller_wrong / _check_wrong / _index_wrong, forall_two_args_one_root / _wrong / _caller_wrong, global_const_offset and _wrong) and the 2 WAITS files (apply_noread, apply_noread_wrong): each waits for C4 as the briefing says.

## (c) Kept Viper
build/m4.5e2/edg/probe51k/ (92 .vpr + .map pairs, INDEX.md with verdict and kept flag per run). "PROBE51 KEPT VIPER READY" is in the state file.

## (d) Draft
build/m4.5e2/edg/encoding-partC-draft.md (generated by build/m4.5e2/edg/mkdraft51.py, which reads probe51k and writes verbatim lines; not run again after the draft is read into encoding.md). Sections: item 7 (null and bound rows of a value form in a contract, a loop invariant and a check; an ordering is a statement; a difference, the one-object row and question 528's `overflow` rule with the lines that show it dropped under a direct comparison and kept in `(q - p) + 1`; the element read `*(p + 1)`), item 8 (the shape line `0 <= k`, the bounds, partners by count and offset, the call rows with the offset bound to `t__2`), item 9 (the element atom as a range of one, `owns(p[0])` against `owns_range(p, 1)` refused), item 10 left empty. Corrections found while drafting: none to the record. Notes for whoever folds it in: (1) the `reads_range` call rows were not quoted (same shape, `d_int` rows only); (2) the draft quotes the encoder's overflow rule only from `f_use_sum` and `f_relate`.

## (e) Lane
Lane /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local at refs/tmp/e2-edg51 (690d204a), built (cerastes, cerastes-fe, selftest), git status empty. No job of mine running.

## Runs (all local)
1. snap51.sh (snapshots). 2. proof-local.sh e2-edg51 e51 (self-test, rejections, regen, vprdiff; build ~ 1 min). 3. lane checkout e2-edg51p + cmake --build -j 8 (16 s). 4. run50.sh probe51 (204 s wall). 5. cmp50.py. 6. lane checkout e2-edg51 + cmake --build -j 8.
Leftovers: lane build/e2s3-e51/{vir,rej.txt,regen}; build/m4.5e2/edg/{probe51,probe51-out,probe51k,probe51-sum.txt,probe51-detail.txt,snap51.sh,mkdraft51.py,encoding-partC-draft.md}; refs e2-edg51, e2-edg51p.
