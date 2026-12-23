# Drafts of the record amendments that M5b's pin move files (question 1005)

The fork's rules as built, one block per rule. The pin move files each in the record named, when cerastes's behaviour
changes; nothing here is in force before that. "Fork" is the organization's EDG fork; the commits are on its `cerastes`.

## 1. Every declarator gets the registered attributes written before the declaration (record 0007)

A registered attribute in front of a declaration with several declarators belongs to each of them. Before fork commit
"every declarator gets ..." (session 1), an attribute with `RAF_MUST_MATCH` was removed from the list the declarators
share when the first of them already had it, and the later ones lost it without a diagnostic. **This was unsound in
cerastes** (every version since the entity-attached attributes, record 0006): with

    void aa(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g));
    CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g)) void aa(void), bb(void) CERASTES_ENSURES(1);

`bb` kept only `ensures(1)`, and a caller that sets `g = 0` and calls `bb` **verified** (2026-12-23, Silicon, today's pin, C23
and C++20: `internal/pending/m5b/s1/probes/lead-hole2/h1.c`, `h1.cpp`; the twin with the contract behind `bb` is a
`precondition` error). It needed all of: the leading position, two declarators, the first already declared with the same
contract, and another clause on the second (without one the call is refused, `call_without_contract`; a leading contract
that is not lost is refused, `contract_not_after_parameters`). After the pin move `bb` has the attribute and cerastes
refuses it for its position. The pin move adds the two programs as must-fail tests.

## 2. `RAF_FIRST_DECLARATION` (record 0006, where `predicate` and `pure` forbid constant evaluation; record 0007, "P")

A registered attribute with the flag 0x10 (it requires `RAF_ENTITY_ATTACHED`; feature macro
`EDG_FIRST_DECLARATION_ATTRIBUTES`), written on a declaration of a function whose first declaration has no attribute
of that name, is EDG's error `attribute "..." did not appear on original declaration` at the attribute, and is not
attached. A later declaration may repeat it or leave it out. Why: `predicate` and `pure` carry
`RAF_NO_CONSTANT_EVALUATION`, which reads the attributes a function has when it is called; a marker that first
appears on a later declaration did not stop an earlier constant evaluation. "First" is decided where the declaration
makes the function's entry (a new bit of the declaration's parse state); where no path sets the bit the answer is the
error. A predeclared function (`operator new`, a builtin) is never first. `extern "C"` declarations of one function
in several namespaces count as one function, and so does a second entry that the front end makes after only
warning about a clash (a `__builtin_*` declared with another type in C). EDG's stock
build scans a template's body at its instantiation in clang mode, so a mark between the definition and the
instantiation is accepted there, and nothing can have been evaluated before it; cerastes's configuration scans the body
at the definition and refuses such a mark (run in session 1's rehearsal). The pin move sets the flag on `predicate` and `pure`.

## 3. An error in a lambda of a contract is never silent (record 0007, "J" and the `decltype` limit; commit R)

The argument of a registered attribute is substituted for each instance of a template, and a lambda in it is scanned
again. The substitution fails, with the one error `bad attribute argument substitution` at the attribute (or the error
the scan itself issued), when the scan finds an error anywhere in the lambda: an issued error, a suppressed one in the
scan's own state, a failed `decltype` in any part of it (parameter, return type, exception specification, body), or an
error type left in what the lambda declares. Before, a lambda that was passed and not called, with a parameter
`decltype(p)` of a function parameter, left an error type in the instance and no diagnostic; cerastes's
`annotation_substitution_error` was the only net (it stays, as a second net).
**What the scan gets wrong is refused** (a contract would silently say something else than its text):
- a requires-expression in such a lambda, satisfied or not: the scan has no template arguments to substitute into it
  and took every one as satisfied (a concept-id is evaluated right and stays accepted);
- a lambda inside a requires-expression in the argument of a contract of a templated declaration, where the declaration
  is written (the lambda was copied outside every check of the substitution, with error types and a wrong constant);
- the definition of a class or union, an enumeration (also without a definition) or a default argument in such a lambda (the instance lost a default member
  initializer, and default arguments were not converted).
This is a list, not a closure: the likely cause (the copy of the lambda is scanned in a template declaration scope) is
upstream's. **Precondition for the session that first verifies a template's contract (M5):** it accepts a lambda there
only after that scope is fixed, or after each accepted form is compared with the tree of the same contract on a function
that is no template; until then cerastes refuses it. Today cerastes verifies no template, and it accepts one body form in
a contract's lambda, `{ return e; }` (a body with a declaration in it, a class, an enumeration, a `static_assert`, an
alias, is `<2 statements>` in the IL and refused: run on 2026-12-23).
Function parameters and the result name inside a lambda that is
scanned again stay unsupported (commit J's limit; M8).
The pin move: the three tests `tests/annotations/negative/forall_function_template_decltype{,_plain_param,_unused}.cpp`
and the page example give EDG's error at the same line.
