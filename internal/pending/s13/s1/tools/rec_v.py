#!/usr/bin/env python3
"""Commit 2's edits of record 0073, "Amended by S13" (after Audits FL and U and the advisor's report 2).  argv[1]: the tree."""
import pathlib, sys
p = pathlib.Path(sys.argv[1]) / "internal/decisions/0073-owning-trees-and-mutual-cycles.md"; s = p.read_text()
def once(o, n):
    global s
    assert s.count(o) == 1, (o[:90], s.count(o)); s = s.replace(o, n)
once("every later `m` a link of the node before it.\n",
     "every later `m` a link of the node before it. A cast to a pointer to the node's own structure, with or without `const`, is no step of its own: the VIR does not keep it, as for a variable.\n")
once("through a holder in a holder (`a->s->head->value`), through a cast, a conditional or a comma expression;",
     "through a holder in a holder (`a->s->head->value`), through a conditional or a comma expression;")
once("    - **Why it is sound:** as 0071 item 6: an `unfold` exchanges a held instance for its body, and the guard decides only whether it happens.\n",
     "    - @@LIMIT@@\n    - **Why it is sound:** as 0071 item 6: an `unfold` exchanges a held instance for its body, and the guard decides only whether it happens.\n")
once("and only where its structure has no pointer to a node: a holder whose unit was dropped is no such site (Audit FL).",
     "and only where no member of its structure is a pointer to a structure: a holder whose unit was dropped is no such site (Audit FL).")
once("@@LIMIT@@", "**A listed limit:** a chain is read under a condition that is false (`have && n->next->value > 0`) while its link has no usable value (never written, or its node was freed). The guard stands before the whole statement and does not know the condition; the link's value is arbitrary there and may equal another list `o` that the function holds, and the guard then opens `o`. "
     "A hand-over closes it again; a written `CERASTES_UNFOLD` or `CERASTES_FOLD` that needs `o` closed is `permission`, and its text names `o`, not the link (a correct program, accepted before S13; question 1210, Audit U). Write the link when the node is made (`n->next = NULL`), or put the read into an `if` of its own (`if (have) { v = n->next->value > 0; }`). "
     "The link's flag in the guard would not help: `malloc` says nothing of its value. Pinned; the condition in front of the guard: M8.")
once("A chain that starts at a holder is not opened inside a loop.", "A chain that starts at a holder is not opened inside a loop, nor in a lemma, which may hold no `unfold` of a node (0074 item 16 (f); question 1212: a lemma that reads `s->head->value` under `cerastes_reads` atoms stays accepted).")
once("a chain that starts at a holder inside a loop, at a global,", "a chain that starts at a holder inside a loop or in a lemma, at a global,")
p.write_text(s)
