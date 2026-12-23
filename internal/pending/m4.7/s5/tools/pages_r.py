"""Part R's page text (Commit 6). Run once, after the merge has landed."""
import sys
W = sys.argv[1] + '/doc/modules/ROOT/pages/'
def edit(name, pairs):
    s = open(W + name).read()
    for a, b in pairs:
        assert s.count(a) == 1, (name, s.count(a), a[:90])
        s = s.replace(a, b)
    open(W + name, 'w').write(s)
TABLES = '''[[callback-tables]]
=== Tables of callbacks

An array of function pointers is accepted wherever an array of pointers is: as a local, a global, a `static` local, a member of a
structure, with two dimensions (`+step_fn *table[STATES][EVENTS]+`), and as an array of structures that each hold a callback. Every
element of an initializer is a place where a function becomes a pointer: cerastes proves there that the function meets the type,
and an error names that line.

The elements of a `const` table never change, so cerastes knows each of them:

[source,c]
----
include::example$memory/function_pointer_table.c[tag=table]
----

A call through it needs an index in range, and nothing else:

[source,c]
----
include::example$memory/function_pointer_table.c[tag=call]
----

Where the table has a hole (`NULL`, or an element that the initializer leaves out), test the element before the call. Without the test:

[source,c]
----
include::example$memory/function_pointer_table_error.c[tag=source]
----

[source,console]
----
function_pointer_table_error.c:32: error: null-dereference: calls `steps[op]`, which may be null
function_pointer_table_error.c:32: note: a call through a function pointer needs it to be non-null
----

About the elements of a table that is not `const`, a function knows their type only. That none is null is said with a
quantifier (xref:annotations.adoc#quantifiers[Quantifiers]), whose function takes the table as a pointer to its elements and compares an element:

[source,c]
----
include::example$memory/function_pointer_table.c[tag=forall]
----

A loop that fills a table states it in its invariant:

[source,c]
----
include::example$memory/function_pointer_table.c[tag=fill]
----

The function of such a quantifier may compare an element with a null pointer or with another element of the same type, and nothing
else: it cannot name a function (`t[i] == add_one`) or call one.

In C the front end replaces an element of a `const` table at a constant index by the function it holds. cerastes reads `steps[1]`, with a
plain number, as that element. Where the front end replaced another spelling (`steps[2 - 1]`, `*(steps + 1)`), and in a contract where it
replaced the element inside a larger expression (`x > 0 && steps[1] != NULL`), cerastes rejects it: write the number, or name the function.

A function may return a callback; its contract says that it is not null, or which functions it can be
(`CERASTES_ENSURES(r, r == add_one || r == twice)`):

[source,c]
----
include::example$memory/function_pointer_table.c[tag=result]
----

'''
edit('memory.adoc', [
    ("global or an allocated one), in a global or a `static` local, and behind a pointer (`+step_fn **pp+`). What a call through it",
     "global or an allocated one), in a global or a `static` local, in an array (<<callback-tables>>), and behind a pointer (`+step_fn **pp+`), and a function may return one. What a call through it"),
    ("----\n\nThe rules:\n\n* A predicate of your own (<<predicates>>) over a structure that holds a callback may say",
     "----\n\n" + TABLES + "=== The rules for callbacks\n\n* A predicate of your own (<<predicates>>) over a structure that holds a callback may say"),
    ("""* Not supported yet: arrays of function pointers, and of structures that hold one (`table[0].cb` through a pointer too); a function with a
  body that returns a function pointer; a `const` function-pointer object, except a local or a parameter whose address is not taken; copying the
  bytes""",
     """* Not supported yet: a `const` function-pointer object, except a table (an array of one dimension) and a local or a parameter whose address is not taken,
  so also a `const` array of structures that hold a callback; a pointer to a `const` element (`+step_fn *const *+`), so a `const` table is used where it is named and cannot be
  passed on; a predicate, a list or a tree over a structure with a table in it; an initializer that names its elements (`[2] = f`); copying the
  bytes"""),
    ("An array of `const` integers or characters with an initializer is read-only.", "An array of `const` integers, characters or function pointers (<<callback-tables>>) with an initializer is read-only."),
    ("`const` arrays of structures, of pointers or of rows, `static const` scalars, the address of a whole", "`const` arrays of structures, of pointers to objects or of rows, `static const` scalars, the address of a whole"),
    ("`const` arrays of other than integers and characters\n(<<const-arrays>>)", "`const` arrays of other than integers, characters\nand function pointers (<<const-arrays>>)"),
    ("thread-local globals, `const` arrays of structures, pointers or rows, and `static const`", "thread-local globals, `const` arrays of structures, pointers to objects or rows, and `static const`"),
])
edit('verifying.adoc', [
    ("* *Function pointers* in some places (xref:memory.adoc#function-pointers[Function pointers]): arrays of them, and of structures that\n  hold one; the result of a function with a body; a `const` object other than a parameter or a local whose address is not taken; an\n  allocated block of several;",
     "* *Function pointers* in some places (xref:memory.adoc#function-pointers[Function pointers]): a `const` object other than a table, a\n  parameter or a local whose address is not taken; an\n  allocated block of several;"),
    ("an object that the contract leaves out is not counted, and neither is one that it was handed in an earlier call.",
     "an object that the contract leaves out is not counted, and neither is one that it was handed in an earlier call. A table with an external name\n(`+step_fn *const steps[]+` without `static`) is such an object: another file can call what stands in it, as it can call any function by its name."),
])
