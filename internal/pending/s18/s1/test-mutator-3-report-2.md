# test-mutator-3 report 2 (S18 session 1: step 4 on h2c, the `_Noreturn` tests, the landing list), 2026-12-27

W = `.claude/worktrees/s18`, S = `W/build/s18/s1`. [R] = output of this session. Counsel calls: none.

## Outcome
**All memory drafts are exact on h2c: no expect line to correct.** [R] A copy of `frozen/h2c` in
`test-mutator-2/bin/h2c/` (sha256 of `cerastes`, first 16: 5b733bebebba308a), one run at a time
(`test-mutator-2/out/h2c/{rej,prv}.json`):
- 30 rejected files, 50 runs, no-prover hook: each exactly its tag, line and number.
- 30 verified and `error` files, 50 runs, Silicon: each as expected.
Nothing is copied into `tests/memory` (waiting for your word that Commit 1 is cut).

## `_Noreturn` (generator `gen2.py`)
| draft | expect | on base | on h2c |
|---|---|---|---|
| `negative/own_text_noreturn_added.c` | rejected, L8, the added declaration | verified | refused |
| its `b` half (the definition, returns) | | verified | accepted (hook) |
| `own_text_noreturn_written.c` (the header writes it) | verified, native-ok | | verified |
| `negative/own_text_noreturn_written_wrong.c` (`x < -1` for `x < 0`) | error postcondition, L21 | | the same |
- c23 only (`c-only`: `_Noreturn` is C's keyword). Headers `own_text_noreturn_{added,written}.h`.
- [R] Linked with its `b`: gcc, exit 139 (segmentation fault); clang `-fsanitize=unreachable`: "execution reached an
  unreachable program point" at the `.c` file's line 12, exit 1.

## Other
- [R] The `b` halves on h2c (hook): 36 runs refused with one error each, 1 accepted (the `_Noreturn` definition file).
- [R] The page's two structure examples on h2c: `structure_in_c_file_rejected.c` refused at L8,
  `structure_in_private_header.c` verified, gcc and clang clean. **Both already stand in
  `doc/modules/ROOT/examples/verifying/`** (file time 12:07:59 local, not my copy), byte for byte my `page/b` ones, so
  nothing is left to copy there. They include `tests/memory/headers/own_text_structure_private{,_def}.h`, which exist
  only after the landing: they must be in the same commit. `check_doc_examples.py`: 0 problems.

## Landing list (103 files): `S/test-mutator-2/landing-commit2.txt` (source and destination per line)
- 99 new: `test-mutator-2/drafts/tests/memory/` (29 rejected, 14 `error` twins, 14 positives, 42 headers).
- 4 from `test-mutator/drafts/tests/memory/`:
  - `contract_incomplete_in_header.c` and `negative/contract_incomplete_in_header_requires.c` **replace existing
    tests**: [R] `diff` shows lines 9 to 11 only (the structure moves into the private header); no `expect:` line changes.
  - `headers/incomplete_widget_private.h` (new).
  - `negative/contract_incomplete_in_header_defined_here.c` (new: question 1730's old form; beyond the files your
    message names; drop its line if you do not want it).
  - `headers/incomplete_widget_contract.h` is NOT listed (identical to the tree's).
- [R] Rehearsed in a scratch tree (`test-mutator-2/fake`): `--check-headers` of `tests/memory` and
  `tests/annotations` 10509 of 10509 ok, 0 orphans; every listed `native-ok` file compiles with `-Wall -Wextra -Werror`
  (gcc and clang, or g++ and clang++, by mode).

## Not run
The harness (`run_tests.py`) on the memory drafts: it would rewrite `build/vpr`; run it after the landing.
`run_contracts.py`, `check.sh`.
