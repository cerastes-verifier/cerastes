# edg-backend-D, report 3: Audit X1's finding (a `#line` that only an erased reading processes)
Diff against report 2's state: S/edg-backend-D/x1-fix.diff (two_readings.{h,cpp}, selftest.cpp); binaries: S/frozen/edg-backend-D-c3.
How: every reading is listed (`--list`); an `L` record without a kind (preproc.c:2645) is a processed `#line` or linemarker, whatever its
flags; refused with `line_directive_in_verify` in the last gate unless it stands in a system file. The gate's record walk cannot run in a
preprocessing run: fe_wrapup_part_2 frees the IL before edg_main returns, and -E calls no back end (tried: segfault). A newline in a
`#line` name could forge listing records: a marker of the -E output that holds one is refused too.
The annotated reading is listed as well because `--list` prints a comment inside a `#` line as blanks (two tests flipped without it).
Self-test 1808. Flips on clang4, 25,957 runs each, default and libc++: none (57 fixture-directory rows rerun in their own trees: none).
The libc++ run was stopped at run 9,000 and resumed with 16 workers; both parts are in /work/flips-d5-libcxx.part{1,2}.
