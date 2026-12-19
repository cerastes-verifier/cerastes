# test-mutator-m3 (M4.6 session 7): Part M's mutation survivors and two S61 (e) fixtures

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s7`). Role `test-mutator-m3`: report
`$S/test-mutator-m3-report-<k>.md`, state `$S/test-mutator-m3-state.md`, scratch `$S/test-mutator-m3/`. **Machine share
3; you hold the session's one `run_tests.py` runner.** Your files: new files under `tests/` only (never an existing
test's `expect:` line). The final Part M build is `$S/frozen/m3/` (snapshot `refs/tmp/m4.6-s7-m3`); run `run_tests.py`
through the wrapper test-mutator-m used (`$S/test-mutator-m-state.md` says where; point it at `frozen/m3`). Read
`$S/test-mutator-m-report-5.md` (the `viper_mutate.py` lane over Part M's must-fail tests: 73 of 334 mutants killed,
the survivors argued redundant in 41 unkilled groups) and `$S/test-mutator-m-report-4.md`.

**Why.** Invariant 2: every encoding rule has a must-verify and a must-fail test; the lane's survivors are rows no
must-fail test exercises. Report 5 argues 219 survivors "cannot fail by construction" (rows that pass in the base). The
advisor and Audit M doubt it: Audit M's probe `$S/auditor-m/q3/x3_keep.c` fails the loop-entry permission row on the
synthetic range (the entry's `argv[0 .. argc]`: "this loop begins without the permission to every element of
`argv[0..argc + 1)`"), so at least one such row can fail from C.

**The work:**
1. Does any of the 69 `main_args_*` tests fail at that loop-entry permission row? If none, write the twin from
   `x3_keep.c` (must fail at that row; one line, one cause).
2. A table of the 41 unkilled (class, row shape) groups of report 5: for each, **new with Part M** (a row only an entry
   with arguments prints: `program_start`'s argument rows, the synthetic range's place rows in the entry, the
   disjunct) or **an older shape** (then name the existing test, anywhere in `tests/`, that kills that shape, by running
   it or by its recorded mutant result). For every group new with Part M that a C program can reach, write the
   must-fail twin that kills it and show it with a targeted `viper_mutate.py` run (private `--vpr-dir`, `--jobs 3`). A
   group no C program can reach: say why, concretely (which row, why no C program reaches it).
3. The two S61 (e) fixtures not yet entered: `internal/pending/m4.6/s1/s61/fixtures/s61_e_main_argvlive_nonnull_fail.vpr`
   and `s61_e_main_loadrow_fail.vpr` (each drops one trusted row: the non-null row of `program_start`, the `ARGV_LIVE`
   disjunct). Enter each in `tests/viper-smoke/memory/` as the encoder's own Viper of `tests/memory/main_args_count.c`
   (regenerated with `frozen/m3`, as the three entered fixtures were) with that one row removed, the header saying which
   row and why the program must then fail (the row is load-bearing: without it the program does not verify), and
   `expect:` at the failing row. Run them.
4. `--check-headers` on every new file; report 1 (the table, the twins, the fixtures, each run's result) and hand back.
