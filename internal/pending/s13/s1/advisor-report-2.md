# Advisor report 2 (S13 session 1, before Commit 1; Opus, 2026-12-24; read only, nothing run)

**Verdict: Q1 no longer blocks Commit 1; Commit 1 proceeds after findings 1 to 3.** Five questions settled, none is the owner's. No ruling here lets a wrong program through.
Two of the brief's premises are wrong: Q1 (b)'s reason, and Q4's sentence (the cast pin already verifies on v1).

## Questions

**Q1. No soundness content. Settled: (a), accept 1.35 for `own_tree_two_children.c`; the cap stays 4.** A deviation: the plan's 4 says to lower the cap first, and a cap of 2 would meet the rule (1.12), so "still over" was never reached. List it in the status entry.
- *Why, corrected.* The double rotation, `own_deep_join` and `own_deep_tree_swap_below` do NOT need three levels: in `rotate_left_right`, `m` ends above both `l` and `t`, two levels. By reading, all three verify with a cap of 2.
  What a cap of 2 loses is a PATH of three open nodes over two links: `own_deep_folder_two_items.c` (`f`, `i`, `j`; Part F) and `t->left->right->value` (`own_via_tree.c`), which the plan's 1 names in Part V's scope. An approved form outweighs 2 s on one test.
- *"d = 3 is right" holds for the rule's count only.* Both hand-overs of `tree_with_both` are the leaves of a block site over `res`, whose children are closed or null: one level is needed.
- *A cheaper option the brief does not name:* under a block site over a node, the site's node is itself a counted opener and is never folded, so `d - 1` would do. That is the measured variant c here (1.12). It has no soundness content, but it is new rule text, changes other programs, and loses a level where the site's pointer is no counted variable. Not in this session: a line in `m8.md`.
- *(c)* changes nothing; *(d)* is rightly refused.
- *Log:* "1209 (no soundness content; advisor): `own_tree_two_children.c` may take 1.35 times its base time (5.6 to 7.5 s), an exception to the plan's 4. A cap of 2 for two links would meet the rule and refuse three open nodes on one path (`own_deep_folder_two_items.c`, `t->left->right->value`)."
- *Agrees:* yes on (a), no on the reason.

**Q2. Fails closed. Settled: right.** The row at every level where `h.depth > 1`, against every site; `d` = 1 unchanged.
- *Why.* My condition "sites of the payload's pointee type" is not needed: for a block of another type the row follows from the two tokens, both held at `write`. The regeneration shows three changed programs, all S13's. At `d` = 1 the row would change `fnptr_node_payload.c` and its `_untested` twin: an existing program's Viper is the owner's (standing rule, `internal/questions.md` 31 to 43).
- *Give that as the reason, not "no consumer":* returning a record that is still in the list is an ordinary mistake, and at `d` = 1 it ends in exit 3 with "cerastes bug". Name it at the close as a limit the owner may lift for two changed programs.
- *Sentences:* the record's are right. Question 1208 points to `internal/notes/m8.md`, which has no such line yet: finding 3.
- *Agrees:* yes.

**Q3. Fails closed (a backstop; the encoder does not write the dropped form). Settled: the widening stays, narrowed.** Dropping it would turn the lint red on the payload-beside-site tests, the only tests of (C2, payloads) (invariant 2).
- *One gap, a note.* `names_node_link_cell` (`lint_viper.py` 6595) knows only links of predicates DECLARED in the file. An encoder that lost a holder's only unit might not declare its predicate either; beside a list of another type that passes, where the base lint refused it.
  With the lint's next change (Commit 2), refuse a plain site with any `v_ptr_struct_*` cell. By the auditor's count (25 sites, all `v_int`) no corpus file is lost. The record then reads: "and only where no member of its structure is a pointer to a structure".
- *Agrees:* yes.

**Q4. No soundness content (the `unfold` exchanges a held instance and reads no type). Settled: opened. But "a cast that changes the type" is wrong.**
- *Why.* `(const struct node *)` changes the type and is opened too: `v1/vpr/.../own_via_limit_cast_chain.c.c23.vpr` 52 to 53 holds the chain's `unfold`, and Audit U's run of that pin says `verified` (`audit-u/out/own_via_limit_cast_chain.c.c23.v1`), against its `expect: error permission @ L22`.
- *Do, in Commit 2:* the pin becomes a positive (`own_via_cast.c`, with `(struct node *)` and `(const struct node *)`): a new test's correction under question 160, listed in the status entry. The plan's 1 lists "through a cast" as not built: list the deviation.
- *Sentences.* Item 18, "A chain", add: "A cast to a pointer to the node's own structure, with or without `const`, is no step of its own: the VIR does not keep it, as for a variable." In "Not built", replace "through a cast, a conditional or a comma expression" by "through a conditional or a comma expression; through a cast by way of `void *` (refused at the cast, as before)".
- *Agrees:* yes on opening, no on the sentence.

