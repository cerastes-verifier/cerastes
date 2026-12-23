# test-mutator-g report 2 (M4.7 s5): Part N2's tests run on x1

**Outcome.** 41 tests and the doc example: 116 passed, 0 failed, on frozen x1, 2 jobs (/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s5/test-mutator-g/run2.log). No must-fail
verified on any run. [R]

**First run** (run1.log): 89 passed, 17 failed, both faults of my tests: a helper `seen(p)` with no contract
(`lifetime` at its `(void)p`, rightly), and one `main` too slow for the runner's 300 s (split). All other predictions,
the 13 rejection pins included, matched as registered. [R]

**For you: a performance fact, not N2's** [R]. A `main` with ten by-reference calls (make, push, destroy, make,
destroy, build_two, need_two, nodes_filter, at_most_two, destroy) does not finish in 290 s on an idle machine, over
`&head` and over `&h->head` (N1's form) alike; 7 of them take 9 s (local) and 30 s (member). /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s5/test-mutator-g/slow/. The cause is not
diagnosed (path branching per call is my guess [I]).

**Also** [R]: `push(&head, -20)` is refused (0069 item 4: an argument beside an instance is a constant or an unmarked
variable; `-20` is neither to the rule). The doc example therefore filters with `drop_below(&head, 15)`.

**Files.** /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s5/part-n2-tests/tests/memory{,/negative}/, /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s5/part-n2-tests/doc/predicate_address.c (tag `source`, verified, native-ok; no error
twin), /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s5/part-n2-tests/INDEX.md. In /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s5/x1-wt I copied them to tests/memory{,/negative} and doc/modules/ROOT/examples/memory/, and
removed pred_place_reject_addr_of_local.c (its program is `pred_addr_null_held.c`, `leak @ L42`, verified as
predicted). Another agent's regen_vpr.py ran over x1-wt while these files were there: its counts may include them.

**Lint** clean on 58 regenerated files. **Mutation lane:** no new row kind (scan2.py): against N1's files four kinds
differ (conversion, getter over a value not held, the two trusted rows of the cell allocation), all four present in
n2f/vpr, the tree before N2. No mutants run.

Processes: none left. No advisor call, no agent spawned.
