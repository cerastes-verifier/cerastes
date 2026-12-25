# test-mutator-c report 2: Part 2, the drafts of question 841

Outcome: the drafts stand. S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s8. Drafts: S/test-mutator/Q841/tests/memory (25 tests: 5 verified, 4 error twins, 16 rejected; 19 headers under headers/), DELETE.txt empty. All named `static_header_*`. Generator: S/test-mutator-c/gen841.py (edit it, not the drafts).

## Checked (front end only; no Silicon ran; the rule's code did not exist: no edg-backend-c report or patch at 01:00Z)
- Every draft, each of its modes (47 runs), on frozen/cq3 with `--cerastes_verify_selftest=silicon_timeout`: accepted, no warning [R, S/test-mutator-c/front-cq3.txt]. So the new rule is the only thing that can refuse a rejected draft.
- Every draft compiles with gcc-16 and clang-21 (positives with -Wall -Wextra -Werror; negatives with -w) [R, same file].
- `run_tests.py --check-headers tests/memory` with the drafts overlaid in tmb-cq3: 8222 of 8222 headers ok [R, S/test-mutator-c/check-headers.log]. The copies are removed from tmb-cq3 again.
- NOT run: any verdict of a positive or of an error twin, and any rejection. Their lines and categories are predictions.

## Verified, each with its twin
| positive | pins | twin (negative/), expectation |
|---|---|---|
| extern | `extern` variable and function; contracts with and without a body | extern_wrong: error check @ L24 |
| inline | `static inline` with a body names the header's `static` | inline_wrong: error check @ L12 |
| constants | header's enumerator, `static const` scalar, `static const int[3]` | constants_wrong: error check @ L16 |
| own_tick | `.c`'s own `static` in a function type's and an exported function's contract | own_tick_wrong: error postcondition @ L20 |
| own_macro_argument | a header macro's ARGUMENT written in the `.c` is the `.c`'s text | twin-exempt (the rejected `macro` is the other side) |

## Rejected (all `cerastes-unsupported_annotation`; lines of headers/static_header_<name>.h unless `.c`)
| test | line | what only it, or it first, pins |
|---|---|---|
| variable (the reported case) | L7 and L8 | once per name and clause |
| address | L7 | `&slot` |
| function | L12 | `static inline` function |
| function_type | L17 | the function type's contract |
| redeclared | L8 | every declaration: a FUNCTION defined in the `.c` |
| redeclared_variable (c-only) | L7 | every declaration: a VARIABLE defined in the `.c` (other IL list) |
| declared_above | L5 | the mention's position, with every declaration in the `.c` |
| named_here | `.c` L12 | EXTRA: mention in the `.c`, declaration in the header: the only one a check of the mention alone would accept |
| macro | L4 (the `#define`) | `orig_seq`: seq is in the `.c` |
| named_by_macro | L5 | EXTRA: `seq` in the header, the text from the `.c`'s macro: the converse |
| command_line | `.c` L13 | EXTRA: `-D`, "a position that is not known" |
| definition | L7 | function with a body, external linkage (finding 2's shape) |
| const_functions | L19 | element of a `const` array of functions is counted |
| spec_function | L7 | specification function only declared in the header |
| unnamed_namespace.cpp | L9 | C++ internal linkage |
| inline_function.cpp | L7 | C++ `inline` |

## To settle on edg-backend-c's build (lines I could not know)
1. macro: I put the header's `#define` (L4), from `diag_position` preferring `orig_seq`. The encoder may report the expansion line in the `.c`.
2. named_by_macro: I put the header's clause (L5). `orig_seq` may make it the `.c`'s `#define WHICH_SLOT slot` (`.c` line 7 of the draft).
3. command_line: whether EDG gives a `-D` macro's body token an unknown position at all. The record says unknown counts as outside; if the token reads as written in the `.c`, the program is accepted and that is a question for you, not a line to change.

No process left. No tracked file edited.
