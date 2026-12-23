"""Part N2's page text (Commit 9). Run once."""
import sys
W = sys.argv[1] + '/doc/modules/ROOT/pages/'
def edit(name, pairs):
    s = open(W + name).read()
    for a, b in pairs:
        assert s.count(a) == 1, (name, s.count(a), a[:90]); s = s.replace(a, b)
    open(W + name, 'w').write(s)
edit('memory.adoc', [
 ("One of the two clauses may hold `cerastes_owns(*n)` alone,", '''The link may also be a local variable of the caller, `&head`. Such a local stands for the list that it points to at each statement: `CERASTES_FOLD(nodes(head))` and
`CERASTES_UNFOLD(nodes(head))` name that list, `nodes_dispose(head)` passes it by value, and `head = create();` gives it one:

[source,c]
----
include::example$memory/predicate_address.c[tag=source]
----

Its address may be taken for nothing else. A getter in a `CERASTES_CHECK` and a loop's invariant cannot name such a local yet (copy it into another local for a check), so a list is not built with
`push(&head, i)` in a loop: write the loop over a local whose address is not taken.

One of the two clauses may hold `cerastes_owns(*n)` alone,'''),
 ("`cerastes_reads(*n)` in place of `cerastes_owns(*n)`; the address of a local variable (`&head`) as the argument; and a loop", "`cerastes_reads(*n)` in place of `cerastes_owns(*n)`; the address of a parameter (`&p`: copy it into a local first); and a loop"),
])
