# edg-backend report 11 (session 3 of M4.5e2, Task 12; instance 10; all runs "local")

## FIRST
- Nothing VERIFIES against a registered error or rejection row (0 of 172 runs).
- No exit 3 except the one named loud site of C4: ptr_spec_apply_noread.c and ptr_spec_apply_noread_wrong.c (both modes, 4 runs, rc=3): "an element address as the pointer argument of a `pure` application (apply_node) reached lowering (record 0065 item 10: Part C4 builds it)". It is the pure-application framer/argument (C4), fail closed. No other exit 3.
- No message prints `[0..` for a non-zero offset (grep of all 172 outputs: none). Report 10's `q[0..m)` / `q[0..2)` are fixed on il68: see (c).
- No file changed its outcome against report 9 (probe51 set: 77 files in common, verdict, got-rows, sites and expect rows all equal).

## (a) Composition
`bash build/m4.5e2/edg/snap53p.sh` (copy of snap52p.sh with e2-il68 as base) made refs/tmp/e2-edg53p = f11d3bcbe3995f60540e441ce6e8af2d2e1ba2c6: the tree of refs/tmp/e2-il68 (abd106e7) with src/backend/encode.cpp = a copy of the session worktree's file (closed blob a25401c1baafd4a66f5baa044830ae6f3a193fce, unchanged) in which `kPointerArithmeticAnnotations {false}` and `kOffsetAtomsLowered {false}` were both switched to true by sed (probe blob 1ff1449f31e638562d14d02cf814d6347138576f). PROBE ONLY, never a commit candidate. Checked out detached in the local lane, `cmake --build build/cmake -j 8` (44 s, log build/m4.5e2/logs/e53p-build.log). No git operation on the branch; nothing committed; session worktree untouched except build/m4.5e2/ files.

