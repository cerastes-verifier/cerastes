# Drafts of the record amendments that M5b's pin move files (question 1005)

The fork's rules as built, one block per rule. The pin move files each in the record named, when cerastes's behaviour
changes. **All are filed (2026-12-26, the pin move's Commit R): the records are the text in force, this file is history.** "Fork" is the organization's EDG fork; the commits are on its `cerastes`.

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

## 2. `RAF_FIRST_DECLARATION` (record 0006, where `predicate` and `pure` forbid constant evaluation; record 0007, "P"): **filed on 2026-12-26** in 0007 (and a pointer in 0006)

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

## 3. An error in a lambda of a contract is never silent (record 0007, "J" and the `decltype` limit; commit R): **filed on 2026-12-26** in 0007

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

## 4. A redeclared typedef keeps every contract inside its type (record 0076 item 12; question 744, the owner's (b)): **filed on 2026-12-26** in 0076, behind item 12

A typedef declared again (an alias-declaration and an alias template too) whose type differs from the first one's in a contract of a function type **anywhere
inside it**, behind pointers, references, arrays, member pointers, parameters and results, is EDG's error #3607 (`attr_redeclaration_mismatch`), at the later
declarator with a note at the first declaration. Before, EDG kept the first declaration's type and the second one's contract was gone: `typedef int (*FP)(int);
typedef first_fn *FP;`. Two spellings of one type, and equivalent contracts written on two typedefs, are accepted. Where the two types cannot be compared place by
place (a type that depends on a template parameter), the error is given when either side has a contract. Feature macro `EDG_TYPEDEF_REDECLARATION_ATTRIBUTES`; no IL change.
**What stays silent in EDG and is refused by cerastes** (run on `m4.7`'s build, 2026-12-23): a C23 redefinition of a tag whose member differs in a contract
(`unsupported_declaration`; it needs this check or its own when M8 opens it); a structure defined in a block; every template. The pin move flips the two tests of the stated limit (`fnptr_*`, "the
second declaration's contract is not read"), tests the macro where the attributes are registered, and removes the page's rule.

## 5. In C, a contract can name a structure that is completed later (record 0076; question 745, the owner's (b)): **filed on 2026-12-26** in 0076, behind item 12

An attribute with the flag `RAF_INCOMPLETE_PLACE_OPERANDS` (0x20; feature macro `EDG_INCOMPLETE_PLACE_OPERAND_ATTRIBUTES`) can pass, in C, a place `*p` of a structure or union type
that is incomplete there to a function declared with `...` (`cerastes_owns`, `cerastes_reads`, ...): `struct w; typedef void cb_fn(struct w *self) CERASTES_REQUIRES(cerastes_owns(*self));
struct w { cb_fn *cb; int n; };`. The argument is read where it is written, and every name in it means what it means there; only the completeness of the type is
checked later, at the end of the unit: a type that is never completed is today's error, at the operand. The IL is the one of the same contract written after the structure.
**Not opened, on purpose:** (1) **a member** (`self->n > 0`) before the structure is completed. Reading the contract late would open it, but the contract would then see the declarations that
follow it, and some change its meaning without a diagnostic; bounded to C it is a larger change, and the owner left it an error (question 1019, 2026-12-23). (2) **C++**, where the completion can change which function the contract calls (a base
class, a conversion function, a friend found by its argument) or what `*(D *)p` is; `cerastes::owns(*p)` accepts an incomplete type already. The pin move sets the flag on `requires`, `ensures` and `decreases` and
flips `tests/annotations/negative/fn_type_contract_owns_incomplete.c`; it pins `void f(struct w *p) CERASTES_REQUIRES(cerastes_owns(*p)) { struct w { int n; }; }`, whose structure only the body completes.

## 6. The front end reports what changes the preprocessor's state (record 0074 item 18; Part P, session 2): **filed on 2026-12-26** in 0074, item 18

Feature macro `EDG_PREPROCESSING_EVENTS`. An embedding program that asks (`request_preprocessing_events`, before the front end runs) reads in `back_end()` the list of
every expansion of `__COUNTER__` and every execution of a pragma operator, in order, each with its position and the macro invocations it stands in, outermost first. The event is raised where
the counter increments and where the operators run, so no paste, second lexing, `-D` macro or system header goes around it; a skipped group raises none. **The chain is the front end's own**, made for this:
its rule is that every invocation whose expansion can have contributed, removed or enabled the event's token, or a token of the text that led to it, is in it; it can hold more. **The macro invocation
records in the IL must not be used for it:** in `#define W(x) ANN(__COUNTER__ >= 0)`, `W(1)` they give `__COUNTER__` the parent `W` and leave the annotation out, and a `_Pragma` in an argument runs after the invocations around it
have ended. Nobody who has not asked can read an empty list (an assertion).
**What the events do not show:** what another compiler expands and this reading does not (an annotation between a macro's name and its parenthesis; `__VA_OPT__`). That is question 1020's comparison of the two readings (record 0011 item 4).
The pin move asks for the events and refuses an event whose chain holds a macro of `<cerastes.h>`; whether an event outside every annotation is then accepted (today every `__COUNTER__` and `_Pragma` in an own file is refused) is the pin move's plan to say,
with the comparison as the second net. A kind of event that the reader does not know is refused.

## 7. A lemma's attribute-declaration, and a ghost statement, stand alone (record 0074 item 13; Part A1): **filed on 2026-12-26** in 0074, item 13

An attribute-declaration, or a null statement, whose attribute has spec-only code carries nothing else: another attribute (in the same or another list, standard, GNU or Microsoft), an alignment specifier, `__extension__` or a linkage
specification without braces is one error at it, in C23 and C++20. `[[]]`, a trailing comma and a `using` prefix are no attribute; a label or `case` before the statement stays, with a GNU attribute behind its colon (the label's in both readings). Before, the front end took each of them and
dropped it, and another compiler, for which the macro is nothing, bound it to the next declaration: a wrong program verified (2026-12-14), closed since by the anchor of `CERASTES_LEMMA`. The rule holds without the anchor, which becomes the second net.

## 8. The front end reports every attribute that is not registered (record 0011 item 7; Part A2): **filed on 2026-12-26** in 0011, items 4 and 7

A kind of draft 6's events: raised where an attribute is scanned, whatever the front end thinks of it and whether it keeps it, with its syntax, namespace and name as written. The table of the attribute positions (`internal/pending/m5b/s2/tables/table-TA.md`)
shows why: the IL keeps nothing of an attribute-declaration at file, namespace or class scope, before `static_assert`, `using enum` and `extern "C"`, around a class or enumeration without a declarator, on a type-id (`sizeof`, a cast, a compound literal), of `(void)`, and `cerastes verify` writes a Viper program for each today. It reports all of them, not the dropped
ones alone: about thirty places drop one, and no list of them is sound. A diagnostic was no carrier: a pragma in the source silences it.
The pin move matches each event to the IL's attribute entry of the same name at the same whole position (`seq`, `column`, `orig_seq`, `orig_column`: on the first two alone a dropped attribute in a macro's argument hides behind its neighbour), applies the allow-list of 0011 item 7, and refuses an event of an own file that has no entry and is not allowed. The front end's own `noreturn` (`__builtin_trap()`, a declaration of `_Exit`) raises events too and stays accepted. It then also refuses what the IL holds and cerastes never looked at (attributes of `using` declarations, `using` directives and namespaces) and three forms in which compilers differ today: `sizeof(int __attribute__((mode(__QI__))))` (1 for EDG and gcc, 4 for clang), `using T = int * alignas(16);` (dropped by EDG, applied by gcc).

## 9. A preprocessing condition whose arithmetic wraps is an error (record 0022; Part I): **filed on 2026-12-23** (questions 1021 and 1027: in `main`'s pin with `q1020-main`)

The front end's diagnostic `pp_value_wraps` (a remark by default, so nothing changes for others) reports a value in `#if`, `#elif` or a parameter of `#embed` or `__has_embed` that is not the mathematical result: an unsigned or signed operation that does not fit, unary minus of a nonzero unsigned value, `INTMAX_MIN % -1`, a left shift of a
negative value or into the sign bit, a count not less than the width, a conversion that changes the value (`-1 > 0u`). An operand that is not evaluated reports nothing, and neither does a literal that does not fit its type (record 0011 item 4 (d) refuses it). Raised with `--diag_error` it is an error in system headers too.
The driver raises it (`src/driver/verify_main.cpp`). No standard header of the workstation raises it (338 compiles, clang mode).

## 10. In C, spec-only code cannot declare a name that a declaration out of sight holds (record 0074 items 14 (iv) and 16 (b); Part C, session 3): **filed on 2026-12-26** in 0074, items 14 and 16

Where a call of an undeclared function is only a warning (the C modes that emulate gcc and clang, cerastes's among them), the call declares a real function implicitly. A lemma of that name defined afterwards was a second function, with a warning, and the earlier call named the real one: `int g(void) { return b(1); }`, then the lemma `b`. It is now the
error "was declared before: spec-only code cannot redeclare it", at the ghost declaration, for functions and variables, wherever the earlier declaration stands (a body, an operand that is not evaluated, a contract, another lemma, the lemma's own parameter list). In C++ no such declaration exists. The uniqueness rule of 0074 item 16 (b) over the whole IL stays as the second net.
No program reaches either of the two second nets of Audit F3 (notes n1, n2): the reasons stand in the fork's comments; over EDG's own tests the first was asked 358 times and never fired.
**What stays:** a call of an undeclared function, or a block-scope `extern` declaration, inside a lemma's body declares a real external name. cerastes refuses both (a lemma's body holds neither).

## 11. Spec-only code cannot declare a structured binding (record 0074 item 14 (i); found by session 3's lane C): **filed on 2026-12-26** in 0074, item 14

`[[cerastes::ghost(auto [c, d] = arr)]];` at file or namespace scope was accepted and the names were not marked: real code in the namespace could name the ghost `c` where the erased program names `::c`. cerastes refused every such program by its own rules (no ghost global; the net over references). It is now the error of a wrong form, as in a block. Of all the other forms of a simple declaration tried
(several declarators, tags, anonymous unions, `extern`, `auto`, a variable template, C++26's `_`), none leaves a name unmarked.

## 12. The front end's own attributes raise no event (draft 8; session 3): **filed on 2026-12-26** in 0011

The types of fourteen builtin functions are texts of the front end with `__attribute((noreturn))`; scanning one raised an attribute event at the place of the function's first use. It raises none now, so the pin move's reader needs no exception for `noreturn`: an event without an entry in the IL is an attribute that the program wrote.

## 13. A set of functions that mixes ghosts and real ones (record 0074 item 14, "Hiding by lookup", and item 16; Part O, session 3, with its audit's fixes): **filed on 2026-12-26** in 0074, items 14 and 16

Outside ghost code and contracts, in C++ (and in C with `overloadable`):
- **A call** of a set that holds a ghost must select a real function; no viable function, an ambiguity, or a selected ghost (a deleted one too) is the error at the name, a hard one also in a requires-expression and SFINAE.
- **Any other use of the name** of such a set is the error where it stands: an argument (`apply(h)`), `&h`, an initializer, a template argument, and also a parenthesized callee, `(h)(x)`. The number of functions in the set changes what deduction and a target type do, though no ghost is selected by anything.
- **A real function counts only where ordinary lookup sees it.** A friend that only argument-dependent lookup finds does not: the erased program's lookup goes on to the enclosing scope, so a set of ghosts and such a friend is refused like a set of ghosts alone (Audit O and C, item 1: `h(K())` called the friend, the erased program the outer `h`).
- **A using-declaration that names only ghosts** is the error where the named namespace has a using-directive: the erased lookup goes on through it and can name another function (item 2 of the audit; the first form of the part had left the rule out for a wrong reason). Without a using-directive the erased program does not compile, and nothing is refused. A using-declaration of a set with a ghost leaves out its hidden friends, which the front end would make visible (EDG bug 0034; the re-read's finding).
- **The `cleanup` attribute** with such a set is the error (the front end had dropped the attribute with a warning, and the erased program cleans up).
- **In a template,** a set with exactly one real function is that function, as in the erased program. A set and a single function differ when a template's expression is scanned again for an instance: the set shows functions declared after the template (EDG bug 0033). Without this a real function was selected that the erased program does not see, and no refusal can notice that (found by a random comparison of programs with and without their ghosts).
- **Ghost code declares no real entity:** a function, a friend function or an `extern` variable declared in a block of ghost code is an error (`extern alignas(64) int v;` in a lemma's body changed the alignment of the real `v`), and so is a generic lambda in ghost code, where the rule does not look. cerastes refuses all of them already (item 16: a lemma's locals).
**What is refused though the erased program compiles:** `(h)(x)`; a requires-expression over a mixed set where nothing at all is viable (a lemma named like a customization point, `size`, reaches into the library that way); a template that uses the set as a value and is instantiated after a later ghost overload.
**What still differs silently, and is owed before item 16's refusals, or M5's and M7's, are lifted** (none verifies a wrong value today: 120 programs run at the pin `c8a18a5c47` on 2026-12-24, one line each in `internal/pending/m5b/s3/probes/results.txt`; 100 are refused, 20 accepted, each of these with the value of a native build or without a native build at all): (1) an instantiation, or a concept's or trait's value, that ghost code or a contract makes first is kept (`internal/notes/m5b.md`, "Owed by M5" 6); (2) an attribute on `struct Y *` before `Y` is defined (`packed`, `aligned`)
changes `Y`, in ordinary code too (clang and gcc: no), so cerastes has to refuse the attribute everywhere, and does; (3) a function, friend or `extern` variable declared in a lambda of a contract of a template, or in a generic lambda of any contract; (4) a ghost that hides a class template of an outer scope changes how `t.h < 3 > (0)` is read; (5) in C, a call of an undeclared function in ghost code declares a real function `int f()`; (6) a pragma between an annotation's parentheses: `_Pragma` is refused; a `#pragma` line in a macro's argument is read as gcc
reads it and refused by clang; in a hand-written `[[...]]` clang and g++ ignore `#pragma pack` and EDG applies it (what protects cerastes there is its refusal of packed structures: whoever lifts it needs a rule first).
**No list of forms is known to be complete:** three audit rounds found new ones each time. A candidate that would close the class, **not measured**: the front end run again over the program without its annotations and the results compared, as question 1020 does with the tokens. What it would not show, and what it costs: `internal/notes/m5b.md`, "Owed by M5" 6.
**For the session that lifts item 16's refusals** (a lemma in a namespace, a lemma that shares its name, templates): these rules, the all-ghost rule and the single-name rule are what it stands on; the encoder's own sweep stays as the second net until then. 23,500 random programs on the final code, each with its ghosts and erased (about as many on earlier states): none different but where EDG's own bug 0034 shows, and one that clang and g++ reject.
