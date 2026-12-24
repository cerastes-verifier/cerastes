"""Part S2's page text (record 0076 item 19, questions 824, 828, 831)."""
import os
from pg import edit, P
B = os.environ.get('S2_WIDTH', 'b')   # 831: (b) with the variable that keeps it, (a) without
KEEP = {'b': """Handing the address to a function of this file that only reads, writes or compares through it, or passes it on to another such function, does not count, and neither does a local pointer used in
the same way (`init(&s);`, `+int *p = buf;+`).""",
        'a': """Every use of the address as a value counts, an argument of a function of this file or a local pointer included (`init(&s);`, `+int *p = buf;+`): only reading, writing and comparing the variable in place do not."""}[B]
edit(P + 'memory.adoc', [(
"""Where a function of the file hands out the address of its `static` local (`return &s;` under
`cerastes_owns(*r)`), other files may hold it. In a file that calls a function defined elsewhere, or that calls
through a function pointer, such a local is not supported yet if it owns heap memory, or if one of
those functions hands back a permission (`cerastes_owns(*r)`) on an object of another type than the local's own: that function may
have kept the address of the local, and through a `+void *+` it can return it as a pointer to any type, without a word from the
compilers. The local is then rejected at its declaration
(`cerastes-unsupported_declaration`).""",
"""Where a function of the file hands out the address of its `static` local (`return &s;` under
`cerastes_owns(*r)`), other files may hold it. In a file that calls a function defined elsewhere, or that calls
through a function pointer, such a local is not supported yet if it owns heap memory, or if one of
those functions hands back heap memory (`cerastes_owns_block(r)`, an `owning` result) or a permission (`cerastes_owns(*r)`) on an object of another type than the local's own: that function may
have kept the address of the local, and through a `+void *+` it can return it as a pointer to any type, without a word from the
compilers. The local is then rejected at its declaration
(`cerastes-unsupported_declaration`)."""),
("""`static struct point { int x; int y; }` is rejected: the other function could return the address of `y`. Otherwise declare the variable at file scope. What is left open:
xref:verifying.adoc#one-static-two-files[The single-unit assumption].""",
"""`static struct point { int x; int y; }` is rejected: the other function could return the address of `y`. Otherwise declare the variable at file scope.

The address may also leave the file without a permission: `return &s;` under `r != NULL` alone, a store in a global or through a pointer, an argument of a function defined elsewhere. That function may still
return it one day under a permission of its own. So a `static` local whose address leaves in such a way is rejected as well, with no exception for its type, where the file calls a function defined elsewhere, or through a function type, that
hands back any permission or heap memory, and also where the local owns heap memory. """ + KEEP + """

What is left open: xref:verifying.adoc#one-static-two-files[The single-unit assumption].""")])
edit(P + 'verifying.adoc', [(
"""in a function that owns what its parameter points to, it takes the parameter to be another object than the one
`where` returns, although the other file may pass `where()` itself.""",
"""in a function that owns what its parameter points to, it takes the parameter to be another object than its own `static` local, or than the one
`where` returns, although the other file may pass `where()` itself, also where `where` promises no permission."""),
("""function where it verifies its file. A `static` local that this file hands out with a permission (`cerastes_owns(*r)`, `cerastes_reads(*r)`, `cerastes_live(r)`)
is not left to that trust: where the other function hands back a permission too, cerastes rejects the local unless it can list every address of the local that the result
could be (xref:memory.adoc#static-locals-callbacks[Calls that may come back]). An address handed out without a permission gives the other file no right to the object, and
that it takes none is trusted.

*A known gap: a wrong program can be reported as verified* where a function defined elsewhere that hands back heap memory (`cerastes_owns_block(r)`, an `owning`
result) returns the address of such a `static` local instead. It is trusted to return a block of its own. Declare the variable at file scope, where contracts can name it.
""",
"""function where it verifies its file. The address of a `static` local is not left to that trust. Where it can reach another file, with a permission or without one, and a function defined elsewhere that this file calls hands back a
permission or heap memory, cerastes rejects the local unless it can list every address of the local that the result could be
(xref:memory.adoc#static-locals-callbacks[Calls that may come back]). Still trusted, as for a file-scope variable: a function defined elsewhere writes an object only while its contract gives it the right. A
`static const` array is not covered by this rejection.
""")])
