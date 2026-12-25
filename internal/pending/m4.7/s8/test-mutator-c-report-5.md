# test-mutator-c report 5: the three gaps of report 4, on frozen/q841c

Outcome: all four drafts are refused by q841c at the drafted names and lines: no finding. `run_tests.py` on them in S/tmc-841: 4 passed, 0 failed [R, S/test-mutator-c/gaps.log]. `--check-headers` from inside tmc-841: 8377 of 8377, the planted bad `twin:` caught [R].
All C++20, `negative/static_header_<name>.cpp`, rejected cerastes-unsupported_annotation, lines of its header:

| name | lines | names | accepted by q841b? |
|---|---|---|---|
| array_of_unnamed | L7, L8 | slot | yes |
| pointer_to_namespace_type | L10, L11 | slot | yes |
| function_of_unnamed_type | L20 | tag | yes |
| default_names_static | L6 | slot | NO, refused there too |

- default_names_static does not pin the walk of default arguments that edg-backend-d added: a named default is copied into the call inside the contract (or body), where the walk of operands already sees it [I, from q841b's refusal at the same line]. It pins the behaviour, not the new branch. The literal default a `.cpp` adds (`default_argument`) stays the pin of the new branch.
- function_of_unnamed_type: g++-16 stops with an internal compiler error (segmentation fault) on it; clang++-21 compiles it [R]. A rejected test is not compiled natively by the runner.
- Q841 now: 46 tests (7 positives, 39 under negative/). The full run of report 4 covered 42; these 4 ran by themselves. No process left.
