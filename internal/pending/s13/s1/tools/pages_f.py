#!/usr/bin/env python3
"""Part F's page edits (item 17).  argv[1]: the tree.  Every old text must occur exactly once."""
import pathlib, sys
P = pathlib.Path(sys.argv[1]) / "doc/modules/ROOT/pages"
def edit(name, pairs):
    p = P / name; s = p.read_text()
    for old, new in pairs:
        assert s.count(old) == 1, (name, old[:80], s.count(old)); s = s.replace(old, new)
    p.write_text(s)

edit("memory.adoc", [
("""builds a list of two nodes: `+b->next = a+` stores a node it holds whole, and
`+CERASTES_FOLD(cerastes_owns_block(a))+` closes `a` into the list `+b->next+` owns
before `b` is handed over (cerastes closes `b` by itself, but not the node below it).
Nothing else is written: cerastes works out the steps in between.
""",
"""builds a list of two nodes, `+b->next = a+`, and hands `b` over with both nodes open:
cerastes closes `a` into the list `+b->next+` owns, and then `b`. Nothing but the contracts
and the invariant is written: cerastes works out the steps in between.
"""),
("""* *It closes one node back where the list is handed over*: at a call that needs it, at
  a `return`, where a loop begins and at the end of each iteration. Closing a node needs
  the whole node, a value in each of its members, and the list its `next` owns or a null
  `next`. A function that has opened two nodes deep closes the deeper one itself, with
  `+CERASTES_FOLD(cerastes_owns_block(m))+`
  (xref:annotations.adoc#lists-fold-unfold[fold and unfold over a list]), before the list
  is handed over; otherwise the hand-over is
  xref:error-messages.adoc#_permission[`permission`].
""",
"""* *It closes the open nodes where the list is handed over*: at a call that needs it, at
  a `return`, where a loop begins and at the end of each iteration, the deepest open node
  first and the one handed over last. Closing a node needs the whole node, a value in each
  of its members, and the list its `next` owns or a null `next`; what is missing is
  reported for the node that lacks it
  (xref:error-messages.adoc#_permission[`permission`], or
  xref:error-messages.adoc#_uninitialized[`uninitialized`] for a value). An open node that
  the one handed over does not reach stays open. cerastes goes as deep as the number of
  nodes the function can have open, at most eight nodes of a list and four levels of a tree
  (fewer where a node has more than two links); beyond that, close the deeper nodes yourself, with `+CERASTES_FOLD(cerastes_owns_block(m))+`
  (xref:annotations.adoc#lists-fold-unfold[fold and unfold over a list]).
"""),
("""cerastes_owns_block(f)+` the nodes `f` owns, cerastes opens and closes one node at a
time, and two functions that walk the folders by recursion, one calling the other
""",
"""cerastes_owns_block(f)+` the nodes `f` owns, cerastes opens the nodes and closes them
again, and two functions that walk the folders by recursion, one calling the other
"""),
("""* two nodes open at a hand-over, until a written `fold` closes the deeper one;
""",
"""* more nodes open at a hand-over than cerastes closes (above), until a written `fold`
  closes the deeper ones;
* a node read through a variable after a call took the list it is in and gave it back
  (`+m = n->next; m->value = 1; nodes_check(n); v = m->value;+`): `permission` at the read,
  since `m` is inside the list `n` owns again; and a use of such a pointer itself, in a test
  (`+m == NULL+`), a copy or a plain pointer argument, also of the call that takes the list
  (`+peek(n, m)+`): xref:error-messages.adoc#_lifetime[`lifetime`]. Take `+m = n->next+` once
  more after the call;
"""),
])

edit("annotations.adoc", [
("""`n == NULL || cerastes_owns_block(n)` names the list `n` owns, and cerastes opens a node before a
statement that dereferences it and closes one node back where the list is handed over. Deeper than one
node, write the step yourself. `+CERASTES_UNFOLD(cerastes_owns_block(n));+` opens the node `n`: the
""",
"""`n == NULL || cerastes_owns_block(n)` names the list `n` owns, and cerastes opens a node before a
statement that dereferences it and closes every open node again where the list is handed over. Either step
can also be written, for the nodes deeper than cerastes goes, or to say at which line a node is closed.
`+CERASTES_UNFOLD(cerastes_owns_block(n));+` opens the node `n`: the
"""),
("""the list `+m->next+` owns"); a null `+m->next+` asks for nothing. A tree node, and any other node
""",
"""the list `+m->next+` owns"); a null `+m->next+` asks for nothing. A written `fold` closes the one node it
names, never the nodes below it. A tree node, and any other node
"""),
("""would have opened it before `+m->value = value+` too), and the written `fold` closes it again, so that the
`return` finds one node open, `n`, which cerastes closes.
""",
"""would have opened it before `+m->value = value+` too), and the written `fold` closes it again; at the end
of the function cerastes closes `n`. Without the two written steps the function verifies too: cerastes then
opens `m` at the store, and closes `m` and `n` at the end.
"""),
])

