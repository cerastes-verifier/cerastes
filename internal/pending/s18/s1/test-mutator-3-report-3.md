# test-mutator-3 report 3 (S18 session 1: the Re-read H2-R tests, h2d, the landing in tests/memory), 2026-12-27

W = `.claude/worktrees/s18`, S = `W/build/s18/s1`. [R] = output of this session. Counsel calls: none.

## Outcome
- **All memory drafts are exact on h2d: no expect line to correct.** [R] A copy of `frozen/h2d`
  (`test-mutator-2/bin/h2d/`, sha256 first 16: 39971471423e7cfe), one run at a time (`test-mutator-2/out/h2d/`):
  36 rejected files, 57 runs (no-prover hook); 32 verified and `error` files, 54 runs (Silicon): 0 differ.
- **Copied into `tests/memory`** (the list `test-mutator-2/landing-commit2.txt`, 118 files: 116 new, 2 changed).
  [R] byte for byte the drafts; `--check-headers tests/memory tests/annotations` 10517 of 10517 ok, 0 orphans;
  `git diff` of the 2 changed tests (question 1730) has no `expect:` line; no other test file is touched.
- [R] The page's two structure examples, in place, on h2d: rejected at L8; verified. `check_doc_examples.py`: 0 problems.

## New drafts (`gen2.py`), each rejected one verified on the base
| `negative/own_text_*` | expect (the definition or the `noreturn` declaration) | modes | `b` | linked, plain / ASan |
|---|---|---|---|---|
| `structure_noreturn_param` (`_Noreturn`) | L8 | c23 | verified | exit 1 / 1 (the proved `check` is false) |
| `structure_noreturn_typedef` (GNU attribute) | L8 | both | verified | 1 / 1 |
| `structure_noreturn_class.cpp` (`[[noreturn]]`) | L8 | c++20 | verified | 1 / 1 |
| `structure_noreturn_member` | L9 | c23 | verified | **0 / 0: no wrong program** |
| `noreturn_no_contract` | L8 | c23 | verified | 139 / 1 (stack-overflow) |
| `noreturn_own_definition` | L9 | c23 | verified | 134 (abort) / 134: **`b` proved nothing false** |
- `noreturn_member`: the callee cannot read the member without an atom, which the by-value rule refused already, so
  no linked program goes wrong; the test pins that the function type is reached. `noreturn_own_definition` is the
  auditor's R3 form (the header has the contract): refused, no pair in that direction.
- Must-verify `structure_by_value_header` (a header's function without a contract takes by value a structure the
  header defines; both modes, native-ok) with its `error` twin `_wrong` (check, L16). [R] base and h2d.
- [R] The `b` halves on h2d: 41 runs refused with one error; 3 accepted (the `b` files of the three function
  `noreturn` tests, which declare nothing of their own).

## Not run
`run_tests.py` on `tests/memory` (it rewrites `build/vpr`, and your comparison runs): so the harness's own native-ok
of the memory positives has not run (compiled by hand with `-Wall -Wextra -Werror` in report 2 and for the new one).
`check.sh`, `run_contracts.py`.
