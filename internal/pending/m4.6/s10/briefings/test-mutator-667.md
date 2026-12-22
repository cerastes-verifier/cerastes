# test-mutator-667 (M4.6 session 10): question 667's tests

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s10`), then the design
`internal/pending/m4.6/s9/667/design-667.md` (§1.4 the list, §2 the detectors, §3 the suite and the tests, §5 risks),
then `tests/README.md` (the header grammar; `native-ok`, `twin:`, `platform:`, `options:`). Role `test-mutator-667`:
report `$S/test-mutator-667-report-<k>.md`, state `$S/test-mutator-667-state.md`, scratch `$S/test-mutator-667/`.
**Machine share: 3 verifier runs.** **One `run_tests.py` runner at a time in the session: ask the orchestrator (a
message) before you start one.**

**Your files:** new test files only, under `tests/scalar/` and `tests/scalar/negative/` (C, `mode: c23` as the area
does) and, for the C++ and library cases, the area that fits (`tests/annotations/` for C++ preprocessor shapes,
`tests/vlibc/` for `<string.h>` shapes; tell me which); two doc examples
`doc/modules/ROOT/examples/verifying/config_macro_rejected.c` and `config_macro_fixed.c` (the shape of
`macro_in_system_file_rejected.c`/`_fixed.c` there, `tag=source` regions); the `scalar/` row of `tests/README.md` (one
sentence for the new tests). Nothing else: no existing test, no `expect:` line of an existing test, nothing under
`src/`, `scripts/`, `internal/`, `doc/modules/ROOT/pages/`.

**Phase 1, the re-scan (report 1, first, today; no build needed).** The design's scan (§3.1) ran at `e27bfed6`, before
session 9's 220-odd tests; its script is gone. Re-scan the tip for **own-text mentions** of every name of groups A to E
(design §1.4: 88 exact names; take them from the table, count them, and list any you cannot place): `tests/`,
`doc/modules/ROOT/examples/`, `third_party/vlibc/src` and `third_party/vlibc/include` (read only), and the C/C++ text
that `scripts/` writes into temporary files (`scripts/test_run_tests.py`, `scripts/test_*.py`, `scripts/testdata/`:
the design left these unscanned). Comments and string literals removed; for each hit say: a read, the operand of a
`#define`/`#undef`, or a file refused already by another rule (name it from the file's `expect:` lines). Save the scan
script and its output under `$S/test-mutator-667/scan/`. A read in a file that verifies or fails for another reason
today is a predicted flip: report it at once (a message), it is the owner's.

**Phase 2, the tests (report 2).** Write the design's §3.2 tests (11 must-fail, 3 must-verify; each must-fail one name,
one line, one cause, `// expect: rejected cerastes-config_macro_read @ L<n>`; the must-verify ones `native-ok` with a
`twin:` to their must-fail partner), and these, which the orchestrator added:
- **(E1) An undefined listed name inside a system macro's replacement list, invoked from the program's own `#if`** (or
  code). The il-analyst-667ev is looking for real system macros of that shape (glibc, libc++, the clang resource
  headers); use the one it names (ask me), and also a C++ case if one exists. Expected: refused at the program's line.
- **(E2) A listed name split by backslash-newline** in the program's text: `#ifdef __OPTIM\` newline `IZE__` and
  `#if __ED\` newline `G__`, and in code. Expected: refused at the line where the name starts.
- **(E3) Shapes from the design's §6 audit list** you can write cheaply: a paste through three levels of macros, a name
  formed with `__VA_OPT__`, a `#define` operand followed by a read on the same logical line (`#define X __EDG__`), `#undef
  __OPTIMIZE__` then `#ifdef __OPTIMIZE__`, a listed name in a `#pragma` line, a listed name in an `#if 0` group, a
  listed name in an include guard (`#ifndef unix`), `linux` used as an ordinary identifier, and in C++ `__has_builtin`,
  `__has_feature`, `__cpp_exceptions`, `__GXX_RTTI`, `_LIBCPP_VERSION`. Each expected outcome by reading the design
  and the record; where you are unsure, write it and say so.
- **(E4) macOS pins (Audit A1's S4, `internal/pending/m4.6/s8/audits/auditor-report-a-1.md` S4 and N1):**
  `#define _FORTIFY_SOURCE 2` before `<string.h>` with a `memcpy` call, and `#undef _FORTIFY_SOURCE` before
  `<string.h>` with a `memcpy` call; `// platform: macos`; expected by reading record 0075 item 14 ("refused at the
  call", `call_without_contract`; EDG's warning #47 for the redefinition on the first: read how verify mode treats it
  in `src/driver/verify_main.cpp`). **These cannot run here** (no macOS): say so in the header comment and the report;
  CI after the owner's push is their first run. They are `#define`/`#undef` operands: never `config_macro_read`.
- The two doc examples: rejected (a program that tests `__OPTIMIZE__` or `_FORTIFY_SOURCE`, `expect: rejected
  cerastes-config_macro_read @ L<n>`) and fixed (the same program testing a macro of its own, `MY_FAST_PATH`, given
  with `// options: -DMY_FAST_PATH` if the grammar allows it, else left undefined; `expect: verified`).

**Probing.** When `$S/frozen/base/README` exists (the baseline's ready signal), run each new file once on the base
binaries through `python3 $S/tools/wrap_run_tests.py $S/frozen/base <files>` (ask me first: one runner) and record
each base outcome (most must-fail files verify or fail differently on the base: that is the escape this item closes).
When I tell you the new build is frozen (`$S/frozen/c1/`), run them all on it and report each outcome against its
`expect:` line; a new test's `expect:` line may be corrected after its first run only with the reason in its header
(question 160), each listed in your report.
