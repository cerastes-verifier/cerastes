#!/usr/bin/env python3
"""Commit 2's additions to internal/notes/m8.md and internal/questions.md.  argv[1]: the tree."""
import pathlib, sys
W = pathlib.Path(sys.argv[1])
p = W/"internal/notes/m8.md"; s = p.read_text().rstrip("\n")
s += """
- **A read through a link under a condition that is false** (question 1210; record 0073 item 18, the listed limit; Audit U, U-2; pinned: `own_via_limit_unset_link_written_unfold.c`): the inserted `unfold` stands before the statement without the condition, and a link that was never written may equal another list. A narrow repair: the condition in front of the guard where it reads plain locals only that the statement
  does not assign (`have && n->next->value > 0`); anything wider would evaluate a condition twice. The link's flag cell does not help.
- **What item 18 leaves** (record 0073, "Not built"): a chain from a holder in a loop (`s->head->value`: read it before the loop), at a global, through a holder in a holder, `&n->next->value`, in a loop's condition or step; a `switch` in a loop over a node that the invariant does not hold; a chain of two or more links as the argument of a call whose contract holds an instance.
"""
p.write_text(s + "\n")
p = W/"internal/questions.md"; s = p.read_text().rstrip("\n")
s += """
- **1210. A correct program that verified before S13 is refused by the opening through a link** (fails closed; found by Audit U; settled with the advisor; for the owner's review). A link that is written only under a flag, read as `have && n->next->value > 0`, and then a *written* `CERASTES_UNFOLD` or `CERASTES_FOLD` of another list: `permission` at the written step. No program of the
  tests or the pages has the form. (a) A listed limit, on the page, pinned; (b) the read's condition in front of the guard, new rule text and another audit round. **Settled: (a);** two ways out for a user, both tested: write `n->next = NULL` when the node is made, or put the read into an `if` of its own. (b) in a narrow form: M8.
- **1212. A lemma that reads through a holder** (fails closed; found while the developer notes were written; settled by the orchestrator). `s->head->value` in a lemma under `cerastes_reads(*s) && cerastes_reads(*s->head)` verified before S13; with the opening through links the lemma held an `unfold`, which a lemma may not. **Built:** no opening from a holder in a lemma, as in a loop.
- **1211. A cast in a path of links** (no soundness content; settled with the advisor): `((struct node *)n->next)->value`, with or without `const`, is opened, as `((struct node *)n)->value` is: the VIR does not keep such a cast. The plan's "Not built" had listed "through a cast".
"""
p.write_text(s + "\n")
