## THROWAWAY probeV: never to be joined (the rehearsal for Commit 6, requested by the coordinator while audit round E3b runs)
refs/tmp/e1e2d-e-probeV = 01e2959063db9b52d5a49e689fd6d01b537ed57c: parent refs/tmp/e1e2d-e-il209 (alias made; il209 = 0a6a11396b45, 4a + 4b PROVED, self-test 3301/553), tree = il209's src/vir and src/viper + j4's tests, scripts, doc examples and src/backend + edg46's internal/encoding.md, with ONE line changed in src/backend/encode.cpp (`kOpenValueDepth2 {true}`; the scratch file is build/m4.5e1e2d/probeV/encode.cpp, `diff` against edg46's shows only that line). Composed with a temporary index and `git hash-object -w` / `update-index --cacheinfo`; the worktree's files were not touched. `git diff probeV j4 -- src/backend internal/encoding.md tests scripts` shows only that one line. kOpenDepth3 stays false. Shipped to lane edg (status 0, built). Proof outputs: lane edg build/e1e2d-e-probeV/{vpr,vir}, record build/rejected-e-probeV.txt (copy build/m4.5e1e2d/probeV/rejected-e-probeV.txt, log rej-probeV.log, provev.log).

## 4b: THE ENCODER'S STATEMENTS (probeV)
Method: the TEMPORARY trace variant (build/m4.5e1e2d/edg-tools/mkdbg.sh over probeV's encode.cpp, dumper vir_dump.inc; never in a snapshot) built in lane edg, sources build/m4.5e1e2d/probeV/src/{u_forms,t_forms}.c, both modes (the C++ run is on a .cpp copy). Raw traces: build/m4.5e1e2d/probeV/trace/{c23,cxx20}/{u_forms,t_forms}.c.txt (`DUMP` lines). **The two modes give the same statements** (diff of the DUMP lines with `struct ` removed: empty, for both files). After the trace I re-shipped probeV CLEAN to lane edg (status 0, rebuilt) and ran everything below on the clean build.

Notation: `mem(x,k)` member k of the object at x; `el(a,i)` element; U = `struct U { int a; int m[2][2]; int b[2]; int c; }` (members 0 a, 1 m, 2 b, 3 c); T = `struct T { struct W v[2]; int k; }`, W = `{ int a[2]; int n; }` (members 0 v, 1 k).

### U: whole copy (`w = u;`, `u = u;`, `*p = *q;`, `*p = *p;`, and `struct U w = *p;`): all four are the same eleven-plus-seven statements, only the places differ
In order (shown for `w = u`; the self-copy has u on both sides, the pointer forms p/q):
1. `DECL copy_0 = *mem(u,0)` (a), `DECL copy_3 = *mem(u,3)` (c): the NON-array members are READ INTO TEMPORARIES first, in member order (named by the member's index).
2. `DECL copy_agg_0..3 = *el(el(mem(u,1),r),c)`: the four matrix cells read into temporaries, row major (r 0, c 0; 0,1; 1,0; 1,1).
3. `STORE mem(w,0) := copy_0`, `STORE mem(w,3) := copy_3`: `a`, then `c`, by stores from the temporaries.
4. `STORE el(el(mem(w,1),r),c) := copy_agg_k` four times, row major.
5. `COPY mem(w,2) <- mem(u,2)`: the `ArrayCopy` of `b`, LAST (a direct scalar array member is not read into temporaries).
Against the lowering's assumption ("every matrix cell READ into a temporary before the first store; `a` and `c` by stores, `ArrayCopy` of `b`, then the matrix stores"):
- **As assumed:** every matrix cell is read into a temporary before the first store, so `u = u` and `*p = *p` read all of a, c and the matrix before writing (the dependency the self-copy needs holds); `a` and `c` are stored from temporaries; `b` is an `ArrayCopy` of the destination member over the source member (for `u = u` and `*p = *p`: `COPY mem(u,2) <- mem(u,2)`, the Same relation; for `*p = *q`: the Maybe relation).
- **DIFFERS in order:** the `ArrayCopy` of `b` comes AFTER the matrix stores, not before them (the statement order is a, c, matrix cells, then b). Also a and c are read into temporaries `copy_0` and `copy_3` (the cases may have stored them straight from the source). Semantically immaterial: the four members are distinct places, and `b` is never read into a temporary, so after `*p = *q` stores to p's a, c and matrix the `ArrayCopy` reads q's `b`, which no earlier store of the same statement list writes (even when p == q: those stores write other members of the same object). So a lowering case written in the assumed order proves the same thing, but the text of the statements the cases ASSUME differs from the encoder's and any case that pins statement order (the il-analyst's `e1e2e_dcopy_*`) should be rewritten to: reads (a, c, four cells), stores a, c, four matrix stores, `ArrayCopy` b.
- Initialization from an object (`struct U w = *p;`): `DECL w` (no initializer), then the same list with `w` as destination: as the copy.
- Stored result `w = make();`: `DECL w` then `STORE &w := call make()` (ONE struct store of the call, no cells; the lowering's store-of-a-call, as assumed by the result cases).

### U: by-value call, return
- `sink(u)`: `EXPR call sink(agg<U>(*mem(u,0), *el(el(mem(u,1),0),0), *el(el(mem(u,1),0),1), *el(el(mem(u,1),1),0), *el(el(mem(u,1),1),1), *el(mem(u,2),0), *el(mem(u,2),1), *mem(u,3)))`: eight reads, the Aggregate's arguments in the order **a, m[0][0], m[0][1], m[1][0], m[1][1], b[0], b[1], c**. No temporaries, no statements before it.
- `return u;`: `RETURN agg<U>(` the same eight reads in the same order `)`.
- The order is `vir::value_cells`' (depth first, members in declaration order, every array's elements in index order, a matrix row major): the encoder's depth-2 value path is `object_value`'s `vir_index_depth(st) >= 2` branch, which takes `value_cells_of` = `vir::value_cells(t, "", false, &complete)` and reads `steps_address(a, vc.steps)` per cell (encode.cpp near line 17544; the same helper at the by-value argument, near 18191, and at 22926 for a leaf's cells). So one enumeration, cell for cell: **as assumed**. (The whole COPY above is NOT in value_cells' order as a whole: it reads the non-array members first, then the matrix cells in value_cells order, and copies direct scalar arrays by `ArrayCopy`; its cell reads inside the matrix follow `value_cells` of the matrix member. A copy is not a value, so item 12's one enumeration is not required of it; the matrix cells of a copy and of a value are the same cells in the same order.)

### T: whole copy and values (no direct array member, so no ArrayCopy at all)
`w = u;`, `u = u;`, `*p = *q;`, `*p = *p;`, `struct T w = *p;`:
1. `DECL copy_1 = *mem(u,1)` (k).
2. `DECL copy_agg_0..5 = *...`: the six cells of `v` in value_cells order: v[0].a[0], v[0].a[1], v[0].n, v[1].a[0], v[1].a[1], v[1].n (spelling `*el(mem(el(mem(u,0),e),0),j)` for a[j] and `*mem(el(mem(u,0),e),1)` for n).
3. `STORE mem(w,1) := copy_1`.
4. Six stores of the `copy_agg_k` into the same cells of `w`, in the same order.
No statement is an `ArrayCopy`. **As assumed** for every statement the il-analyst's report names: all reads precede the first store (so `u = u` and `*p = *p` are exact), `k` is stored by a store, the element cells are stored one by one. (If the cases for T assume `k` AFTER the element cells, that differs: the encoder stores `k` first.)
- `sink(u)` and `return u;`: `agg<T>(v[0].a[0], v[0].a[1], v[0].n, v[1].a[0], v[1].a[1], v[1].n, k)`: value_cells order, `k` last because it is after `v` in declaration order. Seven cells, as the type's limit allows.
- `w = make();`: `STORE &w := call make()`.
Both modes identical again.

### Verdict for the orchestrator
No form differs in a way that could make the lowering's proofs unsound: every depth-2 copy reads every cell it copies into temporaries before the first store (self-copy safe), and by-value arguments and results read the cells in `vir::value_cells` order. What differs from the lowering agent's ASSUMED statement text: (i) U's `ArrayCopy` of `b` is last, after the matrix stores; (ii) `a` and `c` are also read into temporaries (`copy_0`, `copy_3`) before any store; (iii) T's `k` is stored before the element cells. Cases that fix an order of statements should be rewritten from this list (a possible mismatch with the proved cases is for the orchestrator to decide; I changed nothing).

## PROBE V: slice 4a/4b end to end
Clean probeV build in lane edg (status 0), `provev.sh` (build/m4.5e1e2d/probeV/provev.sh, log provev.log), 61 s.

| Check | Result |
|---|---|
| regen into build/e1e2d-e-probeV/vpr | 7371 expected, 7371 written, 0 missing (22 s) |
| vprdiff vs the baseline | the same 2 differences as j4's (range_struct_marker.c, both modes: the test's source changed, explained in section "j4"); nothing else |
| vprdiff vs j4's regeneration (lane edg copy of j4's) | 7371 compared, **7371 identical, 0 differences**: no existing program's Viper changes, and no test of the tree has a depth-2 value in it |
| self-test | 3301 lowering cases, 553 rejection cases, 0 problems (il209's counts); no base case differs |
| rejections vs j4's record | rejected-e-probeV.txt 4020 lines (j4: 4028). ONLY the value rows of tests/memory/negative/matrix_reject_slice4_staging.c move: L30, L35, L44, L52 gone in both modes (by-value parameter, result, compound literal, copy); its depth-3 rows L20 and L25 stay; nothing else changes (`diff` of the two sorted records: those 8 lines). Header MISMATCH is 8 runs (j4's 6 + the staging pin's two modes, whose four value rows are expected to go at Commit 6) |
| backstop scan over the record | 2696 runs, 0 strict rows; the same 19 loose "an array of arrays" encoder rows |

### The value drafts (single-file runs of copies in lane edg build/pV; outside the plan's list, named as probes; both modes; expcheck.py)
| draft | expect | result (c23 / c++20) | time (c23 / c++20) |
|---|---|---|---|
| matrix_value_copy.c | verified | verified both | 11.2 s / 11.1 s |
| negative/matrix_value_copy_swapped.c | error check @ L18 | ok both | 12.7 s / 11.3 s |
| matrix_value_param.c | verified | verified both | 10.5 s / 10.3 s |
| negative/matrix_value_param_shifted.c | error precondition @ L26; uninitialized @ L39 | ok both (both rows) | 21.6 s / 11.4 s |
| negative/matrix_value_result_shifted.c | error postcondition @ L19 | ok both | 9.4 s / 8.8 s |
| matrix_value_limit_seven.c | verified | verified both | **71.5 s / 73.7 s (over 60 s)** |
| negative/matrix_value_limit_seven_wrong.c | error check @ L17 | ok both | 39.4 s / 27.0 s |
| negative/matrix_value_limit_eight.c | five rejections (L21 L26 L34 L42 L46) | C23 ok; **C++20: four of five, L34 NOT reported** | 0.0 s |
| negative/matrix_value_reject_reads.c | four rejections | ok both | 0.0 s |

**MISMATCH (header expectation, not unsound):** negative/matrix_value_limit_eight.c L34, `struct V8 v = (struct V8){{{...8 cells...}}};` (an INITIALIZER, not an assignment), is rejected in C23 and not in C++20. In C++ the front end treats `V8 v = (V8){...}` as a braced initialization of `v` (no value of 8 cells is built, the same path as `struct V8 v = {...}`), so the encoder accepts it and the result is right: probe lit_init.c (build/m4.5e1e2d/probeV/lit/) in C++20 verifies `init_lit` (`r == 8`) and `init_lit_wrong` (`r == 7`) fails its postcondition @ L13; the assignment form `b = (struct V8){...};` (probe lit_assign.c) is rejected in both modes with the 7-cell text. The header's "both modes" expectation for L34 is wrong for C++20 (to the test-mutator: split by mode, or move L34's statement to an assignment). The test-mutator's other drafts match.

