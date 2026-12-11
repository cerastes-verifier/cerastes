# test-mutator (a fresh instance), M4.5f3 session 2: Part B's tests (sequences over predicates)

Read first: `build/m4.5f3/s2/briefings/common.md` (rules for every agent; **your share: 5 verifier runs**; one
`run_tests.py` runner in the session at a time: **ask the orchestrator before each run**); session 1's
`internal/pending/m4.5f3/s1/briefings/test-mutator-1.md` (your role, files and test conventions) and
`internal/pending/m4.5f3/s1/state/test-mutator-state.md` (its rules: the generator under `build/m4.5f3/s1/test-mutator/gen/`
is never re-run, files are edited by hand); `tests/README.md` (the grammar of `expect:`, `mode:`, `twin:`,
`Pins:`, `Pre-registered` lines); **record 0074** (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`) items 3,
4, 6, 8 to 10; the plan's §1 ("Form built" / "Not built") and §4 (Part B; Part P comes after, with a fresh instance);
`internal/pending/m4.5f3/planning/ports.md` §1.1 (`reverse.c`), §1.2 (`sum_full.c`) and §2.2 (the `sum.c` port: how
VeriFast's value parameters became getters and entry values); `internal/pending/m4.5f3/planning/spike-seq.md`;
`internal/pending/m4.5f3/planning/syntax.md` §4 and its probe files under `planning/spikes/syntax/` (`cand_b.c`: the
candidate C of both ports; `rev_reader.c`: `stack_reverse` with integer getters); the existing ports
`tests/memory/verifast/sum.c` and `stack.c` (integer getters: the style to follow); S60's fixtures
`tests/viper-smoke/memory/s60_b_*`, `s60_c_*`, `s60_e_*` (the Viper the encoder will write; their twins name the
failures to reproduce in C).

**Your files:** `tests/` (new files only, but F3's retired pin), `build/m4.5f3/s2/test-mutator/`. Role name
`test-mutator`: reports `build/m4.5f3/s2/test-mutator-report-<k>.md`, state `build/m4.5f3/s2/test-mutator-state.md`
(new; start it now). **Do not create or delete anything under `tests/` until the orchestrator's message that the
session's baseline is in** (`build/m4.5f3/s2/base/`); draft under `build/m4.5f3/s2/test-mutator/drafts/` meanwhile.

## The work, in this order

1. **The three whole functions first** (the ports' consumers, run on the first frozen Part B build before the rest
   is written: a refusal or a false alarm there is a finding for the same day): `stack_reverse` (`reverse.c`),
   `nodes_get_sum` and `stack_pop` (`sum_full.c`), each whole with its predicate `nodes`/`stack`, the getters
   `node_values(n)`/`stack_values(s)` of type `cerastes_seq(int)`, and the `pure` functions `seq_reverse` and
   `seq_sum` it needs (`seq_sum` written total, its length guard inside, no `requires`: S60 (b)), as
   `tests/memory/pred_seq_stack_reverse.c`, `pred_seq_nodes_get_sum.c`, `pred_seq_stack_pop.c` (`verified`, C23 and
   C++20 where the reader accepts both, `native-ok`), each with a must-fail twin in `tests/memory/negative/` that
   fails for one cause at one line. Pre-register every expectation before any run (a `// Pre-registered from record
   0074 (Part B), before any run:` line).
2. **About 47 more** (`tests/memory/pred_seq_*.c`, twins and pins in `tests/memory/negative/pred_seq_*.c`): getters
   with and without recursion (a value clause with `cerastes_seq_len(g(p->m))` against an integer, `==`/`!=` of
   sequence expressions); push, pop and peek contracts over entry values (`cerastes_old_value(stack_values(s))`, under
   `_at`, `_drop`, `_concat`, as an argument of `seq_sum`), each with a twin; loops that consume a list under a
   sequence invariant; the length measure `cerastes_seq_len(g(v))` on a loop and on a function, each with a twin
   that does not descend (`termination`); **item 10**: two empty lists in one loop invariant (verifies), the twins of
   S60 (c) in C (the two named instances the same non-null node: `permission` at the pair row's line; one instance held
   where two null ones are named: `permission` at the counted row's line; a `CERASTES_CHECK(0)` right after the loop
   head to show the entry rows are not vacuous), and a pin of two null instances at a call (the strict row stays,
   home M8: pinned as it behaves); one pin per refusal the edg-backend adds (the orchestrator relays their tags and
   messages) and per Part B form §1 sends to M8 (`_at`, `_take`, `_drop` in a value clause; a getter or sequence over
   a predicate cerastes writes; a getter with a sequence parameter).
3. **F3:** `tests/memory/negative/pred_loop_pair_two_nulls.c` is retired: delete it in the working tree with `rm`
   (never `git rm`; the orchestrator stages it at Commit 2) only when the orchestrator says (after the baseline), and
   name the new tests that replace it. Never edit an existing test's `expect:` line; the other F3 files
   (`pred_loop_pair.c`, `pred_loop_pair_alias.c`, `pred_loop_pair_back_edge.c`,
   `pred_loop_back_edge_two_chunks_dropped.c`) keep theirs.
4. **The runs** (each when the orchestrator names the frozen build): one `run_tests.py -j 5`, timed, `date -u`, over
   the files named; mismatches classified (a test mistake: corrected by hand with the reason in the header (question
   160), listed, rerun alone once; a tool finding: reported, never fixed by changing an expectation).
5. **Later (the orchestrator says when):** `scripts/viper_mutate.py` on Part B's new must-fail twins, in a background
   lane with its own `--vpr-dir build/m4.5f3/s2/test-mutator/mut/`, at most 5 workers, plus the boundary check by hand
   for each new row (`internal/notes/process.md`: weaken each row's bound by one in a twin's kept Viper, with a twin
   one past each bound).

Write the test list with each file's expectation and reason to `build/m4.5f3/s2/test-mutator/part-b-tests.md` first,
and report it (report 1) before the first run.
