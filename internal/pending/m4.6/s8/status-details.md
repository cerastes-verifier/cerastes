# M4.6 session 8 (2026-12-20): details behind the status entry

## CI read (the session's first step)
- The push of `07708f61` (the owner's leave, this session's first message) started run 50565498625 (the PR tier in
  parts). Nightly 50490091122 (`506c145d`, the first nightly in parts): every `tests-K-of-8` slice red on every
  profile; the `static` parts green but `macos-27-static` (the regeneration hook's stage: fortify). Each part took 2.5
  to 4.5 hours (under GitHub's six): `[parts]` N = 8 kept (question 655's (a)). The failures by test:
  `ci/nightly-fails-by-test.txt` (parser `ci/parse_ci.py`).
  - macOS: about 70 C23 `<string.h>` runs (`call_without_contract` on `__builtin___*_chk`), the two C++ `restrict` pins,
    the native GCC build of `macro_channel_feature_posix.c`, one viper-smoke fixture at 600 s
    (`s61_c_memcmp_vacuity_fail.vpr`, one macOS run: not acted on).
  - Linux, every profile: the VIR self-test stage (18 cases whose description began `twin:`, read by the harness as a
    header: never run in Silicon; 2 cases with more errors than expected); Silicon timeouts at 300 s
    (`heap_loop_param_atoms_write_under_reads.c` 7 runs, `string_strcmp_string_wrong.c` 3,
    `forall_not_loop_allsame_inverted.c` 2, `insertion_sort_array_wrong.c` 1).
  - ubuntu-24.04 only (its tests' first run): `string_reject_fortified.c`, `matrix_row_truth_const_assert_c_linux.c`.

## Commits
- `f546079c` (B): 18 descriptions reworded; 4 expectations widened to every error Silicon reports (question 160: their
  first Silicon run); `description_problem` guard. Proofs: the 90 cases new since `506c145d` or failing there through
  Silicon with line 1 reworded (86 passed, 4 extra errors); the 20 changed cases 20 passed; self-test 4701/1323/0;
  lint 20 clean. Audit B: pass with should-fix (below).
- `9a298425` (A): the driver's macOS `-D_FORTIFY_SOURCE=0`; record 0075 item 14 amended before the code and again after
  Audits A1, A2; `check_vlibc_headers.sh` drops the word (A1's B1, blocking, CI only); answers 660, 661, 656; ten
  subobject pins (A1's S1); a harness case. Proofs: object identity 34/34 TUs; regeneration identical to the base but
  the changed and new tests; rejections identical in tag and line; harness self-test OK (1445); format, headers clean.
- `8099ef4c` (C): the owner's 15-minute defaults to questions 665 and 666 (two tests to the long tier, a new twin
  `string_strcmp_string_dropped_call.c`, three ubuntu-24.04 exclusion entries).
- `1e4a48da` (D, Commit 10): the pages and the tutorial chapter "Strings"; 25 doc examples (118 runs passed; the two
  `<string.h>` examples slimmed to about 20 s per mode). Audit D and re-read D2: overclaims fixed (all fail closed).

## Deviations from the plan
- The Linux nightly's fixes (Commits B and C) and the two extra test runs (the stopped full self-test run, replaced by
  the 90-case run; the harness self-test through a wrapper, replaced by a direct run) were outside the plan's budget:
  a red job is fixed first.
- Question 662's rule not built (the owner's literal rule flips about 40 tests; the redesign P flips 2; no 15-minute
  default where an `expect:` line changes): question 663.
- Audit A1's S4 (macOS pins for the routes that turn fortification back on): not taken (cannot be run off macOS).

## Expectation corrections (question 160: new tests or cases, after their first run)
- Self-test cases `hc_malloc_read_before_write`, `hc_malloc_loop_no_zero`, `hcstr_malloc_no_terminator`,
  `ro_contract_oob` (each extra error a true failure of the wrong program; reasons beside each case).
- None for the new C tests: the subobject pins and `string_strcmp_string_dropped_call.c` passed as pre-registered.

## Should-fix items not taken (to the handoff)
- Audit B: an in-tree test of `description_problem` (or a fixed line-1 prefix of every `.vpr`, which removes the class);
  its character classes (`\v`, `\f`, NBSP); `fail_each_conjunct` with fewer than 2; `ro_contract_oob`'s one-sided twins;
  four descriptions still name one error.
- Audit D and D2: some of the record's finer limits on no page (a `reads` atom on a `const` array; a stored or returned
  pointer to one; item 7's performance limit for a user function over two strings in the same arrays; the string
  call's `permission` text); the tutorial's `upcase` caller outside its tag.
- `scripts/object_identity.py`'s constants (33 TUs, 32 files) are stale: `edg_args.cpp` is compiled twice (34, 33).

## Listed limits found this session (all fail closed)
- Question 657's limit is wider than record 0075 item 9 said: a function that reads a literal and lends an `owns(*p)`
  place of its own parameter to a callee ends in an internal check with no loop (Audit D2, `audits/d2/`); a rows
  parameter lent to `strcpy` beside a literal (Audit A2).
- A global or `static` array (`char`, `const`) as a byte argument: `byte_range` (`orch-d/gbuf.c`).
- `strcmp` over two local arrays: minutes (question 617), on `verifying.adoc`.
