"""Part B2's page text (record 0076 item 23): the loop in a function that takes the link."""
from pg import edit, P
edit(P + 'memory.adoc', [(
"""over `s`); `cerastes_reads(*n)` in place of `cerastes_owns(*n)`; the address of a parameter (`&p`: copy it into a local first); and a loop over a list in a function that holds `*n` so.
""",
"""over `s`); `cerastes_reads(*n)` in place of `cerastes_owns(*n)`; and the address of a parameter (`&p`: copy it into a local first).

A loop in such a function that uses `n` holds the link and the list in its invariant, in the order of a contract, and may compare the list with the one that the function was given:

[source,c]
----
include::example$memory/predicate_loop_reference.c[tag=fill]
----

The function must not assign `n` itself. A loop that does not use `n` asks for neither, as one that frees the list that `*n` held through a local. Not supported yet: a loop that uses two such links, and a getter over `*n` in a
`CERASTES_CHECK` or as a loop's `decreases`.
""")])
