**Four answered: Q1, Q3, Q4 settled; Q2 is yours, not the owner's. Take (a) once the measurement is in, on the four conditions under Q2. One stop rule needs work first: the proof (condition 1).**

**Q1. Fails closed; settled: no soundness content.** `open_nodes` has one consumer, `fold_depth` (lower.cpp:10598), read at six places: call :11337, return :11452, step :23021, give-back :23064, loop entry and back edge :36400.
- In `fold_node` (:10672) the depth decides only whether nested blocks stand. At depth 1 the block, held, liveness, sibling and payload rows still stand, and so does the step's link row, which 0077 item 14 rests on (written before any test of the depth). An open node that is not folded fails a held or leak row.
- The separation rows inside a nested block guard only that block's fold. The payload rows stand at depth 1 too (Commit Q). The lint takes "all or none" nested blocks up to the cap (lint_viper.py:25042), so it accepts fewer.
- Texts: "the open nodes" becomes "one node", and the N of "folds N nodes back here" drops. No `expect:` line holds them.

**Q2. Yours to settle, as 1420, for the owner's review.** It changes rule text but fails closed (S13's precedents for this count: 1205, 1209). The advisor's one follow-up is spent (state log 00:41Z), so a scoped Opus re-read is right. List it as a deviation from plan §5 and name it in Audit F's brief. Conditions:
1. **Blocking: `unwand.py` will not be exact.** The three T-K programs have d = 2 in the base (two nested blocks each in `base/vpr`); (a) makes it 1, so base text disappears too, and "a change `unwand.py` does not prove" is a stop (plan §7). Prove it in two steps: k1 against the base (done), then new against k1 with only nested blocks and their texts gone (`tools/unnest.py` with k1 as its deeper side is the start; it does not know the step or give-back). Repeat on the final cut.
2. The three programs keep their whole `expect:` multiset, and the two `listpc_walk_*` cases fail at the same row (their indices in selftest_cases55.inc move again).
3. Text: amend 0073 item 17 "Openers", add item 17 to 0077's "Amends" line, and correct encoding.md:2520. Wording: "a definition of the cursor of a kept walk (K1), inside that walk's body or step, counts nothing". The variable still counts at least 1; its definitions outside the walk, and those of `x`, count as before.
4. Code: ask `vir::kept_walk` itself. Adding its cursor to `freeing.back()` in `OpenerWalk::stmt` is enough, since body and step are walked there and `define` marks the opener first.

**Q3. I found none by argument; il-analyst-v-c's runs must confirm it.** Within an iteration the cursor opens at most two nodes, `w_p` and `v`. `v` is folded before every step, and the step closes `w_p`. Every other open node has its own opener: a chain prefix, a body local, a definition outside the walk. An inner loop that holds an instance must itself be a kept walk (vir.cpp:6206), and its cursor counts. Closest forms, to run:
- `t->left->left->value; t = t->left;` and the same read again (needs 3, gets 3);
- `x = v; v = v->next;`, both nodes written, then an inner kept walk from `x` (needs 2, gets 2; the outer walk may fail for lending `v`, so ask only for the same outcome as on k1);
- `break` with `c->left` open, then `c->left->right->value` before the give-back;
- for Commit 2: a walk left by its test with `n->next` open (`n->next->value` in the condition; needs 2, gets 2).
Wrong programs may gain a second `leak` at the same line: with a lower depth the middle node of a two-node step also fails the held row. Rerun every two-node twin and compare whole multisets (new tests: question 160).

**Q4. No rule against must-fail tests in `tests/long/`** (29 are there). The rules: a positive outside it needs an `error` twin outside it (question 207, tests/README.md:795); a slow test moves with its partner (0057 item 5); `timeout:` is 301 to 3600, at least twice the box time (1800 is only item 8's try limit). So: apply (a), re-time, make smaller what is over 120 s (plan §4), then move pairs. If `child_payload_unset` goes there, list the nested-block row as tested only in the long tier (plan §7 acceptance).

**Not taken.** (b): user tree walks stay near the 300 s limit. (c): a false `leak` for `t->left->left->value; t = t->right;`, and entry, give-back and return keep their cost.
**Do not assume the gain:** by the rule `tree_search` (18 s) and `tree_left_value` (71 s) both have d = 3 today, so depth is not the whole cost. By my count: `tree_search` 3 to 1, `tree_left_value` and `child_payload_set` 3 to 2, the two nested tree walks 4 to 2.
**Checked:** the code, lint, records, plan and base Viper cited. **From the brief or reports, unverified:** all times. **Needs:** il-analyst-v-c's report 1 (times, forms above, the three programs' errors); if any correct program fails there, (a) comes back to me.
