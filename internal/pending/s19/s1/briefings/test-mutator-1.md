# test-mutator, briefing 1 (Step 0: table T-0; then the tests of Part A)

Read `$S/briefings/common.md` first, then plan §3 whole and `tests/README.md` (the expectation grammar). Role `test-mutator`. You own `tests/` (new files; the six flips only when
the orchestrator says so), the doc examples and the mutation lane.

**Table T-0:** every entry of §3 (Parts A to D) run once on the frozen base (`$S/frozen/base`, ready when its README exists), in C23 and C++20 where the program is C, limit 300 s,
with outcome (exit status, the errors with category and line, "cerastes bug" or crash), seconds and peak memory. On the lane once `$S/lane.md` exists; before that write
the reproducers. Entries that the notes give only as text get a program first, in `$S/t0/`: C5 (`push(&head, i)` ten times), C10 (structures of
4, 6, 8 `int` members lent whole), C3 (eight escaped `static` locals and a function without a body), E2 (a by-value structure of 256, 512, 1,024 and about 4,095 cells: a
right and a wrong program each, for question 2208's limit: the largest whose pair ends within 60 s), E6 (`gw(&v[c ? 1 : 0])` over a matrix member), E7 (i) (`g(a, 3)` where `requires` applies a `pure`
function with a quantified clause), E12 (`internal/notes/m4.8.md` line 121 to 124: `f2(int **pp)`, `ok2`), the self-test's output directory (`cerastes-vir-selftest --help`: what it does now).
The programs that exist are named in §3's table with their paths; the notes: `internal/notes/m4.8-triage.md` section 12 and `m4.8.md`.
For E12 say whether a user error is printed first in the same function (the plan's branch depends on it). For the costs (Part D) only the base's time: known large
programs run one at a time on the lane.
An entry that no longer fails is closed with its evidence, and still gets a test pair later. Report `$S/test-mutator-report-1.md` with the table; programs in `$S/t0/`.

**Then, without waiting, the test drafts of Part A in `$S/tests-a/`** (not in `tests/` yet): for each of the five items a must-verify program and a must-fail twin with one specific
reason and its exact `expect:` line; ten calls over one list; a structure of eight members lent whole. Names flat, after the existing tests in `tests/memory/`
(`git ls-files tests/memory | grep call_`). One wrong thing per twin. Drafts of Part B (plan §3, "Part B", test-mutator's sentence) after that.
