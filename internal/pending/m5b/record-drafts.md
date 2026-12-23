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

**Filed on 2026-12-23** (question 1010 (c)): record 0007 has the amendment, and `main`'s pin is the old one with this one fix (`76cfd06573`).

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

## 4. A redeclared typedef keeps every contract inside its type (record 0076 item 12; question 744, the owner's (b))

A typedef declared again (an alias-declaration and an alias template too) whose type differs from the first one's in a contract of a function type **anywhere
inside it**, behind pointers, references, arrays, member pointers, parameters and results, is EDG's error #3607 (`attr_redeclaration_mismatch`), at the later
declarator with a note at the first declaration. Before, EDG kept the first declaration's type and the second one's contract was gone: `typedef int (*FP)(int);
typedef first_fn *FP;`. Two spellings of one type, and equivalent contracts written on two typedefs, are accepted. Where the two types cannot be compared place by
place (a type that depends on a template parameter), the error is given when either side has a contract. Feature macro `EDG_TYPEDEF_REDECLARATION_ATTRIBUTES`; no IL change.
**What stays silent in EDG and is refused by cerastes** (run on `m4.7`'s build, 2026-12-23): a C23 redefinition of a tag whose member differs in a contract
(`unsupported_declaration`; it needs this check or its own when M8 opens it); a structure defined in a block; every template. The pin move flips the two tests of the stated limit (`fnptr_*`, "the
second declaration's contract is not read"), tests the macro where the attributes are registered, and removes the page's rule.

## 5. In C, a contract can name a structure that is completed later (record 0076; question 745, the owner's (b))

An attribute with the flag `RAF_INCOMPLETE_PLACE_OPERANDS` (0x20; feature macro `EDG_INCOMPLETE_PLACE_OPERAND_ATTRIBUTES`) can pass, in C, a place `*p` of a structure or union type
that is incomplete there to a function declared with `...` (`cerastes_owns`, `cerastes_reads`, ...): `struct w; typedef void cb_fn(struct w *self) CERASTES_REQUIRES(cerastes_owns(*self));
struct w { cb_fn *cb; int n; };`. The argument is read where it is written, and every name in it means what it means there; only the completeness of the type is
checked later, at the end of the unit: a type that is never completed is today's error, at the operand. The IL is the one of the same contract written after the structure.
**Not opened, on purpose:** (1) **a member** (`self->n > 0`) before the structure is completed. Reading the contract late would open it, but the contract would then see the declarations that
follow it, and some change its meaning without a diagnostic; bounded to C it is a larger change, and the owner left it an error (question 1019, 2026-12-23). (2) **C++**, where the completion can change which function the contract calls (a base
class, a conversion function, a friend found by its argument) or what `*(D *)p` is; `cerastes::owns(*p)` accepts an incomplete type already. The pin move sets the flag on `requires`, `ensures` and `decreases` and
flips `tests/annotations/negative/fn_type_contract_owns_incomplete.c`; it pins `void f(struct w *p) CERASTES_REQUIRES(cerastes_owns(*p)) { struct w { int n; }; }`, whose structure only the body completes.

## 6. The front end reports what changes the preprocessor's state (record 0074 item 18; Part P, session 2)

Feature macro `EDG_PREPROCESSING_EVENTS`. An embedding program that asks (`request_preprocessing_events`, before the front end runs) reads in `back_end()` the list of
every expansion of `__COUNTER__` and every execution of a pragma operator, in order, each with its position and the macro invocations it stands in, outermost first. The event is raised where
the counter increments and where the operators run, so no paste, second lexing, `-D` macro or system header goes around it; a skipped group raises none. **The chain is the front end's own**, made for this:
its rule is that every invocation whose expansion can have contributed, removed or enabled the event's token, or a token of the text that led to it, is in it; it can hold more. **The macro invocation
records in the IL must not be used for it:** in `#define W(x) ANN(__COUNTER__ >= 0)`, `W(1)` they give `__COUNTER__` the parent `W` and leave the annotation out, and a `_Pragma` in an argument runs after the invocations around it
have ended. Nobody who has not asked can read an empty list (an assertion).
**What the events do not show:** what another compiler expands and this reading does not (an annotation between a macro's name and its parenthesis; `__VA_OPT__`). That is question 1020's comparison of the two readings (record 0011 item 4).
The pin move asks for the events and refuses an event whose chain holds a macro of `<cerastes.h>`; whether an event outside every annotation is then accepted (today every `__COUNTER__` and `_Pragma` in an own file is refused) is the pin move's plan to say,
with the comparison as the second net. A kind of event that the reader does not know is refused.

## 7. A lemma's attribute-declaration, and a ghost statement, stand alone (record 0074 item 13; Part A1)

An attribute-declaration, or a null statement, whose attribute has spec-only code carries nothing else: another attribute (in the same or another list, standard, GNU or Microsoft), an alignment specifier, `__extension__` or a linkage
specification without braces is one error at it, in C23 and C++20. `[[]]`, a trailing comma and a `using` prefix are no attribute; a label or `case` before the statement stays, with a GNU attribute behind its colon (the label's in both readings). Before, the front end took each of them and
dropped it, and another compiler, for which the macro is nothing, bound it to the next declaration: a wrong program verified (2026-12-14), closed since by the anchor of `CERASTES_LEMMA`. The rule holds without the anchor, which becomes the second net.

## 8. The front end reports every attribute that is not registered (record 0011 item 7; Part A2)

A kind of draft 6's events: raised where an attribute is scanned, whatever the front end thinks of it and whether it keeps it, with its syntax, namespace and name as written. The table of the attribute positions (`internal/pending/m5b/s2/tables/table-TA.md`)
shows why: the IL keeps nothing of an attribute-declaration at file, namespace or class scope, before `static_assert`, `using enum` and `extern "C"`, around a class or enumeration without a declarator, on a type-id (`sizeof`, a cast, a compound literal), of `(void)`, and `cerastes verify` writes a Viper program for each today. It reports all of them, not the dropped
ones alone: about thirty places drop one, and no list of them is sound. A diagnostic was no carrier: a pragma in the source silences it.
The pin move matches each event to the IL's attribute entry of the same name at the same whole position (`seq`, `column`, `orig_seq`, `orig_column`: on the first two alone a dropped attribute in a macro's argument hides behind its neighbour), applies the allow-list of 0011 item 7, and refuses an event of an own file that has no entry and is not allowed. The front end's own `noreturn` (`__builtin_trap()`, a declaration of `_Exit`) raises events too and stays accepted. It then also refuses what the IL holds and cerastes never looked at (attributes of `using` declarations, `using` directives and namespaces) and three forms in which compilers differ today: `sizeof(int __attribute__((mode(__QI__))))` (1 for EDG and gcc, 4 for clang), `using T = int * alignas(16);` (dropped by EDG, applied by gcc).

## 9. A preprocessing condition whose arithmetic wraps is an error (record 0022; Part I): **filed on 2026-12-23** (questions 1021 and 1027: in `main`'s pin with `q1020-main`)

The front end's diagnostic `pp_value_wraps` (a remark by default, so nothing changes for others) reports a value in `#if`, `#elif` or a parameter of `#embed` or `__has_embed` that is not the mathematical result: an unsigned or signed operation that does not fit, unary minus of a nonzero unsigned value, `INTMAX_MIN % -1`, a left shift of a
negative value or into the sign bit, a count not less than the width, a conversion that changes the value (`-1 > 0u`). An operand that is not evaluated reports nothing, and neither does a literal that does not fit its type (record 0011 item 4 (d) refuses it). Raised with `--diag_error` it is an error in system headers too.
The driver raises it (`src/driver/verify_main.cpp`). No standard header of the workstation raises it (338 compiles, clang mode).
