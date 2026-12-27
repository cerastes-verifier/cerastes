# test-mutator-c, report 2 (S15 session 1): point 2 run; Part C drafts updated

W = the worktree, S = W/build/s15/s1, D = S/test-mutator-c.

## Outcome
The `const_obj_*` files, the two doc examples and `fnptr_cell_reject_const_struct_local.c` (109 files, every mode) end clean on the CURRENT build: **320 passed, 0 failed** (native-ok:
clang 61, GCC 61), `run_tests.py -j 10`, 151 s [R: `D/point2c.log`; `build/cerastes` of 12:52:03, sha256 24771839..].
`src/` changed at 12:51 (17:51Z), after my first run: the own-initializer refusal (`encode.cpp`) and another form of the loop `reads` repair (`lower.cpp`: `read_amount`).

**First run, on l3's sources** [R: `D/point2.log`, 17:36 to 17:41Z]: 314 passed, 6 failed (4 files). All four were faults of the tests, none of the verifier [I from the outputs].
No `expect:` line changed; originals in `D/before-point2-fix/`; rerun 24 of 24 (`D/point2b.log`).

| File (`const_obj_*`) | Was | Change |
|---|---|---|
| `local_arrays.c`, c++20 | front-end warning #550 "`g` was set but never used" (in C++ `(void)g` is no use) | `g` is compared in the `return` |
| `local_jumps.c` | `rejected cerastes-call_in_annotation` L95: `CERASTES_CHECK(get(&k) == n)` | the call stands before the check |
| `local_owning.c` | `lifetime` L17 (`*pp` compared without `live(*pp)`), `leak` L56: an `owning` parameter lends and gives back, so `put(p)` kept the block | `live(*pp)` added; `fill(p)` (`owning`, lends), then `put(p)` with `p == NULL \|\| owns_block(p)` takes the block |
| `negative/local_beside_list_wrong.c` (mine), c23 | front-end warning: `a` set but never used | `int use`, `return a[0];` |

## Table T-L's 24 programs, base against l3 [R: `D/tl.log`]
40 mode runs each, base and l3 back to back, 4 programs at a time: **same exit status and same error rows in all 40**. Highest ratio 1.35 (`owns_inner_const_cell.c` c++20
6.5 to 8.8 s; `loop_return_frame_const_array.c` c++20 10.2 to 13.8 s): **none slows by more than half**. The load average was about 32 in this phase. These are l3 times, not the 12:51 sources'.

## Report 1's finding is WITHDRAWN: the 16-element array is not slower
My copy of 12:11 has no `fz_arr_` string in it, l3 has [R: `grep -c -a`]: I measured a build from before the array freeze method [I]. Alone, three runs each [R: `D/time16-quiet.log`]:

| `const_obj_local_array_16.c` | base | l3 | l3, without the `const` |
|---|---|---|---|
| c23 | 57.0 / 29.2 / 28.7 s | 12.7 / 9.5 / 11.1 s | 45.0 / 29.4 / 29.2 s |
| c++20 | 23.8 / 21.5 / 18.9 s | 8.0 / 8.8 / 8.4 s | 19.5 / 21.8 / 20.0 s |

Under 10 runs at once the file (both modes) took 65 s.

## Not run
`run_contracts.py`: no new verified program has a `main`. `viper_mutate.py`: point 4, after Commit 2.

## Point 3, drafts only (`S/test-mutator/C/`; originals `D/C-as-received/`; edit script `D/drafts_c.py`)
clang and g++ accept them (224 compile runs); **not run by cerastes**; nothing in `tests/`.
- Write twins per frozen kind: array FIRST and LAST element, character array's terminator, table's last element, function-pointer local, an `owning` pointer's own cell; scalar, members, parameters, table, `int *const` were there.
- New twins per lifted refusal: `==` and difference across `const`, `owns_block`, member atom, double `free`, `owning` local and field leaks, a direct write through `(char *)K`. The literal-cast pair is now `.c` in both modes; a written cast that adds no `const` over `K` added.
- Expectations changed from my predecessor's, by reading [I]: `free` of a frozen local is `invalid-free` (free's token row speaks first), not `permission`; `owns_range` given a `static const` array is `rejected cerastes-unsupported_expression` (0075's read-only rule).

## For the orchestrator
1. Record 0078 item 13 says "`permission` gains ... at free". The rows give `invalid-free` with the "`const` object" text [I, from `block_rows`]; the sentence may want that word.
2. **Do not apply `partc_flips.py` as it stands:** `$S/t-f-c.md` item 1 measures TWO errors for `reject_owns_const_cell_inner.c` (L10 and L16); the script writes L16 only. Its item 4: `reject_owns_block_const.c` needs a caller (my draft `const_conv_owns_block_frozen.c` is such a twin, a separate file).

No counsel call. No process of mine is left. I am probably past 300k tokens [I]: give the next part to a fresh agent from `S/test-mutator-c-state.md`.
