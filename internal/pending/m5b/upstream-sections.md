# Sections for the upstream draft (`internal/upstream/attribute-registration.md`), written by M5b's sessions

The pin move adds them to §5 and §6 of the draft (question 1005). The commit names are the lanes'; the assembled ones
are in `internal/notes/m5b.md`. Session 1's:

<!-- from lane q -->
### 5.n Q `fe010cf33c`, `3c2c9532db`, `aaf0debff5`, `f663999699`, `aac8da5bc5`: `RAF_FIRST_DECLARATION` (and `19d5ffbaba` with its note `190caa2499`, before them)

What it does. A registered attribute with the flag `RAF_FIRST_DECLARATION` (which also requires
`RAF_ENTITY_ATTACHED` and a target that is a routine only) has to be on the first declaration of a function for the function to have it. Written on a
declaration of a function whose first declaration has no attribute of that name, it is an error at the attribute
("attribute "ns::name" did not appear on original declaration") and is not attached; a later declaration may repeat
it or leave it out. The first declaration is the one the front end has, written or not: an implicit declaration by a
call in C, a predeclared function (`operator new`, the GNU builtins, used or not), a friend declaration and a
block-scope declaration come first; an explicit specialization of a function template is a first declaration only
if its instance was not referenced before. The declarations of an `extern "C"` function in two namespaces are
declarations of one function, also in the GNU and Microsoft modes, which make a routine for each (`3c2c9532db`).
Where a declaration does not match an
earlier one and the front end only warns and makes a second routine (a builtin function declared with another type;
in Microsoft bugs mode a second definition of an `extern "C"` function), that routine is not new either
(`aaf0debff5`). "Before" is the order of scanning: where the prototype instantiation of a function template is deferred (GNU and
clang modes by default, variadic templates too) its body is scanned where it is instantiated, so a mark between the
definition and the instantiation is accepted; with the deferral off it is the error after a use in the body. Nothing
in a body that has not been scanned can have been evaluated. The macro `EDG_FIRST_DECLARATION_ATTRIBUTES` tells a
program that the front end has the flag.

Why a tool needs it. `RAF_NO_CONSTANT_EVALUATION` (5.14) reads the attributes a function has when it is called, so a
`constexpr` specification function that is marked only on a later declaration can have been evaluated already, and
the value is in the program. With both flags the mark cannot come after a use.

Implementation. The front end's `first_decl` bit is not the test (it is set for a specialization of an instance that
was referenced, and not for a redeclaration of a template). A new bit of the declaration parse state is set only
where a declaration makes the routine; where it is not set, a flagged attribute that the routine lacks is the error,
so that a path that is missing gives an error rather than accepting the attribute. Files: `attribute.c`
(`check_first_declaration_attributes`), `decls.c`, `class_decl.c`, `templates.c`, `decls.h`, `attribute.h`,
`ext_intf.rst`, a pending-change note. Tests: `GH-first-decl` (C++20, 32 errors), `-ok`, `-c`, `-c-ok`, `-gnu`,
`-gnu-ok`, `-clang`, `-clang-ok`, `-clang-body-ok`, `-scope`, `-scope-c`, `-unmatched`, `-unmatched-ok`,
`-clang-nodefer`, `-clang-variadic-ok`, `-unmatched-c`, `-unmatched-c-ok`. Known limit, in P and not in Q (stated in `ext_intf.rst`): in the GNU (not clang) and Microsoft modes a second
routine of the function (an `extern "C"` declaration in another namespace, or a second definition that is only warned
about) is asked for its own attributes only, so `RAF_NO_CONSTANT_EVALUATION` does not refuse a call of one that
leaves the attribute out.

A fix of D that goes before it (`19d5ffbaba`). The attributes written before a declaration are one list for all its
declarators, and attaching it to one declarator could remove attributes from it: a `RAF_MUST_MATCH` attribute that
the first declarator's function already had was lost by the later declarators, without a diagnostic
(`[[edg::r_pre(1)]] void aa(); [[edg::r_pre(1)]] void aa(), bb();` left `bb` without it). Each later declarator now
gets the registered attributes as written. Tests: `GH-decl-list-attrs` (C++20), `-c`, `-err`, `-ok`.