### What must stay rejected with kOpenValueDepth2 open (probes in build/m4.5e1e2d/probeV/stay, copy in lane edg build/pstay, both modes, all at the front end's rejection stage, exit 2, 0.0 s; no exit 3, no `<verified>`)
- Depth 3 in every form: matrix_depth3.c, matrix_depth3_member.c, array_rows_param_depth3.c and their wrong twins (all `unsupported_type`/`unsupported_declaration`: "a leaf path of three index steps: depth 3 is built by the next step"); my s_d3_value.c (a depth-3 member by value), s_d3_copy.c (`*p = *q`), s_d3_elem_value.c / s_d3_elem_copy.c (an element structure with a matrix member: `struct T { struct W v[2]; }`, W with `int m[2][2]`, by value and copied) all rejected; the depth-3 rows L20 and L25 of the staging pin stay.
- Depth 4: s_d4.c rejected.
- A matrix of structures (question 363): s_matrix_of_struct_value.c (by value and copy) rejected; the pin matrix_struct_reject.c is unchanged in the record.
- More than 7 cells: s_eight_copy.c (`*p = *q`), s_eight_result.c (a return), the compound literal and the by-value parameter in matrix_value_limit_eight.c, and T with 6 + 2 cells as a parameter (L46) rejected; the 7-cell twin verifies.
- Question 364's two forms: matrix_value_reject_reads.c (4 rows) and my s_value_cell_contract.c (a requires reading `v.m[1][1]` of a value; `g().m[1][1]`): both rejected in both modes.
- Question 348's positions and its seventh route, 382, 383, 384: their pins (array_rows_struct_elem_member_reject_positions.c, _route7.c, matrix_member_reject_positions.c, matrix_member_nested_reject_*.c, array_rows_struct_elem_reject_markers.c, array_rows_reject_guarded_atoms.c, array_rows_struct_elem_nested_reject_positions.c, matrix_member_reject_old.c) are in the record and their rows are all unchanged against j4's; spot probes s_value_heap.c (`malloc` of a struct with a matrix member, C23: rejected "heap storage ..."; the C++ copy stops at the front end's own #144 on the `void *` conversion) and s_value_marker.c (`ref_to_uninit` on a pointer to U: rejected, `unsupported_annotation`).
Question 346's two listed rejections (`cerastes_old(gt.v[e].x)`, `fp(gt.v[1])` of a global structure in C) are in the record unchanged.

## STATE (probeV)
THROWAWAY probeV: never to be joined. Lane edg holds the clean probeV build (status 0); lane work still holds j4. Worktree untouched (src/backend, encoding.md, scripts/check.sh). Next free edg number: edg47. Waiting for audit round E3b's encoder items (Task 3).

---