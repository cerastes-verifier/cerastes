# q1020-tests report 2 (the audit's hole: token boundaries; written, not yet run on the repair; 2026-12-23T19:48Z)

## Outcome
[R] Written and pre-registered; NOT run on the repaired build (no `q1020-impl-2-state.md` yet). `--check-headers` 11401 of 11401.
[R] The new self-test sees the hole on the current binary (built 19:39Z, before any "ready"): 119 of 7,921 pairs joined in C,
168 of 9,025 in C++ (e.g. `a é` -> `aé`, `a \u00e9` -> `a\u00e9`), both readings. After the repair it should be 0.

## Added
1. `tests/annotations/negative/two_readings_utf8_boundary.c` (c23), `.cpp` (c++20), `two_readings_utf8_boundary_mirror.c` (both),
   each L29. [R] m5b/build (no check) verifies all three; the native binaries return 2, 2, 1 against claims 1, 1, 2; `-Werror` clean.
   Changed from the probes: `é` and `sizeofé` are file-scope (locals warned "set but never used") and a second function
   reads `sizeofé`.
2. `negative/two_readings_hash_line_inside.c` @ L12: `#pragma pack()` inside a hand-written group (e40's `#pragma STDC` adds
   warning #1041, which would fail a rejected test). Accepted today; a fail-closed pin, no wrong claim, no native-ok.
3. `two_readings_utf8_names.c` (verified, both modes, native 9): a function and a variable named `größe`, `é`, `öl`, wrappers
   that take names and annotations. A MACRO named `größe` is not possible: refused as `ambiguous_source_text` (existing rule), so
   macro names are ASCII. No existing test had UTF-8 names with an annotation in a macro.
4. `TwoReadingsTokenBoundaryTests` in scripts/test_run_tests.py: 89 spellings (C), 95 (C++), every ordered pair through
   `ID(a)ID(b)` in `--cerastes_preprocess`, one process per reading and language (both readings), split by a Python copy of the
   driver's splitter; twin: a text with two boundaries removed is reported. A pair must give the tokens its two spellings give alone.
   [R] Known split, allowed by name (`MAY_SPLIT`): a macro argument `##` prints as `# #` (and `%:%:` as `%:` `%:` in C++). A boundary
   too many, not too few; no compiled program keeps a `##` token. [I] harmless; the audit may want a look.
   If the repair or the implementer changes the driver's splitter, this copy must follow (`split`, `PUNCTUATORS`).
5. NOT placed (no `static_assert` in the fixed names at 19:47Z): drafts for `static_assert` and `_Static_assert`, expecting
   `rejected cerastes-annotation_macro_changed @ L6` (the `#define` before the header), twin two_readings_unfolding.c, in
   /tmp/claude-1000/s/459125290560/scratchpad/q1020/draft/. [R] m5b/build verifies both today. If they are added, copy into
   negative/ as two_readings_define_static_assert.c and two_readings_define_static_assert_c11.c.

## To run on resume
`run_tests.py -j 4` on every `two_readings_*`, `pp_value_wraps_*` and the three examples (report 1's native_unfolding has not been
through run_tests since its fix; unread_file waits for the line fix of impl report 2, which I have not re-run);
`test_run_tests.py TwoReadingsHeaderTests TwoReadingsDriverTests TwoReadingsTokenBoundaryTests`, then the whole self-test;
`--check-headers`.

## Also seen
impl report 2's decision is not mine: 5 existing `source_integer_*` tests change tag under the pin commit.