For §6, in the `flags` row of the table: `RAF_FIRST_DECLARATION` (an attribute written on a later declaration of a
function whose first declaration lacks it is an error; requires `RAF_ENTITY_ATTACHED`). A sentence for the text:
an embedding program whose attribute changes what the front end may do with a function registers it with
`RAF_ENTITY_ATTACHED | RAF_NO_CONSTANT_EVALUATION | RAF_FIRST_DECLARATION`, and then finds it on every
declaration-independent use of the function without checking the order of the declarations itself.

<!-- from lane r -->
### 5.x R1 `5a68cb29c4` + `37a500b974`: one failed substitution is one error

With upstream's expansion statements (`e88c89dc43`) the call of a lambda in an attribute of a template is
dependent at the declaration, so the lambda is scanned again for each instance also when its declaration had an
error, and a body error issued by that scan was followed by "bad attribute argument substitution" (one error
more than recorded in three cases of `GH-postfunc-subst-error`). A lambda whose declaration issued an error is
no longer scanned again for a registered attribute (the substitution fails at once), and the substitution error
is left out when the substitution of that argument has just issued an error of its own. Files: `class_decl.c`
(`scan_lambda`), `exprutil.[ch]` (the set of such lambdas), `il.c`, `attribute.c`, `error.h`
(`reported_error_count`). Tests: `GH-postfunc-subst-error`, recordings unchanged.

### 5.y R2 `e1d13e0be3`: an error in a lambda of a registered attribute is never silent

The substitution of J looked for errors in the expression it got. A lambda whose value the argument does not
depend on (passed and not called, or under `sizeof`) could keep an error type in its signature or body with no
diagnostic: a `decltype` of a lambda that is scanned again is suppressed (the scope is a rescan). The
substitution now fails when the scan of the lambda finds an error anywhere: an issued error, one suppressed in
the scan's own expression stack entry, one of a `decltype` of the lambda (nested deductions are not counted), or
an error type left in the call operator's type or a capture. In the body a failing `decltype` is now issued like
any other body error (the statements that follow expect an error: four internal errors before). The preliminary
substitution of the lambda's type is skipped for these lambdas (internal error "missing default rescan info" for
an array bound that names a function parameter). A requires-expression in such a lambda is refused (5.z: also one that holds a lambda): the scan
binds the template parameters to their names only, so the substitution of the requirements has no arguments and
takes each as satisfied (the same happens to a requires-expression in any rescanned lambda, without
attributes: a separate, older problem). Files: `il.c`, `il.h`, `expr.c` (`scan_decltype_operator`,
`scan_requires_expr`), `ext_intf.rst`, `pending_changes/gh-attr-lambda-error.txt`. Tests:
`GH-postfunc-subst-error-lambda` (20 cases, all fail on the parent) and `-lambda-ok` (9 accepted companions).

### 5.z R3 `15bc3c9493`, `a33326287d` (tests `37694e3910`): what a copy of an attribute's lambda leaves undone

Two further ways an instance of a registered attribute got a value its text does not have, both without a
diagnostic and both older than R. (1) A requires-expression written in the argument is evaluated from its stored
representation when the instance's declaration is scanned again, outside the substitution of the attribute, so a
lambda in it was copied without any of the checks above (error types in the IL, `!requires { ... }` true where
C++ says false, internal errors). A lambda inside a requires-expression in a registered attribute's argument of a
templated declaration is now an error where the declaration is scanned ("a lambda is not permitted in this
context"), instantiated or not. (2) The copy of a lambda is scanned in a template declaration scope: a local
class lost its default member initializers, an enumerator stayed a value of the template, and a default argument
was not converted to the type of its parameter (a class was not constructed). A class, an enumeration or a
default argument declared in such a lambda is now the substitution error. Files: `il.c`, `il.h` (the state of the
argument's scan), `attribute.c`, `expr.c`, `class_decl.c`, `decl_spec.c`, `declarator.c`. Tests (each fails on
the parent and passes on the commit): `GH-postfunc-requires-lambda` (11) and `-ok` (4),
`GH-postfunc-subst-error-lambda-local` (8) and `-ok` (3); the edges that already were errors are cases 21 to 28
of `GH-postfunc-subst-error-lambda`. The fix of the copy itself (so that these can be supported) is not made.

