# Part B (Commit 4): contract types. The rule in short (record 0076 wins: items 1, 3, 4, 5, 6, 8, 12, 18, "Not built")

A typedef of a function type whose declarator carries at least one `requires` or `ensures` after its parameter list is a **contract type** K:
```c
typedef bool int_predicate(int x) CERASTES_REQUIRES(x >= 0) CERASTES_ENSURES(r, !r || x < 100);
int count(int_predicate *p, int n) CERASTES_REQUIRES(p != NULL && n >= 0);
```
A call through `p` must meet K's `requires` (`precondition` at the call, the note at the typedef's clause) and learns K's `ensures`; a function that becomes
an `int_predicate *` is proved to meet K where it becomes one (`function-type:<row category>` at the conversion, the note at the clause). `p != NULL` is all the user writes about the
pointer (`null-dereference` at the call without it).

**B1. Which K.** One K per typedef, named by the typedef (`c_name` = `int_predicate`), `loc` the typedef's declaration; `typedef int_predicate U;` is the same K. K is read from each
declaration's own type (`declared_type`), following typedefs of the **unstripped** type to the `tk_routine` node that holds the attributes. A spelling in which the contract is lost
is refused where it can be told (P94 (d), `$S/edg-backend-report-1.md`, says which). The composite type is never read.
**B2. The contract** is read as a function's is (parameters by position, the result by its name), **under the rules of a contract on a function without a body** (no predicate instance: 0069 item 4;
rule P: 0037 item 12; 0052 item 2a; 0054 item 2), and a function with a body's where those are narrower. Both synthesized methods carry it, clause for clause (`check.cpp` compares them node for node when
`FnType::contracted`); the dispatcher has `fp != NULL` after it, then item 8's implicit atoms. K's contract is checked for well-formedness once, at the typedef's lines.
A contract type that nothing uses is treated as a declared-only function that nothing calls is today (same errors, same silence).
**B3. Two function types are never mixed.** Two contract types of one signature, and a contract type and the plain type of its signature, are different types: assignment, argument, return, initializer, `?:`
arms, `==`, `!=`: refused, with a message that names both and says that a conversion between function types is not supported (M8). The front end says nothing here (record item 3).
A function's name converts to either.
**B4. Refused** (existing tags, a text that names the form and its home; each a pin): a function declared through a contract type (`int_predicate f;`: read from each declaration's own type); a marker, `owning` or
`not_invalidating` in K's parameter list; a function-pointer parameter or result of K; a predicate instance in K's contract; `decreases`, `pure`, `predicate` on a typedef (the front end's `wrong_entity_for_attribute`);
a contract on a typedef of a pointer to a function, on an alias-declaration, on a block-scope or member typedef, in a template, on several names, on a parenthesized declarator, on a typedef without a prototype (the front end's); a
second declaration of the typedef with another list or none (the front end's mismatch); a contract on a typedef of `cerastes_seq`'s own shape; `cerastes_string` in K's contract, and a converted function whose contract holds it (record "Not built"; the cost of
accepting it is to be sized: not built now).
**B5. The flag** `RAF_TYPEDEF_FUNCTION_TYPE` goes on `requires` and `ensures` only, by a flag set of their own (not `kContract`, which `decreases` shares), **in Commit 4 and no earlier**.
**B6. Item 8 with contract types.** `fnptr_ext_<k>` is a method without a body whose contract now has output atoms (`owns(*r)`, `owns(*p)`): everything item 8 says of "a method without a body" (handed-out `static` locals, rules (A) to (C), the lent
amount) applies to it unchanged; so do record 0052's covers and 0055's clauses for a function without a body.
**B7. Pages and flips.** F3: `tests/annotations/negative/requires_on_typedef.cpp` becomes a positive; `requires_on_alias.cpp` and `requires_on_function_pointer.cpp` keep their lines. No other `expect:` line changes, no other
existing program's Viper. The "Annotations" page (the orchestrator).

**Gates.** Nothing of Part B is in Commit 3. New tests are written outside the tree (`$S/part-b-tests/`) until I say that Commit 3 has landed.
