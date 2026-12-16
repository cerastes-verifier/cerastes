# test-mutator, M4.6 session 2: Part A's tests (record 0075 items 1 and 2)

Read first: `build/m4.6/s2/briefings/common.md` (the rules for every agent; session 1's inputs are under
`internal/pending/m4.6/s1/`); your predecessor's state file `internal/pending/m4.6/s1/test-mutator-state.md` (read
only: start your own `build/m4.6/s2/test-mutator-state.md`); **record 0075**
(`internal/decisions/0075-chars-and-strings.md`: items 1 and 2 closely, "Not built"); your list
`internal/pending/m4.6/s1/part-a-tests.md` (54 files: 20 positives, 29 twins, 5 pins; its REVISED line wins over its
first draft); the saved briefing of this same work `internal/pending/m4.6/s1/briefings/test-mutator-2.md` (its §1 and
§2 stand as written, **except its §0, which is done**: Commit R is committed; its paths, report number and build
names are replaced by this file); the test-mutator reports 1 and 2 of session 1 only where your list cites them
(the Flips' lists, decisions U1 to U5). Record 0075 wins over the plan and the list. **Your files:** `tests/`, the
doc examples, the harness and its tables, `scripts/viper_mutate.py`. **Machine share: 5 verifier runs.** You hold
the session's one `run_tests.py` runner for Part A. Role name for report and state files: `test-mutator`.

## 1. What is added to your list

- **Item 1's exception (F1)** as the saved briefing's §1 says: the copy-loop invariant over two character ranges
  (`char`, `signed char`, `unsigned char`) verified; its twin (the loop stores a wrong byte: the invariant fails at
  its row); the same in a `check`; a pin that keeps the refusal (a later class's read under a narrowing or
  sign-changing conversion, or a unary minus: today's text "a computation over the read of a class other than the
  first"; say which C conversion your pin's spelling makes).
- **Item 2's additions** as the saved briefing's §1 says: the too-long pin (`char s[2] = "abc";`, C only, refused at
  its line); a `"\xff"` positive with a twin assuming the other reading; wide, `char16_t`, `char32_t` and C++ `u8`
  initializer pins naming M8 (and say what C23's `u8"abc"` into a `char` array does once the edg-backend's change is
  in: its report says what it chose).
- **Four pins from Commit R's audit** (`internal/pending/m4.6/s1/auditor-report-1.md`; `internal/notes/m4.6.md`,
  "Session 1", the last bullet), each with today's refusal at its line: `const char *g = "glob";` at file scope (Part
  C flips it later); `(const int *)malloc(sizeof(int))` (S15); an array compound literal from a string literal
  `(char[]){"abc"}` (M8); `__func__` read as a value by the program (M8; today's text is "an element of "?", which is
  not an array local of this function": pin it as it is).
- `tests/memory/negative/array_reject_string_array.c` is F2's flip: **delete it with `rm`** (never `git rm`) once the
  edg-backend's change is in and the positive that replaces it verifies; say which positive covers its form.

## 2. Write, then run

Write the files now (the harness's modes; C++20 only where a form is C++; C-only cases marked). **Wait for the
orchestrator's message naming the frozen binaries** (`build/m4.6/s2/frozen/a/`) before any run; then run the first
four (P18, P01, P09, P16 of your list), then the rest, each file once, timed (`run_tests.py` with your share, `-j 5`,
pointing at the frozen binaries the way your predecessor's notes or `run_tests.py --help` say). An `expect:` line of
a new test may be corrected after its first run only with the reason in its header (question 160), each listed in
your report. A form of item 1 that does not verify is a finding: report it at once, do not work around it. Then
`run_tests.py --check-headers`, and `viper_mutate.py` on the new must-fail tests in a background lane with its own
`--vpr-dir` under `build/m4.6/s2/test-mutator/` (each new check row killed; report survivors), within your share.
Report as `build/m4.6/s2/test-mutator-report-1.md`: outcome first; each file with its result and time; every
corrected `expect:` line with its reason; the mutation result; the final file count against the list's 54 + the
additions.
