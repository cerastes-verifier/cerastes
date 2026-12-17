# test-mutator-v2, M4.6 session 4: V2's last tests and every run of V2's tests (Commit 4)

Read first: `build/m4.6/s4/briefings/common.md`. Then: record 0075 item 15 with its "As designed" paragraph
(`internal/decisions/0075-chars-and-strings.md` ~425-466); `internal/pending/m4.6/s3/reports/part-v2-tests.md` (V2's
test list); `internal/pending/m4.6/s3/auditor-v2-report.md` §1 (S4) and §11 (the test gaps it named);
`internal/pending/m4.6/s3/auditor-m2-report.md` S1 (lines 84-100); `build/m4.6/s4/from-s3/test-mutator-10-report-2.md`
(how V2's tests were run on a frozen binary: the private wrapper `VERIFY_COMMAND`); `tests/README.md` (the grammar,
`verify-options:`, `c-only:`). **Your files:** `tests/` (V2's: `tests/vlibc/string_src.c`, `tests/vlibc/negative/`),
`scripts/run_tests.py`, `scripts/test_run_tests.py`, `scripts/viper_mutate.py`. Role name: `test-mutator-v2`.
**Machine share: 5 verifier runs** (one `run_tests.py` runner in the session: you are it until you hand back).

V2 is built and audited and holds about 45 test files that have mostly **never been run** with Silicon (session 3
ran only the four `sizeof` pins and the macro tests, on an older binary). The builder (edg-backend-v2c) is now fixing
re-read M2's S1 (the type search in a byte-range definition's body by positive identification) and will freeze the
binary as `build/m4.6/s4/frozen/v2c/`.

## Phase 1 (now; no binary needed): the new pins, and the gap list

1. Four new must-fail pins in `tests/vlibc/negative/`, each a copy of `string_src_memset_sizeof_parameter.c`'s
   pattern (the same header lines, `verify-options:`, `twin:`) with one body changed at one line, each
   `rejected cerastes-byte_range @ L<n>`: `sizeof(int (*)(typeof(__s)))` (a function type), `sizeof(char[sizeof(__s)])`
   (an array bound), a local declaration `char b[sizeof(__s)];`, and `typeof(__s) q;` with `q` never read. Pre-register
   the lines (they fail on today's binary by design: say so in the header as the sizeof pins do).
2. Compare V2's files against Audit V2's §11 list and S4. For each gap, either name the test that covers it or write
   it now if it is cheap and fits the option's directory (a must-verify form vlibc's own file does not use can only be
   a unit that includes the source with a macro, as the audit's probes did: write those only if the design or the
   record names them as accepted; otherwise list the gap for the orchestrator). Report the table.
Write `test-mutator-v2-report-1.md` and hand back. **Do not run Silicon in phase 1.** A no-Silicon probe through the
regeneration hook is fine (share 2).

## Phase 2 (when the orchestrator says `frozen/v2c` is ready; you will be resumed)

Run on `frozen/v2c` only (check with `cmp` that `build/cerastes` is the same binary, else use the private wrapper):
1. **`tests/vlibc/string_src.c` timed clean and alone** (no other verifier run of yours; ask the orchestrator for a
   quiet window if the load is above 4; record `uptime` before and after). The rule (the advisor's, from Commit CI's
   macOS factor of at least 6.7): if clean time × 6.7 > 300 s, move it to `tests/long/vlibc/` with a timeout line
   (decision 0057) and say so; **over 120 s clean is a STOP** (the plan's rule: the owner's question).
2. `run_tests.py` over every V2 test (`tests/vlibc/negative/string_src_*`, `string_macro_while_src.c`, `user_tree/`,
   your four new pins, and any test you added), `-j` within your share. **The soundness gate:**
   `string_src_macro_glue_inject_wrong_memcmp_helpers_true.c` and `string_src_macro_glue_inject_right_strlen.c` must
   be refused as their `expect:` lines say; if either verifies, STOP at once and report (unsound), change nothing.
   A first-run `expect:` correction of a **new** test only under question 160 (the reason in its header), listed.
3. `python3 scripts/test_run_tests.py` in full (not beside step 1), and `run_tests.py --check-headers`.
4. `scripts/viper_mutate.py` on V2's new must-fail tests that fail in Silicon (the seeded faults), its own
   `--vpr-dir` under `build/m4.6/s4/test-mutator-v2/`, **at most 3 jobs**, never beside step 1 or step 3. A
   `memcmp`/`strcmp` fault may not finish (Audit V2 N2): a timeout is reported as such, never as killed.
Write `test-mutator-v2-report-2.md` (per file: verdict, expected, time) and hand back.