edit("error-messages.adoc", [
("""  names the callee and the list), at a `return` ("returns without owning the whole
  allocation `+s->head+` points to, which its contract promises") and at a loop ("this
  loop begins without owning the whole allocation `n` points to: the loop's invariant
  needs the list `n` owns, and cerastes folds one node back on demand", or "an
  iteration of this loop ends without owning ..."); when a second node is still open
  there (`stack_second` "returns without holding the list `+s->head->next+` owns:
  cerastes folds one node back, write `CERASTES_FOLD` for the nodes beyond", and the same at a
  call, where a loop begins and where an iteration ends); when a list and a block of
""",
"""  names the callee and the list), at a `return` ("returns without owning the whole
  allocation `+s->head+` points to, which its contract promises") and at a loop ("this
  loop begins without owning the whole allocation `n` points to: the loop's invariant
  needs the list `n` owns, and cerastes folds one node back on demand", or "an
  iteration of this loop ends without owning ..."); the same of a deeper node that the
  function opened, by its path from the one handed over ("returns without owning the whole
  allocation `+s->head->next+` points to"; at a call and at a loop "... and cerastes folds the
  open nodes back on demand"); when a node below them is neither open nor held as a list
  ("returns without holding the list `+s->head->next+` owns: cerastes folds one node back,
  write `CERASTES_FOLD` for the nodes beyond", or "cerastes folds 2 nodes back here, ..." in a
  function that can have two nodes open; the same at a call, where a loop begins and where
  an iteration ends: a `next` that points to a freed node or back into the list, a node
  that the function no longer holds, or more open nodes than cerastes closes); when a list and a block of
"""),
("""  whole record ("calls `f` without owning the whole allocation `+e->rec+` points to: `f` needs
  the list `e` owns, and cerastes folds one node back on demand", and the same at a `return`
  and at a loop), or with two payloads of one node that point to the same record ("... while
""",
"""  whole record ("calls `f` without owning the whole allocation `+e->rec+` points to: `f` needs
  the list `e` owns, and cerastes folds one node back on demand", or "... folds the open nodes
  back on demand", and the same at a `return`
  and at a loop), or with two payloads of one node that point to the same record ("... while
"""),
])

edit("error-messages.adoc", [
("""comparison (even with `NULL`), a copy, or a test of its truth. Look for a
pointer that is still used after the block of the variable it points to.
""",
"""comparison (even with `NULL`), a copy, or a test of its truth. Look for a
pointer that is still used after the block of the variable it points to.

A pointer to a node of a list or tree is reported the same way once a call has taken
the list it is in, even where the call gives the list back and the program is correct:
the node is inside the list again
(xref:memory.adoc#owning-lists[A structure that owns more of its own kind]). Load it once
more after the call (`+m = n->next+`).
"""),
("""permission_payload_shared_error.c:62: error: permission: calls `entries_dispose` without owning the whole allocation `b->rec` points to: `entries_dispose` needs the list `b` owns, and cerastes folds one node back on demand
""",
"""permission_payload_shared_error.c:62: error: permission: calls `entries_dispose` without owning the whole allocation `b->rec` points to: `entries_dispose` needs the list `b` owns, and cerastes folds the open nodes back on demand
"""),
])

edit("tutorial/lists.adoc", [
("""where the program dereferences it, and closes one node back where the list is handed over
""",
"""where the program dereferences it, and closes the open nodes where the list is handed over
"""),
("""cerastes closes one node back, not two. A function that opens the second node closes that
node itself, with `CERASTES_FOLD(cerastes_owns_block(m))`, before it returns:
""",
"""A function may open more than one node. `stack_second` reads the second node of the stack; at
its end the first two nodes are open, and cerastes closes both, the second one first:
"""),
("""Without the `fold`, the second node is still open when the function returns, at
`return v;` (line 65 of the whole file):

[source,c]
----
include::example$tutorial/lists_owning_second_no_fold_error.c[tag=second]
----

[source,console]
----
lists_owning_second_no_fold_error.c:65: error: permission: `stack_second` returns without holding the list `s->head->next` owns: cerastes folds one node back, write `CERASTES_FOLD` for the nodes beyond
----
""",
"""Each node must be whole when it is closed. This function puts a new node behind the first one and
forgets its value; the error stands where the list is handed back, and names the node by its path
from `s`:

[source,c]
----
include::example$tutorial/lists_owning_second_unset_error.c[tag=second]
----

[source,console]
----
lists_owning_second_unset_error.c:66: error: uninitialized: returns `s->head->next->value` without a value, but its contract promises the whole allocation with its contents
----
"""),
])

edit("tutorial/trees.adoc", [
("""cerastes closes one node back where nodes are handed over, not two. `folder_wrap` makes a
folder and an item and returns with both open, so it closes the item itself, with
`CERASTES_FOLD(cerastes_owns_block(i))`, and cerastes closes `f`:
""",
"""`folder_wrap` makes a folder and an item and returns with both open. cerastes closes them where
they are handed over, the item first, into the nodes `+f->items+` owns, and then the folder:
"""),
])
