# Part N: the harness's change (by reading only; written before record 0088 is filed, nothing in scripts/ touched)

Draft item 2a/2c. Line numbers of `scripts/run_tests.py` at `6a648313a2`.

## The header line
`// expect: internal-note @ L<n>` and `// expect: internal-note @ <file>:L<n>` (the `_AT` form of `error`, `run_tests.py` 447).

- New regex beside `_ERROR_RE` (448): `_INTERNAL_NOTE_RE = re.compile(r"^internal-note" + _AT)`; `_AT`'s `file` goes through `header_file`.
- `Expectation` (361): new field `internal_notes: list[tuple[str | None, int]]`, default empty.
- `parse_header` (560 ff., the loop over `expects`): the line adds no kind (like `native-ok`); after the loop, rules:
  - only with `kind == "error"` (so it needs at least one `error` line): else `HeaderError("`expect: internal-note` stands only beside `expect: error` lines")`;
  - not in `.vpr` (no driver runs there): `HeaderError`;
  - `_SOLE_KINDS`' count `len(expects) - native_ok - len(diags) != 1` must also subtract the notes (else a note beside `verified` gets the wrong message; it is refused anyway);
  - duplicates are a multiset: two lines `@ L12` mean two notes at line 12 (the driver prints two notes there when two internal rows of one line have different messages; identical notes once).
- The combination with `frontend-warning` lines stays.

## The driver's output (`parse_verify_output`, 2085)
`_VERIFY_DIAG_RE` matches the note today and a `note` after an error is dropped. New, before the generic note branch:

- `_INTERNAL_NOTE_LINE_RE`: the whole stripped-of-newline line
  `^(?P<file>.+?):(?P<line>\d+): note: an internal check of cerastes failed as well: (?P<message>.+) \(mend the errors of this function first; a note that stays without them is a bug in cerastes\)$`
  (the fixed text is the draft's; the driver's self-test and this regex must be changed together).
- A matched line is appended to `VerifyParse.internal_notes: list[tuple[str, int, str]]` (file, line, raw). It sets `after_error = False`: nothing may follow it as its note.
- A `note:` line whose text starts `an internal check of cerastes failed` but does not match the whole form is a problem (`a malformed internal note`): a changed text must not fall back to an ignored note.
- An `error:` line after an internal note is a problem (the notes come after the errors, draft 2a).
- The notes must be sorted by (printed path bytes, line, message) and none twice (the draft says "once each, sorted"); a duplicate or an unsorted pair is a problem.
- An internal note on stderr is already a problem (`_VERIFY_DIAG_RE` match on stderr).

## The comparison (`evaluate_verify`, 2164)
After `compare_errors` for `VERIFY_ERRORS`:

- multiset of expected `(file or test, line)` against `parsed.internal_notes` `(file, line)`, `same_file` for the file (as `compare_errors` does);
- unlisted: `an internal check of cerastes failed beside the errors and the header does not list it: <raw> (list it with `// expect: internal-note @ L<n>` only if the check is explained by the test's own error: record 0088 item 2c)`;
- missing: `the header expects an internal note at L<n>, which was not printed`;
- `VERIFY_OK` with a note: `exit status 0 with an internal note` (a note means status 1, draft 2b). Also covers `expect: verified` (no listed note is allowed there);
- `VERIFY_REJECTED` and status 3 are unchanged; a test that expects a note and gets status 3 fails by the existing line (the note is never read).
- `exp.kind == "error"` with status 1 and problems already set still reports the note problems (no early return).

`run_silicon` (3254, `.vpr` tests) and `evaluate_front_end_run`: nothing. `time_limit_failure`: status 3 only, nothing.