## (b) The fourth probe
Command (local; load average before 6.13 4.48 3.05 at 23:19 UTC, after 43.2 28.4 13.9 from other tenants): `flock build/m4.5e2/local-run.lock bash build/m4.5e2/edg/run50.sh <lane> build/m4.5e2/edg/probe53 build/m4.5e2/edg/probe53k build/m4.5e2/edg/probe53-out` (8 parallel, 317 s wall, per-run `cerastes verify <file> --std=<c23|c++20> --keep-vpr=...`), then `python3 build/m4.5e2/edg/cmp50.py probe53-out probe53 > probe53-sum.txt`. Set: probe53/ = fresh unedited copy of 23 + 58 .c + 1 .cpp (ptr_spec_reject_forall_addr_deref.cpp, c++20 only) of partC-tests/memory{,/negative} = 82, plus the 6 doc examples = 88 files; 172 runs (3 files c23 only, the .cpp c++20 only, the rest both). Totals: **144 MATCH, 24 MISMATCH, 4 WAITS** (report 9's counts for the probe51 set; the 11 added files are all MATCH). Full table build/m4.5e2/edg/probe53-sum.txt, JSON probe53-out.json.

Non-MATCH (15 files; all are the quantifier/application pointer-argument forms of C4; every mismatch is a fail-closed REJECTION `cerastes-unsupported_expression` in place of the registered verdict, missing rows = the registered ones; none has another tag):
| file | modes | result |
|---|---|---|
| ptr_spec_apply_noread.c, ptr_spec_apply_noread_wrong.c | both | WAITS, rc=3 (the C4 loud site above) |
| ptr_spec_apply_offset_check_wrong.c | both | rejected L20, L26 (application arg: "is not a pointer variable that is not address-taken or a named array (...`p + c`/`&p[c]` ... are record 0065 item 10's, built by M4.5e2's Part C" at L20; "is not a parameter of the function (... M4.5f1's, record 0065 item 1)" at L26) |
| ptr_spec_check_base_offsets.c | both | rejected L10, 40-42, 50-52, 58, 64 (element read under a quantifier whose pointer argument is not a pointer variable...; "a quantifier whose body has no element read indexed by the bound variable") |
| ptr_spec_forall_addr_deref.c, _wrong.c | c23 | rejected L11, L15 |
| ptr_spec_forall_offset_args.c | both | rejected L10, 14, 22 |
| ptr_spec_forall_offset_caller_wrong.c / _check_wrong.c / _index_wrong.c | both | rejected L10, L14 (check_wrong: L10, L16) |
| ptr_spec_forall_two_args_one_root.c, _wrong.c, _caller_wrong.c | both | rejected L10 |
| ptr_spec_global_const_offset.c | both | rejected L10, 34-36; _wrong.c: L20 |
Distinct texts (5), quoted by their opening: (1) "argument 1 of the application of 'sum_to' is a pointer the callee's `reads` names, and is not a pointer variable that is not address-taken or a named array (record 0062 item 4; `p + c` and `&p[c]` as such an argument are record 0065 item 10's, built by M4.5e2's Part C; any other argument: M8)"; (2) same with "is not a parameter of the function (... `p + c` and `&p[c]` ... are M4.5f1's, record 0065 item 1; ...)"; (3) "an element read under a quantifier whose pointer argument is not a pointer variable or a named local array (record 0061 item 3: `&a[1]` and `p + 1` are record 0065 item 10's, built by M4.5e2's Part C; ...)"; (4) "a quantifier whose body has no element read indexed by the bound variable (record 0061 item 6; M8)"; (5) "an element read under a quantifier whose pointer argument is not a pointer parameter (record 0061 item 1: ... record 0065 item 10's, built by M4.5e2's Part C; ...)". Note for the orchestrator (wording, fail closed): texts 1, 3, 5 say these forms are "built by M4.5e2's Part C" while C4 has not landed; they must be re-worded or removed when C4 lands.

The 8 new files (all both modes, all MATCH, every printed row and its line equal the registered ones; no program or row looks at fault):
- ptr_spec_range_offset_loop.c: verified.
- ..._loop_below_wrong.c: `permission @ L14`: "writes `p[k + i - 1]` without owning it: the object it points to may have ended" (one error; no out-of-bounds joins).
- ..._loop_high_wrong.c: `out-of-bounds @ L15` then `permission @ L15`, as registered: "writes `p[k + i]` outside the object `p` points into" and "writes `p[k + i]` without owning it: ...".
- ..._loop_invariant_wrong.c: `permission @ L13`: "this loop invariant reads `p[0]`, which this loop does not hold" (one error).
- ptr_spec_range_offset_markers.c: verified.
- ..._markers_partial_wrong.c: `postcondition @ L14`: "returns without initializing every element of `p[1..4)`, which `cerastes::must_init` on `p` promises" (one error; the range is the right one: offset 1, count 3).
- ..._markers_read_below_wrong.c: `uninitialized @ L21`: "`a[0]` may be read here before it is given a value".
- ..._markers_ref_read_first_wrong.c: `uninitialized @ L12`: "`p[1]` may be read here before it is given a value".
The three doc examples new to this table (element_atom.c, range_offset.c, range_offset_error.c) MATCH as in report 10. The two files the test-mutator flagged UNSURE (loop and markers at a symbolic offset, local arrays calling an offset callee) verify as registered.
Against report 9 (probe51): no file changed outcome. Against report 10: the messages of range_offset_error.c and ptr_spec_range_offset_neg_k_wrong.c changed (below).

## (c) The messages that spell a range at an offset or an element atom's place (all identical in c23 and c++20; file:line are the file's own lines as probed)
Computed from the call's arguments and the callee's contract; all spelled elements are RIGHT:
1. range_offset_error.c:20: "calls `set_two`, which needs to own `q[1..1 + m)`, without owning it". Callee owns_range(p + 1, n), call set_two(q, m): elements 1..m+1 = `q[1..1 + m)`. Right (report 10 printed `q[0..m)`: fixed).
2. ptr_spec_range_offset_caller_short_wrong.c:29: "calls `set1`, which needs to own `q[1..4)`, without owning it". set1(q, 3, 7) against owns_range(p + 1, n): `q[1..4)`. Right.
3. ptr_spec_offset_struct_range_short_wrong.c:42: "calls `set_first_y`, which needs to own `q[1..4)`, without owning it" and again with " (the member `x` of every element)". set_first_y(q, 3, 9) against owns_range(&p[1], n): `q[1..4)`. Right. (Two errors at the call, one per member leaf; the registered row `permission @ L42` is one row.)
4. ptr_spec_elem_atom_caller_wrong.c:19: "calls `set_at`, which needs to own `q[n]`, without owning it". set_at(q, n, 5) against owns(p[i]), i = n: the element `q[n]`, spelled as an element, not `q[n..n + 1)`. Right.
5. ptr_spec_elem_atom_zero_wrong.c:20: "calls `set_first`, which needs to own `q[0]`, without owning it" (owns(p[0])). Right.
6. ptr_spec_offset_struct_range_short_wrong.c:33: "calls `set_y`, which needs to own `q[n]`, without owning it", again with " (the member `x` of every element)" (owns(p[i]) over a structure, i = n). Elements right; the suffix says "every element" for a place of ONE element: wording only, fail closed.
7. ptr_spec_elem_atom_other_element_wrong.c:12: "reads `p[i - 1]` without owning it: the object it points to may have ended" (a read of the code, spelled as written).
8. Loops and markers: ptr_spec_range_offset_loop_below_wrong.c:14 "writes `p[k + i - 1]` ..."; _loop_high_wrong.c:15 "writes `p[k + i]` outside the object `p` points into" / "writes `p[k + i]` without owning it: ..."; _loop_invariant_wrong.c:13 "this loop invariant reads `p[0]`, which this loop does not hold"; _markers_partial_wrong.c:14 "... every element of `p[1..4)`, which `cerastes::must_init` on `p` promises"; _markers_read_below_wrong.c:21 "`a[0]` may be read here ..."; _markers_ref_read_first_wrong.c:12 "`p[1]` may be read here ...". Right.
9. ptr_spec_range_offset_read_below_wrong.c:14 "reads `p[0]` without owning it: ..."; ptr_spec_offset_struct_addr_bound_wrong.c:15 "forms `&p[i]` beyond one past the end of the object `p` points into"; ptr_spec_result_add_bound_wrong.c:20 "forms `&p[1]` beyond one past the end ..." (code places, as written).
10. NOT spelled: ptr_spec_range_offset_neg_k_wrong.c:21: "calls `at_k`, which needs to own the range the pointer points to, without owning it" (call at_k(q, -1, 2) against owns_range(p + k, n): the elements are `q[-1..1)`). Correct verdict and line; the generic wording is the fallback where the offset has no spelling (a constant folded against a symbolic `k` and a negative argument). Report 10 printed `q[0..2)` here, a wrong spelling; the new text is not wrong.
Element atom spelling. The encoder builds the atom's text itself (src/backend/encode.cpp, the element-atom builder near `text = std::string(owns ? "owns(" : "reads(") + ...`): `owns(<place>)` or `reads(<place>)` with the place `p[i]` (a subscript) or `*(p + i)` (any other form), chosen by the resolved atom (owns vs reads), NOT by the source spelling, so it begins `owns(`/`reads(` for every spelling; lower.cpp's `range_atom_is_element` tests that prefix (`owns(` / `reads(`; a range atom's text is `owns_range(...)`/`reads_range(...)` or empty). The messages spell it as the ELEMENT (`q[n]`), never as `q[n..n + 1)`. Evidence of the spellings (extra files in build/m4.5e2/edg/probe53x/, not part of the set; 5 runs, kept Viper probe53xk/): `cerastes_owns(p[i])` (macro-free C function form, in c23 and c++20: set files), `cerastes::owns(p[i])` with `[[cerastes::requires(...)]]` (c++20): "needs to own `q[n]`"; `cerastes_owns(*(p + i))` (both modes): "needs to own `q[n]`"; `cerastes_reads(p[i])` (both modes): "calls `get_at`, which needs to read `q[n]`, without the permission to read it". The macros CERASTES_REQUIRES/ENSURES only wrap the attribute; no macro form of the atom itself exists in include/cerastes.h. Not tried: `reads(*(p + i))` with a non-constant, un-spellable offset (the `owns(p[...])` fallback text).

## (d) Kept Viper
build/m4.5e2/edg/probe53k/ (flat; 114 .vpr + 114 .map for the runs that reach Silicon; INDEX.md lists all 172 runs with verdict and whether kept). Rejected runs and the loud exit-3 runs keep nothing. PROBE53 KEPT VIPER READY. Also probe53xk/ (spelling files).

## (e) The slowest five runs (local times, 8 parallel; uptime at start 23:19:08 load 6.13, 4.48, 3.05; at end 23:26:06 load 19.35, 23.53, 13.59; another tenant was loading the machine: 43 at 23:24)
1. ptr_spec_offset_struct.c c++20 37 s (rc 0); 2. same, c23, 36 s; 3. ptr_spec_struct_values.c c23 35 s (rc 0); 4. same c++20 34 s; 5. ptr_spec_result_order.c c++20 32 s (rc 0). Next: ptr_spec_struct_values_wrong.c c23 31 s. None near 60 s. Run in parallel, so not isolated times. The three spelling files 12 to 13 s each.

## (f) Lane
Lane /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local back at refs/tmp/e2-edg51 (690d204a), rebuilt (log build/m4.5e2/logs/e53-lane-back.log), `git status --short` empty. "LOCAL LANE FREE at e2-edg51" in the state file.

## Not run
No neutrality proof (not asked); nothing under tests/; no rerun of older probe sets. Background jobs of mine: none (the flock/python processes in `pgrep` are the lint-owner's and il-analyst's).
