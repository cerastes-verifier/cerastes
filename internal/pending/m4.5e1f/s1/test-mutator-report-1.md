# test-mutator, M4.5e1f session 1, Step 0: report 1 (2026-12-26, 22:58Z to 23:20Z)

Nothing under tests/, scripts/ or src/ changed. No commit, no `git add`. No counsel call. No process left running.

## 1. Pre-registered tests (48 files under S/test-mutator/drafts/memory and drafts/memory/negative)
- Generator: S/test-mutator/gen/gen.py (all but F3). Header and twin check over a mirror tree of tests/ with the drafts laid in and the two
  flipped pins removed: S/test-mutator/checkheaders.py, 48 drafts, 0 problems. The 17 positives compile with gcc, clang (c23) and g++,
  clang++ (c++20), `-Wall -Wextra -Werror -U__CERASTES__`, no output.
- Flips: F1 drafts/memory/range_call_reads_after_keep.c (new twin negative/range_call_reads_after_keep_gone.c, permission @ L38);
  F2 drafts/memory/range_call_reads_twice_after_keep.c (bodies gain `(void)p; (void)q;` for native-ok); F3
  drafts/memory/negative/range_call_reads_two_atoms_local.c (header only: lifetime @ L30, twin F2's file; same line count).
  When moved: remove negative/range_call_reads_unequal_pin.c and negative/range_call_reads_two_atoms_pin.c.
- Shapes: range_least_{scalars,offset,chars,struct,member_array,rows,matrix,reads_parts,guarded}.c, each with `borrowed` (reads_range or
  reads) and `owned` (owns_range or owns) callers, and negative/..._gone.c (element given away by `take` in `owned`) and ..._vacuity.c
  (false check in `borrowed`).
- Plus: range_least_{branch,two_keeps,fnptr,loop_body}.c, each with a ..._vacuity.c twin; negative/range_least_write_through.c and
  negative/range_least_twice_write.c (twins of range_least_scalars.c).
- Part C: struct_array_copy_after_keep.c, negative/..._vacuity.c, negative/..._gone.c. T-C's other copy shapes are not drafted.
- 394: call_keeps_owned_result.c (the planning's q394_nothing.c plus `(void)p;`), negative/call_keeps_owned_result_pin.c.
- Until session 2: negative/range_loop_after_keep_pin.c (twin range_loop_search.c), negative/range_const_array_after_keep_pin.c (twin
  const_array_range_arg.c).

## 2. T-S: S/t-s.md (all nine shapes are the table's first row)
minform.py: S/test-mutator/minform.py IN OUT [--mode inhale|witness|smoke] [--copy] [--count N] [--probe I]. Handles inner binders,
offsets, guards and copies. Copy mode was run on emitted Viper only (statement count checked), not through Silicon.

## 3. The drafts on the frozen base, both modes (S/test-mutator/base-run/*.out; summarize.py; max 14.6 s a run)
| draft | expect after the feature | base today |
|---|---|---|
| call_keeps_owned_result.c | verified | verified |
| negative/call_keeps_owned_result_pin.c | error permission @ L24 | error permission@L24 |
| negative/range_call_reads_after_keep_gone.c | error permission @ L38 | error permission@L38 |
| negative/range_call_reads_two_atoms_local.c | error lifetime @ L30 | error permission@L29 |
| negative/range_const_array_after_keep_pin.c | error permission @ L31 | error permission@L31 |
| negative/range_least_branch_vacuity.c | error check @ L33 | error permission@L32,check@L33 |
| negative/range_least_chars_gone.c | error permission @ L57 | error permission@L46,permission@L57 |
| negative/range_least_chars_vacuity.c | error check @ L39 | error permission@L38,permission@L47 |
| negative/range_least_fnptr_vacuity.c | error check @ L38 | error permission@L37 |
| negative/range_least_guarded_gone.c | error permission @ L49 | error permission@L40,permission@L49 |
| negative/range_least_guarded_vacuity.c | error check @ L33 | error permission@L32,permission@L41 |
| negative/range_least_loop_body_vacuity.c | error check @ L42 | error permission@L41 |
| negative/range_least_matrix_gone.c | error permission @ L49 | error permission@L38,permission@L49 |
| negative/range_least_matrix_vacuity.c | error check @ L31 | error permission@L30,permission@L39 |
| negative/range_least_member_array_gone.c | error permission @ L54 | error permission@L43,permission@L54 |
| negative/range_least_member_array_vacuity.c | error check @ L36 | error permission@L35,permission@L44 |
| negative/range_least_offset_gone.c | error permission @ L49 | error permission@L38,permission@L49 |
| negative/range_least_offset_vacuity.c | error check @ L31 | error permission@L30,permission@L39 |
| negative/range_least_reads_parts_gone.c | error permission @ L53 | error permission@L42,permission@L53 |
| negative/range_least_reads_parts_vacuity.c | error check @ L35 | error permission@L34,permission@L43 |
| negative/range_least_rows_gone.c | error permission @ L49 | error permission@L38,permission@L49 |
| negative/range_least_rows_vacuity.c | error check @ L31 | error permission@L30,permission@L39 |
| negative/range_least_scalars_gone.c | error permission @ L49 | error permission@L38,permission@L49 |
| negative/range_least_scalars_vacuity.c | error check @ L31 | error permission@L30,permission@L39 |
| negative/range_least_struct_gone.c | error permission @ L54 | error permission@L43,permission@L54 |
| negative/range_least_struct_vacuity.c | error check @ L36 | error permission@L35,permission@L44 |
| negative/range_least_twice_write.c | error permission @ L32 | error permission@L30 |
| negative/range_least_two_keeps_vacuity.c | error check @ L32 | error permission@L31 |
| negative/range_least_write_through.c | error permission @ L37 | error permission@L37 |
| negative/range_loop_after_keep_pin.c | error permission @ L23 | error permission@L23 |
| negative/struct_array_copy_after_keep_gone.c | error permission @ L35 | error permission@L35 |
| negative/struct_array_copy_after_keep_vacuity.c | error check @ L27 | error permission@L26 |
| range_call_reads_after_keep.c | verified | error permission@L30 |
| range_call_reads_twice_after_keep.c | verified | error permission@L32 |
| range_least_branch.c | verified | error permission@L32 |
| range_least_chars.c | verified | error permission@L38,permission@L48 |
| range_least_fnptr.c | verified | error permission@L37 |
| range_least_guarded.c | verified | error permission@L32,permission@L40 |
| range_least_loop_body.c | verified | error permission@L41 |
| range_least_matrix.c | verified | error permission@L30,permission@L40 |
| range_least_member_array.c | verified | error permission@L35,permission@L45 |
| range_least_offset.c | verified | error permission@L30,permission@L40 |
| range_least_reads_parts.c | verified | error permission@L34,permission@L44 |
| range_least_rows.c | verified | error permission@L30,permission@L40 |
| range_least_scalars.c | verified | error permission@L30,permission@L40 |
| range_least_struct.c | verified | error permission@L35,permission@L45 |
| range_least_two_keeps.c | verified | error permission@L31 |
| struct_array_copy_after_keep.c | verified | error permission@L26 |

All positives report `permission` at the call or copy today, except call_keeps_owned_result.c (394's twin, verifies, as intended).
No T-S shape verifies already (table row 3 is empty).

## 4. Facts the orchestrator and the il-analyst should know
1. **One keeping call does not fail today on a read lend**: `keep_slot` keeps half of a slot and a one-atom callee takes half of the first
   slot's share. The drafts keep twice (two_keeps: p[1] once, p[2] twice). Copies and loops fail after one keep.
2. **A function type cannot give liveness back alone** (0052 item 2a: `ensures(live(x))` with no `live` in `requires` is refused), so a
   keep through a function pointer shrinks the liveness share with the slot, and the lend's liveness term hides the need for the least.
   range_least_fnptr.c therefore holds a second liveness share (`live(q) && q == p`); without it the program verifies today.
3. A `const` row parameter is refused (S15, ruling 352), so rows and matrices are `int a[][3]` / `int a[][2][3]`.
4. "The lend in a loop body whose loop holds no place of the range": every `requires` range atom is a loop place, so the draft uses a
   block allocated in the body (`malloc(count * sizeof(int))`; a literal size is refused), with `abort()` at the end of the body.
5. "A `const` array": the pin uses a `static const int K[3]` (a read-only block, plan item 6). A local `const` array (0078's frozen
   local) is another form and is not drafted.
6. A callee with a `requires` read atom and no `ensures` at all keeps a share by section 3 item 2, so the wrapper's own caller
   (fnptr's `pass_it`) is marked too.

## 5. Not checked
- Whether each drafted positive verifies, and each twin reports its line, WITH the statement set in: only the T-S programs went through
  Silicon edited (the drafts' own edited runs are not in plan section 7). Static only: minform finds a first slot in every draft that
  lends one (none in write_through, the loop pin, the 394 pair; the copy drafts in --copy mode). The drafts' expected lines for after
  the feature are predictions until Part A.
- Harness `--check-headers` on the real tree: at the move.

## 6. Runs
- Base runs of the drafts: 96, plus reruns after redrafting (rows, matrix, fnptr, loop_body): at most 3 at a time, all through memrun.
- T-S: 27 base verifies (rows and matrix 6 again after the const change), 18 base Silicon (times), 49 edited Silicon.
- Outside section 7: 2 Silicon control runs showing the witness asserts can fail.

## 7. Addendum (after the advisor's read): three T-S rows, their drafts, the `none < amount` row
- T-S rows element_array, string_atom, predicate: S/t-s.md, all the table's first row. Files under S/test-mutator/t-s/<shape>/.
- New drafts (8): range_least_element_array.c (+ negative/_gone, _vacuity), range_least_string.c (+ _gone, _vacuity), range_least_predicate.c
  (+ _vacuity). 56 drafts, header and twin check 0 problems; the positives compile with gcc, clang, g++, clang++ `-Werror`.
- Base, both modes: each positive reports `permission` at both lends (borrowed and owned); each _gone twin at both; each _vacuity twin at both
  lends (the check is reached only after the feature).
- `none < amount`: the 13 element-given-away twins, run c23 with the statement set in (S/test-mutator/gonecheck/; not in section 7's list of runs,
  run for this question), each report exactly one `permission` at the header's line. No draft changes. The message printed is the atom's plain one
  (also for structures). The other drafts' edited behaviour stays unchecked until Part A.
