from pg import edit, P
edit(P + 'annotations.adoc', [(
"""arguments are constants (`-1` is none yet) or variables, or for a parameter that holds a list by reference the address of a link or of such a local. Anything else is `cerastes-unsupported_expression`.""",
"""arguments are values that are only read: constants, variables, arithmetic and comparisons over them (`-1`, `i - 1`), a member, an element or the
object behind a pointer (`p->value`, `a[i]`, `*p`); cerastes reads each of them before the call, and an error in it is reported at the argument. For a
parameter that holds a list by reference the argument is a variable, or the address of a link or of such a local. A call, an assignment, `++` or a comma
in an argument, and anything else, is `cerastes-unsupported_expression`: write it as a statement of its own first.""")])