## The other readers (every script that imports the parser or reads status 1 or 3)
| Script | What it does today | What the change needs |
|---|---|---|
| `rejections.py` (runs rejected tests; `evaluate_verify_run`, 213) | `parse_verify_output` for status 0/1, records `<error:cat>` lines | `parse_verify_output` must accept the note (it does, by the new branch); nothing else: a rejection test with status 1 is a mismatch anyway |
| `viper_mutate.py` (`load_case` 1083, `expected_mapped` 1067, `map_errors` 217) | base run: Silicon on the kept `.vpr`; mapped reports must equal the `expect: error` lines, else the case is `invalid` | **needs a change (test-mutator-M's file):** a test with `internal-note` lines has a mapped `internal` row in its base run, so every such test is `invalid` and drops out of the mutation run silently-ish. `expected_mapped` should add `("internal", file or test, line)` per listed note (Counts, but `map_errors` makes one report per (category, file, line, message, note), so two notes of one line stay two). Then: do not offer an internal row as a `check-dropped` target because a note names its line (`check_rows(..., expected_lines)` picks rows by (file, line): an internal row on the noted line would be mutated; it is not a user row) |
| `mutate.py` (`status_of`, 2360) | status 1 = killed, 3 = tool failure | a mutant with a user error and an internal failure in one function moves from `tool failure` to `killed`; an internal failure alone stays 3. Not wrong (the mutant is reported), but the count of tool failures can fall: say so in the lane's table. No change needed |
| `run_contracts.py` (489, 500: `parse_header`) | reads the twin's header and the native binaries' status, not the driver's | nothing; the new field is ignored |
| `check_doc_examples.py` (881, 975, 1244, 1259, 1262) | `exp.errors` categories for the page rules | nothing; a doc example with a note would pass the lint, and `run_tests.py` checks it (DEFAULT_PATHS includes the examples) |
| `check_parts.py` | splits run_tests.py's runs by file | nothing |
| `regen_vpr.py` | runs with the stop hook before Silicon (status HOOK_STATUS) | nothing (the rule is off under a hook, 2b) |
| `lint_viper.py` (39322) | `rt.read_header` only to learn which files must keep Viper | nothing |
| `check.sh` | runs the tests | nothing |
| `viper_mutate.py`'s own self-tests / `test_mutate.py` | pin the functions above | whoever edits `expected_mapped` adds one |

## Self-tests to add (`scripts/test_run_tests.py`)
Header (`VerifyHeaderTests`, 14534):
1. `internal-note @ L3` beside `error` parses to `internal_notes == [(None, 3)]`; with `file:L<n>` too.
2. alone (no `error` line) -> HeaderError; beside `verified`, `rejected`, `golden`, `frontend-*` -> HeaderError; in `.vpr` -> HeaderError.
3. `internal-note` with no `@ L<n>`, `@ none`, `@ L0` -> HeaderError (cannot parse).
Parse (`ParseVerifyOutputTests`, 14862):
4. the note line after errors lands in `internal_notes` and not as a plain note; its text is fixed: a variant ("failed as well" changed, the trailing sentence missing) is a problem.
5. an error after a note is a problem; duplicated and unsorted notes are problems; a note on stderr is a problem.
Evaluate (`EvaluateVerifyTests`, 15067; `EvaluateVerifyTests.test_error_passes_with_exact_errors_and_notes` is the neighbour):
6. listed and printed -> passes; **printed and not listed -> fails** (the twin of the whole rule: weaken the comparison and this one must fail); listed and not printed -> fails; wrong line -> fails; two listed one printed -> fails.
7. status 0 with a note -> fails, for `verified` and for `error`.
8. status 3 with a note on stdout and a failure on stderr -> fails whatever is listed (existing rule, pinned).
Run (`VerifyRunTests`, 16244, the fake driver): 9. one end-to-end test: fake driver prints errors and a note, status 1, header lists it -> ok; without the line -> FAIL with the message.

## Open for the record's filing
- The harness compares by line only, not by the message of the internal row: a test can list a note and a later encoder change can swap one internal row for another on the same line without notice. A second form `internal-note: <message substring> @ L<n>` would close that; the draft says "by line". Orchestrator's call.
- The draft's "explained" needs a user error in the same FUNCTION; the harness cannot see the function, only the line. Wrong attribution (a note explained by an error of another function) is for the driver's self-test (edg-backend), not for this harness.
