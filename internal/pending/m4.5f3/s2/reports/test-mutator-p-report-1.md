# test-mutator #3 (Part P), report 1, 2026-12-10

**Outcome.** The two ports and 12 twins are written; nothing has been through Silicon (no go). Done and green: native
compile of both ports with gcc, g++, clang, clang++ (`-Wall -Wextra -Wpedantic -Werror -U__CERASTES__`, C23 and C++20)
[R: `build/m4.5f3/s2/test-mutator-p/native.sh`]; `python3 scripts/run_tests.py --check-headers` "8861 of 8861 headers ok,
0 orphan golden files" [R]; a no-Silicon front-end pass (`build/cerastes verify <f> --std=<m>
--cerastes_verify_selftest=silicon_timeout`, one file at a time, both modes, all 14 files): only the hook's message, no
diagnostic or warning [R]; every twin's expected (category, line) has a row in the emitted `.vpr.map` [R: awk over
`fe/tw/*.map`]. `main`'s two written steps and their `sq_in` rows emit exactly the terms of S60 (b)'s fixture (lines
542 to 545 of the emitted `sum_full` against the fixture's) [R]. The harness is unchanged (no self-test needed). No process
left running.

## Files (all new; no existing file touched)

Ports (`expect: verified`, `native-ok`, `mode: c23, c++20`, "Pre-registered from record 0074 (Part P), before any run",
Adaptation, Left out, Line map in the 8 header lines, as `verifast/sum.c`):
- `tests/memory/verifast/reverse.c` (VeriFast `reverse.c`, 170 lines [R: `grep -c ""`; `wc -l` says 169]): `nodes`/`stack`, getters
  `node_values`/`stack_values`, `seq_reverse`, create/push/pop/reverse/dispose/main; no length clause in `nodes`, no
  lemma.
- `tests/memory/verifast/sum_full.c` (141 lines [R]): as above with the clause `len(node_values(n->next)) < INT_MAX`,
  `seq_sum` total (long long, guarded `ensures`), `nodes_get_sum`, `stack_get_sum`, `main` with the two written steps.

Twins, in `tests/memory/negative/` (where the sibling ports' twins are: `sum_*`, `stack_*`, `popn_*`; there is no
`tests/memory/verifast/negative/`), each `twin:` its port, both modes, one cause:
| file | expect | cause |
|---|---|---|
| `reverse_invariant_swapped.c` | invariant-preserved @ L100 | `_concat` operands of the invariant swapped |
| `reverse_not_reversed.c` | postcondition @ L113 (closing brace of `stack_reverse`) | `ensures` claims the list unchanged |
| `reverse_push_wrong_value.c` | postcondition @ L70 (closing brace of `stack_push`) | body stores 0 for `value` |
| `reverse_dispose_nonempty.c` | check @ L121 (`CERASTES_CHECK(head == NULL)`) | `requires` without `== empty` |
| `reverse_measure_grows.c` | termination @ L101 | loop measure is the length of `m` (grows) |
| `reverse_main_wrong_check.c` | check @ L134 | `check(result1 == 10)` for 20 |
| `sum_full_main_no_steps.c` | check @ L140 (`sum == 30`) | both written steps removed |
| `sum_full_seq_sum_no_len_guard.c` | overflow @ L61 | body without `INT_MAX < len` |
| `sum_full_get_sum_wrong_add.c` | postcondition @ L77 (`return result;`) | `1 + tailSum` for `n->value + tailSum` |
| `sum_full_push_no_bound.c` | fold @ L103 | `requires` without `len < INT_MAX` |
| `sum_full_main_third_pop.c` | precondition @ L147 | third `stack_pop` on an empty stack |
| `sum_full_main_missing_pop.c` | precondition @ L147 (`stack_dispose(s)`) | second pop left out |
(The lines are the files' own; a `Pre-registered ... one error:` line in each header says what is expected and what is UNSURE.)

## Adaptations and expectations I am unsure of (the first run decides; a correction goes in the header, question 160)
1. **`stack_dispose` differs from S60 (b)'s fixture** (which has `unfold stack; unfold nodes(head); free(s)` only): the
   ports add `CERASTES_CHECK(head == NULL);` and `if (head != NULL) { abort(); }`. Reason [R]: with only
   `CERASTES_UNFOLD(nodes(head))` the local `head` draws `warning #550-D: variable "head" was set but never used` in C++20
   (a `(void)head;` cast does not count either; checked on three variants, scratch `fe/v1.c` to `v3.c`), and gcc/clang
   reject the unused variable natively since `CERASTES_UNFOLD` expands to nothing. The `if` alone would make the twin
   `reverse_dispose_nonempty` pass (abort ends the path), so the `check` carries the emptiness proof, the pattern of
   `verifast/stack.c`. UNSURE: that `head == NULL` follows from `stack_values(s) == empty` through the getter's
   `unfolding`. If it does not, the fixture's S60 (b) form would be the only one that verified, and the ports need
   another use of `head` (a finding then).
2. **`nodes_get_sum` as VeriFast has it** (`long long tailSum = nodes_get_sum(next); result = n->value + tailSum;`); Part B's
   file has `result = nodes_get_sum(next); result += n->value;`. Fallback to Part B's form if the first run shows an
   overflow row not provable.
3. **Written steps spelled `_concat(_of(10), _empty)` and `_concat(_of(20), _concat(_of(10), _empty))`**, not `_of(int, 20, 10)`:
   the reader folds `_of(..)` left as `sq_cat(sq_one(20), sq_one(10))` [R: encode.cpp:24935-24936], a different term from the
   one `stack_push`'s contract builds. The Adaptation says so.
4. **`reverse.c`: `main` has no written step** and checks `result1 == 20`, `result2 == 10` after two pushes through the
   contracts only (S60 (b)'s fixture has them after `stack_get_sum` and the steps): whether `sq_at`/`sq_drop` over the
   `sq_cat(sq_one(20), ...)` chain need no unfolding. Pre-registered as UNSURE (a).
5. **`values != ints_nil` is `0 < cerastes_seq_len(stack_values(s))`** (the fixture's form), not `!= cerastes_seq_empty(int)` (Part B's `pred_seq_neq.c`).
6. **The lemmas and the two lemma calls are "not needed"** (claim from S60 (a)/(c): the loop verified without them in
   hand-written Viper; this file's emission is not yet run). The header says the first run confirms or corrects.
7. **No length clause in `reverse.c`'s `nodes`** (VeriFast's lists are unbounded; the program converts no length), so
   `stack_push` has no bound there, as VeriFast's has none. `sum_full.c` has the clause and the bound (needed for the
   `long long` sums), documented.
8. Twin-specific UNSURE: `reverse_push_wrong_value.c` leaves `value` unused in the body (front end clean in both modes, [R]);
   `sum_full_seq_sum_no_len_guard.c` (category `overflow`, not also `postcondition`; the fixture twin `s60_b_seq_sum_no_guard_fail.vpr`
   fails at the addition row of the definition check, so I expect the same row); `reverse_measure_grows.c` (a measure over
   `m`, item 9, not refused); `reverse_main_wrong_check.c` and the two `main` twins (that Silicon carries on after a failed
   check/call so the other rows add no error).
9. Two twins duplicate Part B's in shape (`reverse_invariant_swapped` ~ `pred_seq_stack_reverse_swapped`, `reverse_not_reversed`
   ~ `pred_seq_stack_reverse_not_reversed`): they are the port's own twins in its own file; drop them if you prefer fewer runs.

## Findings for the orchestrator
- No form the ports need is missing from Part B: none is built or refused for the ports; no deviation to report.
- VeriFast file lengths: the survey's 169/140 are `wc -l`; the files have 170/141 lines (CRLF, last `}` without newline): the line maps use 170/141.
- C++20 front end: `warning #550-D` for a pointer local read only by a `(void)` cast or by annotation arguments (see 1); Part B met it for a member-access discard.
- Silicon mutation check (`scripts/viper_mutate.py` exists): **not run** (no go), so no survivor list. The rows the ports emit
  that are specific to sequences are covered as follows: the content `ensures` of push/pop/reverse (twins `reverse_push_wrong_value`,
  `reverse_not_reversed`, `sum_full_get_sum_wrong_add`), the invariant (`reverse_invariant_swapped`), the measures
  (`reverse_measure_grows`), the value-clause `fold` row (`sum_full_push_no_bound`), the `seq_sum` row (`sum_full_seq_sum_no_len_guard`),
  `stack_pop`'s `requires` at the call (`sum_full_main_third_pop`), `stack_dispose`'s (`sum_full_main_missing_pop`, `reverse_dispose_nonempty`),
  the written steps (`sum_full_main_no_steps`). Rows with no twin of mine: the element-range `sq_in` rows of the written steps and of
  `seq_reverse`'s arguments (Part A/B twins `seq_*`, `pred_seq_getter_*` cover the rule), the generic memory rows (permission, leak,
  null-dereference, lifetime) which the existing `sum_*`/`stack_*` twins cover.

## What the orchestrator needs to run these
14 files (2 ports + 12 twins), each in two modes = 28 verifier runs: `python3 scripts/run_tests.py -j <n>
tests/memory/verifast/reverse.c tests/memory/verifast/sum_full.c tests/memory/negative/reverse_*.c
tests/memory/negative/sum_full_*.c` on a build you name (my share is 5 runs; one runner at a time; another runner was
active on `build/m4.5f3/s2/b2` when I looked [R: `ps`]). Generators and emitted Viper: `build/m4.5f3/s2/test-mutator-p/`. State: `test-mutator-p-state.md`.
