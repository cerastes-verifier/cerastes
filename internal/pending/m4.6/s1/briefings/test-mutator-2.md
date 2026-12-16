# test-mutator, M4.6 session 1: Part A's tests (record 0075 items 1 and 2)

Read first: `build/m4.6/s1/briefings/common.md`; your state file `build/m4.6/s1/test-mutator-state.md`; **record
0075** (`internal/decisions/0075-chars-and-strings.md`, filed: items 1 and 2 closely, and "Not built"); your list
`build/m4.6/s1/test-mutator/part-a-tests.md` (54 files). Record 0075 wins over the plan. **Your files:** `tests/`,
the doc examples, the harness and its tables, `scripts/viper_mutate.py`. **Machine share: 5 verifier runs.** You hold
the session's one `run_tests.py` runner for Part A.

## 0. First: one Commit R line

`tests/memory/negative/own_payload_reject_string.c:5` still names M4.6 for a string payload ("Pre-registered from
record 0073 "Not built" (M4.6)"): a string payload is M8 now (the owner, 2026-12-14). Reword it string-only (e.g.
"(M4.6 then; a string payload is M8 since record 0075)"), no line added or removed, and check line 4 against the
same rule.

## 1. What record 0075 changed against your list

- **Item 1's exception (F1, new):** in a loop invariant or a `check`, a two-class `cerastes_forall` whose later
  class is a character (or `short`) element read under C's integer promotion is accepted (the conversion keeps the
  value and has no row). Add to your list: the copy-loop invariant over two `char` ranges (and `unsigned char`,
  `signed char`) in a loop that copies, verified; its twin (the loop stores a wrong byte: the invariant fails at its
  row); the same in a `check`; and a pin that keeps the refusal: a later class's read under a narrowing or
  sign-changing conversion (`(unsigned char)b[k]` of a plain `char` range? say what C's conversion there is) or a
  unary minus, refused with today's text "a computation over the read of a class other than the first". The
  minimal pairs are in `build/m4.6/s1/p93/f/min/` (`m_int_char.c`, `t_char.c`, …).
- **Item 2:** the too-long initializer (`char s[2] = "abc";`, C only) is a pin: refused at its line by the front
  end (EDG #1828 made an error; `expect:` the front-end error tag your harness uses for a `--diag_error`, at that
  line). A `char` array from a byte of 128 or more (`"\xff"`): plain `char` and `signed char` hold -1, `unsigned
  char` 255; one positive and one twin that assumes the other reading. The no-terminator case keeps its must-fail
  twin N35. Wide, `char16_t`, `char32_t` and C++ `u8` initializers: pins naming M8.

## 2. Write, then run

Write the files (both modes as the harness runs them; C++20 only where a form is C++; `char s[3] = "abc"` C only).
Run the first four (P18, P01, P09, P16 of your list) once the orchestrator names the build (frozen Part A
binaries: `build/m4.6/s1/frozen/a/`; the orchestrator tells you when), then the rest, each file once, timed
(`run_tests.py` with your share, `-j 5`). An `expect:` line of a new test may be corrected after its first run only
with the reason in its header (question 160), each listed in your report. A form of item 1 that does not verify is a
finding: report it at once, do not work around it. Then `viper_mutate.py` on the new must-fail tests in a background
lane with its own `--vpr-dir` (each new check row killed; report survivors). Report as `test-mutator-report-3.md`:
outcome first; each file with its result and time; every corrected `expect:` line with its reason; the mutation
result.
