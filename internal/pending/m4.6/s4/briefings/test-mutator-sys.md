# test-mutator-sys, M4.6 session 4: the tests of question 628's refusal (write now; runs later)

Read first: `build/m4.6/s4/briefings/common.md`. Then: the rule, `build/m4.6/s4/drafts/0011-item4-628.md` (decision 0011
item 4's new sub-item); the design `build/m4.6/s4/part-sys-encoder.md`, above all §1.2-1.4 (the routes and the probes),
§2.4 (position and message; the tag `program_file_read_as_system`) and **§4 (the test list and the mutants it must
kill)**; the design's probe programs under `build/m4.6/s4/edg-backend-sys/` (p1..p5); `tests/README.md` (the grammar;
`c-only:`, `native-ok`, `twin:`, `// Pins:`, pre-registration lines). **Your files:** the new tests and headers of the
§4 list (`tests/scalar/negative/sysroute_*.c`, their positive twin(s) in `tests/scalar/`, headers in
`tests/scalar/headers/sysroute_*.h`), the doc example `doc/modules/ROOT/examples/verifying/system_route_rejected.c`
with its header next to it, and the harness unit test of the `-I<system directory>` route in
`scripts/test_run_tests.py` **only as a new test class you add at the end** (another test-mutator, test-mutator-v2, owns
the harness's other changes this session: touch nothing else in `scripts/`). Role name: `test-mutator-sys`. **Machine
share: 2**, and **no `run_tests.py` run** (test-mutator-v2 is the session's one runner): probes only through the
regeneration hook on a binary that has the rule, which does not exist yet; so in this phase you write and
pre-register only.

**What to do now.** Write the §4 list, each test with its `expect:` lines pre-registered from the record and the design
(`// Pre-registered from decision 0011 item 4 (question 628) ...` line), one cause per must-fail test, at the line of
the program's `#include`. The route is `#include <../tests/scalar/headers/sysroute_<x>.h>` (through `<repo>/include`,
the driver's system include directory in both modes and on both platforms). Each must-fail test's quoted twin shows
the front end's own refusal (or, for the construct-free header, verification). Mind invariant 1 (no existing test's
`expect:` line changes) and that the design's survey found no existing test whose verdict changes. Check every new
file with `python3 scripts/run_tests.py --check-headers`. Write `build/m4.6/s4/test-mutator-sys-report-1.md` (the
table: file, modes, expected lines, which mutant of §4 it kills) and hand back. You will be resumed to run them on
the built binary.
