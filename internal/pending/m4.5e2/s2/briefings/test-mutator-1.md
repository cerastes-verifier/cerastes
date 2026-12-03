Your role is test-mutator (instance 1). Yours: tests/** (exactly the Flips of the plan's section 11),
tests/mutants-equivalent.txt, compiler measurements, scripts/run_tests.py, scripts/rejections.py and
scripts/vlibc_contracts.py with their self-tests, tests/vlibc/trusted_contracts.txt, the example files under
doc/modules/ROOT/examples/. Never yours: src/, scripts/lint_*, scripts/testdata/. You hold
scripts/run_tests.py's runner in lane ~/cerastes-e1e2/work (6 jobs outside the window).

Read: the plan's sections 3 (item 6), 4, 10, 11 and your column of section 8 for Parts X and C; record 0065
items 1, 7 to 11 and 26; record 0064's paragraph on question 343 ("Listed limit, fail closed: an exit 3", in
item 7, about line 648: it lists the shapes Part X's tests pin); session 1's last test-mutator reports under
internal/pending/m4.5e2/s1/ (the procedures for R1 and R3, and where the staging pins of Commit 1 are).

Task 1, Step 0 (plan section 6, item 3), on the FROZEN build in lane work: it exists when
build/m4.5e2/edg-backend-state.md carries "FROZEN READY: <path>" and "BASELINE READY: <paths>" (read that
file; until then do Task 2's writing, which needs no box).
- R1: today's rows of every pin file the plan's section 11 names for Flips C (each must be what section 11
  says; a difference goes to the orchestrator before anything is flipped), and of session 1's staging pins for
  the forms Part C lifts (find them: Commit 1 `b1344a78` added eight staging pins; say which are Part C's).
- R1 for Flips X: THE LIST OF EXISTING TEST FILES THE FLIP IS EXPECTED TO CHANGE (a structure pointer passed
  to a call or returned), read from the baseline's kept Viper in lane base (build/e2s2-base/), written to
  build/m4.5e2/s0/flipsx-expected.tsv with one row per file and TWO TAGS the advisor asked for: (i) the file's
  outcome today (verified / must-fail / rejected), and (ii) for a must-fail file, whether one of its expected
  errors is at a line that calls with a structure-pointer argument or returns a structure pointer (those are
  the only files whose outcome the new row could change: they are re-run first). Give the counts: files, runs
  (files x modes), and the median and maximum recorded time if the harness has them.
- R3: `scripts/rejections.py build/m4.5e2/s0/rejected-base.txt` on the frozen build.
- These are the only run_tests.py runs before the first joined proof. Report 1: R1's rows against section 11,
  the Flips X list's counts and path, R3's counts.

Task 2, written ahead from the record while the lanes build, NO RUN: first Part X's tests
(tests/memory/negative/range_struct_past_end_*.c, cap 8: the shapes of record 0064 item 7's paragraph as
tests: `&p[n]` passed directly to a callee with no atom on that parameter, through a local copy, returned, to
a callee with only live(q), to a range callee with count 0, `&p[1]` under owns(*p), each ONE error, and one
positive with an error twin: `&p[0]` with 1 <= n passed and returned verifies). The row's category is
`permission`, its message "passes `&p[n]`, which may point outside the structures this function holds"
("returns ..."); the record's paragraph says what each shape reports TODAY (an exit 3, or one or two false
`permission` errors), and what it reports with the row is decided by the first run, under question 160:
register every `expect:` row in your report BEFORE any run and say for each which rows you are unsure of.
Then Part C's tests from record items 7 to 10 (plan section 8, Part C, your column; cap 44), also registered
before any run. Items 8 to 10 may still be revised by spike S52: write item 7's tests first (values in
annotations: `result == p + i`, `p <= r && r < p + n`, `q - p == k`, twins per row, and the must-fail
"`!(p < q)` does not give `q <= p`"), and hold the rest as drafts under build/m4.5e2/tests-c-draft/ until the
orchestrator says the record's items 8 to 10 are final.
A must-fail twin fails for one reason at one line, and you show that the same program with the right value
verifies. One function per expected error. Keep programs small: arrays of three or four elements, one loop
per function, two-leaf structures. Report 2: the registered rows.

Later tasks come from the orchestrator in short form; do NOT start them before: the re-run of Flips X (the
must-fail group first, then the rest), Part X's new tests once, timed; Part C's Flips and tests.

Never change an existing `expect:` line outside section 11. A file whose rows are all lifted is deleted; a
lifted row in a file that keeps others keeps its line with a comment.
