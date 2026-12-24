"""pages_s.py <11|821|823>: the page texts of Part S's three commits; each later commit removes the gap it closes."""
import sys
from pg import edit, P
G1 = """* A structure with members of several types: beside a function that returns an `+int *+`, cerastes knows that the pointer may be the `k` of
  `+static struct { unsigned char c; int k; } s;+`, but not that the other file may return the address of `s` itself, or of `s.c`, as an `+int *+`.
"""
G2 = """* A structure with several members beside a function that returns a pointer to that same structure: the other file may return the address of a later member
  as a pointer to the whole.
"""
G3 = """* A function defined elsewhere that hands back heap memory (`cerastes_owns_block(r)`, an `owning` result) is trusted to return a block of its own; it may
  return the address of such a local instead.
"""
HEAD = """
*Known gaps: a wrong program can be reported as verified* where the other file returns such a `static` local through a `+void *+` in one of these ways. A
variable at file scope, which contracts can name, has none of them.

"""
if sys.argv[1] == '11':
    edit(P + 'memory.adoc', [(
"""through a function pointer, such a local is not supported yet if it owns heap memory, or if one of
those functions returns a pointer that could point into it in a way cerastes cannot tell apart from the local (a
structure inside it, an element of an array inside it, an `unsigned` or an enumeration where the local is an `int`, another
structure without a tag that has the same members): it is rejected at its declaration
(`cerastes-unsupported_declaration`). Declare it at file scope.""",
"""through a function pointer, such a local is not supported yet if it owns heap memory, or if one of
those functions hands back a permission (`cerastes_owns(*r)`) on an object of another type than the local's own: that function may
have kept the address of the local, and through a `+void *+` it can return it as a pointer to any type, without a word from the
compilers. The local is then rejected at its declaration
(`cerastes-unsupported_declaration`). The types that are accepted are the local's own and those of its integer, enumeration, `bool` and
pointer members outside every array (`+int *+` for a `static struct { int a; int b; }`). Otherwise declare the variable at file scope. What is left open:
xref:verifying.adoc#one-static-two-files[The single-unit assumption].""")])
    edit(P + 'verifying.adoc', [(
"""(`+void *p = where(); return p;+`), breaks that trust without a word from the compilers. cerastes refuses such a
function where it verifies its file.""",
"""(`+void *p = where(); return p;+`), breaks that trust without a word from the compilers. cerastes refuses such a
function where it verifies its file. A `static` local whose address this file hands out is not left to that trust where the other
function hands back a permission (`cerastes_owns(*r)`, `cerastes_reads(*r)`, `cerastes_live(r)`) on an object of a type that is none of the local's: cerastes
rejects the local (xref:memory.adoc#static-locals-callbacks[Calls that may come back]).
""" + HEAD + (G1 + G2 + G3).rstrip('\n'))])
elif sys.argv[1] == '821':
    edit(P + 'memory.adoc', [(
"""The types that are accepted are the local's own and those of its integer, enumeration, `bool` and
pointer members outside every array (`+int *+` for a `static struct { int a; int b; }`). Otherwise declare the variable at file scope. What is left open:""",
"""Two types are accepted: the local's own, and for a structure whose members, those of nested structures
included, all have one type and are no arrays, that type (`+int *+` for a `static struct { int a; int b; }`, but not for a
`static struct { char c; int k; }`). Otherwise declare the variable at file scope. What is left open:""")])
    edit(P + 'verifying.adoc', [("on an object of a type that is none of the local's: cerastes\nrejects the local", "on an object of another type than the local's: cerastes\nrejects the local"), (G1, "")])
else:
    edit(P + 'memory.adoc', [(
"""Two types are accepted: the local's own, and for a structure whose members, those of nested structures
included, all have one type and are no arrays, that type (`+int *+` for a `static struct { int a; int b; }`, but not for a
`static struct { char c; int k; }`). Otherwise declare the variable at file scope. What is left open:""",
"""Two outputs are accepted, each on what the result itself points to (`cerastes_owns(*r)`, not `cerastes_owns(r->in)`): a pointer to the local's own type where the local is a single scalar or a structure
with exactly one scalar member; and, for a structure whose members, those of nested structures included, all have one type and are no arrays, a pointer to that type
(`+int *+` for a `static struct { int a; int b; }`, but not for a `static struct { char c; int k; }`). A `+struct point *+` beside a
`static struct point { int x; int y; }` is rejected: the other function could return the address of `y`. Otherwise declare the variable at file scope. What is left open:""")])
    edit(P + 'verifying.adoc', [
("""function where it verifies its file. A `static` local whose address this file hands out is not left to that trust where the other
function hands back a permission (`cerastes_owns(*r)`, `cerastes_reads(*r)`, `cerastes_live(r)`) on an object of another type than the local's: cerastes
rejects the local (xref:memory.adoc#static-locals-callbacks[Calls that may come back]).
""" + HEAD + G2 + G3.rstrip('\n'),
"""function where it verifies its file. A `static` local that this file hands out with a permission (`cerastes_owns(*r)`, `cerastes_reads(*r)`, `cerastes_live(r)`)
is not left to that trust: where the other function hands back a permission too, cerastes rejects the local unless it can list every address of the local that the result
could be (xref:memory.adoc#static-locals-callbacks[Calls that may come back]). An address handed out without a permission gives the other file no right to the object, and
that it takes none is trusted.

*A known gap: a wrong program can be reported as verified* where a function defined elsewhere that hands back heap memory (`cerastes_owns_block(r)`, an `owning`
result) returns the address of such a `static` local instead. It is trusted to return a block of its own. Declare the variable at file scope, where contracts can name it.""")])
