"""Part B1's page text (record 0076 item 23): a loop over a list held by a local's address."""
from pg import edit, P
edit(P + 'memory.adoc', [(
"""Its address may be taken for nothing else. A getter in a `CERASTES_CHECK` and a loop's invariant cannot name such a local yet (copy it into another local for a check), so a list is not built with
`push(&head, i)` in a loop: write the loop over a local whose address is not taken, in a function of its own. Give the local a value before
the first such call, `NULL` where the function only stores into it (`struct node *head = NULL; make(&head);`).
""",
"""Its address may be taken for nothing else. Give the local a value before
the first such call, `NULL` where the function only stores into it (`struct node *head = NULL; make(&head);`). A getter may be applied to it in a `CERASTES_CHECK` (`nodes_count(head) == 1`), and there too it is the list of that moment; the
local is read before the whole check, so a guard in it (`k == 0 || nodes_count(head) == 1`) does not help where the local has no list yet.

A loop builds a list with `push(&head, i)` when its invariant holds the list. `nodes(head)` is the list that `head` points to each time the invariant is read, so it
holds before the first iteration for the empty list, and at the end of each for the longer one:

[source,c]
----
include::example$memory/predicate_loop_reference.c[tag=build]
----

An invariant that leaves the list out gives the body nothing to pass on:

[source,c]
----
include::example$memory/predicate_loop_reference_error.c[tag=source]
----

[source,console]
----
predicate_loop_reference_error.c:69: error: permission: calls `push`, which needs `nodes(head)`, but `head` may point to the object that holds it, or `nodes(head)` is not held here
predicate_loop_reference_error.c:69: error: permission: calls `push`, which needs `nodes(head)`, which this function does not hold
predicate_loop_reference_error.c:72: error: lifetime: uses `head` after the object it points to may have ended
predicate_loop_reference_error.c:72: error: permission: calls `nodes_dispose`, which needs `nodes(head)`, which this function does not hold
----

The invariant may hold one more list of the same predicate over a pointer that the loop walks (`nodes(cur) && nodes(out)`, `push(&out, cur->value)` in the body), and both may be empty. A loop that uses `head`
in any way needs `nodes(head)` in its invariant; one that does not use it leaves the list as it is. Not supported yet, each rejected at the loop or at the clause: two lists that both stand in
such locals in one loop, a getter over such a local as the loop's `decreases` (count with an integer), `do ... while`, and a `goto` out of a loop that does not use the list.
"""),
("""Such a loop carries its instances and nothing else:
every pointer variable it uses from outside it is an instance's argument, and its function has no owner
and no local in memory (a local whose address is taken, a structure or an array); in `main`, the program
has no global variable.""",
"""Such a loop carries its instances and nothing else:
every pointer variable it uses from outside it is an instance's argument, and its function has no owner
and no local in memory (a local whose address is taken, but for <<list-by-reference,the local that holds a list>>, a structure or an array); in `main`, the program
has no global variable.""")])
edit(P + 'annotations.adoc', [(
"""<<predicates-in-loops>>, while the function has an owner, a local whose
  address is taken, or a structure or array local, or, in `main`, while the program has a global
  variable (later);""",
"""<<predicates-in-loops>>, while the function has an owner, a local whose
  address is taken (but for xref:memory.adoc#list-by-reference[one that holds a list]), or a structure or array local, or, in `main`, while the program has a global
  variable (later);""")])
