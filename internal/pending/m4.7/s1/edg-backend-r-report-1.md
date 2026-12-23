# edg-backend-r report 1 (M4.7 s1): Commit R's strings, the baseline, the proof

**Outcome: all done, no STOP.** The seven strings are in `src/backend/encode.cpp`; the rejection record is identical to
the base's; only the messages of the edit differ in the raw outputs. One base step ended rc=1 for a reason that is not a
file problem (below). One of the seven sites is printed by no rejection run (below). No decision is blocked on me.

## 1. The edit and build [R]
- `src/backend/encode.cpp` at :7638, :26165, :32261, :32440, :43609, :43659, :44312: `M4.7` (or `M4.7, M8`) -> `M8`,
  7 lines changed, 7 removed, nothing else (`git diff -U0`). sha256 `7fbc9e6f1db3df72d520e3bb2a72ea4c0d2003bd40705f6cc8c5d888c8575744`.
- Left in `src/`: :17036 and :43782 (a later part builds them).
- `flock build/m4.7/build.lock cmake --build build/cmake -j 8`: rc=0, no warning line. `scripts/format.sh --check`:
  "139 files conform".
- Frozen: `build/m4.7/s1/frozen/r/` (cerastes, cerastes-fe, cerastes-vir-selftest, SHA256SUMS, README); `build/`'s
  binaries matched its SHA256SUMS before and after the proof runs. (`cerastes-vir-selftest` was not relinked by this edit.)

## 2. The baseline at b22e7529 [R] (`build/m4.7/s1/base/`, DONE written; driver of the previous edg-backend)
- VIR self-test (st/): 4802 lowering cases, 1418 rejection cases, 0 problems; 16 s, done 21:23:56Z.
- its lint (st-lint): 4802 files linted, no file problem; rc=1 from the missing MANIFEST of a directory argument; 508 s, done 21:43:35Z (the log is that one line and the summary "1 problems in 4802 files"; not rerun).
- regeneration (vpr/): 12696 files expected, written 12696, missing 0; 671 s, done 21:35:07Z.
- corpus lint (vpr-lint): "12696 files clean" (run 20261221T212439Z-5f06b136), rc=0; 1513 s, done 22:08:48Z.
- rejections (rejections.txt): 4731 runs, 6873 lines, 0 MISMATCH, rc=0; 328 s (-j 2), done 21:40:35Z.
- raw outputs (rej-out/): 4731 files, every run exit 2; 183 s (-j 2), done 21:46:38Z. The texts quote s1/base-wt paths.

- `st-lint rc=1`: **4802 files linted, no file problem; rc=1 from the missing MANIFEST of a directory argument** (the
  log is that line and "lint_viper: 1 problems in 4802 files"). Not rerun, as told. The fault is in
  `s1/edg-backend/baseline.sh` (`lint_viper.py $O/st` where the recipe passes `st/*.vpr`).
