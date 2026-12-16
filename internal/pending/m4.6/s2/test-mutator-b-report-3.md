# test-mutator-b report 3 (M4.6 session 2, Part B): counts after your changes; no run

**114 files** in the working tree (uncommitted): **30 positives** (P01 to P28 minus nothing: P01 to P27, the restored `.cpp` P28 `str_cpp_forms.cpp`, and two new: `str_term_index.c`, `str_term_pure_arg.c`), **52 twins** (49 + `str_cpp_forms_wrong.cpp`, `str_term_index_past.c`, `str_term_pure_arg_past.c`), **32 pins** (31 `cerastes-string`, 1 `cerastes-unsupported_annotation`). [R: `ls | wc -l`: 30, 52+32 = 84 in negative/.]

Your changes, done:
1. `str_reject_strlen_index.c` removed (`rm`). New positive `str_term_index.c` (`s[cerastes_strlen(s)] == 0` in an ensures, a `check` and a loop invariant; `s[cerastes_strlen(s) - 1]` in an ensures) with twin `str_term_index_past.c` (`s[cerastes_strlen(s) + 1]` in a check: `out-of-bounds` and `permission` at the line [I]). New positive `str_term_pure_arg.c` (a pure `ch_at(s, k)` with `k <= 100 && reads_range(s, k + 1)`, applied to `cerastes_strlen(s)` in an ensures and a check, the caller requiring `strlen <= 50`) with twin `str_term_pure_arg_past.c` (`ch_at(s, cerastes_strlen(s) + 1)`: `permission` at the check [I]). New pin `str_reject_strlen_offset.c` (`reads_range(t + cerastes_strlen(s), 1)`, tag `string`).
2. P11/N26 kept; the state file says what to do if the build refuses the walking copy.
3. `.cpp` pair restored (`str_cpp_forms.cpp`, mode c++20, with `cerastes::string/owns_string/strlen`; twin `str_cpp_forms_wrong.cpp`, postcondition at the return).
4. Q2 left as is.

Checks without a verifier: all 30 positives compile clean under gcc and clang in both modes (`native.sh`); `--check-headers` 9541 of 9572 (the 31 failures are the `cerastes-string` pins until the tag exists); every `expect ... @ L` equals its `// <- here` line (0 bad). `part-b-vir.md` now exists and fixes Q1 (`out-of-bounds`, NEW-Q for item 6 (ii), NEW-GF for (iii)): my expectations already match; no line changed because of it.

The state file `build/m4.6/s2/test-mutator-b-state.md` is a complete hand-over (generators, list, how to run on a frozen build with Part A's `env.sh`/`rt.py` pattern, every [I] expectation, the order P01 to P05 first, group V). Processes: none.
