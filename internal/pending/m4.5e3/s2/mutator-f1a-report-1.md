# mutator-f1a report 1: Part F1a's tests on the built tree

W = the worktree m4.5e3; S = W/build/m4.5e3/s2. Paths below are under W/tests/memory/ unless they start with `doc/`.

## Result
Timed pass on W's build (gates open), 30 files (27 under tests/memory named forall_struct_*, the two doc examples,
`negative/forall_reject_member_array_code.c`), both modes, `-j 3`: **104 passed, 0 failed** (S/mutator-f1a/run2.log).
No must-fail verified. Slowest verify run 11.9 s (`forall_struct_member_wrong.c` c23): nothing goes to tests/long.
`run_tests.py --check-headers`: 14915 of 14915. Every must-fail row and note was printed and read (S/mutator-f1a/rows/):
each is the row meant, and only that.

## Changes (no expect line of an existing test touched)
- Point 1: `negative/forall_struct_reject_forms.c`, `step` is now the sum form. L39 now prints the limit's text.
- Your three rulings:
  - `forall_struct_facts.c` `same_block` divides under a second clause over `p` (`x_div`). Its twin in `facts_wrong.c`
    (`two_blocks`, L49) likewise; no expect line moved.
  - `forall_struct_two_leaves.c`: `caller_eight` dropped (header says why); the file now runs in 9.2 to 9.9 s.
  - `negative/forall_struct_types_unframed.c`: `(void)p;` removed; L25 unchanged.
- **My own addition, not asked for:** no test in facts / facts_wrong exercised fact (d) over a leaf (il-analyst-l,
  il-analyst-l2). `keep_y` and `keep_x_only` now ensure a quantified clause (`y_div`). The emitted `keep_y__wf` has
  `hvq_..._m1_post(..) == hvq_..._m1_pre(..)`. The twin now writes `p->y = 0` and still fails at L42.
- Point 4: the limit was not pinned. New `negative/forall_struct_post_read_false_alarm.c`
  (`division-by-zero @ L21`, registered before its first run) and `old_first` in `forall_struct_old.c` (the way out,
  verifies). This makes 27 new files under tests/memory, one over the predecessor's cap of 26.
- `negative/forall_struct_reject_values.c` header only: says what L76 and L113 really pin (below).

## Refusal pins: tag, line, printed text (read in c23 and c++20, same in both)
| File | Line | Tag | Printed text (short) | Is it the form's? |
|---|---|---|---|---|
| reject_code | 22, 30 | unsupported_expression | a member read ... in a loop invariant or a `check` | yes |
| reject_forms | 27 | unsupported_annotation | an element of an array member in the function of a quantifier | yes |
| reject_forms | 39 | unsupported_annotation | reads 3 members of `p[i]`, 3 of `p[i + 1]`: at most 8 combinations | yes (after point 1) |
| reject_marked | 22, 29, 37 | unsupported_annotation | a pre/postcondition that reads `p[i]`, which must_init / ref_to_uninit on `p` says may hold no value | yes (names `p[i]`, not `p[i].x`) |
| reject_values | 28 | unsupported_expression | the address of an element, `&p[e]` | yes |
| reject_values | 40 | unsupported_expression | taking an address in a contract, an invariant or a measure | yes (general address text) |
| reject_values | 52 | unsupported_expression | pointer arithmetic, `p + i` | yes |
| reject_values | 64 | unsupported_annotation | a place reached through a pointer read from an element | yes |
| reject_values | 76 | unsupported_annotation | a member of a call or a temporary in a contract | the `?:` temporary's rule, see below |
| reject_values | 93 | forall_function | ... structure with an `owning` or `ref_to_uninit` member | yes |
| reject_values | 105 | pure_function | "x_pos" cannot be read as a pure function: a parameter is not ... | yes |
| reject_values | 113 | pure_function | "own_contract" cannot be read as a pure function: a parameter ... | the parameter rule, see below |
| reject_member_array_code | 23, 35 | unsupported_annotation | an argument of a quantifier of the array member `s.a` | yes |

- L76: the checker's own text ("a whole structure read as a value in the body of a quantifier", check.cpp) was reached by
  no source form I tried: by value to a pure function (`unsupported_declaration` / `call_in_annotation`), comma
  (`unsupported_expression`), `?:` (the L76 text). The self-test holds it.
- L113: a pure function with a structure pointer parameter is refused for the parameter, with or without a quantifier.

## Runs
- run1 was stopped by me after about 5 minutes (my own runner's PIDs only): `two_leaves` was going to time out on
  `caller_eight`. Up to there the only failure was `forall_struct_facts.c` L54, ruling 1.
- Also: two probe runs (S/mutator-f1a/probe/), and one pass of the must-fail files with `-P 3` for the row texts.
- No process of mine is left. Counsel calls: none.

## Owed
Point 5: the page's sentences when you send them; the mutation lane on the new must-fail tests after the commit, on your word.
