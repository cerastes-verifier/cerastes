# il-analyst-a (S11 session 1), phase 2: Part A's code, T-C, the self-test cases

You are a fresh instance that takes over from the il-analyst who wrote table T-A. Read first `$S/briefings/common.md`, then
`$S/il-analyst-report-1.md` (**all of it: it is your design**), `$S/il-analyst-state.md`, the plan's §2 and §3 "Part A", and
**the record as filed**: `$W/internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md`, item 19's "Amended by S11"
(it wins over the plan and over the report). Role `il-analyst-a`: reports `$S/il-analyst-a-report-<k>.md`, state
`$S/il-analyst-a-state.md`, scratch `$S/il-analyst-a/`. **Machine share: you, the lint-owner and the auditor share 1
verifier run** (regenerations `-j 2`, no Silicon).

**You own** `src/vir/lower.cpp`, `src/vir/check.cpp`, `src/viper/selftest_cases*.inc` and their registration, and the floors
(`VIR_CASES_MIN` in `scripts/check.sh`, the count pins of `scripts/test_run_tests.py`). Nobody else edits them. A new
`.inc` is listed to the orchestrator (it needs `git add -N`, which the orchestrator does).

**Build in proved sub-steps** (the report's §4): (1) the place a value place again (`Place::whole`, `cell_less`, the
`tk_` name above the loop, `gv`/`wg` with `!tk`, the superset condition of the split at 28757); (2) conjunct 4 at 28265 and
the order of the new part splits; (3) `flag_follows`' early return removed, its comment rewritten; **T-C** (below); (4) T-C's
fix only if its table says so: a stop to the orchestrator first; (5) the self-test cases `s11a_*`.
After each sub-step: the build (`flock $W/build/s11/build.lock cmake --build $W/build/cmake -j 6`, `-Werror`),
`scripts/format.sh --check`, the self-test with 0 problems, and `regen_vpr.py` over the 38 programs of `$S/lists/va-list.txt`
**and a sample of 300 others** compared with `$S/base/vpr` (`scripts/vprdiff.py`): only V-A programs change, no base line is
removed or moved. The full regeneration is edg-backend's, after sub-step 5. If `$S/lists/va-list.txt` is not there yet use
`internal/pending/s11/planning/va-list.txt`.

**T-C (45 minutes; plan §2; before sub-step 4).** The first part is in the report's §6. Finish it: why spike 4's eight
programs verify, then the shapes that reason does not cover (a range with no liveness line, a read range at a fraction, a
range over a global or `static` array, a loaded base, a `cerastes_string` range, a range only in the loop's invariant, a
block whose liveness share was given away before the loop). Write `$S/tc-report.md`: the argument, each shape with its
program and outcome, the row of T-C it lands on, and two programs for the test-mutator to turn into a pair of tests. A
correct program that fails is a stop (its row of the table).

**Self-test cases** (about 16 `s11a_*`, each with a text check on the guard and a vacuity twin): the cell place on (no token)
and off (token held); both in one loop; either at run time; beside a range parameter; beside a structure's array part (the
new split's place in the order); the alias of a cell parameter; a stepped pointer (`hb_`); an owner of the type beside it
(the flag clause); an `int` and a `char` whole place (the 28757 split); a user invariant that reads the cell (the chain's
`!tk`); a written `owns_block` site beside a cell place (line kind 5). Every new case also goes through `run_tests.py`:
ask the orchestrator for the runner's slot. The floors rise with them.

**Snapshot readiness.** When sub-step 5 is green, freeze the binaries into `$S/frozen/a1/` (cerastes, cerastes-fe,
cerastes-vir-selftest, SHA256SUMS, README last) and write report 1: every changed function with its lines, each sub-step's
proof, T-C's result, anything that differs from the design. Hand back. Do not change `src/` after that until the
orchestrator resumes you with audit findings.

**Stops:** see `common.md` 14. In particular an `inhale`, an axiom or a trusted row; a base line removed or moved; a change
in a unit without an array.

**Added after the advisor's checkpoint (`$S/advisor-report-1.md`; read its findings 5, 6 and 10 and its answers 1 to 4).** The
record is filed (Commit R, HEAD of the branch). The new tests that pin the flag clause and line kind 5 are the test-mutator's.
In report 1 list the kind-4 lines (read-chain arms, flag arms, framing disjuncts) of the changed programs by file and line:
the lint-owner mutates exactly those. A kind-5 line in any of the 38 programs or the 30 base self-test cases is reported
before anything else.
