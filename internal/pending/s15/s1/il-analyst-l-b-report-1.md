# il-analyst-l-b, report 1 (S15 session 1, Steps 2 and 3; 2026-12-25 ~16:10Z)

## Outcome
The freeze is in the lowering as record 0078 items 2 and 13 (filed, d3d55511bf) say. [R] The tree builds (`-Werror`); self-test 5414 lowering + 1709 rejection cases, 0 problems (5367+47, 1684+25);
the baseline's 10,734 self-test files ($S/base/st) are byte-identical; all 47 new programs give their expected result in Silicon ($S/il-analyst-l-b/sil, check.py: 0 mismatches);
`cl.c` through the real front end verifies, and its Viper differs from `spikes/out/cl_frozen.vpr` ONLY by the `internal` rows of the freeze and the two exact rows of the array exits.

## Built (files: src/vir/lower.cpp, src/viper/selftest_cases105.inc (new, git add -N), 2 lines of src/viper/selftest.cpp)
- `freeze`/`freeze_rows` at the end of `stmt()` and at a parameter's copy-in; `Fn::frozen` (taken at the jump, erased at the declaring block's and the switch body's close).
- exits (`scope_exit`, `array_scope_exit`) and `ap_perm` at the const share; `may_write` takes a share; the exact row `perm(loc(block_of(..), 0).v_T) == write / 2` behind the marked rows.
- switch option B: `edge_freezes` before the dispatch's jump without `default` and before each `break` of the switch that has not passed the freeze; not entered into the set.
- item 13 messages; internal errors for the shapes Part L does not have (positive identification: a frozen local = a scalar cell, a 1-D array of scalars, a structure of scalar cells and 1-D scalar arrays).

## Decisions / things to look at
1. **Message wording** [built]: "<what the program does>, but `x` is a `const` object": "writes `*p`, but `k` is a `const` object"; "calls `set`, which needs to own `k`, but `k` is a `const` object";
   "frees `p`, but `x` is a `const` object" (`owning` lend: "calls `f`, which needs to own the whole allocation `p` points to, but ..."). No existing text changes. `free` and `owning` arms: NO self-test case (not run).
2. **Read-only blocks have no such row**: check_program refuses a write, `owns` lend and `free` rooted at a read-only block before lowering (check.cpp 12984, 13013, 13074), so nothing is built there.
3. **`fz__<n>` locals** [built]: a structure's array member needs a bound local in the freeze (the lint's marked-row rule asks a variable). A `t__` temporary would renumber every later one and break
   unfreeze.py's byte identity, so the freeze has its own counter. lint-owner's report asks for `t__`: instead widen `FZ_TEMP_RE` to `(?:t|fz)__[0-9]+` (his file). [R] With that one change, on a copy, his lint accepts all 47.
4. **For the owner of $S/tools/unfreeze.py** (part-l-rows.md section 8): the exact array row, a structure's per-leaf exit rows and cells' `exhale` (no liveness atom), the edge freezes, `fz__` lines.
5. The order item 2 asks for is what Silicon gives: a kept share is reported by the array's marked row first. A freeze removed from one switch edge is reported by the new exact row (array) resp. the exit row (scalar).
6. Observation (completeness, no change from today): a loop whose body stores an `int` through a pointer loses a frozen ARRAY's values, as for any array; a frozen scalar keeps its value.
7. `text_of` and `block_call_rows` (for item 13) are not in the plan §1's list of my functions; they are not in S14's either (its diff of lower.cpp touches neither).

## Not run
The regeneration of the programs without a frozen local and unfreeze.py over it (edg-backend-b's step 3; not started by me, one at a time); run_tests.py; run_selftests.py; format.sh --check fails only on
src/backend/encode.cpp (not mine, in progress).

## Cases
cof_scalar* (10), pointer (2), fnptr, array* (7), loop before the declaration, struct* (6), plain struct (2), param* (4), jumps (2), branches (2), switch* (7: scalar/array, with/without default, vacuity,
nested), lent twice, recursion, goto past an unfrozen local; refusals cof_rej_* (il-analyst-v's list) and 4 cof_raw_* guards.

## counsel calls
None. Processes left running: none. Context is large: a fresh instance should take follow-ups (state: il-analyst-l-b-state.md).
