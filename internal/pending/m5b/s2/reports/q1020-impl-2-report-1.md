# q1020-impl-2 report 1: the repair after Audit 1020 (2026-12-23T20:21Z)

## Outcome
**Done and proven. Nothing committed; nothing of mine runs.** `third_party/edg` is detached at `602e10f496` (not staged; the fork
branch `cerastes-1021` is not pushed). Worktree m5b-q1020.

## Changes
1. **Item 1.** Both readings run with `--separate_pp_tokens`. It is added by the hidden command itself (`preprocess_command`,
   verify_main.cpp), not by the parent: q1020-tests' TwoReadingsTokenBoundaryTests calls that command directly and now passes
   unchanged, testing what the driver does. A front end without the option: exit 3, "the program was not checked" [R on the old pin].
   With the option, a longest match is the front end's token list [R: every pair of 90 (C) and 97 (C++) spellings, self-test;
   fork's brute force]. tokenize also changed: `\u{..}` is a universal character name; a literal's suffix may start with one;
   a backslash that starts none is "cannot be split". No refusal of UTF-8. Raw strings stay C++ only, as the front end in C23 [R].
2. **Item 3.** e40.c refused at line 3 [R]; q1020-tests' `two_readings_hash_line_inside.c` passes.
3. **Item 5, narrower than the briefing for one name.** `_Static_assert` is in `fixed[]`. `static_assert` is refused only when the
   program's own definition (verified file or -D) stands in front of <cerastes.h>: C's <assert.h> defines it in C23 (EDG claims
   __GNUC__ 4), and two existing `lemma_reject_unanchored_define_static_assert*` tests define it after the header and would gain a
   second error [R: they pass as they are]. The guard is taken away only in the one spelling per language and only in the
   header's text.
4. **Item 6.** `ferror(stdout)` -> child status 3; an erased reading that fails with no position is a tool failure (3), not a
   refusal. On /dev/full the child exits 4 with an internal error before that line, which the driver already takes as 3 [R child;
   I driver: a full disk was not injected into a driver run].
5. `edg_options.inc` regenerated (387 options; goes with the pin commit).

## Proofs [R]
- j1.c, j1.cpp, j3.c: `annotation_changes_program`. h2.c, h3.cpp: `annotation_macro_changed` at line 1. e08.c refused.
- Probes (31 files, the briefing says 30): c3 c4 c5 c7 d3 e1 e6 f1 f2 f3 refused; the other 21 (c6, e2 accepted among them)
  print what main's build prints.
- run_tests.py -j 4, final binary, source_integer_* + two_readings* + pp_value_wraps* + the examples (59 files): 267 passed, 0 failed.
  The five source_integer_* are as on main.
- Differential against the kept base: 26,244 + 152 (long) Viper and map files identical (worktree name aside), 5,087 + 82 rejected
  runs identical; the 48 extra files are all new tests.
- `--selftest` 1012 (the new pair test FAILS with the option taken out); test_run_tests.py TwoReadings* 11 of 11;
  check_edg_options, check_edg_config, check_vlibc_headers, check_paths, format.sh --check pass.
- Not run: check.sh, the whole suite, the whole test_run_tests.py, build_docs.

## For you
- Records/pages (yours): 0008 item 2 (guard, the two names, the static_assert rule); 0011 item 4 (the option). From the fork's
  report: `18446744073709551616u > 0` in an #if is now silent under pp_value_wraps, so 0011 item 4 (d) is its only guard and must
  not be dropped.
- [R] The front end prints a UTF-8 name from a replacement list as `\u00e9`. [I] a refusal too many only if one reading takes the
  name from a replacement list and the other from source.
- [I] For the audit: a `#` that an expansion puts at the start of an output line, followed by a number and a string, would be read
  as a line marker and dropped; a compiler rejects a stray `#`, so I see no binary that differs.
- test_run_tests.py's Python `split` lacks my two tokenizer additions; none of its spellings reaches them.
- 20:04-20:05Z q1020-tests' -j 2 batch overlapped my -j 4 differential (6 silicon_timeout/short runs); nothing failed.
- Delete when done: `q1020/diff/` (large).
