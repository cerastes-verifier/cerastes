# test-mutator-5, M4.6 session 3: the tests Audit V1 found missing (S2), and the pins of its fixes (B1, S1)

Read first: `build/m4.6/s3/briefings/common.md`; **Audit V1's report** `build/m4.6/s3/auditor-v1/report.md` (S2 lists
each missing test with the auditor's probe program name; the programs are in `build/m4.6/s3/auditor-v1/p/`, their
outputs in `out/`; B1 and S1 name the programs that become refusals); record 0075 items 12 and 13; the V1 build report
`build/m4.6/s3/edg-backend-v1b-report-1.md` (the recognizer's refusals, the library fixture probes `rp_*`);
`scripts/test_run_tests.py`'s `LibraryFixtureTests` and the library fixture directory compiled into the binary
(`CERASTES_TOOL_LIBRARY_FIXTURE_DIR`, `tool_paths.h.in`; record 0046 item 11). **Your files:** `tests/`, the harness
(`scripts/run_tests.py`, `scripts/test_run_tests.py`, the fixture headers), `scripts/viper_mutate.py`. Role name:
`test-mutator-5`. **Write only**: test-mutator-4 holds the `run_tests.py` runner; you may run
`scripts/test_run_tests.py` (the harness self-test) once at the end, share 2, when the orchestrator says the fix build is
frozen (it is being built: `frozen/v1c`, `frozen/v1c-vlibc`).

Write (each with its `expect:` line as the record and the audit say; a question-160 correction after the first run):
1. **Item 13's refusal and acceptance, as library fixtures** with their `LibraryFixtureTests` cases: a `restrict`
   parameter with no atom; with a guarded atom; with an atom at an offset; with an atom only in the `ensures`; the
   accepted form (a guard-free, offset-free `requires` atom); and one whose `restrict` comes only from an earlier
   bodiless declaration of the same routine (the path every real routine takes: glibc's first declaration).
2. **The `void *` result:** positives (`char *q = memcpy(...)`, `static_cast<char *>` in C++, `return memset(...)` in a
   function returning `char *`, `(void)memset(...)`; the auditor's b16, b22, b24, b70, b73, b74, c05, c17) and pins
   ("used other than discarded or converted": b13, b14, b18, b71, c18; "converted to `int *`": b19, b20, b21, c04, c07,
   one or two of each).
3. **The other `byte_range` arguments:** a `void *` expression (b11), a structure's address (b04, c14), `signed char
   *` (b08), a discarded `const` under `(void *)` (b30); a string literal argument (tag `string`, b33).
4. **B1's pins** (after the fix a program's own redeclaration with `restrict` is refused): a13 (`memcmp` redeclared
   with `restrict`), c15 (C++), and one of a14/a15/a21; the expect line's tag and text from the fix build's probe.
5. **S1's pins**: the auditor's g02, g06, g08, g13 (C++20: a program's overload of a helper or specification name
   declared before `#include <cstring>`), refused by the fix with `annotation_reserved_library`; the text from the fix
   build's probe.
6. A recognizer refusal sample, if a fixture header can reach it (two or three of its reasons).
Write the list first (`build/m4.6/s3/test-mutator/part-v1-audit-tests.md`), then the files; read each new pin's text
from a no-Silicon probe on `frozen/v1c-vlibc` once it exists (wait for its README). Report
`build/m4.6/s3/test-mutator-5-report-1.md` and hand back.
