# q1020-impl report 1: the comparison is built and the probes behave (19:02 UTC)

[R] All 30 probes as the briefing's table: refused by `annotation_changes_program`: c3 c4 c5 c7 d3 e1 e6 f1 f2 f3;
accepted (Viper written): c6 e2; the other 18 print byte for byte what `main`'s build prints.
[R] `cerastes --selftest`: 1000 checks pass (new: the tokenizer and the erasure). `format.sh --check`: 146 files conform.
[R] Time (11 runs each, silicon_timeout, load 17): small C 64 ms -> 64 ms; C++ with libc++ headers 3475 ms -> 3555 ms.

## Files (worktree m5b-q1020)
- new `src/driver/two_readings.{h,cpp}`; `src/driver/verify_main.cpp` (hidden command `--cerastes_preprocess annotated|erased`,
  both children started beside the main front-end run, compared after every other refusal and before Viper files and Silicon);
  `src/driver/selftest.cpp`; `src/driver/CMakeLists.txt` (two_readings.cpp, built `-O2`: 0.4 s per C++ run without, 35 ms with).
- `src/backend/diagnostics.def` (tag `annotation_changes_program`); `include/cerastes.h` (guard).

## Changed from the briefing's shape, with the reason: no reserved macro
The header's `#error` guard is now `static_assert(false, ...)` / `_Static_assert(0, ...)`, and the erased reading is the front
end with no attribute registered and nothing else (no extra macro). `-E` only copies the declaration to its output and the
driver removes exactly it. Reason [I]: a macro the header can see is one the program can see, also in a file that ONLY the
erased reading includes, which no check of the main run reads (`#ifndef <marker>` around code another compiler compiles:
accepted by the comparison, built by gcc). `#error` itself cannot be tolerated: EDG makes it catastrophic [R].
In every other run the guard still fails the compile (an error, exit 2). Record 0008 item 2 says `#error`: yours to amend.
The header keeps its line count.

## Added beyond the record's text (tell the record)
1. Another compiler may read no file cerastes does not read (refused): textual checks (configuration macros, ambiguous text)
   never saw such a file. Probe [R]: `#ifndef CERASTES_ATTRIBUTES_` + `#include` of an empty-reading header.
2. A `#` line OR a `_Pragma`/`__pragma` inside what is taken away is refused. [R] EDG's `-E` keeps `_Pragma(..)` as tokens, it
   prints no `#pragma` line, so the group would have taken it along.
3. A group is taken away only in the header's shape (one `cerastes::` attribute); `[[cerastes::check(1), M]]` is compared whole.
4. The `;` of CERASTES_LEMMA and cerastes_unfolding's operand are taken from the ANNOTATED reading only (a hand-written
   `(cerastes_unfolding_(evil()), (e))` in a native-only branch would otherwise erase to `(e)`).
5. A difference between two string literals is re-run (up to twice): `__TIME__`/`__DATE__` follow each run's clock.

## For the tests and the page
- [R] `__has_c_attribute` / `__has_cpp_attribute` in own files is already refused (`config_macro_read`); a branch that differs
  between the readings is reachable through `CERASTES_ATTRIBUTES_` (record 0011 item 4 says it "differs on purpose": it now
  is refused when it changes tokens outside annotations).
- Message: `<file>, line N: error #cerastes-annotation_changes_program: cerastes reads "X" here and another compiler reads "Y": ...`
  (or "another compiler's reading of the program fails (...)", "another compiler reads the file ..."). Exit 2, no .vpr.
  Timeout of a preprocessing run 300 s, crash or unreadable output: exit 3.
- Not mine: `tests/README.md` tag list (q1020-tests), `doc/`, record 0011.
