# test-mutator #3 (a fresh instance), M4.5f3 session 2: Part P, the ports `reverse.c` and `sum_full.c`

Read first: `build/m4.5f3/s2/briefings/common.md` (rules; **your share: 5 verifier runs**; one `run_tests.py` runner in
the session at a time: ask the orchestrator before each run); the role's briefing
`internal/pending/m4.5f3/s1/briefings/test-mutator-1.md` (files and conventions); the plan's §4, Part P
(`.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md`); record 0074 (`internal/decisions/0074-ghost-sequences-and-
ghost-code.md`), items 1 to 10 and the facts S60 (b) and (c); `internal/pending/m4.5f3/planning/ports.md` §1.1
(VeriFast's `reverse.c`, in full), §1.2 (`sum_full.c`, in full), §2 (how the sibling ports were done: value
parameters and binders become getters and entry values) and §2.2 (the full `sum.c` port); the existing ports
`tests/memory/verifast/sum.c`, `stack.c` and `popn.c` (the header format: `Adaptation:`, `Left out:`, `Line map`);
S60 (b)'s fixture `tests/viper-smoke/memory/s60_b_sum_full.vpr` (what `sum_full.c` must encode to: the guarded
`ensures` of `seq_sum`, `main`'s two written steps); Part B's tests that already verify the ports' functions:
`tests/memory/pred_seq_stack_reverse.c`, `pred_seq_nodes_get_sum.c`, `pred_seq_stack_pop.c` (and the rest of
`tests/memory/pred_seq_*.c`); the test-mutator's Part B state `build/m4.5f3/s2/test-mutator-state.md` (its lessons: the
native-warning spellings that C++20 refuses). Role name `test-mutator`: reports
`build/m4.5f3/s2/test-mutator-p-report-<k>.md`, state `build/m4.5f3/s2/test-mutator-p-state.md` (new).

**The work.** `tests/memory/verifast/reverse.c` and `tests/memory/verifast/sum_full.c`: each VeriFast program whole,
ported as `sum.c` was (VeriFast's `nodes`/`stack` predicates with their value lists become `nodes(n)`/`stack(s)` and
the getters `node_values(n)`/`stack_values(s)` of type `cerastes_seq(int)`; VeriFast's `list<int>` functions
`reverse`/`sum` become the `pure` functions `seq_reverse`/`seq_sum`; its `?x` binders and value parameters become
entry values `cerastes_old_value(...)`; `seq_sum` written total, its length guard inside, no `requires`; `main` with
the written steps S60 (b) needed), each with its `// Adaptation:` paragraph, its `// Left out:` line (anything of
VeriFast's file not ported, each with its reason and home: a lemma that Viper's sequence axioms make unnecessary is
"not needed", not "left out"), and its line map; `expect: verified`, `native-ok`, both modes;
`Pre-registered from record 0074 (Part P), before any run`. Then **about five twins each** in
`tests/memory/verifast/negative/` (or the directory the sibling ports' twins use), each failing for one cause at one
line (a swapped invariant, a wrong content `ensures`, a missing step in `main`, a non-descending measure, an
out-of-bounds `_at` over an entry value, ...). A form a port needs that Part B does not build is a finding for the
orchestrator the same day, not a rewrite of the port around it. Check the native compile (`-Wall -Wextra
-Wpedantic -Werror`, gcc and clang, both modes) and `run_tests.py --check-headers`. **No run without the
orchestrator's go** (the build to use is named then). Report as `test-mutator-p-report-1.md` with the files, their
expectations, and every adaptation you are unsure of.
