# test-mutator-c, report 1 (S15 session 1): point 1 done

**Correction (report 2): the "twice the base" finding below is WITHDRAWN. It was measured on a build without `fz_arr_T`; on l3 the file is faster than the base.**

W = the worktree, S = W/build/s15/s1.

**Outcome.** Point 1 is in `tests/memory{,/negative}`, nothing staged. All 14 files touched or checked give their pre-registered outcome in each mode on a copy of
`build/cerastes` of 12:11 (`S/test-mutator-c/bin/cerastes`, sha256 b8431afe..) [R: `S/test-mutator-c/probe/`], after ONE correction of mine (below). Headers 13978/13978;
clang and g++ accept all `const_obj_*` native-ok files (61 compile runs) [R]. These are probes, not the point-2 run.

**One finding: a `const` array of 16 elements costs about twice the base's time** [R: `S/test-mutator-c/time16*.log`, one run each, one at a time, machine shared]

| `const_obj_local_array_16.c` | c23 | c++20 |
|---|---|---|
| base (`S/frozen/base`) | 44.8 s | 27.5 s |
| Part L, as written | 94.8 s | 53.7 s |
| Part L, the same file without the `const` | 33.8 s | 22.0 s |

Counsel report 1 asked for "back to me" past 1.5 times the base at 16 elements; the plan's time rule says more than half is reported. Every run verifies. Under three
runs at once c23 took 106 s. Not isolated further; 64 elements not measured.

**What changed**
- `const_obj_local_loop_reads.c`: `pointer_cell` now ends `return c == NULL;`. My first correction (`int *r = *c;`) failed `lifetime` too (L55), so `*c` cannot be read
  after that loop at all without liveness of `**c`. `expect:` unchanged (`verified`). Its two twins are unchanged and pass.
- `const_obj_struct_copies.c`: `member()` moved out; `adds_const()` added (`const struct S m = n;`, then `n.x = 0`), `ensures r == 13`.
  `negative/..struct_copies_wrong.c` rewritten for it (`check @ L19`); new `negative/..struct_copies_keep.c` (`lifetime @ L23`: kills a dropped freeze after a copy).
- New c23-only `const_obj_struct_copies_braced.c` + `_braced_wrong.c` (`check @ L24`), each with `// c-only:` (record 0044 item 15).
- Frozen array of 16: `const_obj_local_array_16.c` + `negative/.._16_keep.c` (keeps the LAST element, `lifetime @ L17`: the one twin that sees a freeze of 15).
- Array beside an owned list: `const_obj_local_beside_list.c` + `_keep.c` (`lifetime @ L31`) + `_wrong.c` (`check @ L26`).
- The `const` character array from a string lent to a string parameter: it exists (`const_obj_local_arrays.c` L58, L61). It had no twin over a character array:
  new `negative/const_obj_local_string_keep.c` (`lifetime @ L17`, the last element, `fz_arr_char`).

Two header lines of my own new files named the line beside the error line at first writing; corrected before any run. Counsel calls: none.
