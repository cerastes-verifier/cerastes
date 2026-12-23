# test-mutator (M4.7 session 2, Part A): the tests, the harness

Read first: `$S/briefings/common.md`. Role `test-mutator`: report `$S/test-mutator-report-<k>.md`, state
`$S/test-mutator-state.md`, scratch `$S/test-mutator/`. **Machine share: 1 verifier run now, 2 once
`$S/base/steps.txt` ends with `ALL`; the session's only `run_tests.py` runner over tests is you, when I say so.** Your
files: `tests/**`, `scripts/run_tests.py`, `scripts/test_run_tests.py`, `scripts/viper_mutate.py` and its tests,
`tests/README.md`.

Session 1 pre-registered Part A's tests: `internal/pending/m4.7/s1/part-a-tests/` (139 files; `INDEX.md` lists them
with their expectations and what each is unsure of; none has run). Its reports: `internal/pending/m4.7/s1/
test-mutator-report-1.md` (the flips by rule) and `-2.md`. Record 0076 was filed after them: where the record settles
one of `INDEX.md`'s questions, the test follows the record **now, before any run** (the pre-registration stays honest
only if the expectation comes from the record and not from the build's output).

1. **The harness first** (question 720): `expect: error function-type:<row category> @ L<n>` reads the bracket of the
   message "`f` does not satisfy `K`: [<category>] <message>"; the plain `function-type @ L<n>` is refused by the
   header check (a must-fail test names the row it fails at), the bracket form on any other category too; `function-type`
   in `DRIVER_CATEGORIES`, the copies in `test_run_tests.py`, the table of `tests/README.md` (the record's 0011 item 10
   table is mine: tell me the line). Two errors of one category at one line: `tests/README.md` line 271 ("none twice")
   says what the harness does today; see whether two rows of one implementer at one conversion can be stated, and
   propose, do not build, if not. The tag `function_pointer_recursion` needs nothing if tags are read from
   `diagnostics.def` (the edg-backend adds it there). Self-test cases for each.
2. **The files into the tree** (`tests/memory/`, `tests/memory/negative/`): drop the ten near-duplicates `INDEX.md`
   names; the 61 `error` headers to the new grammar, each row category derived from the record and the program;
   `fnptr_impl_declared_only*` stay in Part A (item 4). Their lines "Pre-registered from record 0076 (draft …)" become
   one line that says what the test pins.
3. **New files:** a `const` local and a `const` parameter of the kind (question 722, about four: used, the twin without
   `!= NULL`, a `const` pointer address-taken refused, an assignment to it is the front end's error if a
   `frontend-error` header fits); a block-scope `extern` declaration of a function pointer (refused in this part: a
   global); a function whose two declarations spell the parameter differently (`int (*)(int)` and a typedef: one type,
   accepted) ; `K p` against `K *p`; `cerastes_seq` parameters beside a function pointer (`seq_shape` first); a call
   `f(f(x))`, a call in an argument, a call whose result is discarded; the callee in an unsequenced position; the two
   arms of `?:` where one is a null constant and where the arms have different types; an implementer's `requires` over a
   global; two pointers of one type called in one expression; forms a later part builds have no pin (they would flip).
4. **S62 (a)'s fixtures** into `tests/viper-smoke/memory/` with their headers (`internal/pending/m4.7/s1/s62/fixtures/
   s62_a_*.vpr`, failing lines in `s62/fixtures.txt`, to be shifted by the header): the verifying ones and their twins.
   The two `_unframed` ones verify a wrong emission on purpose: leave them out. `s62_c_*` wait for Part N1.
5. **The flips of this part** (record and plan: F2, F5): `tests/scalar/negative/reject_function_pointer.c` is retired
   for positives (delete it in the working tree only; do not stage it); `tests/memory/negative/
   range_reject_function_pointer.c` gets the new line you predicted (`rejected cerastes-unsupported_annotation @ L10`,
   from the rule); `reject_not_invalidating_typedef_used.c` keeps its line. Any other existing test whose outcome
   changes is a STOP.

Checks without a verifier: `run_tests.py --check-headers`, `python3 scripts/test_run_tests.py` once at the end,
compilation of every `native-ok` file with the four compilers as session 1 did (its script is in
`internal/pending/m4.7/s1/test-mutator/`). Report 1 when 1 to 5 are done; the runs follow as a second briefing when the
build is ready.
