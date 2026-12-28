# test-mutator-4 report 2 (S18 session 1: the widened rule (D) and step 4 on h2g), 2026-12-27

W = `.claude/worktrees/s18`, S = `W/build/s18/s1`. [R] = output or code of this session. Counsel calls: none.

## Outcome
- [R] **Every H2 test is exact on `frozen/h2g`: 0 differ, no expect line to correct.** 105 test files of
  `tests/memory` (`test-mutator-4/h2-tests.list`), both modes, one run at a time: 74 refused runs (no-prover hook),
  each exactly its tag, line and ONE error per expect line; 92 other runs (Silicon), as expected
  (`test-mutator-4/out/h2g/cmp.txt`, copy of the binary `bin/h2g`, sha256 first 16: 346441317a7e7027).
- [R] The two pins added after that run, and the changed positive with its twin: exact on h2g and on the base
  (`test-mutator-4/out/order/`). So 107 test files now.
- [R] **The two-header tests of report 1 keep line 9** (the definition), one error each.
- [R] `b` halves on h2g (`out/h2g/pairs.txt`): 52 runs refused with one error; 8 accepted (reach the prover): the three
  `noreturn` ones as before, and the `b` files of `redeclared_enumeration`, `_in_header`, `_pointer`, `_variable`,
  `_headers_disagree`, which declare only the header's type.

## Added (all in `tests/memory`; `test-mutator-4/landing-h2g.txt`, plus the changed own files)
| test | expect | on base |
|---|---|---|
| `negative/own_text_redeclared_headers_disagree.c` (hh's `c.c`: the enum header first) | rejected, L8: the `#include` of the second header | verifies; `b` too; linked exit 3 (gcc, clang, plain and ASan+UBSan) |
| `negative/own_text_redeclared_headers_disagree_variable.c` (beyond the list: (D) now covers variables) | rejected, L7: the second `#include` | verifies; a pin, no pair |
| `negative/own_text_redeclared_header_twice.c` (beyond the list: one header declares twice, the `.c` file nothing) | rejected, L6: the `#include` | verifies; a pin, no pair |
| `own_text_redeclared_two_headers.c` (same prototype in two headers; `extern int t[]` in one, `t[2]` in the other) + `_wrong` (precondition) | verified, both modes, native-ok | verifies |
| `own_text_redeclared_nodiscard.c` (`[[nodiscard]]`, `warn_unused_result` on the header only) + `_wrong` | verified, both modes, native-ok | verifies |
| `own_text_redeclared_constexpr.cpp` (`extern const int` / `constexpr int`) + `_wrong` | verified, c++20, native-ok | verifies |
| `own_text_unnamed_parameter_typedef.c` (with a header: `typedef void fn(struct s);`) + `_wrong` | verified, both modes, native-ok | verifies |

## Notes
- [R] A header's `extern` variable declared by two headers and defined nowhere is refused on the base (M8), even unused:
  the variable pin therefore defines it (`unsigned`, the later header's type). h2g gives one error there, not two.
- [R] No existing test's `expect:` line changed (`git diff tests/memory`: the two tests of 1730, as before).
  `--check-headers tests/memory tests/annotations`: 10556 of 10556 (run before the variable pin's definition was added;
  `tests/memory` alone after it: 9412 of 9412).

## Not run
The harness (`run_tests.py`: waits for your word that `build/cerastes` is final), `run_contracts.py`, `check.sh`,
`check_doc_examples.py`.
