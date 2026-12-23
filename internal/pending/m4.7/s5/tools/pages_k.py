"""Question 749's page text (Commit 6b). Run once, after pages_r.py."""
import sys
W = sys.argv[1] + '/doc/modules/ROOT/pages/'
def edit(name, pairs):
    s = open(W + name).read()
    for a, b in pairs:
        assert s.count(a) == 1, (name, s.count(a), a[:90]); s = s.replace(a, b)
    open(W + name, 'w').write(s)
edit('memory.adoc', [
    ("\nA function may return a callback; its contract says that it is not null, or which functions it can be",
     """
A `const` table is passed to a function whose parameter points to `const` elements (`+step_fn *const *+`), under
`cerastes_reads_range` or `cerastes_reads`. The function sees any table there, one that is not `const` too, so it knows the elements' type only and states
the rest with a quantifier, whose function takes the same parameter type. The caller knows its table, and proves the statement there:

[source,c]
----
include::example$memory/function_pointer_table_pass.c[tag=pass]
----

Here the second call asks for more of the table than has no hole:

[source,c]
----
include::example$memory/function_pointer_table_pass_error.c[tag=source]
----

[source,console]
----
function_pointer_table_pass_error.c:39: error: precondition: the precondition of `run_first` may not hold
function_pointer_table_pass_error.c:28: note: this is the requirement of `run_first`
----

A local may point to a `const` table too, as long as the program does not take the local's address. Such a pointer cannot be a structure's member, a global or a result yet, and nothing takes the
`const` away.

A function may return a callback; its contract says that it is not null, or which functions it can be"""),
    ("  so also a `const` array of structures that hold a callback; a pointer to a `const` element (`+step_fn *const *+`), so a `const` table is used where it is named and cannot be\n  passed on; a predicate,",
     "  so also a `const` array of structures that hold a callback; a pointer to a `const` element (`+step_fn *const *+`) anywhere but as a parameter or a local; a predicate,"),
])
