# test-mutator-c report 4: the Audit 841 drafts, and all of Q841 on frozen/q841c

Outcome: all 42 drafts pass as written; no expected line needed correcting. In S/tmc-841 (build repointed at q841c, SHA256SUMS OK): `run_tests.py -v -j 4` 107 passed, 0 failed, native-ok clang 14, GCC 14 [R, S/test-mutator-c/q841c.log].
Lint (W/scripts/lint_viper.py, working tree's, --jobs 1) over the kept Viper: 26 files clean [R].
Vacuity: `CERASTES_CHECK(1 == 2)` at the end of every function with a body of all 7 positives, both modes: each fails as `error check` at exactly its line, nothing else [R, S/test-mutator-c/run841c.out].
Refusals: each message names the intended object [R, same file].
S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s8. Drafts: S/test-mutator/Q841 (generator S/test-mutator-c/gen841.py; rerun: S/test-mutator-c/run841c.sh).

## CORRECTION to report 2 (and its hand-back)
The `--check-headers` result given there did not read the drafts: I ran it with a relative path from the main worktree's directory, so it checked W/tests/memory. Run now from inside tmc-841 with all 42 drafts: 8373 of 8373 headers ok; a planted dangling `twin:` is caught [R, S/test-mutator-c/headers.sh]. The runs of reports 3 and 4 were unaffected (runtests.sh runs inside the checkout).

## New since report 3 (14)
- Verified: predicate (+ predicate_wrong), pure_constants (+ pure_constants_wrong).
- Rejected: unnamed_type, namespace_type (B1); inline_predicate, inline_getter (B2); spec_callee, spec_constant, default_argument (B3); owning_count (B5, c23 only); element_above, array_bound (should-fix 4).
- On the OLD build q841b the eight B1/B2/B3/B5 rejected drafts were accepted by the front end (each reproduces its hole); element_above and array_bound were refused there already [R, S/test-mutator-c/front-q841b.txt].
- element_above is the audit's a.c form (the function has a body): the bodiless form is refused by an older rule and pinned nothing.

## Table (files static_header_<name>; `h:` = its header under headers/; rej = rejected cerastes-unsupported_annotation; seconds c23/c++20 or the one mode, 4 at a time)
| name | expectation | s |
|---|---|---|
| `constants.c` | verified | 4.7/4.8 |
| `extern.c` | verified | 4.2/4.5 |
| `inline.c` | verified | 4.1/4.2 |
| `own_macro_argument.c` | verified | 3.9/4.0 |
| `own_tick.c` | verified | 4.8/4.9 |
| `predicate.c` | verified | 4.5/4.7 |
| `pure_constants.c` | verified | 3.3/3.5 |
| `address.c` | rej h:L7 | 0.1/0.1 |
| `array_bound.c` | rej h:L5 | 0.1/0.1 |
| `command_line.c` | rej L13 | 0.1/0.1 |
| `const_functions.c` | rej h:L19 | 0.1/0.1 |
| `constant_above.c` | rej h:L5 | 0.1/0.1 |
| `constant_above_const.c` | rej h:L5 | 0.1/0.2 |
| `constants_wrong.c` | error check @ L16 | 4.6/4.8 |
| `declared_above.c` | rej h:L5 | 0.1/0.1 |
| `default_argument.cpp` | rej h:L4 | 0.1 |
| `definition.c` | rej h:L7 | 0.1/0.1 |
| `element_above.c` | rej h:L5 | 0.1/0.1 |
| `extern_wrong.c` | error check @ L24 | 4.2/4.3 |
| `function.c` | rej h:L12 | 0.1/0.1 |
| `function_type.c` | rej h:L17 | 0.1/0.1 |
| `inline_function.cpp` | rej h:L7 | 0.1 |
| `inline_getter.cpp` | rej h:L22 | 0.2 |
| `inline_predicate.cpp` | rej h:L16 | 0.2 |
| `inline_wrong.c` | error check @ L12 | 3.9/4.0 |
| `macro.c` | rej h:L4 | 0.1/0.1 |
| `named_by_macro.c` | rej L7 | 0.1/0.1 |
| `named_here.c` | rej L12 | 0.1/0.1 |
| `namespace_type.cpp` | rej h:L10; rej h:L11 | 0.1 |
| `own_tick_wrong.c` | error postcondition @ L20 | 4.6/4.8 |
| `owning_count.c` | rej h:L4 | 0.1 |
| `predicate_wrong.c` | error check @ L23 | 4.5/4.5 |
| `pure_constants_wrong.c` | error check @ L11 | 3.6/3.6 |
| `redeclared.c` | rej h:L8 | 0.1/0.1 |
| `redeclared_variable.c` | rej h:L7 | 0.1 |
| `sizeof_type.c` | rej h:L5 | 0.1/0.1 |
| `spec_callee.c` | rej h:L6 | 0.1/0.1 |
| `spec_constant.c` | rej h:L6 | 0.1/0.1 |
| `spec_function.c` | rej h:L7 | 0.1/0.1 |
| `unnamed_namespace.cpp` | rej h:L9 | 0.1 |
| `unnamed_type.cpp` | rej h:L7; rej h:L8 | 0.1 |
| `variable.c` | rej h:L7; rej h:L8 | 0.1/0.1 |

## Gaps: branches of the completed rule with no must-fail draft (read from the record and briefing, not measured)
1. B1 at depth: only a variable whose OWN type is unnamed or in an unnamed namespace. A walk that looks at the top type only would pass all drafts (audit's `s8/u_array`, `s6/anon_type_ptr`).
2. B1 for a function whose parameter's type has no linkage (`s7/anon_type_cb`, clang only).
3. A default argument that names something (a header's default naming a `static`); only the file-added literal default is drafted.
I can draft them if wanted. B4, B6, B7 are not built and have no draft.

## Left behind
S/tmc-841 (registered worktree; holds the drafts, probes removed). No process of mine is left (a `regen_vpr.py` run on q841c was going: not mine). Not run: check.sh, the other lints, mutation.
