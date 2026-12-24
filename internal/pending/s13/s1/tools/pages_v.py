#!/usr/bin/env python3
"""Part V's page edits (item 18), over a tree that has Part F's.  argv[1]: the tree.  Every old text must occur exactly once."""
import pathlib, sys
P = pathlib.Path(sys.argv[1]) / "doc/modules/ROOT/pages"
def edit(name, pairs):
    p = P / name; s = p.read_text()
    for old, new in pairs:
        assert s.count(old) == 1, (name, old[:80], s.count(old)); s = s.replace(old, new)
    p.write_text(s)

edit("memory.adoc", [
("""  list `+n->next+` owns. It does so for a node variable, a local or a parameter whose
  address is not taken, in an expression statement, a declaration, a `return`, a
  `check`, the condition of an `if` and the first clause of a `for`.
""",
"""  list `+n->next+` owns. It does so for a node variable, a local or a parameter whose
  address is not taken, in an expression statement, a declaration, a `return`, a
  `check`, the condition of an `if` or a `switch` and the first clause of a `for`. A node
  reached through links is opened too, with each node on the way: `+n->next->value = 3;+`,
  `+if (t->left->right->value > 0)+`, `free(t->left)`, and, from a structure that holds the
  first node, `+s->head->value+`. A link that may be null is reported where it is read
  through (xref:error-messages.adoc#_null_dereference[`null-dereference`]).
"""),
("""* a dereference that cerastes does not open the node for: through a pointer loaded from
  memory (`+s->head->value+`), in the condition of a `switch`, through an expression that is
  not a variable (`+(c ? n : m)->value+`, `free(c ? h : k)`, a comma expression),
  through a node variable whose address is taken or a global, `+&n->value+`
""",
"""* a dereference that cerastes does not open the node for: in a loop, through the first link
  of a structure (`+s->head->value+`; read the value before the loop), and in the condition of a
  `switch` whose loop does not hold the node's list in its invariant; through a structure
  reached from another one (`+a->s->head->value+`); through an expression that is
  not a variable or a path of links from one (`+(c ? n : m)->value+`, `free(c ? h : k)`, a
  comma expression),
  through a node variable whose address is taken or a global, `+&n->value+` or `+&n->next->value+`
"""),
("""(`+peek(n, m)+`): xref:error-messages.adoc#_lifetime[`lifetime`]. Take `+m = n->next+` once
  more after the call;
""",
"""(`+peek(n, m)+`): xref:error-messages.adoc#_lifetime[`lifetime`]. Read `+n->next->value+`, or
  take `+m = n->next+` once more after the call;
* a read through a link under a condition that is false (`+v = have && n->next->value > 0;+`)
  while the link was never written, or points to a freed node, and then a *written*
  `fold` or `unfold` of another list `o`: `permission` there, naming `o` ("unfolds the list `o`
  owns, which this function does not hold"), since such a link may hold any address, that of `o`
  too. Write `+n->next = NULL+` when the node is made, or put the read into an `if` of its own;
"""),
])
edit("annotations.adoc", [
("""`n == NULL || cerastes_owns_block(n)` names the list `n` owns, and cerastes opens a node before a
statement that dereferences it and closes every open node again where the list is handed over. Either step
""",
"""`n == NULL || cerastes_owns_block(n)` names the list `n` owns, and cerastes opens a node before a
statement that dereferences it, through a variable or through links (`+n->next->value+`), and closes every
open node again where the list is handed over. Either step
"""),
])