- Against earlier counts: self-test 4802 / 1418 equals session 9's full check; regeneration 12696 (session 9's base:
  12380); rejections 4731 runs, 6873 lines (session 9's base: 4602, 6742). That the growth is session 9's new tests is [I].
- `base-wt` (`build/m4.7/s1/base-wt`) is still there; its binaries compile its `include/` in.

## 3. The proof of Commit R [R] (tree: the 7 strings and 16 test comments; `git diff b22e7529 -- src tests`: 17 files, 23+/23-)
HEAD moved during the run to `a66e596e` (the orchestrator's record commit); the diff of `src`/`tests` against b22e7529 is
the same 17 files.
- `scripts/rejections.py <new> --base base/rejections.txt -j 3`: "identical" (4731 runs, 6873 lines, rc=0, 152 s).
- `rejtexts.py edg-backend-r/rej-out build -j 3`: 4731 files, every run exit 2 (93 s). Compared with `base/rej-out` by
  `edg-backend-r/compare.py`: same 4731 names; 326 differ raw; **18 differ after normalizing the two worktree paths**,
  one line each, and each old line becomes its new line by exactly one of these replacements (checked by script, 0
  unexplained): `(a pointer to a function: M4.7)` 8 outputs; `` `void *` objects: M4.7, M8 `` 4;
  `a pointer to a function: M4.7;` 4; `a function type with an array parameter: M4.7;` 2. (Both sides need both roots
  replaced: `base-wt/third_party` is a symlink, so base outputs name `$W/third_party/vlibc` too.)
- `python3 scripts/run_tests.py --check-headers`: "10937 of 10937 headers ok, 0 orphan golden files, 1 skipped", rc=0.

**Site :32261 has no rejection run that prints it** (`the result of \`malloc\` converted to \`void *\`, or to a pointer
to nothing a type describes`): 0 of the 4731 base outputs hold that text, and no file of `tests/` or `doc/` does. Its
proof is the diff only. The 4 `void *` outputs are :32440's text. Six of the seven sites are exercised.

## The changed outputs, old and new line (`build/m4.7/s1/edg-backend-r/rejtexts.diff`)
```
files: base 4731 new 4731 only base 0 only new 0
CHANGED tests__memory__negative__reject_malloc_discarded_glibc.c.c++20.txt
  old: "tests/memory/negative/reject_malloc_discarded_glibc.c", line 13: error #cerastes-unsupported_expression: the result of `malloc` is not converted directly to a pointer to the object it allocates (`void *m = malloc(4)`, a discarded or tested result, an argument to a `void *` parameter): write `(T *)malloc(sizeof(T))`, or `(T *)malloc(n * sizeof(T))` for an array (`(char *)malloc(n)` for characters) (decisions 0047 item 11 and 0065 item 1; `void *` objects: M4.7, M8) is not supported by "cerastes verify" (decision 0012)
  new: "tests/memory/negative/reject_malloc_discarded_glibc.c", line 13: error #cerastes-unsupported_expression: the result of `malloc` is not converted directly to a pointer to the object it allocates (`void *m = malloc(4)`, a discarded or tested result, an argument to a `void *` parameter): write `(T *)malloc(sizeof(T))`, or `(T *)malloc(n * sizeof(T))` for an array (`(char *)malloc(n)` for characters) (decisions 0047 item 11 and 0065 item 1; `void *` objects: M8) is not supported by "cerastes verify" (decision 0012)
CHANGED tests__memory__negative__reject_malloc_discarded_glibc.c.c23.txt
  old: "tests/memory/negative/reject_malloc_discarded_glibc.c", line 13: error #cerastes-unsupported_expression: the result of `malloc` is not converted directly to a pointer to the object it allocates (`void *m = malloc(4)`, a discarded or tested result, an argument to a `void *` parameter): write `(T *)malloc(sizeof(T))`, or `(T *)malloc(n * sizeof(T))` for an array (`(char *)malloc(n)` for characters) (decisions 0047 item 11 and 0065 item 1; `void *` objects: M4.7, M8) is not supported by "cerastes verify" (decision 0012)
  new: "tests/memory/negative/reject_malloc_discarded_glibc.c", line 13: error #cerastes-unsupported_expression: the result of `malloc` is not converted directly to a pointer to the object it allocates (`void *m = malloc(4)`, a discarded or tested result, an argument to a `void *` parameter): write `(T *)malloc(sizeof(T))`, or `(T *)malloc(n * sizeof(T))` for an array (`(char *)malloc(n)` for characters) (decisions 0047 item 11 and 0065 item 1; `void *` objects: M8) is not supported by "cerastes verify" (decision 0012)
CHANGED tests__memory__negative__reject_malloc_truth_test.c.c++20.txt
  old: "tests/memory/negative/reject_malloc_truth_test.c", line 11: error #cerastes-unsupported_expression: the result of `malloc` is not converted directly to a pointer to the object it allocates (`void *m = malloc(4)`, a discarded or tested result, an argument to a `void *` parameter): write `(T *)malloc(sizeof(T))`, or `(T *)malloc(n * sizeof(T))` for an array (`(char *)malloc(n)` for characters) (decisions 0047 item 11 and 0065 item 1; `void *` objects: M4.7, M8) is not supported by "cerastes verify" (decision 0012)
  new: "tests/memory/negative/reject_malloc_truth_test.c", line 11: error #cerastes-unsupported_expression: the result of `malloc` is not converted directly to a pointer to the object it allocates (`void *m = malloc(4)`, a discarded or tested result, an argument to a `void *` parameter): write `(T *)malloc(sizeof(T))`, or `(T *)malloc(n * sizeof(T))` for an array (`(char *)malloc(n)` for characters) (decisions 0047 item 11 and 0065 item 1; `void *` objects: M8) is not supported by "cerastes verify" (decision 0012)
CHANGED tests__memory__negative__reject_malloc_truth_test.c.c23.txt
  old: "tests/memory/negative/reject_malloc_truth_test.c", line 11: error #cerastes-unsupported_expression: the result of `malloc` is not converted directly to a pointer to the object it allocates (`void *m = malloc(4)`, a discarded or tested result, an argument to a `void *` parameter): write `(T *)malloc(sizeof(T))`, or `(T *)malloc(n * sizeof(T))` for an array (`(char *)malloc(n)` for characters) (decisions 0047 item 11 and 0065 item 1; `void *` objects: M4.7, M8) is not supported by "cerastes verify" (decision 0012)
  new: "tests/memory/negative/reject_malloc_truth_test.c", line 11: error #cerastes-unsupported_expression: the result of `malloc` is not converted directly to a pointer to the object it allocates (`void *m = malloc(4)`, a discarded or tested result, an argument to a `void *` parameter): write `(T *)malloc(sizeof(T))`, or `(T *)malloc(n * sizeof(T))` for an array (`(char *)malloc(n)` for characters) (decisions 0047 item 11 and 0065 item 1; `void *` objects: M8) is not supported by "cerastes verify" (decision 0012)
CHANGED tests__memory__negative__reject_marked_field_function_pointer.c.c++20.txt
  old: "tests/memory/negative/reject_marked_field_function_pointer.c", line 9: error #cerastes-unsupported_annotation: "cerastes::ref_to_uninit" on the member `fn` of S (a pointer to a function: M4.7; decision 0058 item 4) is not supported by "cerastes verify" (decision 0037)
  new: "tests/memory/negative/reject_marked_field_function_pointer.c", line 9: error #cerastes-unsupported_annotation: "cerastes::ref_to_uninit" on the member `fn` of S (a pointer to a function: M8; decision 0058 item 4) is not supported by "cerastes verify" (decision 0037)
CHANGED tests__memory__negative__reject_marked_field_function_pointer.c.c23.txt
  old: "tests/memory/negative/reject_marked_field_function_pointer.c", line 9: error #cerastes-unsupported_annotation: "cerastes::ref_to_uninit" on the member `fn` of struct S (a pointer to a function: M4.7; decision 0058 item 4) is not supported by "cerastes verify" (decision 0037)
  new: "tests/memory/negative/reject_marked_field_function_pointer.c", line 9: error #cerastes-unsupported_annotation: "cerastes::ref_to_uninit" on the member `fn` of struct S (a pointer to a function: M8; decision 0058 item 4) is not supported by "cerastes verify" (decision 0037)
CHANGED tests__memory__negative__reject_marker_function_pointer.c.c++20.txt
  old: "tests/memory/negative/reject_marker_function_pointer.c", line 7: error #cerastes-unsupported_annotation: "cerastes::ref_to_uninit" on parameter "fp" (a pointer to a function: M4.7) is not supported by "cerastes verify" (decision 0037)
  new: "tests/memory/negative/reject_marker_function_pointer.c", line 7: error #cerastes-unsupported_annotation: "cerastes::ref_to_uninit" on parameter "fp" (a pointer to a function: M8) is not supported by "cerastes verify" (decision 0037)
CHANGED tests__memory__negative__reject_marker_function_pointer.c.c23.txt
  old: "tests/memory/negative/reject_marker_function_pointer.c", line 7: error #cerastes-unsupported_annotation: "cerastes::ref_to_uninit" on parameter "fp" (a pointer to a function: M4.7) is not supported by "cerastes verify" (decision 0037)
  new: "tests/memory/negative/reject_marker_function_pointer.c", line 7: error #cerastes-unsupported_annotation: "cerastes::ref_to_uninit" on parameter "fp" (a pointer to a function: M8) is not supported by "cerastes verify" (decision 0037)
CHANGED tests__memory__negative__reject_not_invalidating_function_pointer.c.c++20.txt
  old: "tests/memory/negative/reject_not_invalidating_function_pointer.c", line 8: error #cerastes-unsupported_annotation: "cerastes::not_invalidating" on parameter "fp" (a pointer to a function: M4.7) is not supported by "cerastes verify" (decision 0037)
  new: "tests/memory/negative/reject_not_invalidating_function_pointer.c", line 8: error #cerastes-unsupported_annotation: "cerastes::not_invalidating" on parameter "fp" (a pointer to a function: M8) is not supported by "cerastes verify" (decision 0037)
CHANGED tests__memory__negative__reject_not_invalidating_function_pointer.c.c23.txt
  old: "tests/memory/negative/reject_not_invalidating_function_pointer.c", line 8: error #cerastes-unsupported_annotation: "cerastes::not_invalidating" on parameter "fp" (a pointer to a function: M4.7) is not supported by "cerastes verify" (decision 0037)
  new: "tests/memory/negative/reject_not_invalidating_function_pointer.c", line 8: error #cerastes-unsupported_annotation: "cerastes::not_invalidating" on parameter "fp" (a pointer to a function: M8) is not supported by "cerastes verify" (decision 0037)
CHANGED tests__memory__negative__reject_owning_field_function_pointer.c.c++20.txt
  old: "tests/memory/negative/reject_owning_field_function_pointer.c", line 9: error #cerastes-unsupported_annotation: "cerastes::owning" on the member `fn` of S (a pointer to a function: M4.7; decision 0055 item 2) is not supported by "cerastes verify" (decision 0037)
  new: "tests/memory/negative/reject_owning_field_function_pointer.c", line 9: error #cerastes-unsupported_annotation: "cerastes::owning" on the member `fn` of S (a pointer to a function: M8; decision 0055 item 2) is not supported by "cerastes verify" (decision 0037)
CHANGED tests__memory__negative__reject_owning_field_function_pointer.c.c23.txt
  old: "tests/memory/negative/reject_owning_field_function_pointer.c", line 9: error #cerastes-unsupported_annotation: "cerastes::owning" on the member `fn` of struct S (a pointer to a function: M4.7; decision 0055 item 2) is not supported by "cerastes verify" (decision 0037)
  new: "tests/memory/negative/reject_owning_field_function_pointer.c", line 9: error #cerastes-unsupported_annotation: "cerastes::owning" on the member `fn` of struct S (a pointer to a function: M8; decision 0055 item 2) is not supported by "cerastes verify" (decision 0037)
CHANGED tests__memory__negative__reject_owning_function_pointer.c.c++20.txt
  old: "tests/memory/negative/reject_owning_function_pointer.c", line 8: error #cerastes-unsupported_annotation: "cerastes::owning" on parameter "fp" (a pointer to a function: M4.7) is not supported by "cerastes verify" (decision 0037)
  new: "tests/memory/negative/reject_owning_function_pointer.c", line 8: error #cerastes-unsupported_annotation: "cerastes::owning" on parameter "fp" (a pointer to a function: M8) is not supported by "cerastes verify" (decision 0037)
CHANGED tests__memory__negative__reject_owning_function_pointer.c.c23.txt
  old: "tests/memory/negative/reject_owning_function_pointer.c", line 8: error #cerastes-unsupported_annotation: "cerastes::owning" on parameter "fp" (a pointer to a function: M4.7) is not supported by "cerastes verify" (decision 0037)
  new: "tests/memory/negative/reject_owning_function_pointer.c", line 8: error #cerastes-unsupported_annotation: "cerastes::owning" on parameter "fp" (a pointer to a function: M8) is not supported by "cerastes verify" (decision 0037)
CHANGED tests__memory__negative__reject_owning_global_function_pointer.c.c++20.txt
  old: "tests/memory/negative/reject_owning_global_function_pointer.c", line 9: error #cerastes-unsupported_annotation: "cerastes::owning" on `g` (a pointer to a function: M4.7) is not supported by "cerastes verify" (decision 0037)
  new: "tests/memory/negative/reject_owning_global_function_pointer.c", line 9: error #cerastes-unsupported_annotation: "cerastes::owning" on `g` (a pointer to a function: M8) is not supported by "cerastes verify" (decision 0037)
CHANGED tests__memory__negative__reject_owning_global_function_pointer.c.c23.txt
  old: "tests/memory/negative/reject_owning_global_function_pointer.c", line 9: error #cerastes-unsupported_annotation: "cerastes::owning" on `g` (a pointer to a function: M4.7) is not supported by "cerastes verify" (decision 0037)
  new: "tests/memory/negative/reject_owning_global_function_pointer.c", line 9: error #cerastes-unsupported_annotation: "cerastes::owning" on `g` (a pointer to a function: M8) is not supported by "cerastes verify" (decision 0037)
CHANGED tests__scalar__negative__reject_typedef_function_array_param.c.c++20.txt
  old: "tests/scalar/negative/reject_typedef_function_array_param.c", line 7: error #cerastes-unsupported_declaration: a typedef or alias of a type that contains an array type without being one (a pointer to an array: M8; a function type with an array parameter: M4.7; decision 0024 item 6) is not supported by "cerastes verify" (decision 0012)
  new: "tests/scalar/negative/reject_typedef_function_array_param.c", line 7: error #cerastes-unsupported_declaration: a typedef or alias of a type that contains an array type without being one (a pointer to an array: M8; a function type with an array parameter: M8; decision 0024 item 6) is not supported by "cerastes verify" (decision 0012)
CHANGED tests__scalar__negative__reject_typedef_function_array_param.c.c23.txt
  old: "tests/scalar/negative/reject_typedef_function_array_param.c", line 7: error #cerastes-unsupported_declaration: a typedef or alias of a type that contains an array type without being one (a pointer to an array: M8; a function type with an array parameter: M4.7; decision 0024 item 6) is not supported by "cerastes verify" (decision 0012)
  new: "tests/scalar/negative/reject_typedef_function_array_param.c", line 7: error #cerastes-unsupported_declaration: a typedef or alias of a type that contains an array type without being one (a pointer to an array: M8; a function type with an array parameter: M8; decision 0024 item 6) is not supported by "cerastes verify" (decision 0012)
raw files differing 326 ; differing after path normalization 18
```

Processes: none of mine is running (my one auto-backgrounded poll was stopped with TaskStop; the proof command finished). Written Mon Dec 21 10:14:34 PM UTC 2026.
