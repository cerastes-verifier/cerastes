"""Part N1's page text (Commit 7). Run once."""
import sys
W = sys.argv[1] + '/doc/modules/ROOT/pages/'
def edit(name, pairs):
    s = open(W + name).read()
    for a, b in pairs:
        assert s.count(a) == 1, (name, s.count(a), a[:90]); s = s.replace(a, b)
    open(W + name, 'w').write(s)
edit('memory.adoc', [("A loop may walk a list: its invariant may hold an instance over the walking pointer (`nodes(n)`) and\n", '''[[list-by-reference]]
A function that may change a list's first link takes a pointer to that link, `+struct node **n+`. Its contract holds the link and the list at it, in this
order: `cerastes_owns(*n) && nodes(*n)`. In the `requires` that is the list that `*n` points to on entry, in the `ensures` the one that it points to
on return, so a function that stores another pointer in `*n` owes the list at the new one:

[source,c]
----
include::example$memory/predicate_place.c[tag=filter]
----

A getter applies to `*n` in the same way, and may be the measure. A call passes the pointer on, or the address of a link, `&v->next` or `&s->head`:

[source,c]
----
include::example$memory/predicate_place.c[tag=caller]
----

If the filter forgets to store the next node, it promises a list that it does not hold:

[source,c]
----
include::example$memory/predicate_place_error.c[tag=source]
----

[source,console]
----
predicate_place_error.c:43: error: permission: calls `drop_negative`, which needs `nodes(*n)`, which this function does not hold
----

One of the two clauses may hold `cerastes_owns(*n)` alone, as in a function that makes a list (`CERASTES_REQUIRES(cerastes_owns(*n))`,
`CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))`) or gives one up. Inside the function, read `*n` into a local before `CERASTES_UNFOLD` or
`CERASTES_FOLD`. Not supported yet: a second list in such a contract; a list over any other loaded place (`nodes(s->head)` in a contract: write a predicate
over `s`); `cerastes_reads(*n)` in place of `cerastes_owns(*n)`; the address of a local variable (`&head`) as the argument; and a loop over a list in a function that holds `*n` so.

A loop may walk a list: its invariant may hold an instance over the walking pointer (`nodes(n)`) and
'''),
 ("sequence) and a callback's `!= NULL`, an instance beside an ownership annotation in one contract, and a\nloop over instances", "sequence) and a callback's `!= NULL`, an instance beside an ownership annotation in one contract (but for the link of a\n<<list-by-reference,list taken by reference>>), and a\nloop over instances")])