**Q5. Fails closed. Settled: leave the message.** Its row is an existing one: another text changes existing programs' maps, which is the owner's.
- *A user needs one thing more, on the page.* `memory.adoc` sends him to `error-messages.adoc`, "lifetime", which speaks only of ended blocks and tells him to look for one. Add there, before "Look for a pointer ...":
  > A pointer to a node of a list or tree is reported the same way once a call has taken the list it is in, even where the call gives the list back and the program is correct: the node is inside the list again (xref:memory.adoc#owning-lists[A structure that owns more of its own kind]). Load it once more after the call (`+m = n->next+`).
- *The record* says "Pinned." of all forms; pinned are the read and the test `m == NULL`. Say so, or pin `peek(s, m)`.
- *Agrees:* yes on the text.

## Findings for Commit 1 (outside the questions)

1. **Blocking: no corpus lint exists for the final lint.** `lint-owner/f1-lint.txt` ("15632 files clean") cannot be its result: `f1/vpr` predates B1, and the lint-owner's report says the final lint refuses the old payload form by design (`own_deep_payload_beside_site.c` there has no root row). Run the final `lint_viper.py` over `f2/vpr` and `f2/st`, with `build/env.sh` sourced (Audit FL's own two runs lacked the token-level check).
2. **Blocking until read: one lint suite has no result yet.** `lint-owner-report-1.md` holds the literal texts `TEST_VIPER_RESULT`, `TEST_MUTATE_RESULT`, `F1_RESULT` and `PROCESSES`, and says "FL-2: this report's results are filled". By the logs: `test_lint_mutate.py` ended OK at 17:11Z (138 tests); `test_lint_viper.py` was still running at 17:13Z. The plan's 6 wants both and `test_viper_tokens.py` passed before Commit 1 (the token suite's one stated run was on the lint before the fixes). Read the logs, not the report.
3. **Should fix: the `m8.md` lines** (1208's `d` = 1 form; Q1's `d - 1`) land with Commit 1, not at the close: `questions.md` already points there, and Commit 1 is a split point.
4. **Note:** still owed before Commit 1 by your own log: f2's proof, the text review of the negatives, the four new tests' first run, re-read 1.

## Checked
The state log; the plan's 1 to 7; record 0073 "Amended by S13" and the worktree's diff; `lower.cpp` `fold_depth`, `fold_node`, the call's hand-over; the lint's plain-site rule; both audit reports; the reports of il-analyst-b (2), edg-backend (3), edg-backend-b (3, 4), test-mutator-b (1) and the lint-owner; the tree tests named above; f1's and v1's emitted Viper for the slow test and the cast pin; f2's page diff; the "lifetime" section.
**Unverified:** that the three tree programs verify with a cap of 2 (read from their shapes, not run); all times; the regeneration's "exactly three programs"; C++20 for the cast pin (the auditor's run is C23).

## Needs
Nothing for the rulings. Runs to assign: finding 1's lint, and the cast test in C++20 (Commit 2).

# Follow-up: question 1210 (Audit U, U-2; blocks Commit 2)

**Fails closed. Settled: (a), the listed limit; not the owner's to decide first.** It is a choice between fail-closed alternatives (`internal/questions.md` 35 to 37), and no existing program or `expect:` line changes, so the stop rule is not met. My report 1's fallback (Q4 (b), the flag conjuncts) is **withdrawn**: `fix/g2_flag.vpr.out` fails at the same row, and `malloc`'s `ensures` says nothing of the flag's value. Do not add them.
- *Why not (b) now.* The condition would be evaluated a second time, before the statement. It may read cells (`n->next != NULL && ...`: each read then needs its own permission guard) or have effects (a call, an assignment). Only a condition over plain locals that the statement does not assign is simple. Give `m8.md` that narrow form: it covers `g2a`.
- *Why not (c).* Nothing waits on him. List it at the close as a regression: fails closed; `g2a` verified before S13; home M8.
- *Your sentence is too narrow in two places.* (1) A link whose node was freed is as arbitrary: `free` leaves nothing that keeps a later block apart from the old one [inferred from the two contracts, not run]. (2) It should say that the text names the other list, or the user cannot find the cause.

**The record, item 18 (replaces your sentence):**
> **A listed limit:** a chain is read under a condition that is false (`have && n->next->value > 0`) while its link has no usable value (never written, or its node was freed). The guard stands before the whole statement and does not know the condition; the link's value is arbitrary there and may equal another list `o` that the function holds, and the guard then opens `o`. A hand-over closes it again; a written `CERASTES_UNFOLD` or `CERASTES_FOLD` that needs `o` closed is `permission`, and its text names `o`, not the link (a correct program, accepted before S13; question 1210). Write the link when the node is made (`n->next = NULL`), or put the read into an `if` of its own (`if (have) { v = n->next->value > 0; }`). The link's flag in the guard would not help: `malloc` says nothing of its value. Pinned; the condition in front of the guard: M8.

**With it, in Commit 2:** `g2a` as the pin (`permission` at the written `unfold`), and one positive twin that holds both mends, in both modes: neither mend has been run. If one fails, take it out of the sentence. The page's entry stands under "Reported although correct" and names the message.

**Q4's cast:** agreed. Audit U ran it: casting `const` away and `(void *)` are refused at the cast, so "Not built" needs no cast at all; drop my "through a cast by way of `void *`" clause and keep the sentence in "A chain".
