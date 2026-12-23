# test-mutator-679c report 1 (M4.6 session 11): the pins of (i), (j) and S1 are written; not run on a build with the rules

## Outcome
15 new test files (list: build/m4.6/s11/test-mutator-679c/jobC2-files.txt). `--check-headers` 11159 of 11159, 0 orphans [R].
`git diff --stat -- tests` is empty: no existing test or expect line changed [R]. No `cerastes verify`, no runner, no
self-test run. I wait for your word (build c3e).

## Files (error line; all `rejected cerastes-ambiguous_source_text`; paths under tests/scalar/)
(i)
- negative/source_macro_name_outside_ascii.c  L8 `#define HASé 5` (ensures r == 2, the front end's value)
- negative/source_macro_parameter_outside_ascii.c  L8 `#define ID(é) é` (no condition reaches it)
- source_macro_for_name_outside_ascii.c  verified, native-ok (`#define N größe`)
(j)
- negative/source_condition_raw_string.cpp  L10, Audit D's B1
- negative/source_condition_string_dropped.c  L9 `#if SECOND("x", 1)`
- negative/source_condition_string_in_list.c  L10, the `#if` line (see point 1)
- negative/source_system_condition_string.c  L8, the `#define SYSFIX_CFG` (system fixture)
- source_strings_outside_conditions.c  verified, native-ok (string in unreached macros; `"` in comments; `'"'`)
(h), S1
- negative/source_defined_reached_from_argument.c  L12 `#if E(HAS_TOO)` (two levels: kills "direct definitions only" too)
- negative/source_defined_open_parenthesis.c  L11 `#if OPEN defined FOO)`
- negative/source_defined_unbalanced_lists.c  L12 `#if C` (line without parentheses: only the lists' imbalance shows it)
- negative/source_defined_after_parenthesis.c  L11 `#if ID(E)(defined FOO)`
- negative/source_defined_call_command_line.c  L14, `-DCHECK=E(defined FOO)`, the `#if` line
- negative/source_defined_iso646_group.c  L11, c23 only, the listed limit
- source_defined_iso646.c  verified, native-ok, c23 only (`not defined(NOPE) and defined(A)`)

## What was checked before registering (no rule involved)
[R] `test-mutator-679c/tri.sh` (frozen/c3d/cerastes-fe, gcc-16, clang-21, `static_assert` on V): front end / natives are
2/1 for HASé, 1/2 for the raw string and all of the (h) files but iso646 (1/1), 1/1 for the dropped and listed strings.
The parameter and system-condition files compile in all three. The three positives compile with `-Wall -Wextra -Werror`
under gcc and clang and pass the front end. (The `.cpp` and `.c` C++ modes included.)

## Points for you
1. Record item 4 (j) does not say whether a string in a list the line reaches is reported at the `#if` or at the macro's
   `#define`. I registered the `#if` line, as (h) and (f) do. If c3e says `#define`, that is your ruling to make.
2. (j)'s "a raw string in a system macro's list" has no C test: no system-fixture header holds one and
   `scripts/testdata/` is not mine. It needs 683c's self-test case, or a fixture header if you want a C pin.
3. Beyond the briefing: source_defined_unbalanced_lists.c (open_parenthesis alone also has an unbalanced line) and the
   positive source_defined_iso646.c.
4. [I] The `line.balanced` initialisation (annotation_checks.cpp `refused_defined`) has no test of its own that I see
   as possible: a stray `)` on a line that compiles must be opened by a list, which is then unbalanced too.
5. Audit D's B2 shape (`#define HASé defined FOO` / `#if E(HASé)`) has no file of its own: (i) refuses it by the same
   branch as the first test.
