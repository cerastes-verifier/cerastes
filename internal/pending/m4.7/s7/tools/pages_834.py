"""Questions 834 and 835: the pages' sentences."""
from pg import edit, P
edit(P + 'verifying.adoc', [(
"""  variadic functions, `CERASTES_REQUIRES` on `main`, a
  `main` declared not to return,""",
"""  variadic functions, in C a function with a body that is declared `inline` without `static` (C lets a call run the definition of another file instead:
  write `static inline`; a pure function or a predicate may be `inline`), `CERASTES_REQUIRES` on `main`, a
  `main` declared not to return,""")])
edit(P + 'annotations.adoc', [(
"""contract is not read, and its body is not checked; one that only `cerastes_forall` names is inlined at the
quantifier (<<forall>>).
""",
"""contract is not read, and its body is not checked, except that no pure function and no predicate, read or not, may use a global variable (a standard library's included) or a function
that is neither pure nor a predicate: another file can call it as an ordinary function. That holds for a name in a `sizeof`, a `decltype` or a `static_assert`
too, and such a body holds no lambda, no `asm` statement and no `+__func__+`. One that only `cerastes_forall` names is inlined at the
quantifier (<<forall>>).
""")])
