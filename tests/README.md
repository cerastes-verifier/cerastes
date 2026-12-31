# Tests

Run everything with `python3 scripts/run_tests.py` (or a list of files and
directories). With no arguments it runs the default paths, `tests/` and the
user-documentation examples in `doc/modules/ROOT/examples/` (see
[Documentation examples](#documentation-examples)); paths named on the command
line replace them. A default directory that does not exist is an error (exit
2) that names it, so a deleted examples directory cannot silently drop the doc
tests. `scripts/check.sh` runs the harness after the self-tests of the scripts
(below). `-v` prints full diffs and tool output for
failing tests. The exit status is 0 when every selected test passes, 1 when
any fails and 2 on usage or environment errors, including when nothing is
left to run.

`python3 scripts/run_selftests.py` runs the self-tests, every
`scripts/test_*.py` suite (decision 0016 item 16). It cuts them into units (a
`TestCase` class, or a share of a long one) that run in a pool of `--jobs`
processes, else `CERASTES_JOBS`, else half the CPUs, each with `CERASTES_JOBS=1`
of its own; the classes that measure time or write a fixed path under `build/`
then run one at a time. A test that does not run or runs twice makes the run
red, as does a suite that the runner's table lacks. There is no option to run a
part; `--serial` runs the suites one after the other, and one suite or class is
run as ever (`python3 scripts/test_run_tests.py CiGuardTests`). A new suite is
added to the runner's `SUITES`; a new class that times a run or writes under
`build/` to its `ALONE`, and a class that takes minutes to its `SPLIT` (its
tests must not depend on each other).

The harness self-test (`scripts/test_run_tests.py`) has end-to-end classes
that need the built front end. They are skipped when it is missing, unless
`CERASTES_REQUIRE_E2E=1` (which `scripts/check.sh` sets), in which case they
fail, so a missing build cannot silently switch them off.

The verify tests (`verified`, `error`, `rejected` in C and C++) are tested against a
fake `cerastes verify` that the self-test writes, so those checks always run; a
class that runs the real driver is added with the driver (M3-3).

| Directory | What it checks | Runner |
|---|---|---|
| `viper-smoke/` | Silicon and Z3 work, and the harness reads Silicon's errors correctly | Silicon |
| `edg-smoke/` | The pinned EDG front end parses C++20 and C23 against the system headers | `scripts/cpfe.sh` |
| `il/` | Golden tests of the IL walker (`--cerastes_walk`): the Gate G1 probes (`g1/`), annotation-free copies of the VeriFast tests (`verifast-plain/`), contrast probes that expose a vacuous pass (`contrast/`) and walker smoke tests | `scripts/cerastes-fe.sh` |
| `annotations/` | The annotation front end (`frontend-ok`, `frontend-error`, goldens, in `contracts/`, `statements/`, `macros/`, ...) and, since M4.5f3 (record 0074), the ghost-sequence tests `seq_*.c`: `verified` positives (`cerastes_seq(T)` and its operations, each row of item 5, the length in each position of item 6, the element range of item 4, `seq_sum`, `seq_reverse`, a range function), each with a must-fail twin in `annotations/negative/` (`out-of-bounds`, `conversion`, `postcondition`, `termination`), and the `seq_reject_*.c` pins (`rejected cerastes-sequence`); the sequence tests run in both modes and the positives are `native-ok`. `two_readings_*` (record 0011 item 4, "No annotation that changes the program beside it", question 1020): `verified` positives for macros that only copy an annotation or that stand beside one, and in `annotations/negative/` one `rejected cerastes-annotation_changes_program` test per route (`__VA_OPT__`, `#`, an invocation prevented or formed, a condition, counting, markers, a header of the program, `-D`, a reading of another compiler that cannot be made or that reads a file of its own, a token boundary beside a name outside ASCII, a `#` line inside an annotation; and two `rejected cerastes-annotation_macro_changed` tests of a program that defines `static_assert` or `_Static_assert`, which the comparison knows by name); each header line says what the native binary does, and `headers/two_readings_*.h` are their helper headers. The driver makes the comparison (`cerastes verify` only, last, when nothing else was refused); `TwoReadingsHeaderTests` and `TwoReadingsDriverTests` of the harness self-test hold `<cerastes.h>`'s macros and the comparison together, and `TwoReadingsTokenBoundaryTests` holds the preprocessor's text to showing every token boundary (every pair of a list of spellings through `ID(a)ID(b)`) | `scripts/cerastes-fe.sh`; the `seq_*` and `two_readings_*` tests `build/cerastes verify` |
| `scalar/` | M3: scalar code through `cerastes verify` (`verified` positives, each with a must-fail twin in `scalar/negative/`; `config_read_*` and `config_*` are record 0011 item 4's "No configuration macro read in a verified file" (M4.6 session 10, questions 667 and 672): one `rejected cerastes-config_macro_read` test per route and shape in `scalar/negative/` (a direct read, a name formed by `##`, a name reached through a system macro, a name split by a line splice, a skipped group, a macro parameter), the `config_own_macro_*`, `config_names_in_comments_and_strings.c` and `config_define_operand*.c` positives (each `twin-exempt`: the twins are rejected tests), the C++ cases in `annotations/negative/config_read_cpp_*.cpp`, and the command-line macros `config_read_command_line*.c`, whose error has no position: `// expect: rejected cerastes-config_macro_read @ none`; `sizeof_string_return.c` is S15 Part Z's `sizeof` of a string literal returned (decision 0078 item 8); `pp_value_wraps_*` are question 1021, a condition of `#if` or `#elif` whose arithmetic wraps or overflows in the front end (the EDG diagnostic `pp_value_wraps`, which `cerastes verify` raises to an error): `rejected pp_value_wraps` tests in `scalar/negative/`, one of them in the header `headers/pp_value_wraps.h`, the pin that a diagnostic pragma cannot lift it (`pp_value_wraps_pragma.c`), and the positives `pp_value_wraps_ok.c`/`.cpp` with their `error` twins `pp_value_wraps_ok_wrong.*`) | `build/cerastes verify` |
| `memory/` | M4.5b1 (b1a–b1c3): pointers to address-taken locals (decision 0032), pointer parameters, results and contracts (decision 0037: `owns`, `reads`, `live`, `old`, framing, `restrict`, `&param`), loops and jumps over memory (decision 0038: automatic loop invariants, invariants and measures over memory, scope exits at `break`/`continue`/`goto`/`return`), sequencing over memory (decision 0039) and pointers to pointers, `[[cerastes::owning]]` parameters, `*result` and written atoms in loop invariants (decision 0040), initialization through pointers (decision 0042: `uninit`, `ref_to_uninit`, `must_init`, the call's flag row, `--strict-init` through `// verify-options:`), the heap (decision 0047, M4.5d2a: `malloc`/`calloc`/`free` through vlibc's contracts and the typed view, `owns_block`, owning and `ref_to_uninit` results, `invalid-free` and `leak`, two calls over liveness and token cells, `heap_*`; every heap twin and pin carries a `// Pre-registered from record 0047 ...` line, the expectation written before the encoder existed; `memory/verifast/` holds ports of VeriFast's C examples with their adaptation header and line map; a string atom on a result that points into a string argument (record 0078 item 12, `str_result_*`), a read-only block's address as the initial value of a `const` pointer or a pointer global (record 0078 item 11, `const_ptr_init_*`), arrays of one function (decision 0059, M4.5e1a: `array_*`); ranges in contracts (decision 0060, M4.5e1b): `range_*` the callee (`owns_range`/`reads_range` atoms, element reads in contracts, framing, guards, partners, the element types, the rejections of items 1 and 3, one pin each), `range_call_*` the caller (a local array passed whole, as a sub-range, twice; separation, amounts, placement, the question-238 pins), `range_loop_*` loops over a parameter's range and `p[i]` in invariants, `range_marker_*` P4222's markers over a range, `range_owning_*` `owning(n)`, `range_restrict_*` `restrict` backed by a range, `array_param_*` array parameters and the matrix's rejected shapes, `memory/verifast/carrays.c` the VeriFast port; quantifiers (decision 0061, M4.5e1c Part B): `forall_*` `cerastes_forall(f, ...)` over a `pure` function in contracts (callee and caller, guards, `cerastes_old` under the binder, a trusted contract and its vacuity twin, the obligations of `f` and of its arguments at the site, neighbours, two arrays, bool and pointer elements, a read the binder does not index, the question-253 pin `forall_one_term_false_alarm.c` and its sibling), `forall_reject_*` one pin per rejection of items 1 to 4 and of cut 3 (the new tags `forall_function` and `forall_argument_mismatch` each with their rules; Part C and audit round 3 add the narrowings of questions 259, 261 and 262: `forall_reject_check_*`, `forall_reject_invariant_*`, `forall_reject_multiclass_arith_*`, and the shape pin `forall_reject_shape_in_pure.c`; the pins of a quantifier on the right of `||` and in an arm of `?:` flipped with record 0086 item 8: `forall_or_right_*`, `forall_arm_*`), `forall_check_*` and `forall_fill_*` and the other Part C loops and checks (`forall_check_conjunct*.c`: a check split per top-level conjunct); every test carries a `Pre-registered from record 0061` line; several twins register the driver's merged errors: rows of one atom with one text print once; every such test says in its `Pins:` line what is expected); a trailing argument that reads memory (decision 0082 item 8, M4.5e3 Part A1): `forall_argument_reads_*`, a count read where the quantifier stands (`requires`, `ensures`, loop invariant, `check`), with the refused forms in the `forall_argument_reads_reject_*` pins and the two programs of the retired pins under their new outcomes; function pointers (M4.7, decision 0076): `fnptr_*`, Part A's values, conversions, calls, the dispatcher and the recursion refusal: `function-type` twins name the failing row (`function-type:<row category>`), and a form a later part builds has no pin; Part X, what this unit did not convert (item 8): `static_local_ext_*` without a function pointer and `fnptr_ext_*` with one); calls that lend memory, record 0086 item 10: `by_value_cells_*` (more than 256 cells by value, and a call through a pointer with such a structure, are `rejected`), `call_cond_index_*` (a lent place whose value holds a conditional), `loop_pointer_copied`, `_literal`, `_ordered_copy`, `_passed` and `_structure` (a pointer a loop writes, passed or returned: `lifetime`, and `permission` for a structure pointer); `const` objects (decision 0078, S15 Part L: `const_obj_*`, a `const` or `constexpr` local or parameter copy that is a cell, held for reading only from the end of its initialization: a callee that keeps a share fails every exit (`lifetime`), a jump past the declaration and an initializer that names the object are `rejected`, and so are the `const` forms still refused; S15 Part G1: `const_stat_scalar_*` and `const_stat_fn_*`, a `const` scalar or function pointer of static storage whose address is taken, a read-only block: a callee that keeps a share fails the `return` and a store through a written cast is `permission`; S15 Part G2: `const_stat_struct_*`, a `const` structure of static storage, a read-only block held leaf by leaf with one liveness share for the block: a callee that keeps the share of one leaf or of the liveness fails the `return`, and `const_stat_struct_live_*_false` must keep failing `check(false)`, since a share counted twice would make a method vacuous; S15 Part A: `const_arr_*`, a `const` array of static storage or a frozen local whose elements are `bool`, enumerations, structures, rows or pointers, held for reading only: a store through a written cast is `permission`, a callee that keeps a share fails the `return` or the exit, and the forms still refused are `rejected` pins; `const_arr_member_*`, the same arrays as members of a `const` structure or of a by-value `const` parameter; `const_arr_local_*`, the frozen locals; S15 Part Z: `sizeof_string_*`, `sizeof` of a written string literal or of the program's own string macro, a constant): `verified` positives, each with a must-fail twin in `memory/negative/` that fails for one reason at one line (the twin rule as in `scalar/`: an `error` twin in every mode), and the `rejected` pins of what later sessions lift (M4.5b2 on) (each has a `// Pins:` line) | `build/cerastes verify` |
| `vlibc/` | M4.5d1 (decision 0046): vlibc's trusted contracts as `cerastes verify` reads them: the C library through the driver's shim (`<stdlib.h>`, `<cstdlib>`, `<array>`) and `<vlibc/stdlib.h>`, the trusted functions (`abort`, `exit`, `_Exit`: each positive relies on `ensures(false)`, its twin in `vlibc/negative/` removes the call; `malloc`, `calloc`, `free`, decision 0047: the positives allocate and free through `<cstdlib>` and `<vlibc/stdlib.h>`, each twin violates the trusted contract: a double free of `free`'s `requires`, a missing null test after `malloc`, a wrong value after `calloc`), the reserved names (`rejected annotation_reserved_library`), a user redeclaration of a platform function, and the `platform: linux` items of decision 0031 item 10; `vlibc/trusted_contracts.txt` is the committed list of every trusted declaration in vlibc's shim headers (name, header, declaration, tag), compared by `python3 scripts/vlibc_contracts.py check --include-dir third_party/vlibc/include/vlibc --list tests/vlibc/trusted_contracts.txt` (`check.sh` runs it): a pin move that changes a trusted contract fails until that file changes, and changing it is a golden change (invariant 1, audited per decision 0030 item 5); its `#` lines and blank lines are ignored; the same script refuses a tagged `vlibc_<name>` whose declaration is not `<name>`'s with the name substituted, one outside `extern "C" { }` or without a trusted `<name>` in its header (decision 0048 item 2, M4.5d2v; `scripts/test_vlibc_contracts.py`'s `Pairing`). The area is like `scalar/`: `.c` tests run in both modes, positives carry `native-ok` and an `error` twin in `vlibc/negative/` | `build/cerastes verify` |
| `long/` | Decision 0057: the long-running tests, the verify tests that need more than the driver's 300 s, in the subdirectory of their area (`long/memory/`, `long/scalar/`, ...) with a `// timeout:` line. A default run skips them and counts them; `--long` (`CERASTES_LONG=1` for `check.sh`) runs them. See [Long-running tests](#long-running-tests). Empty until a test needs it | `build/cerastes verify` |
| `differential/verifast/` | Nothing yet: unmodified reference copies of VeriFast's template tests, with no `expect:` headers. Skipped (`.harness-skip`) | none |
| `../doc/modules/ROOT/examples/` | The code examples of the user documentation, which are ordinary tests (not under `tests/`, but run by default with it) | by the example's `expect:` kind |

`annotations/`, `scalar/`, `memory/` and `vlibc/` each have a `negative/` directory of must-fail twins
(see [Twins](#twins)); so does each area of `long/`. Later milestones add `templates/` and `concepts/`,
and the differential tests against VeriFast in M5 (see plan.md).

## Header format

Every test file starts with a block of `//` comment lines. The `expect:` and
`mode:` lines in that block are the test's expectations; other comment lines
describe the test. An `expect:`, `mode:` or `twin:` line after the first
line of code is an error, so an expectation can never be silently ignored.

```
// expect: verified
// expect: error <category> @ L<line>
// expect: error <category>[:<reason>] @ L<line>      (.vpr files: Viper reasons)
// expect: error function-type:<row category> @ L<line>   (.c and .cpp: the only C and C++ `:` form)
// expect: internal-note <message> @ L<line>   (.c and .cpp, beside error lines only: see Internal notes)
// expect: rejected <diag> @ L<line>      (may be followed by frontend-warning lines: its expected warnings)
                                       (so may verified and error: see Verify tests)
// expect: rejected <diag> @ none          (an error the driver prints with no position; see below)
// expect: frontend-ok
// expect: frontend-error <diag> @ L<line>
// expect: frontend-warning <diag> @ L<line>
// expect: frontend-refused <substring>
// cerastes-fe-options: <options>
// verify-options: <options>                (verified, error, rejected and driver-refused tests only; see Verify options)
// expect: driver-refused <substring>      (needs verify-options)
// timeout: <seconds>                       (301 to 3600; verified and error tests, and every test of tests/long/ and no other: see Long-running tests)
// expect: golden
// expect: native-ok
// mode: c++20 | c23
// twin: <repo-relative path of a test>
```

- **`verified`**: verification succeeds with no errors (`.vpr` through Silicon,
  `.c`/`.cpp` through `cerastes verify`). It must be the only outcome line
  (`native-ok` and `frontend-warning` lines may accompany it).
- **`error <category> @ L<line>`**: one line per expected error.
  The test passes only if the reported errors are exactly these: each one
  with that category, at that line, and no others. The harness says whether
  a miss was the *wrong line*, the *wrong reason* (a wrong category), a
  *missing* error or an *unexpected* one. In `.vpr` tests the category is a
  Viper error kind and `:<reason>` (a Viper reason) may follow it; in `.c` and
  `.cpp` tests the category is one of the driver's ([Categories](#categories-for-c-and-c-tests))
  and a `:<reason>` is a header error, with one exception (record 0076 item 5):
  `function-type` is written `function-type:<row category>` and in no other way.
  The driver's message is "`f` does not satisfy `K`: [<category>] <message>"; the
  harness reads `<category>` from the brackets (it anchors on the two backquoted
  names), so the must-fail twins of one conversion are told apart. `<row
  category>` is a driver category other than `function-type`. A `function-type`
  message that does not have that grammar is an unrecognized error. Both a plain
  `function-type` header and a `:<row>` on any other category are header errors.
  Several expected rows at one line are written as several lines: they are a
  multiset.
- **`internal-note <message> @ L<line>`**: one internal check of cerastes that
  the run reports as a note beside the errors (decision 0088 item 2c). Only
  beside `error` lines, `.c` and `.cpp` only, and only in the files that
  `INTERNAL_NOTE_FILES` of `scripts/run_tests.py` names: see
  [Internal notes](#internal-notes-internal-note).
- **`rejected <diag> @ L<line>`**: one line per diagnostic. `cerastes verify`
  does not accept the program (exit status 2) and prints exactly these errors.
  `<diag>` is an EDG tag or `cerastes-<tag>`, as for `frontend-error`
  (validated the same way). `.c` and `.cpp` only. Not mixed with `error`.
  See [Verify tests](#verify-tests-verified-error-rejected).
  **`rejected <diag> @ none`** names one error that is printed with no position, no file and no line (the error of
  a macro defined on the command line whose body reads a configuration macro, decision 0011 item 4: `-DX=__EDG__` through
  `// verify-options:`, which no line of any file wrote; the same for a body that the preprocessor scan refuses, record
  0074 item 18: `-DX=×1`, `ambiguous_source_text`). It matches exactly one such error with that tag; it never
  matches a positioned one, and a position-less error that no `@ none` line names fails the test as an unexpected
  error (in no file). The form exists for `rejected` tests only (not `error`, `frontend-error`, `frontend-warning`);
  the other lines of the test name the positioned errors as always. Pinned by `CompareDiagsTests`, the header
  grammar tests and `VerifyTests` in `scripts/test_run_tests.py`.
- **`frontend-ok`**: the EDG front end accepts the file with exit status 0
  and prints nothing. For front-end smoke tests only.
- **`frontend-error <diag> @ L<line>`** and **`frontend-warning <diag> @ L<line>`**:
  the front end prints exactly these errors and warnings, each with that
  diagnostic at that line. `<diag>` is an EDG diagnostic tag or
  `cerastes-<tag>`. Any number of lines; not mixed with the other outcome
  kinds, except that `frontend-warning` lines (and only those) also accompany
  `rejected`, `verified` and `error` (see [Verify tests](#verify-tests-verified-error-rejected)),
  where they list the warnings the run prints; `.c` and `.cpp` only. See [Front-end diagnostics](#front-end-diagnostics).
- **`frontend-refused <substring>`** with **`cerastes-fe-options: <options>`**:
  the driver refuses these command-line options. See
  [Refused options](#refused-options).
- **`driver-refused <substring>`** with **`verify-options: <options>`**: `cerastes verify` refuses the command line
  itself, before it reads the program. The run of each mode must end with exit status 2, nothing on stdout and exactly
  one line on stderr, `cerastes: error: ...`, that holds `<substring>`. It must be the only outcome line (no `native-ok`,
  no warning), and it counts as a must-fail test, so that one may stand under a `negative/` directory with its `twin:`.
  A refusal of the *program* is `rejected`. Pinned by `DriverRefusedTests` in `scripts/test_run_tests.py`.
- **`golden`**: the IL walker's output equals the test's golden file, byte
  for byte. It must be the only outcome line (`native-ok` may accompany it),
  and it applies to `.c` and `.cpp` files only. See [Golden tests](#golden-tests).
- **`native-ok`**: Apple clang, and GCC when installed, also accept the file
  with `-Wall -Wextra -Werror` and without `__CERASTES__`. It accompanies an
  outcome line and is a header error alone, twice or in a `.vpr` file. See
  [Ordinary compilers](#ordinary-compilers-native-ok).
- **`run-contracts: <verdict>`** (and `run-contracts-flags:`): read by `scripts/run_contracts.py` only; `run_tests.py`
  treats the line as a comment. See [Tests that run](#tests-that-run-run-contracts).
- **`verify-options: <options>`**: options added to the `cerastes verify` command of a
  `verified`, `error`, `rejected` or `driver-refused` test. A closed list: today `--strict-init`, `--strict-owner`, `--cerastes_verify_selftest=vlibc_source_fixture`, `--cerastes_verify_selftest=system_fixture` and macro definitions `-D<name>[(<params>)][=<value>]`. See
  [Verify options](#verify-options).
- **`timeout: <seconds>`**: the limit of the `cerastes verify` run of a long-running test, an integer from
  301 to 3600. It is the mark of `tests/long/`: required there, an error anywhere else, and valid only with
  `verified` or `error` in a `.c` or `.cpp` test. See [Long-running tests](#long-running-tests).
- **`twin: <path>`**: the positive test a must-fail test was derived from.
  See [Twins](#twins).
- **`mode:`**: the language modes to run a C or C++ test in, comma-separated
  or on several lines. Each mode is a separate test run. The default is
  `c++20` for `.cpp` and `c23` for `.c`. Not allowed in `.vpr` files.

An `expect:`, `mode:`, `twin:` or `timeout:` line after the first line of code is an error.

Line numbers are 1-based lines of the test file itself. Solver timeouts,
crashes, parse or type errors and messages the harness cannot classify always
fail the test, whatever the expectation.

**Must-fail twin rule:** every must-verify test that exercises an encoding
rule has at least one twin that must fail for the right reason at the right
line.

## Golden tests

For each mode of a `golden` test the harness runs, from the repository root,

```
scripts/cerastes-fe.sh <mode option> --cerastes_walk <test path relative to the root>
```

(`--c++20` or `--c23`; it needs `CERASTES_FE`, which `scripts/bootstrap.sh`
writes into `build/env.sh`). The output it compares is the front end's
stdout, then, only if stderr is not empty, a line `--- stderr ---` followed by
stderr (if stdout then lacks a final newline, a line
`\ No newline at end of stdout` comes first, so the difference stays
visible). The two streams are never interleaved. Running from the root keeps
the paths in diagnostics stable.

The expected output is in a golden file next to the test:

- `<test>.golden` when the test has one mode (the default mode or one
  `mode:` line), for example `il/g1/check1_inc.cpp.golden`;
- `<test>.<mode>.golden` for each mode when it has several, for example
  `x.c.c++20.golden` and `x.c.c23.golden`;
- `<test>.libc++.golden` and `<test>.libstdc++.golden` (with the mode before the library where there are
  several) for a test whose listing names the C++ library (`std::__1::integral` in the one,
  `std::integral` in the other): a run reads the file of the library it reads, and a test has either
  both or the plain file (record 0083 item 9).

The walker's stdout must end with the line

```
end walk: <R> routines reported, <U> routines with bodies in non-system files outside the primary file
```

(`R` and `U` are numbers). It is the last line of stdout, before any
`--- stderr ---` section, and it proves that the walk ran to the end. A run
without it (a crash, a run that printed only diagnostics, a line that is
missing, malformed or followed by more output) fails with "walker did not
finish" even when its output equals the golden file, and `--update-golden`
refuses to write it.

The test fails if the golden file is missing (it is never created by a normal
run), if the front end exits with a nonzero status, crashes or times out
(even when its output matches), if it prints nothing at all (an empty golden
would pass vacuously), or on any difference, including whitespace at line
ends, line endings and the final newline. A difference is shown as a unified
diff from the golden file (`-`) to the actual output (`+`), with whitespace at
line ends shown as `<SP>`, `<TAB>` or `<CR>`; long diffs are cut short unless
`-v` is given.

Golden files are not tests themselves (`.golden` is not a test suffix). A
golden file that no golden test uses (left behind by a renamed test, a
changed mode list or a changed expectation) is an *orphan*: both
`--check-headers` and normal runs report it as an error.

**Writing golden files.** `python3 scripts/run_tests.py --update-golden
<files or dirs>` writes the golden files of the selected golden tests from the
current output instead of comparing, and prints `UPDATED <golden file>` with
the diff (or `UNCHANGED <golden file>`). It never writes the output of a run
that failed or printed nothing. A golden file is an expectation, so
invariant 1 applies to it: regenerate it only for an intended change, review
the diff line by line, and state the reason in the commit message. Never
regenerate a golden file to make a test pass. `scripts/check.sh` never uses
`--update-golden`, and the harness self-test fails if a script does.

## Front-end diagnostics

`frontend-error` and `frontend-warning` tests check what the EDG front end,
with the cerastes back end behind it, says about a file. For each mode the
harness runs, from the repository root,

```
scripts/cerastes-fe.sh <mode option> --brief_diagnostics --display_error_number --no_colors <test path relative to the root>
```

(never `--cerastes_walk`, never `--no_code_gen`: the back end has to run, or its
own diagnostics could never appear). The test passes only if stdout is empty and
the diagnostics on stderr are exactly the expected ones.

A `frontend-warning` test with one deliberate warning (for example
`[[unreg_ns::x]] int g;`, an unrecognized attribute namespace), in a file of
includes and code under test, is the way to run cerastes-fe to the end on code
that has no golden: the test passes only if that warning is the
only diagnostic, so any error in the includes or the code, or a front end that
stopped early, fails it (see `edg-smoke/libcxx_headers_cerastes_fe.cpp`).

**The diagnostic names.** `<diag>` is the tag of EDG's diagnostic, the name in
`error_msg.txt` without its `ec_` prefix (`undefined_identifier`,
`attribute_namespace_unrecognized`), not its number. Tags are validated, so a
misspelling is a header error with a suggestion, not a test that fails
mysteriously. The tables are EDG's generated `err_data.h` (the tag table, lines
`{ "tag", ec_name }`, `NUMBER_OF_ERROR_TAGS` of them) and `err_codes.h` (the
number of each `ec_name /* = N */`) in `$CERASTES_EDG_GEN`, the stock build of the
*active* EDG tree (decision 0005): they are generated from that tree's own
`error_msg.txt`, so a fork that adds diagnostics brings its own tags. The
harness refuses tables that it cannot read completely (a declared count that
differs from the entries parsed, a tag whose code has no number, a repeated
tag). `cerastes-<tag>` names a diagnostic of the cerastes back end, which prints
`#cerastes-<tag>` where EDG prints the number; it is validated against
`src/backend/diagnostics.def` (lines `MACRO(tag, ...)`). Until that file exists,
a `cerastes-` tag is a header error ("no cerastes diagnostics are defined
yet").

**What is compared.** Primary diagnostic lines start in column 0:

```
"file", line N (col. C): error #NNNN[-D]: message
"file", line N (col. C): warning #NNNN-D: message
```

(`-D` marks a discretionary diagnostic; it is compared like any other: `scripts/run_tests.py` stores the flag (`FeDiag.discretionary`) and never reads it, so an unlisted `#177-D`, `#550-D` or `#951-D` warning needs a `frontend-warning` line.) `note` and `remark`
lines, and the indented lines that continue a diagnostic (argument lists,
instantiation contexts), belong to the previous diagnostic and do not count.
The harness compares the multisets of (tag, line) for errors and for warnings
separately, so a repeated line expects a repeated diagnostic. It says whether a
miss was the *wrong line* (same tag elsewhere), a *wrong diagnostic at this
line*, a *missing* one or an *unexpected* one, with the message text and column
of what was printed. A diagnostic in another file (a header the test includes)
is unexpected, whatever it is.

**Always a failure**, whatever the test expects: a catastrophic, command-line or
internal error, `Compilation terminated.`/`aborted.`, `Error limit reached.`, a
crash, a timeout, anything on stdout, and any other line starting in column 0 (a
format the parser does not know, reported as "unrecognized front-end output").
The `N errors detected in the compilation of ...` summary must agree with the
number of errors parsed (and is required when there are errors). The exit
status must be 2 when at least one error is expected and 0 otherwise.

**Limitation.** EDG's errors stop the back end, so a test cannot expect an EDG
error and a back-end diagnostic together. Write two tests.

`--update-golden` leaves these tests alone. They need `CERASTES_FE`,
`CERASTES_EDG_GEN` and `EDG_CLANG_VER_SCRAPE` from `build/env.sh`.

## Verify tests (`verified`, `error`, `rejected`)

A `.c` or `.cpp` test with one of these outcomes runs the verifier (decision 0011).
For each mode of the test the harness runs, from the repository root,

```
build/cerastes verify <test path relative to the root> --std=<c++20|c23> --keep-vpr=build/vpr/<test path>.<mode>.vpr
```

(the program is `CERASTES_VERIFY` of `build/env.sh`, which `scripts/bootstrap.sh`
writes from M3 on; the harness needs it, and treats these tests like the other
tests that run a tool built from the EDG tree, see
[The EDG tree](#the-edg-tree-decision-0005)). One run per mode; a test passes
only if every mode passes. The exit status says what happened:

| Exit | Meaning | What the harness reads |
|---|---|---|
| 0 | verified | on stdout exactly one line `<test path>: verified (<n> functions; one translation unit: ...)` with `n >= 1`, no `error:` line, nothing on stderr |
| 1 | verification errors | on stdout one or more lines `<file>:<line>: error: <category>: <message>`, each possibly followed by `<file>:<line>: note: ...` lines, sorted by printed path (byte order), line and category (byte order) and none twice; behind the last error, the [internal notes](#internal-notes-internal-note) if any, each one listed by the header; nothing on stderr |
| 2 | the program is not accepted (a front-end error, a cerastes rejection) | EDG-format diagnostics on stderr, as in [Front-end diagnostics](#front-end-diagnostics) (`"file", line N: error #<id>: ...`, with the `N errors detected` summary), nothing on stdout |
| 3 | tool failure (Silicon crashed or timed out, an error the position map does not explain, an internal inconsistency in cerastes's own encoding: decision 0022 item 12) | always a failing test, whatever the test expects |

A timeout, a crash (a signal) and any other exit status always fail too. The
streams are those of decision 0011 item 9: the verdict, the errors and their notes
are on **stdout**, front-end diagnostics on **stderr**. For exit status 0 and 1
a verdict or an error on stderr fails the test, and so does anything else on
stderr (a front-end warning in a test is unexpected output unless the test lists
it, see below) and a front-end diagnostic on stdout. A blank line or an indented
line continues the previous line and is ignored, and a `note:` line is ignored but
must follow an error. Any other line in column 0 of stdout (a note with no error,
a line the harness does not know) fails the test as unrecognized driver output.
Errors out of order, or printed twice, fail it too.

### Internal notes (`internal-note`)

A failed row of category `internal` holds in every correct program, so a run that fails one of them ends with status 3
and the words "cerastes bug". Decision 0088 item 2: when **every** failure of a run is such a row in the method of a C
function that also has a user error, the run prints the errors as always and then, behind them and sorted by printed
path, line and message, none twice,

```
<file>:<line>: note: an internal check of cerastes failed as well: <message> (mend the errors of this function first; a note that stays without them is a bug in cerastes)
```

and ends with status 1. A test in which the note is printed **fails** unless its header lists it, one line for one note:

```
// expect: internal-note <message> @ L<line>
```

`<message>` is the row's whole message, exact (the text between `as well: ` and ` (mend the errors`; it often begins
`internal check: `), and `<line>` a line of the test file. There is no `@ <file>:L<line>` form: a note at a line of a user
header cannot be listed, so a test whose run prints one always fails. A listed note that is not printed fails too, and so does a note
with status 0, a note on stderr, an `error:` line behind a note, notes out of order or printed twice, and any line that
holds "an internal check of cerastes failed" without the whole form at column 0. The line stands only beside
`expect: error` lines, not in a `.vpr` test, and once for one note.

**An `internal-note` line is an expectation** (CLAUDE.md, invariant 1): it is written only in the test of an entry that a
record names (decision 0088 item 2e), never to make an existing test pass. `INTERNAL_NOTE_FILES` in
`scripts/run_tests.py` holds the files that carry one, each with its entry; the run and `--check-headers` fail on a test
with such a line that the list does not name, and on a listed test without one. A must-fail test of such an entry has, as
always, a twin that verifies. The other readers of the driver's status read the note too: `scripts/mutate.py` counts a
mutant whose run ends with status 1 and a note as a tool failure, and `scripts/viper_mutate.py` counts a listed note's row
as expected in the base run and never mutates it. In `scripts/rejections.py` a run with a note is a failure, never a
record. A tool that sorts runs by status (a differential runner, a table) gives
a run with a note a class of its own.

**Where an error is.** `@ L<n>` is a line of the test file. An error in a user
header (decision 0011 item 4 verifies them) is expected with
`// expect: error <category> @ <repository-relative file>:L<n>`, and a rejection
the same way (`rejected <diag> @ <file>:L<n>`); the file is compared with what the
driver prints. An error in a file that no expectation names is a failure. The path
has no `..`, `.` or empty component, and `@ <file>:L<n>` is not for `.vpr` or
`frontend-*` lines.

**`verified`** passes with exit status 0. **`error`** passes with exit status 1
and exactly the expected errors: the multiset of (category, line) is compared as
for `.vpr` tests (*wrong line*, *wrong reason*, *missing*, *unexpected*); an
error reported in another file (a header) is a failure, so is a category the
driver does not define (`unknown`, "unrecognized error"). **`rejected`** passes
with exit status 2 and exactly the expected errors as (diagnostic, line), with
the comparison, the fatal diagnostics (catastrophic, command-line, internal) and
the summary check of `frontend-error` tests; warnings are not expected, so a
warning fails, unless the test lists it: a `rejected` test may also carry
`// expect: frontend-warning <diag> @ L<n>` lines (one per warning), and then the multiset of
(warning tag, line) the front end prints must equal them exactly (a listed warning that is
not printed fails as *missing*, an unlisted one as *unexpected*; the same tag at another line is
*wrong line*). Without such lines no warning is allowed. A `frontend-error` line does not mix
with `rejected`, and `frontend-warning` lines without a `rejected` line are a front-end test.
A `verified` or `error` test may list its warnings the same way (decision 0025 item 4, owner
question 31): `// expect: verified` plus `// expect: frontend-warning <diag> @ L<n>` lines, or
`// expect: error <category> @ L<n>` lines plus them. Then the warnings on stderr (exit status 0 or
1) must be exactly the listed ones, as a multiset of (tag, line) with the messages above (*missing*,
*unexpected*, *wrong line*), and nothing else may be on stderr; without such lines any warning still
fails as before. They do not count as outcome lines, so `verified` stays the only outcome line. A
`frontend-error` line does not mix with `verified` or `error`, and a `.vpr` test takes none. The
tests use it for EDG's #187 (`assign_where_compare_meant`), which fires on `a && (y = 2);`, a shape
that every compiler accepts silently and that cerastes verifies. The list of tags a `verified` or
`error` test may name is closed (`VERIFY_WARNING_TAGS` in `scripts/run_tests.py`, today
`assign_where_compare_meant`, `pointer_outside_base_object`, EDG's #170 on a constant offset past the
end of an array: record 0065 item 2, and `bad_return_value_type`, C's warning for a `return` that takes `const` off a
pointer's pointee: record 0078 item 3): any other tag is a header error, since a warning in a verified program
is a finding to fix, not to list; a `rejected` test may list any warning. The warnings are compared
per run, so a warning that EDG prints in one mode only (as #186 is in C but not in C++) belongs in a
test restricted to that mode (`// mode:`, with `// c-only:` for a `.c` file), and the other mode gets
its own test.
The cerastes tests use it for EDG's #174 (`expr_has_no_effect`), which the owner decided
not to suppress: it fires on every comma operator whose left operand has no effect, which
`comma_without_effect` rejects. A verdict that is not the expected one is named: a `verified` test
that is rejected, an `error` test that verified, a `rejected` test that reports
verification errors.

**Viper output.** For a `verified` or `error` test (a run that ended with exit
status 0 or 1) the driver must leave the file given by `--keep-vpr=<path>` and
its position map `<path>.map` (decision 0011 item 2); a missing or empty file
fails the test. The position map (tab-separated, the file the 4th field:
encoding.md section 5) must have at least one entry whose file is the test, so a
test none of whose bodies was verified (all skipped, or taken for system code)
cannot pass. The harness deletes both files before each run. A run that selects
such a test first clears `build/vpr/` and writes `build/vpr/MANIFEST`: a first line
`# run-id: <UTC time>-<hash of the file list>` (the run prints it as
`build/vpr: run <id>, <n> files expected`), then one line per file it expects
(`<test path>.<mode>.vpr`, relative to `build/vpr/`, sorted), so that
`scripts/lint_viper.py` can require every one of them, refuse an empty set and
refuse a `.vpr` file that the current MANIFEST does not list (a stale file).
`rejected` tests write no Viper and are not in the manifest. A test outside the
repository (the harness self-test) writes under `build/vpr/external/`.
`--update-golden` leaves verify tests alone, and does not clear `build/vpr/`.

**Silicon's axiomatisation warning** (decision 0062 item 11, owner question 275). A program with a read `pure`
function (a Viper function `pf_<name>__<id>`) can make Silicon print, before its verdict, `Could not resolve expression
<e> (<file>@<l>.<c>--<l>.<c>) during the axiomatisation of function pf_<name>__<id>. This typically happens if the
expression is on an infeasible path, i.e. is dead code. The unresolved expression will be replaced by a fresh symbol,
i.e. an arbitrary value.` The harness and the driver accept exactly this line, whatever the verdict, and only when it
stands before the verdict line and names a `pf_` function with a digits-only id (`_AXIOMATISATION_WARNING_RE` in
`scripts/run_tests.py`; `src/driver/silicon_output.cpp` reads the same text, and the self-test runs both readers on
the same samples). Any other warning, and this line for another function or for a name that is not `pf_<name>__<digits>`,
are stray lines: no verdict, exit status 3, a failing test whatever it expects. After the verdict the line is stray too,
except that after an error entry it joins that entry's text, as any continuation line does (audit round 1, N2; the two
readers agree). The warning is not an outcome and a test does not list it.

### Verify options

`// verify-options: --strict-init` (decision 0042) adds the words after the colon to the
`cerastes verify` command of each mode of the test, after `--keep-vpr=...`:

```
build/cerastes verify <test path> --std=<c++20|c23> --keep-vpr=build/vpr/<test path>.<mode>.vpr --strict-init
```

It is how a test runs the verifier in an opt-in mode (`--strict-init`: every local without an initializer
must be marked `uninit`, and an argument to a marked parameter must be a marked local's address or the caller's own
marked parameter; `--strict-owner`, decision 0058 item 3: the result of a call that gives a block must go to an owner, and
what a call that takes a block releases must be an owner by name, P4417R0's p4 and p6). Both may be named on one line
(`// verify-options: --strict-init --strict-owner`). The rules, each pinned by the harness self-test:

- it is valid only with `verified`, `error`, `rejected` or `driver-refused`, in a `.c` or `.cpp` test: with `frontend-*`,
  `golden`, `frontend-refused` (which has `cerastes-fe-options:` of its own) or in a `.vpr` file it is a header error;
- one line at most, in the leading comment block, with at least one option and no option twice;
- each option must be on the closed list `VERIFY_OPTIONS_ALLOWED` in `scripts/run_tests.py` (today
  `--strict-init`, `--strict-owner`, `--cerastes_verify_selftest=vlibc_source_fixture` and
  `--cerastes_verify_selftest=system_fixture`, below); any other word, a
  misspelling or a standard such as `--std=c23` (the harness chooses it from `mode:`) is a header error, and so is
  any other self-test hook (`--cerastes_verify_selftest=...`: a test never names one but these two). A new driver option is added
  to the list together with its self-test;
- `--cerastes_verify_selftest=vlibc_source_fixture` (record 0075 item 15) is for the must-fail twins of vlibc's own
  sources, files directly in `tests/vlibc/negative/` (`string_src_*.c`): with it the driver reads that one compiled-in
  directory as a second vlibc source directory, so a `vlibc_<name>` definition there is verified against the header's
  contract as if it were `src/string.c`. It is additive (it does not replace the hook `scripts/regen_vpr.py` appends, so
  the two combine), the success line names it, and the driver refuses (exit 2) any file whose own directory is not that
  one: a test naming it outside `tests/vlibc/negative/` fails. Pinned by `VerifyOptionsHeaderTests`,
  `VerifyOptionsRunTests` and `VlibcSourceFixtureTests` in `scripts/test_run_tests.py`;
- `--cerastes_verify_selftest=system_fixture` (record 0075 item 10 (l)) is for tests that need a system header of a shape no
  header cerastes reads has (a system header's `__has_include` whose operand a macro of the program steers): with it the driver
  makes the one compiled-in directory `scripts/testdata/system_fixture/include` a system directory, last on the front end's
  system include path and among the back end's system directories, so `#include <sysfix_*.h>` finds its headers and they are
  trusted as system text. It is additive like the vlibc option (it combines with the regeneration hook), the success line
  names it, and the driver refuses it when the directory is missing. The native-ok compile of such a test gets the directory
  too (`-isystem`), so it builds with ordinary compilers as cerastes reads it. Pinned by `SystemFixtureTests` in `scripts/test_run_tests.py` (each fixture header
  used by a test: `sysfix_own_condition*.h`, `sysfix_stdint_shapes.h`, `sysfix_nonascii_*.h` and `sysfix_raw_*.h` by
  tests of `tests/scalar/` (record 0011 item 4 (c), (d), (f) and (i)), and `sysfix_computed.h`, `sysfix_generic.h`,
  `sysfix_pop_macro.h` and `sysfix_template_namespaces.h` by tests of `tests/scalar/` too (record 0084 C1, C6 and C9, question 2014), the others by tests of `tests/memory/`; nothing else in the directory);
- `--stdlib=libc++`, `--stdlib=libstdc++` or `--stdlib=libstdc++-<N>` **ties** the test to one C++ library (record 0083
  item 9): for a test that rests on one library's own macros, names or numbers. Only a test that runs in C++ alone may carry
  one. The test is skipped, by name, on a host without that library (`build/env.sh` lists the installed ones; macOS has
  libc++ only), so a tie to libstdc++ goes with `// platform: linux` where the program needs it, and one to
  `libstdc++-<N>` runs only where that version is installed. Its native-ok compile reads the same library: clang with
  `-stdlib=libc++` or `--gcc-install-dir=`, GCC only where its major is the tie's. A tied test never runs in the second
  pass (below);
- `--compiler=<name>` (record 0083 item 3) runs the test with a **stand-in compiler**: `<name>` is an executable of
  `scripts/testdata/compiler_fixture/`, by its name alone, and one that `COMPILER_FIXTURE_LIBRARIES` in
  `scripts/run_tests.py` lists (today `gxx_like`, `clangxx_libcxx_like`, `wrong_sysroot` and `wrong_debug`); a path, another name or a
  compiler of the host is a header error, as are two of them. The harness gives the driver the fixture's path. A fixture
  prints what such a compiler prints over the row of the table of `build/env.sh`, which it reads from the environment, so
  the test says the same on every host. **The test is tied to the library that the fixture answers** (the `--stdlib=`
  beside it, where there is one) in every respect of the item above: c++20 alone, skipped by name where the table has no
  such row, its native-ok compile with that library, never in the second pass. `scripts/regen_vpr.py`, `scripts/mutate.py`
  and `scripts/rejections.py` pass the option as the harness does, because the path is part of the parsed options;
  `scripts/run_contracts.py` treats the test as any test tied to that library. What a fixture refuses and why is
  `scripts/test_compiler_option.py`, which also asks the host's own g++ and clang++;
- `-D<name>[(<params>)][=<value>]` is the one open form (record 0074 item 18: a macro that carries `__COUNTER__` or `_Pragma` from the
  command line): the name is an identifier attached to `-D`, the value is whatever follows the first `=` and may hold spaces
  and quotes through the shell-style quoting of the line (`'-DPUSH=_Pragma("push_macro(\"N\")")'` is one word); a
  function-like macro is `-D'X(m)=_Pragma(#m)'` (identifier parameters, no spaces); `-D <name>` with a space, `-U`, and `-D__CERASTES__` (the driver refuses it) are header errors, and a
  macro is defined at most once. The native-ok compile does not get the macro: such a test defaults it (`#ifndef`) so that
  the ordinary compilers build it;
- the options are the same in every mode of the test, and no other test of the run gets them;
- `scripts/mutate.py` verifies a `verified` test's mutants with the same options as its original, so that a
  mutant is judged under the language its test is written for.

The same program without the line is a different test: a twin that shows the option is what rejects a program
carries the line, and its positive does not (or the other way around), each with its own `expect:` lines.

### Helper headers

A test may include a header of its own (the driver verifies user headers). Such
helper files, of any C/C++ include suffix (`.h`, `.hpp`, `.inc`, `.def`, ...), live
only in a directory named `headers/` below the test area that uses them, for example
`tests/scalar/headers/`. They are never run as tests. Each one has no `// expect:`
line (it is not a test) and must be included, with `#include "..."` (the harness
passes no `-I`, so the name is resolved against the including file's directory,
for example `"headers/h.h"` or `"../headers/h.h"`), by a test of the area or by
another helper that a test includes; an orphan, which nothing verifies, is an
error. An include in a comment or in an `#if 0` block does not count (other
conditionals count as active). A verify test that includes a helper header with a
function body, directly or through other helpers, needs a position-map entry whose
file is that header (exit status 0 or 1), so a driver that skipped the header's
bodies fails; a header with only declarations, types and macros needs none. A source-like file anywhere else under `tests/` is still an error (it would
never run). `--check-headers` reports both.

### `.c` tests run in both languages

A `.c` test under `tests/scalar/`, under `tests/memory/` and under the example directories of the M3
pages, of the Memory and ownership page and of the tutorial and developer guide (`DUAL_MODE_DIRS`; the documentation examples are tests too) lists both modes,
`// mode: c23, c++20`, because the code is valid C and C++ and the dual run is what
checks it. A test that is only C says why: `// c-only: <reason>` (`.c` files only;
not with `c++20` in `mode:`). Negative tests are covered too.

A test of one platform's system headers by design ends its `mode:` or `c-only:` line with
`; platform: macos` or `; platform: linux` (decision 0031; owner, 2026-10-28): it runs only on that
platform and is reported elsewhere as `SKIP  <test>: runs on <platform> only (decision 0031)`, counted
in the summary's skips; `--check-headers` checks it everywhere. The suffix goes on an existing line so
that no line of the test moves. It is for a test that names what only one C library declares
(`__assert_rtn`, `idtype_t` in strict C23, `sys_nerr`, a redeclaration that glibc's `noexcept` or
`__nothrow__` changes): every other test must give the same outcome on both platforms. The eight
tagged in S5 are `platform: macos`: `tests/scalar/negative/reject_assert_shape_{no_not,second_arg,third}.c`,
`reject_enum_system.c`, `reject_enum_system_use.c`, `reject_global_system_const.c`,
`reject_noreturn_not_first.c` and `reject_quick_exit_user_declared.c`. Four more (M4.5e1e2, question 395)
are the `assert` rows of `tests/memory/negative/matrix_row_truth_const{,_c}`, in
`matrix_row_truth_const_assert_{linux,macos}.cpp` and `matrix_row_truth_const_assert_c_{linux,macos}.c`: `assert` is
the platform's own macro, so what the front end folds from it (and the tag of the rejection, which both platforms
give) differs between macOS and glibc, and each platform has its own file with its own tags. Two more (the CI side
session, question 1704) are the `register` asm label of question 836, where the name is an architecture's and not a C
library's: `tests/memory/negative/register_asm_label.c` (`ebx`) is `platform: linux`, because `ebx` is no arm64 register
and there the front end's `bad_reg_name` comes first, and `register_asm_label_macos.c` (`x19`) is `platform: macos`.

### Categories for C and C++ tests

The categories of `// expect: error <category> @ L<line>` in a `.c` or `.cpp`
test are the driver's (`DRIVER_CATEGORIES` in `scripts/run_tests.py`, the table
of decision 0011 item 10). An unknown category is a header error. They are the
contract between the driver, the harness, the error-messages page and the tests,
and the harness self-test compares this table with the decision record.

| Category | Meaning | Reported at |
|---|---|---|
| `precondition` | a call may not satisfy a `requires` of the callee | the call |
| `postcondition` | an `ensures` may not hold | the `return` (or the closing brace of a `void` function) |
| `check` | a `check` may not hold | the `check` |
| `invariant-entry` | a loop invariant may not hold on entry | the invariant clause |
| `invariant-preserved` | a loop invariant may not be preserved by an iteration | the invariant clause |
| `overflow` | arithmetic may overflow, signed or unsigned (decision 0022: nothing wraps) | the operator |
| `division-by-zero` | a divisor may be zero | the operator |
| `shift` | a shift amount or a left-shifted value is out of range | the operator |
| `conversion` | a conversion to an integer type, signed or unsigned, or to an enumeration may not fit | the conversion |
| `missing-return` | a non-`void` function may reach its end without `return` | the closing brace |
| `termination` | a termination measure (`decreases`) may be negative or may not decrease (decision 0013) | the loop's `decreases` clause, or the recursive call |
| `noreturn` | a function declared `[[noreturn]]` or `_Noreturn` may return (decision 0015) | the reachable `return`, or the closing brace |
| `uninitialized` | a local declared without an initializer may be read before it is given a value (decision 0019); an address-taken local's cell is read before it is written (decision 0032) | the read |
| `null-dereference` | `*p` may be applied to a null pointer (decision 0032 item 6) | the `*` |
| `permission` | `*p` reads or writes an object the function no longer owns, because the object it points to may have ended (a block's local read after the block) or because a callee kept it (decision 0032 item 6, 0037 item 11); a call needs a permission the caller does not hold, a `return` does not give back what its `ensures` promises, a contract clause reads `*p` without an earlier `owns`/`reads` of it (decision 0037 items 7, 8, 10) | the `*`, the call, the `return`, the contract clause |
| `lifetime` | a pointer is used (compared, tested, copied) after the object it points to may have ended; at a scope exit, the address of the local may still be in use (decision 0032 item 6) | the use of the pointer; the scope's closing brace or `return` |
| `pointer-comparison` | `==`/`!=` of pointers that may point into different objects, one of them one past its end (decision 0037 item 12; `owns`/`reads` of both exclude it, `live` alone does not) | the operator, or the contract clause |
| `unsequenced` | two accesses to one object, at least one a write, that C does not order, or an access and a call that may change the object (decisions 0028, 0039) | the later access, or the later call |
| `invalid-free` | `free` is given what is not the start of an allocation the function owns entirely: a double free, a local, a global, a member, a block a callee still holds (decision 0047 item 6) | the `free` call |
| `leak` | a function returns while it still owns an allocation it does not hand back (decision 0047 item 7; `main`'s return included, question 123), or a loop iteration ends owning an allocation the loop does not carry | the function's closing brace; for an iteration, the loop body's closing brace |
| `out-of-bounds` | an index or a formed address may be outside the object it is taken from: `a[i]` read or written with `i` outside `[0, N)`, `&a[i]` with `i` outside `[0, N]` (one past the end is formed, never accessed; decision 0059 item 4, decision 0028 item 10); a constant index outside a named array is not this category but is rejected (EDG's `subscript_out_of_range`) | the subscript |
| `function-type` | a function converted to a pointer does not satisfy the pointer's function type: a call through the pointer could ask of it what the type does not grant, or rely on what it does not promise (record 0076 item 5); a test writes it as `function-type:<row category>` | the first conversion of that function to that type |
| `fold` | a `fold` may not satisfy a value clause of its predicate: the clause compares constants with a getter applied to the nested instance (`nodes_count(n->next) < INT_MAX`), and the folding state may not prove it (decision 0070 items 1, 6 and 14; the block atom's, the nested instance's and the liveness rows of a `fold` keep `permission`, `uninitialized` and the rest) | the `fold` |

## Rejection records (`scripts/rejections.py`)

A session that lifts rejections (a construct a test pins as `rejected`) needs to know, per part, exactly which rejection
runs changed. `python3 scripts/rejections.py <out-file> [--base <file>] [--bin-dir <dir>] [-j N] [--timeout S]` runs
every `rejected` test under `tests/scalar/negative`, `tests/memory/negative`, `tests/vlibc/negative` and
`tests/annotations/negative` (`cerastes verify`, in each mode the test declares, with its `// verify-options:`) and every
`frontend-error` test under `tests/annotations` (`scripts/cerastes-fe.sh`'s command line, as the harness runs it), and
writes what the **binaries printed**, never what the headers say: one line per error diagnostic of a run, tab-separated
and sorted, `<test file>`, `<mode>`, `<tag>`, `<line>` (`<header>:<line>` for an error in an included file). A run that
is no rejection is recorded as what it did, so that a lifted rejection shows in the diff: `<verified>` (line 0), one
`<error:<category>>` per verification error, `<frontend-ok>`; each is also listed as a `MISMATCH` with the test's header
(as is a rejection whose diagnostics differ from the expected ones), and the exit status is then 1 with the record
complete.

The tool **fails** (exit status 1, every failing run listed, no out-file written: the old file stays) on a timeout, a
crash, exit status 3 or any other unexpected status, output that does not parse (stdout of a rejection, an unknown
format, a fatal diagnostic, a summary that disagrees with the errors printed, a rejection with no error); a bad header, a
missing directory, a missing binary and no test at all are usage errors (exit status 2). Tests of the other platform
(`platform:`) and front-end tests with no expected error are noted and not run.

`--bin-dir` (default `build/`) names the directory of `cerastes` and, for the front-end tests, of `cerastes-fe.sh`; the
default directory without a wrapper uses `scripts/cerastes-fe.sh`, any other directory without one is a usage error (a
record must not silently come from a different front end). The tool passes no `--keep-vpr` and never touches `build/vpr`
or its lock: it can run beside the harness. `--base <file>` prints what differs from an earlier record (`added`,
`removed`, `changed`, per test and mode, with `-`/`+` lines) and exits 1 on any difference. The per-directory counts are
printed. The self-test is in `scripts/test_run_tests.py` (`Rejections*Tests`).

## Every back-end diagnostic has a test

`src/backend/diagnostics.def` lists the tags of the cerastes back end
(`CERASTES_DIAG(tag, severity, "message")`); the harness reads the tags from it
(a `cerastes-<tag>` in a header is validated against it). The harness self-test
requires every tag of that file to be named by at least one `frontend-error` or
`rejected` test under `tests/` or the documentation examples, with these exceptions, listed
with their reasons in `UNTESTED_BY_FRONTEND_ERROR` in `scripts/test_run_tests.py`
(an entry for a tag that a test names, or that the file no longer defines, fails
as stale):
- `contract_not_propagated`, `parameter_after_pack` and `result_name_on_void` are
  defense-in-depth checks that EDG's own checks make unreachable from source.
  `annotation_substitution_error` is one of them again since M5b's pin move: the only source shape
  that reached it, a `forall` lambda that takes `decltype(p)` of a function parameter in a function
  template's contract, is now the front end's own `bad_attribute_template_substitution`
  (`tests/annotations/negative/forall_function_template_decltype.cpp`), so the back end's check is a
  second net. A self-test runs `scripts/cerastes-fe.sh --c++20 --cerastes_checks_selftest
  --brief_diagnostics --display_error_number` on a contracted function template,
  a contracted variadic template and a function whose contract holds a `forall` lambda, requires every tag that only
  the hook reaches, `analysis_limit_reached` among
  them (`annotation_substitution_error` three times), plus two
  `unsupported_annotation_expression` errors (and no other error) with the
  option, and a clean run without it. The same option injects an error node into a substituted annotation tree (the
  `annotation_substitution_error` check) and makes the first tree of
  the walk read one parameter reference as `(unmapped)` and one node as visited
  twice (`(repeated node)`); `PrinterPathTests` checks both lines and both
  errors, and that they are absent without the option. The hook injects an error
  expression into the first node and an error type into the second, so both branches of
  `annotation_substitution_error` fire (`(error expression)` and `(error type)`), and reads the first parameter type of a
  lambda's own signature as an error type, so that check fires too (three errors, at the first template's line twice and
  at the function with the lambda);
- `source_scan_incomplete` is reached when the primary source is read from standard input
  (`cerastes-fe.sh -`), which a test file cannot be; `SourceFromStdinTests` runs it, and
  the same text from a file, which is clean (`STDIN_ONLY_TAGS`);
- `analysis_limit_reached` (a budget of a million shared expression nodes) is not
  reached by any reasonable source (EDG's own parser slows down first);
  `--cerastes_checks_selftest` lowers the budget, so `ChecksSelftestTests` shows it fire
  (`SELFTEST_ONLY_TAGS`).

`unsupported_annotation_expression` (a fallback node, a depth over 256, a lambda
body that is not one `return <expr>;`, an unmapped or repeated node) has
negatives for the first three. `PrinterPathTests` (real front end, from source)
shows each path of the walker's printer fire on a fixture, with a twin that
does not reach it: `(children not printed)` (a requires-expression in a
dependent contract), `(depth limit)`, `body <N statements>`, `tconst` kinds
other than `tpck_expression`, `contract from root template`, and the walker
warning `contract of <root> missing on <routine>` (with
`--cerastes_walk_selftest` on a contracted template, never without it).

## Refused options

The driver refuses some options before EDG runs (`--remove_unneeded_entities`,
C modes older than C23, GNU emulation `--gcc`/`--g++`/`--gnu_version`, and `-U` of
`__CERASTES__`, which the driver defines itself: decisions 0007 and 0008), with exit status 2 and a
single line, not with a diagnostic at a line of the file. A `frontend-refused`
test says so:

```
// expect: frontend-refused is not supported
// cerastes-fe-options: --remove_unneeded_entities
```

The harness runs, from the root, `scripts/cerastes-fe.sh <options> <test path>`:
the options of `cerastes-fe-options:` (shell-style words, each starting with
`-`) **replace** the mode option, and nothing else is added. One run, whatever
the file's suffix. The test passes only if the run is one of two shapes, and
the message contains the substring:

- **the driver's refusal**: exit status 2, nothing on stdout, and exactly one
  non-empty line on stderr, which starts in column 0 with `cerastes-fe: error: `
  (`REFUSAL_PREFIX`; src/driver/main.cpp prints it for every refusal);
- **EDG's own command-line error** (an unknown option): exit status 4, nothing
  on stdout, and exactly `Command-line error: <message>` (or `Command-line
  error #N: ...`), `1 catastrophic error detected in this compilation.` and
  `Compilation terminated.`.

Anything else fails: a run that compiles (status 0), an ordinary compilation
with errors (also status 2, but not one line with the prefix), another status,
a crash, a timeout, anything on stdout, an extra stderr line. The expected
substring is matched in the message, not in the prefix. The kind is not
combined with other outcome kinds, `golden`, `native-ok` or `mode:`;
`cerastes-fe-options:` is valid only with it; `.c` and `.cpp` only. It counts as
a must-fail test (it can live under `negative/`), runs the EDG-built front end
(so the tree and stamp checks apply), and `--update-golden` leaves it alone.

## Ordinary compilers (`native-ok`)

A test with `// expect: native-ok` is also compiled, for each of its modes and
by each compiler, with

```
<compiler> -x c++ -std=c++20 -Wall -Wextra -Werror -U__CERASTES__ -I <include dir> -I <vlibc include dir> -c -o /dev/null <file>
<compiler> -x c   -std=c23   ...        (mode c23)
```

The mode, not the suffix, picks the language: a `.c` test that lists
`// mode: c++20, c23` is compiled as C++ (`-x c++`, by `clang++` and `g++`) in its
`c++20` run and as C (`-x c`) in its `c23` run, so the dual-mode scalar tests of
`tests/scalar/` are checked by the compiler of each language.

The second `-I` is vlibc's `include/` (`CERASTES_VLIBC_DIR` of `build/env.sh`, else `third_party/vlibc`; decision 0046), so
`#include <vlibc/stdlib.h>` builds; never `include/vlibc`, the shim directory, which would put vlibc's headers in front
of the system ones.

and passes only if the compiler exits with status 0 and prints nothing on
stdout and stderr. The ordinary compilers never define `__CERASTES__` (the
cerastes front end does), and `-U__CERASTES__` makes sure: that is what makes
`<cerastes.h>` expand its annotations to nothing. The compilers come from `build/env.sh`, which is
[authoritative](#the-environment): `CERASTES_CLANG_CC`/`CERASTES_CLANG_CXX`
(Apple clang, found with `xcrun`; run by its real path the harness sets
`SDKROOT` for it if it is not set) and `CERASTES_GCC_CC`/`CERASTES_GCC_CXX` (the
highest-numbered `gcc-NN`/`g++-NN` found, or empty strings; an empty value
exported by the shell cannot switch GCC off). Without a GCC the run prints one note,
`native-ok: GCC not installed; Apple clang only`; a GCC that `env.sh` names but
that cannot be run fails the run. The summary line ends with the per-compiler counts
(`native-ok runs: Apple clang 6, GCC 6`). A native run happens even when the
test's own outcome fails; `--update-golden` and `--check-headers` never compile.

An unknown namespaced attribute is a warning for both compilers, so with
`-Werror` a file with `[[unreg_ns::x]]` is never native-ok; that is why
the annotation layer's positive tests spell their attributes through the macros
of `<cerastes.h>`.

**Anti-vacuity canaries.** Once per compiler and language per run, before any
test, the harness checks that the compiler can vouch for a file: its
`--version` banner says Apple clang (resp. GCC, and not clang), a snippet that
is fine compiles silently with the same flags, and both a snippet with an unused
variable and one with an unknown scoped attribute (`[[unreg_ns::x]] int v;`) are
rejected by them. A canary prints as `canary native-ok [<compiler>,
<language>]`; when it fails, every native run of that compiler fails with it,
so a compiler that accepts everything cannot make files pass.

**A native-ok test cannot switch its own check off.** A `#pragma clang|GCC
diagnostic ignored|warning`, a `#pragma clang|GCC system_header` or a
`#define __CERASTES__` in a native-ok test is a header error (`#undef
__CERASTES__`, `diagnostic push|pop|error` stay allowed).

**Policy.** `native-ok` is required (a header error, also with
`--check-headers`) of every positive test (`golden`, later `verified`) in the
directories listed in `NATIVE_POLICY_DIRS` in `scripts/run_tests.py`:
`tests/annotations`, `tests/scalar`, `tests/memory`, `doc/modules/ROOT/examples/annotations`,
`doc/modules/ROOT/examples/ordinary-compilers` and the examples of the M3 pages,
`doc/modules/ROOT/examples/verifying`, `doc/modules/ROOT/examples/error-messages` and
`doc/modules/ROOT/examples/integer-semantics`, and the examples of the Memory and ownership page,
`doc/modules/ROOT/examples/memory` (with their subdirectories), and the examples of the tutorial and the developer guide,
`doc/modules/ROOT/examples/tutorial` and `doc/modules/ROOT/examples/dev` (decision 0049), and
of every positive test, wherever it is, whose source has an
`#include <cerastes.h>` (or `"cerastes.h"`) line. Negative tests are exempt, and so is a `c-only` `verified` test that lists a
warning no ordinary compiler lets through `-Werror` (`NATIVE_REFUSED_WARNING_TAGS`, today `bad_return_value_type`). `expect: frontend-ok` is a header error in these
directories (stock cpfe does not define `__CERASTES__`, so the annotations
would not even be parsed, and the test would escape both the twin rule and
native-ok).

**No code only the verifier sees (owner, 2026-10-22; decision 0019 item 11).** A native-ok test may not hide code
from the ordinary compilers: no `#ifdef __CERASTES__` around code of the program itself (the macros of `<cerastes.h>`
are the one use of `__CERASTES__`, and they expand to annotations only). M4.2b2 had accepted one exception, a
never-taken `case 4:` over an enumeration under `#ifdef __CERASTES__` that `-Wswitch` refuses; the verifier now rejects
such a switch itself (`cerastes-case_not_in_enumeration`, `cerastes-enumerator_not_handled`), so the program is not
valid for cerastes and must be written without it. A shape the compilers refuse is a negative test (a `rejected` or an
`error` one), which is exempt from native-ok. This is a convention reviewed by hand, not a harness rule.

## Tests that run (`run-contracts`)

`<cerastes.h>`'s opt-in, `-DCERASTES_RUN_CONTRACTS=1` or `=2`, turns the contract macros into C++26's `pre`, `post` and `contract_assert`
(record 0008, "Amended by S17"), so those tests have to be built and **run**: `scripts/run_contracts.py`, the stage `run-time contracts` of
`check.sh`. Its tests are every `.c` and `.cpp` file under `tests/run_contracts/` and the `run_contracts*` examples of the page
"ordinary-compilers". They are also ordinary tests with `// expect:` lines, which `run_tests.py` checks as usual; a correct program is
`verified` and `native-ok` where `cerastes verify` accepts it, and its wrong twin names the verification error it gets. The lines the lane reads,
in the leading comment block:

```
// run-contracts: ok                                 both levels build and run: exit status 0, nothing on stdout or stderr
// run-contracts: 1 ok                               one level
// run-contracts: 2 stops post @ L14                 the program is stopped by a violation of this kind (pre, post, assert) at line 14
// run-contracts: 2 refused must be const @ L9       the program does not compile: the FIRST error line holds this text, at this line
// run-contracts-flags: -std=c++20                   flags instead of `-std=c++26 -fcontracts` (only when every verdict is `refused`)
```

A `refused` verdict always ends in `@ L<line>`, the line of the test that the first error names, or in `@ none`: the first error is
not in the test file (an `#error` of the header, or an error in a header that the test includes), as `run_tests.py` writes an error
without a line of the test.

Levels 1 and 2 are each named exactly once (`ok` without a level names both); a further level (`3 refused ...`) may be named as well. A test
with no such line, a line that cannot be read, or one that only nearly spells the directive is a failure. A `stops` verdict is exact:
the program must end by `SIGABRT` with one violation text in the form of GCC's (`contract violation in function ... at <this file>:<line>: ...`,
`[assertion_kind: ..., semantic: enforce, mode: predicate_false, terminating: yes]`, `terminate called without an active exception`), of that
kind, at that line, and nothing else on either stream. The line is that of the macro's use (the first line of a clause over several lines). Each
build is made twice, at `-O0` and `-O2`, with `-Wall -Wextra -Werror`, and each run has 20 s. A `.c` file is compiled as C23, where the
opt-in does nothing. Programs run with a soft core limit of 1, so that a stop leaves no core dump.

```
python3 scripts/run_contracts.py [--cxx CXX] [-j N] [-v] [file|dir ...]
```

The compiler is `--cxx`, else the GCC that `build/env.sh` names, else the highest `g++-N` on `PATH`; `-j` defaults as `run_tests.py`'s
(`CERASTES_JOBS`). **A canary goes first:** one program that must stop and one that must not; if either does not behave, every test fails. On Linux with
GCC 16 or later that is a failure, never a skip; with an older GCC or none the lane prints one note and succeeds; on macOS the canary decides. An
explicit `--cxx` is never skipped. Self-test: `scripts/test_run_contracts.py`, which also compares the two headers (every macro, function and
member that `cerastes.h` offers must exist in `cerastes_run.h`; the one exception is listed there) and pins the direct include of `cerastes_run.h`,
which the harness cannot express (`#error` is a catastrophic error).

**The sweep** (`--sweep [dir ...] --level 1|2 [--opt O0|O2] [--flags="-fsanitize=address"] [--report FILE]`; not part of `check.sh`) takes every
`verified` test with a `main` that runs in C++20 mode (default: `tests` and the doc examples), builds it with and without the opt-in by the same
command otherwise, runs both with an empty standard input and 10 s, and requires the same exit status and output (addresses and process ids
masked). The report has a line per program and optimisation level: `same`, `refused` (does not build with the opt-in; counted by its first error),
`no-base` (does not build without it either), `timeout` (neither build ends in time: not compared), `DIFFERENT` or `STOPPED`. The exit status is 1
for a `STOPPED` or `DIFFERENT` program: a verified program that is stopped is a mistake of the header or a wrong verification.

## The second pass (`--stdlib=libc++`)

On Linux cerastes reads libstdc++ by default, so that is what every C++ test runs on. `python3 scripts/run_tests.py
--stdlib=libc++ [paths]` runs the C++ tests whose own text has an `#include <name>` without `.h` a second time, on libc++,
the library of macOS (record 0083 item 9). It is a pass and not a mode: the same `expect:` lines hold, and nothing is
written in a test for it. C runs are left out, and so are tied tests, whose skip is printed. The run is named
`<test> [c++20, libc++]`; its Viper goes to `build/libc++/vpr` and is not linted; its native-ok compiles use clang with
libc++ only; a profile's exclusions do not apply. `scripts/check.sh` runs it in its stage "second pass", on Linux only, and
CI in the part `libcxx` (the tests under `tests/long` in the part `long`).

A test that fails in one of the two runs only is the point of the pass: it holds a number, a type or a macro of one library.
Tie it if that is what it is about, write it without the library's number if not, and never change an `expect:` line to
fit one library.

## Time limits

Each run of the front end (`cerastes-fe`, `cpfe`) has a limit of ten minutes, `FRONTEND_TIMEOUT_S` in
`scripts/run_tests.py`. The largest front-end
test, `edg-smoke/libcxx_headers_cerastes_fe.cpp` (the libc++ headers in the cerastes configuration), takes about
70 seconds of CPU, which a loaded machine (a parallel build, other test runs) stretches well past the two minutes
that the limit used to be. A run of Silicon through `.vpr` has a limit of thirty minutes (`SILICON_TIMEOUT_S`):
a loaded machine has stretched VIR self-test cases of about 100 seconds past ten.

A run of `cerastes verify` has two limits, and the driver's is the one a test meets first. The harness passes no
`--timeout`, so the driver stops Silicon after its own default of 300 seconds (`--timeout=<n>`, 1 to 86400; reaching
it is exit status 3, a failure of the test whatever it expects), inside the harness's own ten minutes
(`VERIFY_TIMEOUT_S`) for the whole run. A test that needs more than the driver's 300 seconds is a long-running test
and has its own limit (see [Long-running tests](#long-running-tests)): `// timeout: <seconds>` becomes
`--timeout=<seconds>` on its command, and the harness gives that run `<seconds>` plus `LONG_RUN_SLACK_S` (120).

A limit is there to catch a hang, never to measure speed: reaching it always fails the test, whatever the
expectation.

A slower machine gets more patience, and nothing else changes: the environment variable `CERASTES_TIME_SCALE`, an
integer from 1 to 8, multiplies every limit of this section by that number. GitHub's hosted runners have 3 cores (macOS)
and 4 (Linux), where several tests take about the driver's 300 seconds, so CI's jobs set it: each macOS and Linux
profile of `scripts/ci_toolchains.toml` has a `time_scale` field, which `.github/workflows/ci.yml` hands the job as
the variable (a Windows profile has none). A session does not set it for its own check. Unset, the harness runs exactly
as described above. Set, the run:

- names the scale in its first line (`time scale 4 (CERASTES_TIME_SCALE): every time limit of this run is multiplied
  by 4`);
- passes `--timeout=<300 * scale>` to each ordinary `cerastes verify` run when the scale is above 1 (at 1 the command
  is the one of the variable unset), and `--timeout=<seconds * scale>` for a long test;
- multiplies the harness's own limits: `VERIFY_TIMEOUT_S`, a long test's `<seconds> + 120`, `SILICON_TIMEOUT_S`,
  `FRONTEND_TIMEOUT_S`, `NATIVE_TIMEOUT_S` and the 60 seconds of a compiler's `--version` and of `xcrun`;
- lists its ten slowest `cerastes verify` runs (test, mode and wall seconds) before its summary line, so that the scale
  can be tuned from a CI log;
- ends its summary line with `, time scale <k>`, 1 included, so that a green run with longer limits says so.

`check.sh` does the same for the whole check: with the variable set (not empty), every final line, green or not, is
followed by `check.sh: time scale <value> (CERASTES_TIME_SCALE): every time limit of the harness was multiplied by it`.
It only reports the value; the harness refuses a wrong one.

Any other value, the empty string included, stops every run of `run_tests.py`, also `--check-headers`, with exit status 2
and a line that names the variable. The variable does not reach the other scripts that run a tool (`viper_mutate.py`,
`run_contracts.py`, `rejections.py`, `regen_vpr.py`, `mutate.py`): their limits are their own.

**Going on after a time limit** (question 813, decision 0016). A full check under heavy load now and then loses one test
to the driver's limit although it passes alone, and `check.sh` stops at the red tests stage. `CERASTES_CHECK_KEEP_GOING=1`
(unset or `0`: the check as always; any other value, the empty string included, stops it) lets it go on in one case only:
every failed run of the tests stage is the driver's Silicon time limit. `check.sh` then runs the later stages on the same
output (any failure among them stops it), runs the lost tests alone last (`run_tests.py -j 1`, their Viper in
`build/check-alone/vpr`, so that `build/vpr` stays what the tests stage left) and ends with exit status 1 and a line that
starts with `check.sh: NOT green:` and says how many runs reached the limit, how many of them passed alone and how many
did not, and ends with the exit status of the run alone (or says that nothing was run alone, when the report names no
test by then). It never ends green, also when every lost run passes alone. The line is evidence that the only thing
missing is a time limit only when it says `0 did not` and the run alone ended with status 0: the run alone also runs the
lost tests' other modes and their native compiles, and a failure there shows in that status. CI does not set the
variable. The harness's side is `run_tests.py --time-limit-report FILE` (a file below `build/`, since the run removes it
first; anything else is a usage error before anything is removed), which writes one line per run that failed only
because `cerastes verify` ended with exit status 3 and its `Silicon did not finish within <n> seconds` line (with
`frontend-warning` lines, after exactly those warnings; never for a `rejected` test), named as the `FAIL` line names it,
and exits 75 when at least one run failed and every failed run is of that kind; with anything else failed, the harness's
own limit, a signal or `--expect-passed` among them, the status is what it is without the option. `--vpr-dir DIR` (a
directory named `vpr` under `build/`, other than `build/vpr` and what is below it) keeps a run's Viper apart.

## Long-running tests

A verify test that needs more than the driver's 300 seconds (decision 0057) lives under `tests/long/`, in the
subdirectory named after its area (`tests/long/memory/`, `tests/long/scalar/`, `tests/long/vlibc/`,
`tests/long/annotations/`), and starts with `// timeout: <seconds>`, an integer from 301 to 3600. The rules, each
pinned by the harness self-test:

- **The header is the tier.** A `timeout:` line outside `tests/long/` is a header error, and so is a test under
  `tests/long/` without one, directly in `tests/long/` or in a directory that is not an area's. The line is valid
  only with `verified` or `error` in a `.c` or `.cpp` test, once, in the leading comment block. `--timeout` in
  `// verify-options:` is a header error: only the header line sets the limit.
- **The command.** The harness adds `--timeout=<seconds>` to the `cerastes verify` command of each mode of the test
  and no other test gets it. It gives each run `<seconds> + 120` seconds of its own (`LONG_RUN_SLACK_S`), so that
  the driver's limit, not the harness's, ends a run that is too slow. Reaching it is exit status 3 and fails the
  test, like any other.
- **Opt-in.** `run_tests.py` skips `tests/long/` unless `--long` is given. A path named on the command line inside
  `tests/long/` (a file, `tests/long/memory`, `tests/long`) is run without it: naming a long test asks for it.
  `scripts/check.sh` passes `--long` when `CERASTES_LONG=1`; unset or `0` skips the tier, and any other value, the
  empty string included, stops the check (as `CERASTES_JOBS` does). CI sets neither.
- **Never silent.** Each skipped long test prints a `SKIP` line, and the summary says how many it skipped
  (`1 passed, 0 failed, 0 skipped, 2 long skipped`; the clause is there when the number is not zero). A skipped
  long test is never counted as passed, so `--expect-passed` does not take it into account. `check.sh`'s last line
  says whether the tier ran: `check.sh: long tier: ran (CERASTES_LONG=1)` or `check.sh: long tier: skipped (set
  CERASTES_LONG=1 to run tests/long)`.
- **Checked even when skipped.** The header of every long test is read in every run (`--check-headers` reads
  `tests/long/` too), and a long test with a bad header fails the run instead of being skipped. The twin rule and the
  area rules read `tests/long/<area>/` like `tests/<area>/`: a long `.c` test runs in both modes or says
  `// c-only:`, a long positive carries `native-ok`, a negative test of `tests/long/<area>/negative/` is a must-fail
  twin, and a positive needs an `error` twin in each of its modes. **A positive outside `tests/long/` needs that
  twin outside `tests/long/` too** (owner, question 207): CI never runs a long test, the PR tier never selects it and
  `mutate.py` never mutates it, so the must-fail half of invariant 2 for a test that CI runs cannot rest on one; a
  long twin may stand beside the ordinary one but never in its place (the header error says that the positive's only
  twins are long-running). A long positive may count a twin of either tier, and `--count-error-twins` counts only the
  pairs that count in this sense.
- **The PR tier never selects a long test**, changed or sampled, and a named long path is skipped under
  `--pr-base`; `--long` with `--pr-base` is a usage error (exit 2), and so is `CERASTES_LONG=1` with
  `CERASTES_CHECK_BASE` in `check.sh`. Skipped long tests are counted apart from the Silicon runs the tier leaves
  to the full check.
- **Mutation.** `scripts/mutate.py` does not mutate `tests/long/` and says how many tests it left out.
- **Choosing the limit.** At least twice the test's measured time on the quiet x86-64 box, rounded up to a whole
  minute, the same for both modes (the header has one value). A limit catches a hang; it is not a measurement.

Run the tier with `python3 scripts/run_tests.py --long` (or name `tests/long`), and in the full check with
`CERASTES_LONG=1 scripts/check.sh`.

## Parallelism (`-j`, `CERASTES_JOBS`)

`run_tests.py` and `mutate.py` run tests in parallel, each with a pool of `-j N` workers (`--jobs`). The
default is `CERASTES_JOBS` if it is set, else half the CPUs (at least 1: `default_jobs()` in
`scripts/run_tests.py`). The variable is read from the shell, never from `build/env.sh` (a value there is
ignored, and `bootstrap.sh` does not write one). It must be a positive decimal integer (`3`, `10`): the empty
string, `0`, a sign, a leading zero, a space or anything else is a usage error (exit 2) that names the variable,
so that a typo cannot silently change a job count. An explicit `-j` always wins and does not read the variable,
so a bad value stops only a run that needs the default (`--check-headers` and `mutate.py --validate` run
nothing in parallel). `scripts/check.sh` passes no `-j`, so the variable sets its job count too (the VIR
self-test run included: the self-test guard rejects any `-j` on that line). Each worker may start a Silicon JVM,
which is why CI sets `CERASTES_JOBS=3`: three fit the 7 GB of its runner, eight do not (the Linux job, with 4
cores and 16 GB, sets 4). `scripts/walker_oracle.py` reads the variable too, for its front-end runs, with
the same rule for a value that is no positive integer and for `-j`; unset, it keeps its own default
(`min(8, cores)`, not half the cores).

Inside one worker, a Silicon run starts at most 16 parallel provers: `--numberOfParallelVerifiers min(cpu count, 16)`, from `run_silicon` of `run_tests.py` for a `.vpr` test and from the driver (`src/driver/silicon.cpp`) for `cerastes verify` (M4.5e1d, owner question 286: Silicon's default of one prover per hardware thread cost about 30 s of startup on a big box). No outcome depends on it; `SiliconProverCapTests` pins the harness's command line.

## The PR tier (`--pr-base`, `CERASTES_CHECK_BASE`)

CI runs the full check every night and on request, and a smaller PR tier on pull requests and pushes to `main`
(decision 0016 item 14). `run_tests.py --pr-base <ref>` is that tier: a test that reaches Silicon (a `.vpr`
test, or a `verified` or `error` test) runs only when it changed since `git merge-base <ref> HEAD` (the
working tree and untracked files count, so a new test runs before it is committed), when it includes a helper
header that changed, when it is a doc example, or when it is in the fixed sample: 1 in `PR_SAMPLE` (8) by a
SHA-256 of its repository-relative path, so adding a file moves no other test in or out. Every other run is
made as usual: rejections, front-end and golden tests, native-ok compilations, header checks and twins. The
first line names the merge base and the summary counts the Silicon runs left to the full check; `--expect-passed`
counts those as passed (the VIR self-test's cases are sampled the same way). An empty `<ref>` is the full run, and
a ref git cannot resolve is a usage error (exit 2). A long-running test (`tests/long/`, decision 0057) is never
selected by the tier, changed or sampled; the summary counts it as skipped (`N long skipped`), not as a run left to
the full check.

`scripts/check.sh` reads `CERASTES_CHECK_BASE` once and passes it to both of its test runs: unset or empty
(the default, and what a session ends with) is the full check, which ends with `check.sh: all green`; set, it is
the PR tier, which ends with `check.sh: green in the PR tier (not the full check)`. Either way its last line
says whether the long-running tests ran (see [Long-running tests](#long-running-tests)). To rehearse CI's pull-request
run locally: `CERASTES_CHECK_BASE=main scripts/check.sh`.

## Mutation testing (`scripts/mutate.py`)

`python3 scripts/mutate.py` (45 to 90 minutes at `-j 8` for `tests/scalar`: run it alone, and give it a
time cap you can live with, since it logs as it goes, see Progress below) mutates every `verified` test one place at a
time (flip a relational operator, a literal plus or minus one, drop one operand of `&&`, swap `&&` and `||`,
delete a statement; and, in code only and where the value of the expression is used, `drop-store` (`(x = e)`
becomes `(e)`, `y = x = a` becomes `y = a`), `swap-incdec` (`x++` and `++x` swapped, `++` and `--` swapped) and
`drop-comma` (`(a, b)` becomes `(b)` when `a` has an effect, also in a `for` init or step clause and as an
expression statement; never an argument or declarator separator, and no mutant at a statement that discards the
value, such as `x = 1;`, `i++;` or `(void)x++;`), and, for calls in expressions and also in code only,
`swap-logical` (the two operands of an `&&` or `||` swapped when one of them contains a call:
`a > 0 && pos(a) > 1` becomes `pos(a) > 1 && a > 0`, which pins that a call's guard is placed right) and
`swap-arms` (`c ? a : b` becomes `c ? b : a`), and, for the initialization markers of record 0042 (questions 10 and
49), `drop-marker` (`CERASTES_REF_TO_UNINIT`, `CERASTES_MUST_INIT`, `CERASTES_UNINIT` or the sole-attribute
`[[cerastes::...]]` form removed; `uninit` only in a file that verifies with `--strict-init`, without which the marker
changes nothing) and `swap-marker` (`ref_to_uninit` and `must_init` swapped), and, for the bitwise operators (decision 0023) in code and in
contracts alike, `swap-bitwise` (a binary `&` becomes `|`, `|` becomes `&`, `^` becomes `|`; never `&&`, `||`, a
compound assignment or a unary `&`) and `drop-complement` (`~e` becomes `e`); clauses with bitwise operators are never
modelled by the safe-direction grid, and hex literals are not mutated, so a mask that must be reached is written in
decimal) and verifies each mutant. A mutant that is rejected by the verifier (exit status 1) is
killed; one that still verifies survived, which means that the test would not notice the change. Every
survivor must be killed (by strengthening the test), or listed with one reason in `tests/mutants-equivalent.txt`
(`id<TAB>reason`, plus a `# reviewed:` line), or be in the safe-direction bucket. The run ends with zero
unexplained survivors, and a test none of whose mutants was killed fails the run.

The long-running tests of `tests/long/` (decision 0057) are not mutated, even when named on the command line, and a
run says so: `mutate: skipped N long-running tests under tests/long/ (decision 0057: they are not mutated)` (on
standard error with `--list`, which prints ids only). A test of the equivalence list that is long is a stale entry.

**Why a safe-direction bucket (owner decision, 2026-10-16).** A sound verifier must accept a program that
meets a *weaker obligation than the original*. Changing a contract so that it is easier to meet gives such a
program: a stronger `requires` (the body has less to prove; a caller in the file may fail it), a weaker
`ensures` (the body proves more than the clause says; a caller may rely on it) or `check` (the body proves
more than the clause says, and nothing relies on a check). A
verifier that rejected these mutants would be unsound or incomplete the other way, so a surviving one says
nothing about the test, and listing thousands of them would bury the survivors that do. They are counted in
their own bucket, `safe-direction`, which the run reports for each test and in total; they are neither
required to be killed nor listed (a listed one is a stale entry). The direction is decided by comparing the two
clauses on a grid of values (`clause_relation` in `scripts/mutate.py`). The grid is mathematics on plain
integers, so a mutant is bucketed only when the grid models C for it; otherwise it is `unknown`, never
bucketed, and must be killed or listed. A mutant is bucketed only when all of these hold:

- every variable of the clause (original and mutant) is a parameter of the enclosing function whose declared
  type is a signed builtin integer type (`signed char`, `short`, `int`, `long`, `long long`, with an optional
  `signed` or `const`; not `bool`, plain `char`, anything unsigned, a typedef, a pointer or a reference), or, in a
  `check`, a local variable of such a type ([below](#typed-locals-in-a-check)); the result name of an `ensures` counts
  only if the return type is one; a contract of a bodyless declaration is `unknown`;
- no variable of the clause has a name that is a word of Python (`not`, `True`), in which the grid is evaluated;
- the clause is linear: no `*` at all (a literal coefficient is not monotone: `3 * x + y < 10` against
  `4 * x + y < 10` is incomparable), no `/`, `%`, `<<`, `>>`, bit operation, `?:`, cast, call, subscript or
  unsigned literal suffix;
- Python and C read the clause alike: at most one comparison between two `&&`/`||` or brackets (`x < r < 1`,
  `r == x > 0`), the operand of `!` is followed only by `&&`, `||`, `)` or the end (`!r < 1`), and a bracketed
  group with `&&` or `||` of its own is not an operand of a comparison or of arithmetic;
- the mutation is not an `==`/`!=` flip;
- for a stronger `requires` or a weaker `ensures` (not a `check`), the function's name occurs nowhere else in
  the file, except in its own declarations and definitions: a call, a recursive call, its address, a mention in a
  contract, in a `#define` body (or any directive but `#include`), in a default argument or in an initializer
  is a use (comments and strings are not read; a directive the script cannot lex makes every name used);

`assert(e);` (decision 0015: a failing assert is a `check`) is a `check` clause: a mutant inside the argument
of an `assert(...);` statement is bucketed when the argument gets weaker, under the rules above as for a `check`,
and only when the argument is pure (no call, `++`, `--`, assignment or comma). A stronger argument is never
bucketed. Only the macro is meant: `static_assert` and names that merely contain `assert` are not, and `assert` is the
macro only by rule 7 below.

<a id="typed-locals-in-a-check"></a>
**Typed locals in a `check`** (owner, 2026-10-27, question 11; built 2026-12-23). For a `CERASTES_CHECK(e);` and an
`assert(e);` the classifier reads the declarations that are visible at the statement (`typed_clauses` in
`scripts/mutate.py`). It is a reader of tokens, not a front end, so whatever it does not understand is `unknown`:

1. The reader walks the function body statement by statement, with a scope for each block, `for`, `if`, `while` and
   `switch`. A clause counts only if the walk reached it as a statement of its own, and it sees the names that are
   visible there (a check inside a lambda, a nested function or a statement expression is not reached).
2. A name is typed when its innermost visible declaration is a parameter or a local of a signed builtin integer type,
   by the list above. `const`, `static`, `register` and `constexpr` may stand beside the type, `CERASTES_UNINIT` too,
   `[[maybe_unused]]` before the declaration, and the declaration may be a ghost one, `CERASTES_GHOST(int g = x);`. Each declarator is
   read for itself: `int *p = &x, y = 3;` types `y` and not `p`.
3. Never typed: `bool`, plain `char`, an unsigned type, a typedef name, `auto`, `volatile`, `extern`, `thread_local`, a
   pointer, a reference, an array, a declaration with another attribute, and a name that is declared later, whose scope
   has ended, or that the function does not declare (a global).
4. A name in a declaration that the reader cannot parse is `unknown` in the whole function, wherever the clause is: a
   structured binding, `typeof` and `decltype`, a template type, `ns::T x`, a declarator in parentheses, every name of a
   statement or head that defines a type (`enum { x = 3 }`), every name of a condition with an `=` or a `{` at its top
   level (`if (T x = e)`, `if (T(x) = e)`; an assignment looks alike), a declaration as a branch without braces,
   every name of an attribute that is no clause, `[[cerastes::ghost(...)]];` among them, and of a statement with an
   attribute after its first word (`T [[a]] x`), every name after a comma that follows a `?` or a `<` in an initializer
   (`int a = c ? b++, x = 4 : 2;` declares no `x`) or in a declarator (`W<1, x>::*p`), and a name declared twice in one scope.
5. `T(x);` may declare `x`. The names in the parentheses are `unknown` in the whole function unless `T` can only be a
   function (the file declares it as one, writes a `(` after its name everywhere, and has no namespace), or `x` is already
   declared in that same scope, where the declaration would be an error (the parameters belong to the scope of the
   function's outermost block).
6. No clause of the function is modelled when it holds a preprocessor directive other than `#pragma`, names a macro that
   the file defines (a macro without parameters that stands for one decimal number is fine), is a template, or contains a
   statement or an annotation that the reader does not know (`try`, `asm`, `using enum`, `CERASTES_LEMMA(...)` and the like). No clause of the file is, when
   the file includes anything but the C standard headers, a header named in lower case without a suffix or a directory
   (the C++ standard ones, `<cassert>`), `<cerastes.h>` and `<vlibc/...>`, or its
   `// verify-options:` define a macro (`-D`): those macros are not seen, and one could declare a variable. The same holds
   for a file with a digraph or a `_Pragma`, and for one in which the compilers may end a comment elsewhere than the reader
   does: a backslash with blanks or a CR before the end of the line, and `*\` at the end of a line before a `/`.
7. `assert` is the macro only when the file includes `<assert.h>` or `<cassert>` before its first `assert` and before any
   `#if`, includes nothing that rule 6 refuses, and neither declares `assert` nor names it in another directive
   (`#define`, `#undef`, `#pragma pop_macro`). The same rule, with `<cerastes.h>`, holds for every `CERASTES_...` name in a
   function, or none of its clauses is modelled: a function or a type of the file may have the name. Without the macro
   `assert`, neither
   its argument's mutants nor its deletion are bucketed.

**Why the bucket does not ask whether the mutated clause is well-defined (owner, 2026-10-21: "verifier-checked").**
A bucketed mutant is a correct program only if its mutated clause is well-defined, and a dropped conjunct, a swapped
`&&`/`||` or a relop or literal change can weaken a guard (`x != 0 && 100 / x > 1` becomes `100 / x > 1`). The bucket
does not check that: a surviving mutant has already passed cerastes' own well-definedness check of contract arithmetic
(decision 0010 item 11: contract arithmetic has its C meaning, overflow and division by zero included, checked by the
emitted `__wf` methods and the clause's own checks), so an ill-defined survivor would be a bug of the verifier, not a
hole in the test. That check is pinned by must-fail tests, which a weakened verifier would fail:
`tests/scalar/negative/contract_wf_divzero.c` and `contract_wf_overflow.c` (twin `tests/scalar/contract_wf.c`), and,
with the guarded originals in `tests/scalar/guard_kept.c` as their must-verify twin, the contracts written as a mutant
would leave them: `guard_dropped_requires.c` (a requires, division by zero), `guard_dropped_ensures_later.c` (an
ensures whose guard sat in an earlier ensures that lost it, division by zero in the later one),
`guard_dropped_overflow.c` (`r < 2147483647 &&` dropped before `r + 1`, overflow), `guard_dropped_ensures_later_overflow.c`
(the same for the later ensures), `guard_swapped_requires_overflow.c` (`||` swapped to `&&` in a requires, overflow),
`guard_changed_invariant.c` (a loop invariant's guard changed, division by zero at entry) and
`measure_loop_overflow_later.c` (a measure that overflows; invariants and measures are never bucketed but are clauses
too). A weaker `check` or `assert` can become ill-defined as well: `x == 5 || y > 0 || x < 6` with the 5 changed to 6 is
weaker, and yet it reads `y` when `x` is 5, which the original did not. If `y` is an uninitialized local, the mutant is a
wrong program (with `y + 1 > 0` it also is one when `y` can be the largest `int`); cerastes reports it, so it is killed and
never reaches the bucket.
`guard_changed_check_uninit.c` and `guard_changed_assert_uninit.c` (twin `tests/scalar/guard_kept_local.c`) pin that, and
`guard_swapped_check.c` and `guard_swapped_assert.c` (`||` swapped to `&&`, division by zero) pin the same check for the
stronger form that the bucket never accepts, as defence in depth.

"Only when the grid models C" is not a proof (the grid is a handful of values per variable), so the rules above
fail closed: when in doubt a mutant is `unknown` and must be killed or listed.

`python3 scripts/mutate.py --list [paths]` prints the mutant ids and exits without running anything.
Everything else still has to be killed or listed: a weaker `requires` (a caller may now
break the body), a stronger `ensures` or `check` (the body may not prove it), any change of an `invariant` or a
`decreases`, a mutant that leaves a clause's meaning unchanged, and every mutant of code, never bucketed.

**Progress.** A run writes one line to stderr, flushed, when each verifier run finishes (in finishing order):
`mutate: [k/N] <mutant id or "<path> (original)"> [<mode>]: <outcome>`. k and N count the originals and the
mutants apart (outcomes `verified`, `does not verify`, `rejected`, `tool failure` for an original; `killed`,
`survived`, `stillborn`, `undecided`, `tool failure` for a mutant). Stdout is the report and does not change. A run stopped by a
time cap still leaves its outcomes in the log: `python3 scripts/mutate.py -j 8 2> build/mutate.log`.

**Undecided** (question 49; record 0027 item 7): a `literal` mutant of a *mask constant*, a literal that is an operand
of `&`, `|`, `^`, `&=`, `|=` or `^=` (in parentheses or under `~` or a unary `-` too), whose run ends at Silicon's time
limit (the driver's `Silicon did not finish` line) is `undecided`: the new constant makes a shape Z3 does not decide.  It is
listed by id and counted apart; it is not a survivor and does not fail the run.  No verdict is changed by this (such a
mutant that verifies survived, one rejected with errors was killed), and a time limit on the original or on any other
mutant, or the harness's own limit on any run, stays a tool failure.

**The equivalence list and the selection.** A run over some of the tests checks only the entries whose file it
selected. `--validate` (the `check.sh` step, `tests/scalar` by default, a few seconds of work) also generates every
file the list names outside the selection (the doc examples) and checks all entries against them; an entry whose file
does not exist or is not a `// expect: verified` C or C++ test is stale. A run does not check the entries of
files it did not select, and `--validate` cannot tell whether an entry survives: the acceptance run must name every
file the list names (the doc examples among them: `python3 scripts/mutate.py tests/scalar doc/modules/ROOT/examples/...`),
or those entries are never checked for survival.

## The environment

`scripts/run_tests.py` reads `build/env.sh` the way the scripts do, by sourcing
it: **the file is authoritative**. Every variable it defines (`CERASTES_FE`,
`CERASTES_EDG_GEN`, `CERASTES_INCLUDE_DIR`, `CERASTES_GCC_CC`, ...) takes its
value from the file, whatever the shell exported. An inherited value that
differs is ignored, with one note per variable on stderr (`ignoring the inherited
NAME=... ; build/env.sh defines NAME=...`), so that a stray variable cannot
silently drop GCC, swap the tag tables used to validate `frontend-error` tests,
or change the include directory. Variables the file does not define (`PATH`,
`SDKROOT`, ...) are inherited. The one exception is the selection of the EDG
tree: `CERASTES_EDG_SRC` is read from the shell, and checked against what
`env.sh` was written for (see [The EDG tree](#the-edg-tree-decision-0005)). The
harness self-test points the harness at fixture env files, not at the process
environment.

`CERASTES_JOBS` (the default `-j`, [Parallelism](#parallelism--j-cerastes_jobs)) is also read from the shell
and not from the file.

## Twins

Every test under `tests/annotations/negative/` (`NEGATIVE_DIR`, with its
subdirectories), under `tests/scalar/negative/` (`SCALAR_NEGATIVE_DIR`) and under
`tests/memory/negative/` (`MEMORY_NEGATIVE_DIR`; all in `NEGATIVE_DIRS`) is the must-fail twin
of a positive test and names it:
`// twin: tests/annotations/<name>.cpp`, `// twin: tests/scalar/<name>.c` or
`// twin: tests/memory/<name>.c`, a
repository-relative path. A missing
`twin:` line is a header error, and so is a twin that does not exist, is itself
under `negative/`, is the test itself, has a bad header, or has an outcome other
than `golden` or `verified`. A `twin:` line in any other test is checked the
same way. The harness does not compare the two files; the line records, and
checks the existence of, the pair that the must-fail twin rule asks for.

A test under `negative/` must be a must-fail test: it expects at least one
error (`frontend-error`, `error` or `rejected`). `golden`, `verified`,
`frontend-ok` and warning-only tests are header errors there; tests that
document a warning live in `tests/annotations/warnings/`.

The rule also runs the other way (invariant 2: every encoding rule has a
must-fail test), in each of the three areas (`TWIN_AREAS`). Every positive test
(`golden` or `verified`) under `tests/annotations/` (resp. `tests/scalar/`, `tests/memory/`)
outside its `negative/` must be named as the `twin:` of at least one test under
that area's `negative/`, or say why not with
`// twin-exempt: <reason>` (a non-empty reason; not allowed together with
`twin:`, on a test that is not positive or under `negative/`). A positive test
that no negative test names is reported as a header error (`bad header:`),
also by `--check-headers`, whatever subset of the tests was selected: the
check reads the whole tree of an area whenever a selected test is in it.

In `tests/scalar/` and `tests/memory/` (`ERROR_TWIN_AREAS`) the twin must expect an `error` and must run
in every mode of its positive (a twin that runs in c23 only says nothing about the
c++20 run of a dual-mode positive; two twins, one per mode, are enough): a
`rejected` twin shows that a construct is refused, not that the encoding rule of
the positive test is checked, so it does not count (the header error then says
that the test has only a `rejected` twin). The acceptance count of pairs counts
only those: `python3 scripts/run_tests.py --count-error-twins` prints the number
of positive tests of `tests/scalar/` with at least one `error` twin (a positive
test with `twin-exempt:` is not counted).

The `rejected` tests of `tests/memory/negative/` that pin what a later session lifts (decisions 0032
item 10 and 0037 item 15: loops over cells, owning results, ...) carry a `// Pins:` line that names the item and the
session that re-expects the test (`re-expected by b1c`, `by M4.5d2`, ...); they are the only tests of the area that
a later session may retire or re-expect (owner, 2026-10-28), and each is the `twin:` of the positive test
whose rule the rejected construct would extend.

**Pinning the size of a generated directory.** `python3 scripts/run_tests.py --expect-passed N
<dir>` fails unless exactly `N` tests passed and none failed. `scripts/check.sh` uses it for the
cases that `build/cerastes-vir-selftest` generates (`N` is the count the tool prints, which must
be at least `VIR_CASES_MIN`), so a smaller set of cases, or a file that is not run, cannot pass. The tool's
rejection cases leave no file; the number of them it states must be at least `VIR_REJECTIONS_MIN`.

**What counts as Silicon's verdict.** The harness (and the driver, which must agree with it, see
`ClassifySiliconAgreementTests`) accepts Silicon's output only as the banner, exactly one verdict
line and its error list: a stray line, a second banner or verdict, or a missing banner is "no
verdict", never a pass.

## The EDG tree (decision 0005)

Tests that run a tool built from the EDG tree (`frontend-ok`, `golden`,
`frontend-error`/`-warning`, `frontend-refused`, and the `verified`, `error` and
`rejected` tests of `.c` and `.cpp` files) first check that `build/env.sh` was written for the
tree that `CERASTES_EDG_SRC` of the current shell selects (`third_party/edg` when
it is unset or empty), compared by real path, and stop with exit status 2 and
`build/env.sh is for <X> but CERASTES_EDG_SRC selects <Y>; run
scripts/bootstrap.sh` when it does not. `scripts/cerastes-fe.sh` and
`scripts/cpfe.sh` do the same. Before such a test runs, the harness also
verifies the active kind's build stamp against the tree and the cerastes
configuration as they are now, as `edg_tree.py describe --verify-build` does,
and stops with exit status 2 (`run scripts/bootstrap.sh`) when the binary is
stale. `--check-headers` does not need the tree. A
relative path in `CERASTES_EDG_SRC` is refused with exit status 2 and a message
(`... is a relative path; use an absolute path`) by `run_tests.py`,
`cerastes-fe.sh`, `cpfe.sh`, `bootstrap.sh` and `edg_tree.py`.
`scripts/edg_tree.py` (`resolve`, `stamp`, `check`, `describe --verify-build`)
implements the guards that `scripts/check.sh` runs first and last; the harness
self-test runs it on temporary repositories (a nested repository at
`third_party/edg` with a fake gitlink and fake `origin/cerastes` and
`fork-local/cerastes` branches, override trees)
and checks that `check.sh` runs both guards as active, ordered steps that
cannot be ignored. The guards, beyond a clean `third_party/edg` at its gitlink
with the fork's URL (`https://github.com/cerastes-verifier/edg-compiler.git`, in
`.gitmodules` and as the submodule's `origin`; upstream's URL and the owner's
personal fork's, `https://github.com/mborland/compiler.git`, fail: decision 0066):
- the pin is a commit of the organization's fork (decisions 0009, 0066): the gitlink must be
  an ancestor of the submodule's `refs/remotes/origin/cerastes` (pushed; the
  report line is `EDG tree: fork third_party/edg @ <8> (gitlink, clean)`) or of
  `refs/remotes/fork-local/cerastes` (the local clone, added by a session as the
  remote `fork-local`; the report line then says `NOT YET PUSHED to
  origin/cerastes` and a warning says the owner must push the fork's `cerastes`
  branch, to `cerastes-verifier/edg-compiler`, before cerastes `main`). A commit on neither, or missing refs, fails
  with `git -C third_party/edg fetch origin` / `fetch fork-local`; `origin/main`
  and other branches do not count. The kind label `upstream` (the
  `resolve` output, `CERASTES_EDG_KIND`, the `build/` layout) is kept as the
  name of the pinned tree; only the report line says `fork`;
- an override needs an absolute path, a git work tree root with `src/il_def.h`,
  not the submodule or inside it, and HEAD of the repository must be a named
  branch other than `main` (not detached);
- the build stamp has five lines (`tree`, `head`, `branch`, `dirty`, and
  `config <sha256 of cmake/EdgFrontEnd.cmake and src/backend/edg_il.h>`), so a
  binary built under an older cerastes configuration does not verify;
- every git command runs without `GIT_DIR`, `GIT_WORK_TREE`, `GIT_INDEX_FILE`
  and the other variables that redirect git (`bootstrap.sh` unsets the same
  list, `GIT_REDIRECTS`, which the self-test compares; a stub `git` logs what
  each call of a real `bootstrap.sh --build-only` saw).

## Documentation examples

Every code example in the user documentation (`doc/`, Antora; invariant 8) is a
test. The examples live in `doc/modules/ROOT/examples/` (subdirectories are
fine) as ordinary `.c`, `.cpp` and `.vpr` files with the usual `// expect:`
header, and `scripts/run_tests.py` discovers them by default (`DEFAULT_PATHS`),
with the same rules as `tests/`: skip markers are not allowed there, a source
file with a non-test suffix and an orphan golden file are errors, and a bad
header fails.

A page shows an example only through an include of a tagged region, so the
expectation header never appears on the page. The block holds exactly one
include and nothing else:

```
[source,cpp]
----
include::example$installation/hello.cpp[tag=hello]
----
```

The example has the tag lines after its header, written as comments:
`// tag::hello[]` and `// end::hello[]`. Put them outside `#if`, `#ifdef`,
`#ifndef` and `/* */`, or the page could show code that is compiled out.

Two checks guard this. They are complementary, because a line-based reader
cannot know every AsciiDoc form:

**1. The source lint**, `python3 scripts/check_doc_examples.py` (a
`scripts/check.sh` step, and a step of the CI build job before the build; exit
0 clean, 1 problems, 2 when the doc component is missing or `doc/modules/` has
a module other than `ROOT`; `--root DIR` checks another tree). It reads
`nav.adoc`, `pages/**/*.adoc` and `partials/**/*.adoc` line by line and reports
`<file>:<line>: <message>` for:

- a source block in a language cerastes reads (`c`, `cpp`, `c++`, `cxx`, `h`,
  `hpp`, `vpr`, `viper`, case-insensitive, with a few other spellings) whose
  body is anything but one `include::example$<file>[tag=...]` line, where the
  file has a test suffix (`.c`, `.cpp`, `.vpr`). A `partial$`, an attachment, a
  non-test file or inline code is an error. The forms recognised are:
  `[source,cpp]`, `[,cpp]`, `language=cpp`, `----`, `--`, fenced blocks, the
  paragraph form without delimiters, blocks that start on a table cell line
  (`a|[source,cpp]`), with a title, anchor or blank line before the block. This
  is a best-effort line reader, not an AsciiDoc parser; the `--html` check
  below is the backstop for the forms it cannot see;
- code or text shown without a declared language, which is how code could hide
  from the check above: a `----` listing, fenced block or source paragraph that
  does not declare `[source,<language>]` (the language must be a cerastes one,
  included from a test, or one of `sh`, `console`, `text`: `OUTPUT_LANGUAGES`,
  extended only by a reviewed change); a literal block (`....`); a paragraph
  that starts indented (a literal block, also after a list `+` continuation,
  in a description list or in a table cell; an indented list item is fine); the
  `[verse]` and `[pass]` styles; any `subs=` on a block attribute line (it
  can switch off escaping and emit raw HTML); `l|` and `m|` table cell styles and `cols`
  specs with `l` or `m`; a `++++` passthrough block; a `pass:[...]` whose
  content has `<` (raw HTML); a `:source-language:` entry, and a
  `source-language` attribute in `doc/antora.yml` or a playbook in `doc/`;
- an `include::example$...` without `tag=` or `tags=`, with `lines=` (which
  wins over the tags and shows the header), with an empty tag, or with a tag
  that is not a plain name (`*`, `**` and `!x` select untagged lines);
- an include whose target does not exist, is not `example$` (or `partial$`),
  is not a valid test (bad or missing header, or not a test suffix), uses a tag
  that the file does not define, has a tagged region that contains an
  `// expect:` or `// mode:` line, or has a tag directive inside an `#if`,
  `#ifdef`, `#ifndef`, a `/* */` comment or unclosed parentheses (a macro
  call's arguments). A tag directive must be a `// tag::x[]` or `// end::x[]`
  line comment alone on its line, and not follow a line ending in a backslash
  (a continued `#define` would hold it). A raw string literal (`R"`) anywhere in
  an example, and a `//` comment ending in a backslash, are errors too: they
  can hide a tag directive in code that is not compiled;
- walker listings (rule g). The listing the IL walker prints for an example
  is the example's `.golden` file, so it can be shown and tested. An
  `include::example$<test>.golden[]` is allowed only as the whole body of a
  `[source,text]` block (`----`, nothing else in it), with an empty attribute
  list (no `tag=`, `lines=`, `indent=`, `opts=`), for the golden file of a
  `golden` test under `examples/` (`<test>.golden`, or `<test>.<mode>.golden`
  for a test with several modes) whose test the **same page** includes through
  a tagged region: a listing only appears next to the code that produced it.
  The golden must not have a line ending in a callout marker (`<1>`), which
  Asciidoctor would turn into a callout (a real build shows it; includes,
  conditionals and tag directives inside an included file are left alone).
  Any other include of a golden file is an error, and so is a line that looks
  like walker output in a `text`, `console` or `sh` block that is not such an
  include, or in inline code (`` `...` ``, `+...+`) in prose: a listing written
  by hand, even an excerpt, could not be told from a tested one. A line looks
  like walker output when it contains, anywhere (so a prefix such as `out> `
  does not hide it), a source position (` @ L<n>:<c>`, ` @ -`), `type_kind=`,
  `end walk:`, `op eok_...`, `stmt stmk_...`, `tconst tp...`, `node enk_...`,
  `attr [[ns::...` or a `const V type=T` leaf; or when it starts, after such a
  prefix, with a line kind that has no position (`routine F plain|prototype|
  instance|specialization`, `returns T`, `param N x: T`, `template F args`,
  `constraint <kind>`, `field Q: T`, `binder N: T`, `this: T`, `body return`,
  `arg N binder|const|@`, or one of the walker's `warning:` lines). The
  self-test checks that every line of every walk in `tests/il/*.golden` is
  recognised;
- a file under `doc/modules/*/examples/` that is not a test or its `.golden`
  file, and any C/C++/Viper source file (by suffix) elsewhere under
  `doc/modules/` (`partials/`, `attachments/`, `pages/`...);
- an orphan: a test under `examples/` that no page includes (an include inside
  a `////` comment block does not count);
- a `++` in text outside `pass:[...]`. It opens an AsciiDoc passthrough that
  silently swallows text up to the next `++`, and Antora gives no warning. A
  real build (tested in the harness self-test) shows that one alone is left
  alone, two garble the paragraph (`libc++`, `g++` and `-std=c++20` too, in
  backticks too), `+...+` does not protect them, and `pass:[...]` does. So write
  `pass:[C++]` (and `pass:[C++]20` for a version), `pass:[libc++]`,
  `` `pass:[--c++20]` ``. It applies to prose, titles, headings, list items,
  table cells, inline code, link text and attribute entries, not to `----` and
  fenced blocks, source or listing paragraphs, `////` blocks, `//` comments and
  include lines. A block attribute line is checked, but its language
  (`[source,c++]`) is not;
- a doubled formatting mark (`__`, `**`, `##`) that occurs twice in a paragraph
  outside `pass:[...]` and `+...+` literal spans (counted per paragraph, per
  list item or description-list entry and per table cell): the pair formats what
  is between them, across code spans (two `` `__algorithm` `` spans on a line render
  as an italic run). One alone is safe (tested against a real build). Wrap it:
  `` `+__algorithm+` ``.

**The error-messages page (rule h).** `pages/error-messages.adoc` has exactly one
`== <category>` section per category of `DRIVER_CATEGORIES` (the driver's, see
[Categories for C and C++ tests](#categories-for-c-and-c-tests)), titled with the
category name, and each section includes at least one example whose header expects
`error <that category> @ ...` (for `function-type`, `error function-type:<row category> @ ...`,
any row; a `verified`, `rejected` or other-category example does
not count, nor an include in a comment or in another section). A missing category, a
category twice, a section that is not a category and a section without such an
example are problems. Inactive while the page does not exist and no `verified`,
`error` or `rejected` C or C++ test is under `tests/`; once one is, a missing page is
a problem (the trigger is `scripts/lint_viper.py`'s).

**2. The built-site check**, `python3 scripts/check_doc_examples.py --html
build/doc`, run after `scripts/build_docs.sh` (in `check.sh` and in the docs
workflow's build job). It does not read the pages: it classifies every `<pre>` of the
generated HTML (and every `<code>` with a `language-X`, `lang-X` or `data-lang`):

- a block in a cerastes language must, after unescaping, equal a tagged region
  of a test under `examples/` (the lines of the chosen tags in file order, tag
  lines dropped; whitespace at line ends, common indentation and blank lines
  around the code are ignored), and the site must have at least as many such
  blocks as the page sources declare (so a UI change that renames the class
  cannot make the check pass without looking at anything);
- a block in `sh`, `console` or `text` is fine, except that a block with
  walker output (as in rule g) must equal a golden file of a golden test under
  `examples/` after the same normalisation, and the site must have at least
  as many such blocks as the page sources have golden includes, and inline
  `<code>` with walker output is an error;
- anything else is an error: a `<pre>` without `<code>` (a literal block, verse,
  raw HTML), a `<code>` without a language class, any other language, `lang-cpp`
  and so on. Page chrome is not exempt (the default UI's own pages have no
  `<pre>`; a future one would need a precise rule and a test);
- broken markup is an error: a backtick in the text outside `<pre>` (a code
  span that was not rendered) and an inline element closed while one inside it
  is still open (what two `__` code spans render to).

Code that the source lint misreads usually fails here, but not always:
`--html` cannot see raw HTML that looks like text (a `[subs=none]` paragraph
with a `<div style="white-space:pre">`), a `++` pair that eats text, or `**`
pairs (they render as well-formed HTML). Only the source lint catches those,
so the two checks are both required.

`check.sh` runs the examples as tests, both checks, and the docs build. Three
workflows run in CI: `ci.yml`, `docs.yml` and `rerun.yml`, which re-runs the failed jobs of a run of `CI`
when every job that is not green is one that no runner took (decision 0016 item 19).
`.github/workflows/ci.yml` runs `scripts/check.sh` once for every toolchain profile
its event selects: the full check every night at 07:00 UTC and on `workflow_dispatch`, the PR tier on pull
requests and pushes to `main` ([The PR tier](#the-pr-tier---pr-base-cerastes_check_base)), so the examples
run as tests there too (every one, in both tiers). The toolchains are the toolchain profiles of
`scripts/ci_toolchains.toml` (decision 0053), read and validated by `scripts/ci_profile.py`: a name, a
GitHub runner label, a cadence (`every`: pull requests, pushes, the nightly run and dispatches; `nightly`:
the nightly run and a dispatch that names no profile; `rotating`: the same two, but only one `rotating`
profile a day, the one whose index among the `rotating` profiles, in the file's order, is the UTC day of
the year, 1 to 366, modulo their number (`ci_profile.py matrix --day N` gives the day for a test, and the
run's log names the choice); `dispatch`: only a dispatch that names it, or `all`; a dispatch runs every
profile it names, and every profile for `all`), `CERASTES_JOBS`, the
declared majors (the Command Line Tools, Apple clang, the SDK and GCC on macOS; Ubuntu's release, glibc,
clang with libc++ and GCC on Linux), the compiler that builds EDG and cerastes (`clang`, or `gcc` on Linux)
and optional exclusions. A first job, `profiles`, prints the two job matrices (`ci_profile.py matrix`);
the jobs `check` (macOS, `scripts/ci.sh <profile>`) and `check-linux` (Linux, `scripts/ci-linux.sh <profile>`,
decision 0031) run one job per profile of their matrix, each then running the same `scripts/check.sh`, with
`CERASTES_CI_PROFILE`, `CERASTES_JOBS` and (macOS and Linux) `CERASTES_TIME_SCALE` from the matrix. The two reference profiles are the only `every`
ones: `macos-27` (GitHub's `xcode-27` runner, `CERASTES_JOBS=3`, decision 0016) and `ubuntu-26.04` (x86-64,
`CERASTES_JOBS=4`), and every test must give the same outcome on both platforms. There the native-ok runs
use `clang-21` (labelled `clang` instead of `Apple clang`, `CLANG_FAMILY` in `run_tests.py`) and Ubuntu's
`gcc-16`. The setup scripts assert the toolchain at the majors their profile declares (decision 0053 item 1)
and write the exact builds to the job log and `build/ci-toolchain.txt`, so an image update within a major
does not stop a job; a test whose result moves does. A test whose outcome on a toolchain differs from its
`expect:` lines fails that job: it is fixed, or the profile records an exclusion (the test, optionally one
mode, and a reason). An excluded test still runs and must still fail (reported as `DIVERGES`); one that
passes fails the run, so an exclusion cannot outlive its cause, and the references carry none.
`run_tests.py` reads the profile from `CERASTES_CI_PROFILE` (the jobs set it); unset, nothing is excluded.

The harness self-test guards the three CI files and the profile file without a copy of their text
(decision 0053 item 8). `ci_sh_problems` (given `CI_LINUX_SH_SPEC` for `ci-linux.sh`) pins every assertion
line, in order, as a pattern (the expected values come from the profile, so the only literals left are the
Command Line Tools path, `MIN_FREE_GB`, the OS id and the architecture) and holds a line-shape allow-list:
every other active line must be a harmless reporting shape (a `step "..."` label, `ver <tool> --version`,
`uname -a`, a `printf` of variables and a few read-only commands), so an extra command, a `break` in a
loop, a redirection, a reassigned constant or a function shadowing a command fails it; the rules about
`set -euo pipefail`, `||` only as `|| want`, no early `exit`, `|| true` or background `&`, `trap`,
constants assigned once before use, bootstrap run once and the environment ban hold on the lines too.
`ci_workflow_problems` reads `ci.yml` as the small YAML subset it uses and compares it with a pattern tree:
exactly the jobs `profiles`, `check` and `check-linux`, each with its keys, `needs`, the pinned `if`,
`fail-fast: false`, the matrix of its own output, `runs-on` from the matrix, its environment and its steps in
order, every action SHA-pinned with its `with:` values; only the SHAs, the step and job names,
`timeout-minutes` (at most 360) and the dispatch input's description may change without the self-test, and
the dispatch input may reach a command only through an environment variable. The profile file is checked by
`ci_profile.py check` (the schema) in the self-test, and `ci_reference_problems` pins the two references'
declared facts (`CI_REFERENCE_PROFILES`) and that exactly they are `every`: a new toolchain is one profile
entry, and changing a reference is a reviewed change of the profile file and the self-test. Each rule has
mutation twins (`CiGuardTests`, `CiProfileTests`, `CiSelectionTests`, `ProfileExclusionTests`).
The docs workflow (`docs.yml`) still builds
and deploys the docs: it runs the source lint, `scripts/build_docs.sh` (which
fails on any Antora warning) and the `--html` check, but not the examples as
tests, because those need the EDG and Silicon toolchain. The harness self-test
has a twin for each rule; it checks that `check.sh` and the docs workflow run the checks
as active, ordered steps that cannot be ignored (`|| true`, `set +e`,
`continue-on-error`, a comment); and an end-to-end twin builds a temporary copy
of `doc/` with Antora to show that a broken xref or include tag fails the
build, that pages which evade the source lint (a partial in a cpp block, a
non-test include, a table cell, another module, a component-wide
`source-language`, `++++` or `[verse]` or `l|` or an indented literal showing a
`<pre>`, `pass:[<pre>]`, ...) still fail `--html`, and which markup garbles a
page in a real build.

## Files that are not tests

Under a scanned directory, a file whose suffix says C, C++ or Viper source
but is not a test suffix (`.vpr`, `.c`, `.cpp`) would silently never run, so
it is an error, in normal runs and with `--check-headers`: `.cc`, `.cxx`,
`.c++`, `.cp`, `.CPP`, `.C`, `.h`, `.hh`, `.hpp`, `.hxx`, `.ipp`, `.inl`, `.tcc`,
`.i`, `.ii` and `.sil` (the comparison ignores case, except that the exact
`.c`, `.cpp` and `.vpr` are tests). Rename such a file or remove it; a test
cannot keep a helper header next to it. Skipped directories are exempt (see
below), and other files (`.md`, `.golden`, ...) are ignored.

## Skipped directories

A directory that contains a file named `.harness-skip` is skipped, with all
its subdirectories, by test runs and by `--check-headers`, even when a file
inside it is named on the command line. The marker holds a one-line reason;
an empty or multi-line marker is an error.

A marker is permitted only in the directories listed in `SKIP_ALLOWED` in
`scripts/run_tests.py`, which is currently `tests/differential/verifast`
alone (never a documentation example directory). A marker anywhere else, including `tests/il`, is an error (exit 2) that
names the marker file, so that nobody can turn a directory of real tests green
by adding one. Adding a directory to the list is a reviewed change; the
harness self-test checks that the real tree has no other marker.

A file in a skipped directory that starts with an `// expect:` header is a
real test that would never run; that is an error too, in normal runs and with
`--check-headers`.

The harness prints `SKIP  <directory>: <reason>` once per skipped directory and counts skipped
directories separately (`N passed, M failed, K skipped`); a skipped directory
never counts as passed. Use it only for files that are not tests, such as
the reference copies in `differential/verifast/`.

## Categories for `.vpr` tests

Silicon prints only a readable message per error. `scripts/run_tests.py`
recovers the Viper error kind from the fixed text each kind starts with (from
silver's `VerificationError.scala` at the pinned commit), and
`viper-smoke/fail_kinds.vpr` checks that table against the pinned Silicon.

| Category | Viper error id | Message starts with |
|---|---|---|
| `assert` | `assert.failed` | Assert might fail. |
| `postcondition` | `postcondition.violated` | Postcondition of M might not hold. |
| `precondition` | `call.precondition`, `application.precondition` | The precondition of method M… / Precondition of function F… |
| `invariant-entry` | `invariant.not.established` | Loop invariant I might not hold on entry. |
| `invariant-preserved` | `invariant.not.preserved` | Loop invariant I might not be preserved. |
| `assignment` | `assignment.failed` | Assignment might fail. |
| `call` | `call.failed` | Method call might fail. |
| `exhale` / `inhale` | `exhale.failed` / `inhale.failed` | Exhale/Inhale might fail. |
| `fold` / `unfold` | `fold.failed` / `unfold.failed` | Folding/Unfolding P might fail. |
| `if` / `while` | `if.failed` / `while.failed` | Conditional/While statement might fail. |
| `wellformedness` | `not.wellformed`, `function.not.wellformed`, `predicate.not.wellformed`, `wand.not.wellformed` | … might not be well-formed. |
| `termination` | `termination.failed` | Function F might not terminate. |
| `package` / `apply` / `letwand` | `package.failed` / `apply.failed` / `letwand.failed` | Packaging/Applying/Referencing a wand… |
| `quasihavoc` | `quasihavoc.failed`, `quasihavocall.failed` | Quasihavoc(all) might fail. |
| `heuristics` / `internal` | `heuristics.failed` / `internal` | Applying heuristics failed. / An internal error occurred. |

Reasons are Viper reason ids: `assertion.false`, `insufficient.permission`,
`division.by.zero`, `receiver.null`, `negative.permission`,
`permission.not.positive`, `qp.not.injective`, `seq.index.negative`,
`seq.index.length`, `map.key.contains`, `labelled.state.not.reached`,
`wand.not.found`, `invalid.perm.multiplication`, `epsilon.as.param`,
`quasihavocall.not.injective`, `feature.unsupported`, `unexpected.node`.

Categories for C and C++ tests are the driver's: see
[Categories for C and C++ tests](#categories-for-c-and-c-tests).

### The rows of a Viper function (`pure_function`, decision 0062)

A read `pure` function is a Viper `function` named `pf_<name>__<id>` (a digits-only id), not a method, and the driver maps
only two kinds of its rows to errors (decision 0062 item 11); every other row on a function is `internal` and a test
that reaches one fails as a tool failure:

| Row | Viper error | C/C++ category | Reported at |
|---|---|---|---|
| a line of a `pf_` function's `ensures` | `postcondition.violated` | `postcondition` | the function's `return` (the position of the returned expression), with a note at the clause |
| a line of its body that begins with an application of the function itself | `termination.failed` | `termination` | the recursive call, with a note at the `decreases` |

Every other row on a function is `internal`; the obligations of a function's body (an overflow, a read its `requires` do not
frame, a callee's `requires`) are reported through other rows (decision 0062 items 6 and 7). A twin whose failing row is inside a `pure` body gives that function no `ensures`, or one that holds for any
value (a guarded body takes its default where the row fails, and a real `ensures` may then fail beside it: S46 (a)).
`tests/viper-smoke/memory/s46_*.vpr` are the hand-written fixtures of these rows. A `pf_` function with no `decreases`
and a self-application is `missing_decreases`, rejected before Viper.

The tag `pure_function` (`cerastes-pure_function`) is a `pure` function that `cerastes verify` reads and cannot encode; the
message names the rule it breaks (the list is in the annotations page). Today the pins that name the tag are
`tests/scalar/negative/reject_pure_{two_statements,local_declaration,constexpr}` and
`tests/memory/negative/reject_pure_{returns_pointer,struct_pointer_parameter}`; the other rules of the list are pinned
under the tag of the construct (for example a member function is `unsupported_declaration`, a `void` result
`pure_returns_void`), and a rule with no pin yet (a template, a variadic function) is pending. A rejection of a construct *inside* a returned expression keeps the tag of the same construct in an annotation
(`call_in_annotation`, `old_outside_ensures`, `unsupported_annotation`).
