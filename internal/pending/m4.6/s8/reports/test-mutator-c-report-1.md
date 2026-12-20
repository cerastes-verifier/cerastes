# test-mutator-c report 1 (M4.6 session 8): CI-timeout moves and ubuntu-24.04 exclusions

Outcome: done. Two tests moved to the long tier and proved there; two exclusions (three entries) added; one new cheap
twin added because `--check-headers` required it. Nothing committed. The runner is handed back (no process of mine runs).

## 1. Question 3 (a): the moves [R]
- `tests/memory/negative/heap_loop_param_atoms_write_under_reads.c` -> `tests/long/memory/negative/` (old path deleted with `rm`).
  `// timeout: 900` added after `// mode:`; the blank line after the includes removed so `expect: error permission @ L20`
  stays valid (line 20 is `*c = i;  // <- here`); `twin: tests/memory/heap_loop_param_atoms.c` unchanged; a "Moved to
  tests/long/ in M4.6 session 8" note appended to the Pre-registered line (as the sibling's move did).
- `tests/vlibc/negative/string_strcmp_string_wrong.c` -> `tests/long/vlibc/negative/` likewise; one of the two blank lines
  after the includes removed, `expect: error postcondition @ L15` stays (line 15 is the `return strcmp(a, b);`).
- Long-tier proofs (wrapper `$S/test-mutator-a/wrap_run_tests.py $S/frozen/a --long -j 2 -v`, both modes in parallel,
  machine load 3 to 7 from other agents): heap_loop_param_atoms_write_under_reads PASS c23 and c++20, 2 m 02 s wall;
  string_strcmp_string_wrong PASS c23 and c++20, 1 m 42 s wall. Logs: `$S/test-mutator-c/long_*.log`.
- `--check-headers` then refused `tests/vlibc/string_strcmp_string.c`: its only `error` twin was the moved one
  ("a positive outside tests/long/ needs an error twin outside it in each of its modes", decision 0057 item 6). The
  heap positive `tests/memory/heap_loop_param_atoms.c` has other twins and was not affected.
  What I did: new test `tests/vlibc/negative/string_strcmp_string_dropped_call.c` (twin of string_strcmp_string.c; body
  `return 0;` instead of `strcmp(a, b)`, so the postcondition `r != 0 || strlen(a)==strlen(b)` fails at the return;
  `expect: error postcondition @ L14`, both modes, PASS first run, 14 s wall for both modes). It is the mutant "drop the
  call", written so Silicon does not reason about strcmp's contract. Two drafts before it, both removed/replaced:
  (i) `requires cerastes_string(a)` only: refused with `#cerastes-string` (a rejection, not an error); (ii) b as a range
  of m bytes: `error out-of-bounds` at the call, correct category, but 81 s wall for both modes, as slow as the moved
  test (strcmp's contract is the cost), so it would time out on CI too: deleted. (strcmp_same_wrong.c, a nightly PASS,
  takes 52 s here.) The expect line of the kept test was written L14 from the start; (ii) had a miscounted L16 corrected
  to L14 after its first run (reason in its header), and that file no longer exists.
- Whole tree: `python3 scripts/run_tests.py --check-headers`: 10712 of 10712 headers ok, 0 orphan golden files, 1 skipped.
  `python3 scripts/check_parts.py verify`: "10712 test files, 37 long: a partition for N in [1..9]" rc 0.

## 2. Question 4 (a): ubuntu-24.04 exclusions [R]
`scripts/ci_toolchains.toml`, after the profile's three existing exclusions, same form (test, mode, reason):
- `tests/vlibc/negative/string_reject_fortified.c` in `c23` and in `c++20` (two entries; the schema takes one mode each).
- `tests/memory/negative/matrix_row_truth_const_assert_c_linux.c` in `c23`.
Nightly lines quoted (`$S/ci/nightly-failed.log`, run 50490091122):
- line 174803/174805: `check (ubuntu-24.04-tests-4-of-8) ... FAIL  tests/vlibc/negative/string_reject_fortified.c [c23]` (and `[c++20]`), each
  `unexpected error: cerastes-annotation_reserved_library @ L72 in .../third_party/vlibc/include/vlibc/string.h: a contract of
  `strcpy` in a library file beside another source of contract or a body (the routine is not trusted from vlibc) (decision 0046)`.
- line 200405: `check (ubuntu-24.04-tests-5-of-8) ... FAIL  tests/memory/negative/matrix_row_truth_const_assert_c_linux.c [c23]`, then six
  `wrong diagnostic at this line: expected error cerastes-unsupported_expression @ L34, got cerastes-array_address_null_test @ L34` (and L44, 54, 64, 74, 84).
  The same two tests PASS on the 26.04 profiles in that log (e.g. lines 40227/40228, 70924).
Validation: `python3 scripts/ci_profile.py check` rc 0; `ci_profile.py exclusions ubuntu-24.04` lists six entries (3 old, 3 new).
The reasons say "still a rejection". I did not run the tests on ubuntu-24.04 (no glibc 2.39 here): the exclusion's
semantics (an excluded test must still fail, decision 0053 item 7) are checked on CI, not here [I].

## 3. Not run / caveats
- `python3 scripts/test_run_tests.py` (harness self-test): started once, killed by my own `timeout 590` at 9 m 50 s with no
  summary line (many dots, no failure printed): INCONCLUSIVE, not a pass. I changed no harness file; the orchestrator's
  full check should cover it. Log: `$S/test-mutator-c/selftest.log`.
- `scripts/check.sh`, the Linux/glibc 2.39 behaviour, and the doc build: not run.
- Whether the new twin could rate a `twin:` mention in the plan or notes is the orchestrator's call.

## 4. Files
Changed: `scripts/ci_toolchains.toml`; deleted `tests/memory/negative/heap_loop_param_atoms_write_under_reads.c`,
`tests/vlibc/negative/string_strcmp_string_wrong.c`; new `tests/long/memory/negative/heap_loop_param_atoms_write_under_reads.c`,
`tests/long/vlibc/negative/string_strcmp_string_wrong.c`, `tests/vlibc/negative/string_strcmp_string_dropped_call.c`.
Scratch under `$S/test-mutator-c/`. No `twin:` line elsewhere names the moved files (grep of tests, doc, scripts).
Processes: none running (checked with ps). Runner: handed back.
