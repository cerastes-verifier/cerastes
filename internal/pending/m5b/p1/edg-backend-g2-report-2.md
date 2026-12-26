# edg-backend-g2, report 2: Part T (Commit 3), the type-transforming builtins

## Outcome
Built in `t-wt` as filed (0011 item 7). Patch `edg-backend-g2/commit3-t.diff` against 8b8cce916d (3 files, 98 lines added); `git apply --check` on `W` passes. No decision of yours blocks. [R]

## Exact message (tag `unsupported_expression`, at the name)
`the type-transforming builtin "__remove_pointer" (write std::remove_pointer_t from <type_traits> instead; support for the builtins is planned for M5.0) is not supported by "cerastes verify" (decision 0012)`
Each name gets its own trait (`__decay` -> `std::decay_t`, `__remove_extent` -> `std::remove_extent_t`, `__remove_reference_t` -> `std::remove_reference_t`, and so on).
`__remove_restrict` alone: `(<type_traits> has no trait for it; support for the builtins is planned for M5.0)`.

## Code
`annotation_checks.cpp`: the 16 names; `check_preprocessor_operators` notes the first place of each in each verified file (verify mode, C++ only) from the identifiers it already reads; `report_type_transform_builtins()` reports.
`encode.cpp`: called behind `report_unaccounted_attributes()`, before `check_program`; it does nothing when anything else was reported.

## By hand [R] (`edg-backend-g2/t/p/`), each for test-mutator-3 with its report line
- Refused, one report at the name: statement local, first parameter, functional cast, `sizeof` (the four forms); typedef; global; a contract; a `case` label; an unused `#define`; a skipped group; `__remove_restrict`; `sizeof(__remove_extent(int[n++]))`.
- `__remove_extent(int[n++]) x = 0;` as a statement: **the encoder's `unsupported_declaration` (a variable length array), not this tag** (the gate is last). Use the `sizeof` form for a test of this rule.
- Two names, one of them twice: two reports, each at its first place. An own header: reported in the header.
- Behind a dropped attribute, or an encoder refusal (`float`): that report alone.
- Verified: `std::remove_pointer_t` with `std::decay_t`; a name in a comment and in a string; in a system header (system fixture); a program that includes vlibc's `<stdlib.h>` and `<string.h>`.
- **A vlibc (library) file is a verified file:** a name in a library-fixture header is refused there (hooks `library_fixture`, with `-I` of the fixture). vlibc's own headers hold none.
- In C the front end refuses the names, as identifiers too (`int __decay` is `#1543`): a C test of this gate is not possible.

## Checks [R]
Twenty C++ tests with libc++ headers (which use these builtins): `.vpr`, map and output identical before and after, all pass every gate. `format.sh --check` 174 conform; `--selftest` 1314; built without warnings (`cerastes`, `cerastes-fe` in `t-wt`). Not run: test suites, lint.

## For you
1. **Not seen, and 0011's "Not seen" does not say it:** a command-line macro (`-DRP=__remove_pointer`, then `RP(int*) x = 0;`) is `verified`. Harmless by the same reason as a paste (no wrong program known). I would add the words to the record and not build more.
2. Your page text for a skipped group counts as built.

`counsel`: 0 calls. Silicon: 4 short runs, one at a time (plus `silicon_timeout` runs, which start Java and kill it).
