# test-mutator-d (M4.6 session 8): Part D's doc examples

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s8`). Role `test-mutator-d`: report
`$S/test-mutator-d-report-<k>.md`, state `$S/test-mutator-d-state.md`, scratch `$S/test-mutator-d/`. **Machine share: 5
verifier runs, and only once the orchestrator says the session's one `run_tests.py` runner is yours** (go file
`$S/go-test-mutator-d-runner`; another test-mutator holds it first). Your files: new files under
`doc/modules/ROOT/examples/` only (no page: the orchestrator writes `doc/modules/ROOT/pages/`). Read
`doc/modules/ROOT/pages/dev/documentation.adoc` ("Examples are tests", "Markup pitfalls") and two existing examples
(`doc/modules/ROOT/examples/tutorial/heap_cell.c`, `heap_cell_double_free_error.c`) for the form.

**Why.** Part D of the plan (`.claude/plans/m4-6-chars-and-strings.md` §6): the row's pages and the tutorial chapter
"Strings". Every code example on a page is a test (invariant 8), **each derived from an existing test** of the row (say
which in a `// Derived from <path>.` line, as the existing examples do), never a new semantics. The rule text is record
0075 (`internal/decisions/0075-chars-and-strings.md`; items 2 to 17). Write C (`.c`, both modes unless `// c-only:` with
the reason) in the tutorial's style: short programs, the plain `CERASTES_` macros of `<cerastes.h>`, two-space bodies as
the existing examples have them. An `_error` example names one error at one line for one cause. Tag regions so a page
can show a part (`// tag::<name>[]` ... `// end::<name>[]`).

**The examples** (names are proposals; keep the directory; about 25 in all; add a twin only where a page needs to show
an error):
- `tutorial/` (the chapter "Strings", in this order): `strings_strlen.c` (a `my_strlen(const char *s)` in index form,
  `cerastes_string(s)`, `ensures r == cerastes_strlen(s)`, its invariant and measure; tags `strlen`, `caller`: a caller
  from `char buf[] = "hello"` that checks the length); `strings_strlen_unterminated_error.c` (a caller passing a buffer
  with no terminator: `out-of-bounds` at the call); `strings_literal.c` (`my_strlen("Hello, world!")` checked exactly,
  and a pointer local to a literal subscripted); `strings_literal_write_error.c` (a write through `char *s = "abc"`:
  `permission`); `strings_table.c` (a `static const` table read at a variable index, from `const_array_*`);
  `strings_upcase.c` (`upcase` under `cerastes_owns_string`, from `tests/memory/str_upcase.c`, with a caller);
  `strings_upcase_zero_error.c` (the writer stores a zero: fails); `strings_library.c` (`<string.h>`: `strcpy` into a
  buffer then `strlen` checked, `memcpy` then a read, `strcmp(a, b) == 0` and what it gives; from `tests/vlibc/`);
  `strings_heap_copy.c` (`char *p = malloc(n + 1)`, `strcpy`, use, `free`; from `heap_char_*`);
  `strings_heap_copy_short_error.c` (a buffer one too short: fails at the call); `strings_args.c` (`main(int argc, char
  **argv)` counting the non-null `argv[i]`, from `main_args_*`); `strings_args_chars_error.c` (`argv[1][0]`:
  `permission`, the argument strings are not modelled).
- `annotations/`: `strings_atoms.c` (both atoms and `cerastes_strlen` in `requires`, `ensures`, an invariant, a range
  count); `strings_call_shapes.c` (one callee called with a literal, the caller's own string at an offset `s + 1`, an
  array, a pointer local tied to an array); `strings_cpp.cpp` (the C++ spellings `cerastes::string`,
  `cerastes::strlen` if the row has them: check `tests/memory/str_cpp_forms.cpp`).
- `memory/`: `literal_read.c`; `const_arrays.c` (a local, a global and a `static` local `const` array, read and passed
  as a range); `heap_char_buffer.c` (the spellings `malloc(n)`, `malloc(n * sizeof(char))`, `calloc(n, 1)` and the zero
  row read); `main_args.c` (what the entry gives: `argv[argc] == NULL`, a loop).
- `verifying/`: `string_h.c` (a call of each of the six with what is known after); `string_h_overlap_error.c` (an
  overlapping `memcpy`: `permission`).
- `error-messages/`: one example per new text the pages quote if the tutorial's do not already show it (`string`
  refusal: "cerastes cannot tell which buffer holds this string"; `byte_range`: a non-`char` argument to `memcpy`).

**Then, once the runner is yours:** run every new example once through `run_tests.py` (with `-v` for the error
examples), timed. Report for each: path, derived-from test, verdict, time, and **for each error example the exact
message lines the driver prints** (the page quotes them; the harness checks category and line only). An example that
does not verify as written is fixed in the example (never in the rule); if no small change fixes it, drop it and say
why. Also run `python3 scripts/check_doc_examples.py` (it will list the new examples as unused until the pages include
them: expected; report anything else). Report 1 and hand back.
