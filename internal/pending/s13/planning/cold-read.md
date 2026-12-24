# The cold read of S13's plan (2026-12-24; soundness-auditor on Opus, read only)

The reader's second and last report, on the plan's first draft. What came of it: findings 1 and 2 were run and confirmed, and are (C1) and (C2) of the plan's item 17 (`spikes.md`, section 0); 3 is in "Not built"; 4 was
confirmed (`programs/loop_switch.c`) and is item 18's rule for a `switch` in a loop; 5 to 12 and 18 are worked into the plan's text. Its open point on the consuming loop is settled: `programs/loop_peek.c` verifies.

**Reading only; nothing was run, so every Silicon outcome is [inferred].** I reached all four questions. I have not read the plan's new text (filled placeholders, `switch`, NULL sentence). For question 3 I read the lint's predicate, fold, loop, landing, token and flag rules; the rest I only skimmed by name. This replaces my earlier report and **corrects its finding 11**: with `switch` included, an accepted program can be newly refused (finding 4).

**Verdict:** I found no wrong program that verifies and no hidden leak. Findings 1 to 4 should be settled before Commit R.

**Blocking**
1. **A block site beside a list, one level deeper** [read: order; inferred: outcome].
   - Separation rows compare only the root instance with the sites (`src/vir/lower.cpp:10857-10879`). They and the site rows stand before every fold (20508-20509, 11084, 11103; at a return 25646-25647).
   - Take `both(s, n)` with `n == s->head->next`, both nodes open. The nested fold of `s->head` consumes `n`'s block. The next guard, `if (perm(PL(n->next)) < write)`, then reads a cell no longer held, and Viper's precondition fails too.
   - An unmapped `insufficient.permission` is a tool failure (`src/driver/selftest.cpp:711-714`); today this is `permission`. The rule needs a separation at each level.
2. **One node under two parents of different levels** [read: order; inferred: outcome].
   - Rows run per link in member order (`lower.cpp:10600-10628`), each nested block just before its own held row.
   - Take `t->left = x`, `t->right = y` (open), `y->left = x`. `left`'s held row passes, then `right`'s nested fold consumes `P(x)`. `fold P(t)` fails as `internal` (10677).
   - This contradicts "still fails at a row in source terms" and §3's own twin. The held rows must follow all nested blocks, but §7 makes that change a stop.
3. **`stack_push(s, s->head->value)` (§3, Part V positive) is rejected by the reader** [read].
   - A pure read may not pass through an `owning` member (`src/backend/encode.cpp:13456`, 13486-13500; 0076 item 20, "Refused as before"). No part widens this, and §3 wants the rejection corpus unchanged.
4. **`switch` can make an ordinary loop a predicate loop** [read: mechanism; inferred: that such a program verifies today].
   - Today `switch (n->value)` inserts nothing. An `unfold` inside a loop makes it a predicate loop (`src/vir/vir.cpp:3203`, 3252), and that loop is refused if it uses a pointer variable that is not a holder (`encode.cpp:39070-39088`).
   - So `while (i < k) { switch (n->value) ... }`, with `n` open before the loop and not in the invariant, may go from accepted to refused. Item 18's "no loop becomes one by this item" is then false.
   - Either insert for `switch` only outside loops or where the loop already holds or declares `n`, or accept the refusal knowingly. T-V should look for this shape.

**Should fix**

5. **"Passes one to a parameter that carries an atom" is too broad.** It holds for `free(t->left)` and callees without an instance. For `node_free(t->left)`, item 11 makes a local (`encode.cpp:13314-13344`) and the `unfold` lands before its declaration (37189-37202). 0076 item 20 says `check.cpp` refuses that when the callee takes it as non-null. [inferred for this callee]
6. **A second checker rule is unnamed:** `instance_argument` refuses a `fold`/`unfold` argument that is not a `Local` (`src/vir/check.cpp:4415-4429`). [read]
7. **Texts false for `d` > 1:** "folding one node back" also stands in the block rows of calls (`lower.cpp:11106-11110`) and loops (35528). [read]
8. **`open_nodes` misses two forms**, both fail closed [inferred]:
   - `n->next = calloc(1, sizeof *n)`, never dereferenced, has no variable and no chain.
   - A `free(v)` on an error path lowers the count of a variable defined twice.
9. **"Inside a loop" must exclude `do { } while (0)`** (0071 item 6). I found no reader state for it, so edg-backend must add it.
10. **Lint, the unnamed rule that would refuse:** `lint_predicates`' closing net. Its held-row patterns take an identifier root only (`scripts/lint_viper.py:5732-5734`), so `lint_list_blocks` must return every nested line (6961). [read]
11. **Lint, two silent admissions:** the `fold.failed` map check runs only for a one-link argument (6653, pattern 5711), and the `unfold` check only for an identifier (5709, 7199). [read]
12. **Ownership:** `internal/encoding.md` has two writers (§5 against Part D). `scripts/viper_mutate.py` and `src/viper/selftest_cases58.inc` to `60.inc`, which pin "folds one node back", have no owner in §5.

**Notes**

13. **No problem found** [inferred]: cycles, two lists in one clause list, payloads shared across levels, entries and back edges, landings. The nested guard's read of `D` is safe because the block rows before it assert both cells.
14. **Callee hands the node back:** an open `m = n->next` ends up inside `P(n)`, so the false `permission` moves from the call to a later read of `m`.
15. **Chains in a loop, `switch` apart:** `list_derefs` already notes the root variable (`encode.cpp:37084-37103`), so chains alone make no new predicate loop. [read]
16. **Which stands first:** inserted `unfold`s stand before the locals of 0073 item 11 and 0076 item 20. Apart from finding 5, that order is right. [read]
17. **NULL sentence:** sound as you describe it, since every row is under `null != null`. The lint must accept a `null` root without a nested block when `d` > 1. [inferred]
18. **Smaller points:**
    - `landing_statement_problem` needs the recursive reader too.
    - `stmt_holds_inserted_fold` (T-V) has no caller.
    - "At most 15 blocks" is false for four links at depth 3 (21).
    - Item 18's chain term in `open_nodes` should be zero until Commit 2.
    - "The four examples lose their folds" named only three when I read it.

**Not determined, and what settles it**
- The exact reports for findings 1 and 2: two hand-written spikes, before Commit R.
- Whether finding 4's loop verifies today: one run of the current binary.
- Whether the consuming loop that reads `n->next->value` keeps its measure after the refold (D5): one Silicon run.

I ran one `cd /tmp` by mistake, in no worktree.
