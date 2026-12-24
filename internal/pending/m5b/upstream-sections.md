# Sections for the upstream draft (`internal/upstream/attribute-registration.md`), written by M5b's sessions

The pin move adds them to §5 and §6 of the draft (question 1005). The commit names are the lanes'; the assembled ones
are in `internal/notes/m5b.md`. Session 1's:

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

<!-- question 744 (2026-12-23) -->
### 5.n A contract inside the type of a redeclared typedef (branch `m5b-744`, from the fork's `cerastes` `7ca74c058a`; question 744)

What it does. §5.16's rule that a later declaration of a typedef repeats the flagged attributes of its function type
holds for **the function types inside the typedef's type** (not those of a class's members).
`check_typedef_function_type_attributes` (called by `decl_typedef`, as before, for every redeclaration with the same
type, alias-declarations included, and by `check_alias_template_redecl` for a redeclared alias template) walks the earlier
and the later type in parallel, after `skip_typerefs`: pointers and references, arrays, pointers to members (class, then
member type), routine types (the two attribute lists, then the result, then the parameters pairwise). Members of classes
are not walked. The first difference is the error 3607:

    typedef int F(int x) [[mine::pre(x > 0)]];
    typedef int (*P)(int x);
    typedef F *P;            // Error (before: accepted, and F's contract lost)

Position: when the two types are themselves function types, as in §5.16 (the attribute, else the declarator); a
difference further inside is reported at the later declarator, with the note at the earlier declaration (the attributes
are written on other typedefs). Silent, as they were: the same function typedef, an alias of it, or another typedef with
equivalent attributes at the same place; any redeclaration without flagged attributes.

Types that cannot be walked in parallel (different kinds or parameter counts, two distinct class entries: a type that
depends on a template parameter): the error if `traverse_type_tree` (results, parameters, `this` class, template
arguments) finds a flagged list in either; otherwise accepted. So `typedef U T; typedef F *T;` in a template is an error
at the definition, whatever `U` is later.

The feature macro is `EDG_TYPEDEF_REDECLARATION_ATTRIBUTES` (a program that rests on the check tests it; the older macro
`EDG_TYPEDEF_FUNCTION_TYPE_ATTRIBUTES` says only that the attributes exist). No IL, enumeration or `il_display` change,
no new diagnostic.

| Letter | SHA | Subject |
|---|---|---|
| P1 | `dff5527ddb` | A redeclared typedef must repeat the attributes of the function types inside its type |
| P2 | `40683ddb78` | ... of a dependent type cannot drop them |
| P3 | `436d5a58f2` | Tests only: a list of typedef declarators under the attribute is refused (C++ and C) |
| P4 | `1c84f4d9fc` | Tests only: another parameter count, two specializations in a template |
| P5 | `46630466e3` | Tests only: the note's line and one error per case; a class against a struct |
| P6 | `86a19a1bf5` | A redeclared alias template must repeat them |

Tests (C++20 and C23; recorded on one configuration, the stock clang build, as `default.N`): `GH-typedef-ptr-redecl-err`,
`-err-c`, `-ok`, `-ok-c`, `-dep-err`, `-dep-ok`, `-alias-err`, `-alias-ok`; `GH-typedef-fn-list-err`, `-err-c`, `-ok`,
`-ok-c`. Each case of an error test pins the error's line, the note's line and one error.

Alias templates: each declaration has its own template parameters, so two specializations written alike (`W<U, F *>`
twice) are two entries, which cannot be walked: an alias template with flagged attributes in a template argument of a
dependent specialization is an error when declared twice (fail-closed; walking the template argument lists of two
specializations of one template pairwise would accept it).

Still one of two, with no diagnostic:
- a using-declaration that follows a typedef; two using-directives; two using-declarations in one scope; an inline
  namespace and its parent (§5.16's list, for the pointer forms too);
- **template arguments that differ only in flagged attributes name one specialization** (`S<F *>` and
  `S<int (*)(int)>`), whose members have the type of whichever template-id came first;
- two dependent template-name types of kind `tk_template_param` (`TT<F *>` against `TT<int (*)(int)>`;
  `typename U::template X<F *>` against `X<int (*)(int)>`): the walk accepts them;
- a C23 redefinition of a tag whose member differs (`typedef struct S { int (*f)(int); } T; typedef struct S { F *f; }
  T;`): both declarations name the first entry, so the walk has nothing to see.
IFC modules and several translation units were not examined.

<!-- question 745 (2026-12-23) -->
### 5.n U1 to U5: in C, a place of a type that is completed later (branch `m5b-745`, from `7ca74c058a`; not merged, not pushed)

What it does. A registered, entity-attached attribute with the new flag `RAF_INCOMPLETE_PLACE_OPERANDS` (the feature macro
is `EDG_INCOMPLETE_PLACE_OPERAND_ATTRIBUTES`; the test attributes `edg::r_place`, `edg::r_tplace`, `edg::r_place_post`,
`edg::r_place_list`, `edg::r_place_first`) can name, in an argument of a C program, a place of a structure or union type
that is completed later:

    _Bool owns(...);
    struct w;
    typedef void cb_fn(struct w *self) [[ns::pre(owns(*self))]];
    struct w { cb_fn *cb; int n; };

Without the flag `*self` passed to `...` is the error "incomplete type is not allowed". With it, an indirection (unary
`*`) of an incomplete structure or union type that is passed to an ellipsis is converted as it is when the type is
complete, and the argument's tree is that of the same attribute written after the completion. A program that embeds the
front end uses it for a condition that describes a place without reading it.

The argument is scanned where it is written: every name, macro and pragma in it is that of its position. The only thing
deferred is the completeness of one type, which is checked at the end of the translation unit
(`check_incomplete_place_operands`); a type that is still incomplete is the error at the operand. That includes a tag
that the parameter list of a declaration declares and a tag of a block. A tag that the parameter list of a definition
declares can be completed in the body, and is then accepted: it is one structure. The record of the operands is saved in
a precompiled header and kept per translation unit.

Accepted only in the argument expression itself (the flag is on its expression-stack entry and on no entry pushed inside
it, such as the operand of `sizeof` or `typeof`) and only in an unevaluated argument. A conditional or comma operand, a
variable, subscripting and member access keep their errors. No IL layout, enumeration or `il_display` change.

**The flag has no effect in C++.** A first form accepted C++ too, and there the completion can change what the same text
means, so that the attribute written before it is not the attribute written after it, without a diagnostic:

    bool pred(const B &);
    bool pred(...);
    struct D;
    void f(D *d) [[ns::pre(pred(*d))]];   // calls pred(...)
    struct D : B {};                      // written after this line, it calls pred(const B &)

The same holds for a conversion function or a hidden friend of the completed class, for a cast such as `*(D *)bp` when
`D` turns out to be derived from the class of `*bp` (a reinterpreting cast before, an adjusting one after), and for the
address-of operator of the class in `*&r`. C has none of these (checked also for clang's `overloadable`: a by-value
overload declared before the completion is chosen and refused; the ellipsis stays chosen otherwise). A C++ program can
pass a place of an incomplete class to a function template with a parameter of type `const T &`, which the front end
accepts without the flag; the limits of C++ itself about such a use apply to it.

| Letter | SHA | Subject |
|---|---|---|
| U1 | `a12b846742` | The flag, the end-of-unit check, the tests |
| U2 | `b75a94617a` | A comment only (`attribute.h`) |
| U3 | `b3a94106bc` | The flag takes effect in C only |
| U4 | `736c7b1d3d` | Tests only: the C refusals with the type completed, and further C cases |
| U5 | `0496dd9dfb` | One sentence of `ext_intf.rst` |

(U1 and U2 describe C++ behaviour that U3 removes; for a submission the five are better squashed into one.)

Tests (C23; the accepted ones also in GNU and clang modes, the refusals also in a clang mode): `GH-incomplete-place-c-ok`,
`GH-incomplete-place-c`, and `GH-incomplete-place` (C++: each form that the first version accepted is refused, with the
class completed later).

Limits.

* **A member needs the completion.** `self->n > 0` before the structure is completed is still the error for a pointer
  to an incomplete type. (A function declared before the attribute and defined after the structure, which the
  attribute passes the pointer to, is accepted today.)
* **Why the argument is not scanned late.** Keeping the tokens and scanning them when the type is complete would accept
  `self->n` too, but the scan would then see the declarations that follow the attribute, and some change its meaning
  without a diagnostic. In C++, with `ok(long)` declared, then the attribute `pre(ok(p->n))`, then `ok(int)`, the call at
  the attribute's own position is of `ok(long)` and a late scan's is of `ok(int)`; both are accepted. An operator
  declared later (`bool operator==(E, E)`, with `p->e == A` in the attribute) replaces the built-in comparison the same
  way, with no name in the argument that could be checked. In C a later declaration can make a name visible that the
  attribute's position does not have. The lookup boundary that the front end has for templates hides later symbols
  only, not later changes of an earlier one, and C's lookup does not apply it.
* **Microsoft bugs mode** already accepted an lvalue of an incomplete class passed to `...` in an unevaluated context,
  without ever checking it. In the argument expression of a flagged attribute of a C program the new check applies;
  elsewhere (unflagged attributes, `sizeof` inside a flagged one, C++) that mode behaves as before.

## Session 2 (Parts P, A, I and four small commits; base `088182e8b1`)

### 5.n P `c759f65083`: preprocessing events (`EDG_PREPROCESSING_EVENTS`)

What it does. A program that embeds the front end calls `request_preprocessing_events()` before `edg_main` and reads
in `back_end()` (`first_preprocessing_event()`, `macro.h`) a list of every expansion of `__COUNTER__` and every
execution of a pragma operator (`_Pragma`, and `__pragma` where enabled), in order, each with its position and the
chain of macro invocations it stands in, outermost first. The rule of the chain: every macro invocation whose
expansion can have contributed, removed or enabled the event's token, or a token of the text that led to it, is in
it; it can hold more. The list is in file-scope IL memory (no IL structure changes) and is saved with a precompiled
header. With no request and no PCH processing nothing is recorded. `record_preprocessing_event` is extern so that a
later kind of event can be added to the same list. Test builds: `--list_preprocessing_events`.

Why a tool needs it. A tool that reads the program with a macro expanded that another compiler sees as empty (an
annotation) must know when such an expansion changes the preprocessor's state; a scan of the source text cannot.

Why not the macro invocation records (`MACRO_INVOCATION_TREE_IN_IL`). A name in an argument whose text came from a
replacement list is recorded with the macro of that list as its parent, not the macro whose argument it is
(`#define W(x) ANN(__COUNTER__)`, `W(1)`: the parent of `__COUNTER__` is `W`). A `_Pragma` left as an identifier in an
argument runs after the invocations around it have ended. The front end therefore keeps a small node per invocation
(lexical parent, argument parent, the range of nodes made while it ran), discarded after each outermost invocation.

Limits. The events describe this preprocessing only: a macro that another compiler sees as empty can change what
that compiler expands with no event (`ext_intf.rst`, "What the events do not show"). `back_end()` is not called
after an error. A module or header unit built separately has its events in its own build. Positions inside an
expansion are those of the outermost invocation unless `FULLY_RESOLVED_MACRO_POSITIONS`.

Cost. Recording off: one test per invocation. On: about 60 bytes per invocation of the largest outermost expansion
(262,000 invocations: +17 MB); `#include <bits/stdc++.h>` showed no difference in peak memory.

Tests. `changes/GH-pp-events*` (C, C++20, Microsoft): the whole event list of each, no other event.

### 5.n A1 `4ba2fda06e`: an attribute-declaration with spec-only code stands alone

What it does. An attribute-declaration or null statement whose attribute has spec-only code carries nothing else:
another attribute (in the same or another list: standard, GNU, Microsoft, an alignment specifier), `__extension__`
or a linkage specification without braces is one error (`ec_spec_only_not_alone`) at it, in C23 and C++20, in both
forms. An empty attribute list, a trailing comma and the `using` prefix of a list are no attribute; a label or case
label before the null statement stays accepted (GNU attributes after a label's colon are the label's), and so does
a braced linkage specification.

Why a tool needs it. Another compiler reads the declaration or statement without the code. What was written with the
attribute then applies to something else there (where the code and its semicolon come from a macro that is empty, to
the next declaration), and the front end dropped it silently: a tool could accept a program that means something
else natively.

Implementation. `check_spec_only_stands_alone` (`attribute.c`), called from
`spec_only_attribute_stands_alone` (`decls.c`) and `spec_only_null_statement` (`statements.c`). Where unrecognized
attributes are not recorded (`record_unrecognized_attributes` FALSE) they leave no entry in the list, so
`scan_attributes` marks the pending spec-only argument when an attribute scanned with it was not recorded.
Files: `attribute.c`, `attribute.h`, `decls.c`, `statements.c`, `error_msg.txt`, `ext_intf.rst`, a pending-change
note. Tests: `GH-spec-only-alone` (C++20, 27 cases), `-c` (C23, 14), `-ok`, `-ok-c`.

### 5.n A2 `33a35afff8`: each attribute that was not registered raises an event

What it does. The preprocessing events (the list of `macro.h`) gain the kind `ppek_unregistered_attribute`, raised
where an attribute that no embedding program registered is scanned, with its syntax (`attribute_family`),
`attribute_namespace` and `attribute_name` as written and its position. Recognized and unrecognized attributes,
kept or not, standard, GNU, `__declspec`, alignment specifiers and annotations.

Why a tool needs it. The front end keeps many attributes nowhere in the IL (attribute-declarations at file,
namespace and class scope, before `static_assert`, on type-ids and `(void)`, around tags and enumerations without a
declarator), so a tool that refuses attributes it does not know cannot see them (`[[omp::directive(...)]];`). A
diagnostic is not a carrier: `#pragma diag_suppress` and `--no_warnings` silence one raised by `--diag_error`.

Interface. `record_unregistered_attribute_event` (`macro.c`), called from `scan_attribute`,
`scan_alignas_construct`, `scan_annotation` and the Microsoft `__declspec("...")` path; fields of
`a_preprocessing_event`; `--list_preprocessing_events` lists them. No IL change.

Limits. An attribute scanned more than once raises one event per scan. Text never parsed raises none (an
uninstantiated function template body with `--defer_parse_function_templates`). The Microsoft `[...]` blocks, module
files, pragma-made and compiler-made attributes raise none. A tool must treat an event kind it does not know as an
error. Tests: `GH-pp-events-attributes` (C++20 and C23, every dropped position), `-scan`, `-ms`, `-ok`.

### 5.n I `b4a40ed591`: a diagnostic for preprocessing arithmetic that wraps or overflows (`pp_value_wraps`)

What it does. A new diagnostic (error tag `pp_value_wraps`, "integer wraparound, overflow or out-of-range value in a
preprocessing expression") reports a value of an `#if` or `#elif` expression, or of a parameter of `#embed` or
`__has_embed`, that is not the mathematical result: a signed or unsigned operation whose result does not fit its type
(unary minus of a nonzero unsigned value and `INTMAX_MIN % -1` among them), a left shift of a negative value, a shift
count that is not less than the width where that is only a warning, an implicit conversion that changes the value
(also where the sign-change warning is silent: `~0 > 0u`), and a literal that does not fit its type. Operands that are
not evaluated are not reported; a case that is already an error gets nothing new (except in the `#embed` parameters,
where an over-large literal keeps its error and gets the diagnostic too). It is a remark: without `--remarks` or a
severity option nothing changes. Raised to an error (`--diag_error`, or a diagnostic pragma) it is issued at
`es_error`, so that a system header does not hide it. The type of an operand is the one the front end computes in (int
for a plain character constant, and for a `bool` value in C++), so `'z' * 'z' * 'z' * 'z' * 'z'` is reported although
gcc and clang, which compute it in `intmax_t`, have no wrap.

Why a tool needs it. A preprocessing condition decides which program is read; a tool that treats integer wraparound as
an error has to know that a condition was decided by one. Most of these cases had no diagnostic at all.

Implementation. `folding.c` (`diagnose_pp_value_wraps`, `integer_operation_wraps` after `unary_operation` and
`binary_operation`, a value comparison at the end of `type_change_constant_full`), `expr.c` (literals; the operand of
`?:` that is not selected is converted without the report, through a bit of the expression stack entry), no IL change.
Tests: `GH-pp-wrap` (C and C++), `-ok`, `-off`, `-remark`, `-pragma`, `-system`, `-shift`, `-embed`. A pending-change
note.

Limits. Where the front end's operand values differ from the compilers' (unsigned character constants in `#if` are
computed at `int` or 32 bits, not at `uintmax_t`), a condition can differ without any wrap: reported separately.

### 5.n I2 `3243a81f78`: a virtual destructor's override and `RAF_NO_CONSTANT_EVALUATION`

The attribute was checked on the destructor that the call named; now also on the one the virtual call is dispatched to
(`process_dtor_work`, after `adjust_virtual_callee`, as `process_call_work` does): a `delete` or an explicit destructor
call through a base class. All other destructions run the destructor of the static type, which was checked already.
Tests `GH-no-constant-evaluation-dtor`, `-ok`.

### 5.n I3 `a7de8f7204`: constant evaluation does not run a spec-only statement

The block of a GNU statement expression of a function that is not constexpr can hold spec-only statements, and the
interpreter ran them: `constexpr int k = ({ int r = 1; [[m::ghost(r = 2)]]; r; });` was 2. A spec-only statement met
during constant evaluation now fails it ("statement cannot be interpreted", a note of the interpreter: the messages of
the spec-only series name an attribute and speak of constexpr functions, none fits). Where a constant is not required
the expression is evaluated at run time. In C these expressions were never constants. Tests `GH-spec-only-interp`,
`-ok`, `-c`; a pending-change note; a paragraph of `ext_intf.rst`.

### 5.n I4 `8dbbb42dd0`: a dependent predicate is converted to `bool` in the instance

An argument of a registered attribute whose signature code has `b` was not converted where it was dependent, and kept
its type in the instance. It is now converted (contextually) after substitution (`convert_predicate_in_instance`,
`expr.c`); a failed conversion is `ec_bad_attribute_template_substitution`. Where the front end also diagnoses the
conversion while it declares the instance, there are two errors, as for other failed substitutions. Tests
`GH-predicate-instance`, `-ok`, `-err`; a pending-change note; a sentence of `ext_intf.rst`.

### 5.n I5 `c748192499`: the C++ generator closes a group that ends in a registered attribute

`gen_attributes_full` closed a `[[...]]` group only after its last attribute, which a registered one (not rendered) is
not; a `using` prefix that only registered attributes follow is not written now. Test `GH-registered-attr-group` (rp);
the recorded failures of `GH-first-decl-ok` 4 and `GH-first-decl-clang-ok` 4 in `edg_x86_64_cp` are removed.

Also `2efb6202e3` (a test guard) and `21b8c63751` (an assertion that a registration never names an attribute of the
front end; `DI_LAST` and its comment in `declarator.h`).
### 5.n E `57b3da70b7`: `--separate_pp_tokens`

What it does. Preprocessing output has white space between any two tokens whose boundary comes from a macro
expansion or from its end, including the join of two output lines, so that reading the output again gives the tokens
the front end read. Without the option the output is unchanged. A `##` that gives no token and brings together `/`
with `/` or `*` (read again as a comment) or `?` with `?` (a trigraph) is separated too; a `\` token that ends a
line of the output is an error, since white space cannot stop the line splice.

Why a tool needs it. A tool that compares or re-reads preprocessed text takes token boundaries from white space.
The default puts a blank only when the two characters on the two sides could form one token by their lexical
category, which does not count a byte of 0x80 or above or a `\` as an identifier character: `ID(sizeof)ID(x)` with
a non-ASCII `x` prints one identifier.

Interface. The command-line option; the macro `EDG_SEPARATE_PP_TOKENS`; diagnostics
`cl_separate_pp_tokens_incompatible` and `pp_output_line_ends_in_backslash`.

Limits. Not available with `--no_token_separators_in_pp_output`, K&R (pcc) preprocessing or the traditional
Microsoft preprocessor (a command-line error). With `-C`, a block comment line that ends in `\` is reported too.
The raw listing output is unchanged. The output has some blanks that are not needed.

Implementation. `lexical.c` (`gen_pp_output_for_curr_line`: every source line modification and lexical escape is a
token start), `macro.c` (an end-of-token marker between the two operands of such a `##`, whose room is counted in
`length_of_replacement_text`), `cmd_line.c`, `error_msg.txt`, `ext_intf.rst`, a pending-change note. Tests:
`GH-pp-separate` (C and C++), `-off`, `-trigraph`, `-compile`, `-conflict`, `-conflict-ok`, `-backslash`,
`-backslash-ok`.

### 5.n E `602e10f496`: `pp_value_wraps` does not report a literal by itself

A literal of a preprocessing expression that does not fit its type is no longer reported as `pp_value_wraps` (a tool
with a rule of its own for such literals got a second error). An operation or a conversion on it that changes the
value is still reported.
# The driver and the two new preprocessing options (lane M)
**What.** `util/eccp.sh` passes `--list_preprocessing_events` and `--separate_pp_tokens` to the front end, as
options without arguments.
**Why.** The test harness runs front-end positive and negative tests through the driver, which refuses an option it
does not know (`eccp: unknown option`).  A driver user could not reach the options either.
**Interface.** None beyond the two options themselves.
**Limits.** Neither option implies `-E`.  With the C++ generating back end the driver runs the front end a second
time on the generated code, so a listing of events appears twice; the tests that read one listing require
`DO_IL_LOWERING`.
**Tests.** The `GH-pp-events*` and `GH-pp-separate*` tests (all fail in the harness without the change).

## Session 3 (Parts O and C, three small commits; base `707518db46`, upstream `6c9d69db9f` merged)

### 5.n O `bba3d6ac3a`, `4f7c76c78c`, `61be6747a7`, `26e955d4da`: a set of functions with a spec-only one

**What.** Outside spec-only code and the arguments of registered attributes:
- a call of a set that has a spec-only function and functions of the program must select a function of the program;
  every other outcome (none viable, an ambiguity, a spec-only function selected, a deleted one too) is
  `spec_only_name_in_code` at the name, a hard error also in SFINAE and a requires-expression (`bba3d6ac3a`);
- the name of such a set can only be the callee of a call ("(" follows it) or have an explicit template argument
  list; every other use is the error, also when the name is scanned again for an instantiation (`4f7c76c78c`);
- the `cleanup` attribute cannot name a set that holds a spec-only function (`61be6747a7`);
- in a template definition, a set with one function of the program is bound as that function (`26e955d4da`).

**Why.** The program that another compiler builds has no spec-only declarations, and must mean the same.  A function
of the program that resolution selects from a set is the one it selects from the set without the spec-only
functions, but every other outcome can differ: an ambiguity or a deleted function makes a requires-expression false;
a second match makes a template parameter non-deduced or gives a target type two candidates (`apply(h)`); the
`cleanup` attribute dropped a set with a warning, so that the cleanup the other program runs did not run; and a set
where the other program has a single function shows, in a rescan, functions that are declared later.

**Interface.** None (no option, no macro, no IL change).  The diagnostic is the existing
`spec_only_name_in_code`.

**Limits** (all errors, never another meaning): a call for which no function of the set is viable, spec-only or
not, in a requires-expression or SFINAE (`static_assert(!C<Z>)` compiles without the spec-only code); a
parenthesized callee `(f)(x)`, and `(&f)(x)`; a template defined before a spec-only function is declared, whose
instantiation uses the name of the set as a value.

**Accepted on purpose.** An `alias` attribute that names a spec-only function (the program without the spec-only code does not
link). For a using-declaration of spec-only names alone see O2.

**Found on the way, not fixed (upstream behaviour, no spec-only code needed).** A dependent call that is scanned
again for an instantiation (a requires-expression) sees functions of an overload set that are declared after the
template:
```c++
constexpr int h(long *) { return 1; }
constexpr int h(int *) { return 1; }
template <class T> constexpr bool r(T t) { return requires { h(t); }; }
constexpr int h(double) { return 2; }
static_assert(!r(1.0));   // fails; clang and g++ accept
```

**Implementation.** `overload.c` (`select_overloaded_function`), `expr.c` (`scan_identifier`), `attribute.c`
(`spec_only_function_in_symbol`, `apply_cleanup_attr`), `ext_intf.rst`,
four pending-change notes.

**Tests.** `GH-spec-only-mixed-call` (C++20) and `-ok`; `-mixed-value`, `-mixed-value-ok`, `-mixed-value-c`,
`-mixed-value-ok-c`, `-mixed-value-gnu`; `GH-spec-only-cleanup-set` and `-ok`;
`GH-spec-only-mixed-template-ok`.

### 5.n O2 `9b9b68ac0e`, `0905e6a90d`, `0cb1edf820`, `c6f1b39f28`, `c2a98463af`, `3974e59437`, `6cf63d29dd`: the fixes after the audit of O

**What.**
- A member of a set that normal lookup does not see (a friend found by argument-dependent lookup only; where template
  bodies are scanned late, a function declared after the template) is no function of the program in a set with a
  spec-only function: such a set is refused at the name as an all spec-only one is (`9b9b68ac0e`).
- A selected, not deleted spec-only function is refused where its use is (the node check of `il.c`), and early, at
  overload resolution, only where errors are suppressed (SFINAE): the output of a use with errors issued is as for any
  other use of a spec-only function (`0905e6a90d`).
- A block of spec-only code cannot declare a function or an `extern` variable (`0cb1edf820`): it declares a real
  entity, and `alignas`, `weak` or other attributes on it change the declaration that follows in code.
- A using-declaration that names only spec-only entities of a namespace (or the global scope) that has a
  using-directive is the error (`c2a98463af`): without the spec-only code the lookup goes on to the nominated
  namespaces and can name another function there.
- Text: two differences that are not seen (below), and what a template binding does in a function body
  (`c6f1b39f28`); re-wrapping (`3974e59437`).

**Why.** Each of the first, third and fourth was a program that compiled both ways and meant something else, with no
diagnostic.

**Interface.** None (no option, no macro, no IL change).  New in attribute.h:
`declaration_is_in_spec_only_code_block`; in overload.h: `function_is_visible_to_normal_lookup`.  No new diagnostic.

**Limits.**
- Not seen (silent): a spec-only function that hides a class template from the lexer's lookup before `<` after a
  dependent member name; spec-only code that instantiates a class template that defines a friend.
- Not refused: a function declared in a lambda in the argument of a registered attribute of a template; the implicit
  declaration of a function by a call of an undeclared one in spec-only code (C).
- Errors that the program without the spec-only code does not have: a call for which no function of the set is viable
  in a requires-expression or SFINAE, library concepts that find the set by argument-dependent lookup included; a
  ghost that declares the signature of a friend of the same scope (it cannot redeclare it).

**Tests.** `GH-spec-only-mixed-friend` (6 cases) and `-ok` (3), `GH-spec-only-block-extern` (8), `-c` (3) and `-ok`,
`GH-spec-only-using-name` (10, rewritten) and `-ok` (2); `GH-spec-only-inst` case 7 again gives its recording.

### 5.n O3 `e6375a92d3`, `6c03b9c99f`, `1f56c0e508`, `db189714a1`: the fixes after the re-read

**Using-declarations and hidden friends.** A using-declaration makes a friend that only argument-dependent lookup finds
visible to normal lookup. With a class of the same name in the namespace, a set of a spec-only function and such a friend
was a mixed set in the scope with the using-declaration: a call selected the friend where the program without the
spec-only code has no function there (another value, no diagnostic; in a requires-expression a silent true or false).
The using-declaration of a set that has a spec-only function now names no hidden friend. Sets without a spec-only
function are unchanged.
Limit: the front end's own using-declaration of {friend, function} without any spec-only code makes the friend callable
by normal lookup (EDG selects the friend, GCC and Clang the function: `internal/edg_bugs/0034`, upstream's own). Where such a set also has a spec-only function, the result is now GCC's and Clang's.

**Friends in a class of spec-only code.** A friend function declaration in a local class of a block of spec-only code
(qualified, or unqualified after a using-declaration, or of a static member) declares a function of the program; its
attributes (`weak`) changed the code that follows. It is the error of a block-scope function declaration. Not refused in
the argument of an attribute of a template, as block-scope function declarations there.

**Generic lambdas.** The body of a generic lambda is scanned in a template scope, where the checks of spec-only code are
off, so it could declare `extern` variables or functions (alignment changed, silently). A generic lambda in spec-only
code proper is now the error that the code must be a declaration of variables, an expression or a function definition.
One in the argument of an attribute of code that is not spec-only stays accepted.

**Not refused** (also in `ext_intf.rst`): see its list; the program that embeds the front end must refuse the first three.

**Tests.** `GH-spec-only-using-friend` (8, fail on the parent except one) and `-ok` (5, four fail on the parent);
`GH-spec-only-friend` (5) and `-ok`; `GH-spec-only-generic-lambda` (6) and `-ok`. Notes `gh-spec-only-27` to `-29`.

### 5.n N `1fb8e95a7b`: the front end's own attributes raise no attribute event

**What.** `record_unregistered_attribute_event` records nothing while the front end scans its own text
(`scanning_generated_code`).
**Why.** A builtin function's type string holds `__attribute((noreturn))` and is scanned at the first use of the
function, at that use's position: a program that declared `_Exit` or called `__builtin_trap` got an event for an
attribute it does not hold.
**Interface.** No change: `ext_intf.rst` already says that the attributes the front end makes raise none.
**Limits.** None known: the three places that set the flag scan buffers the front end made.
**Tests.** `GH-pp-events-attributes-own-text(-c)`.

### 5.n C `ffe55e1e63`: spec-only code cannot declare a name that a declaration out of sight holds (C)

**What.** The spec-only declaration is the error "... was declared before: spec-only code cannot redeclare it" when an
external name of the identifier existed already.
**Why.** Where an undeclared call is only a warning, it declares a real function in its block; a spec-only function of
the name declared later became a second function, and the earlier calls named the real one.  Emulating gcc before 3.4,
a block declaration of an incompatible type did the same, for functions and variables.
**Interface.** No new diagnostic, no IL change (one bit in `a_decl_parse_state`).
**Limits.** C only (C++ has no implicit declaration and finds these by redeclaration).  A block `extern` inside the
body of a spec-only function still declares a real external name (seen by no real code).
**Tests.** `GH-spec-only-implicit-decl(-ok, -old-gcc)-c`.

### 5.n B `97334f0491`: spec-only code cannot declare a structured binding

**What.** A structured binding at file or namespace scope is the "spec-only code must be a declaration of variables..."
error, as it was in a block.
**Why.** Only the variable that holds the binding was marked; real code could name the bindings, and in a namespace a
binding hid an outer real variable of the same name.
**Interface.** No new diagnostic, no IL change.
**Tests.** `GH-spec-only-struct-binding(-ok)`.

### 5.n I6 `268d528b50`: `pp_value_wraps` where `an_integer_value` is 64 bits wide

Without 128-bit integers a signed left shift into the sign bit (`#if (1 << 63) < 0`) lost no bit and was not reported. A negative result of a signed left shift of a value that is not
negative is reported now. Proved on a 64-bit-only build and the normal one: 18,528 expressions against Python integers, none missed, none reported without a wrap.

### To do before upstreaming: the fork's tests outside `edg_x86_64` (measured on 2026-12-24 at `c0ad499c44`)

`changes/GH` of the fork's tests was run in upstream's other configurations: the 32-bit pair and `macos_like`, `windows_like`,
`variants`, `legacy` (each with `_cp`). No expectation or recording was made. One defect of the fork showed and is fixed
(268d528b50): `pp_value_wraps` was not reported for a signed left shift into the sign bit (`#if (1 << 63) < 0`,
`(3 << 62) < 0`) where `an_integer_value` is no wider than `intmax_t` (the i686 build, which has no `__int128`); the table
below is from before the fix. Still to do:

- outputs that differ by configuration (IL sizes and listings, diagnostics worded by type): `edg_<config>.*` recordings;
- tests that assume a size or a feature (`long` of 8 bytes, `size_t` = `unsigned long`, `__int128` in `#if`: the remaining
  lines of `GH-pp-wrap-c` and `GH-pp-wrap-ok`; GNU vector types; function multiversioning): `//require:` lines;
- `legacy` has Sun mode on by default, where template definitions are not scanned, so the cases that expect an error in an
  uninstantiated or partly instantiated template accept: `--no_sun` or a requirement;
- under `variants_cp` and `legacy_cp` the generated C++ is refused by the second front-end pass (five cases of
  `GH-generic-lambda-substitution`; in `variants_cp` also the preprocessing-event tests, for the next item but one);
- **an internal error in `legacy`** (`lower_name.c`, `mangled_encoding_for_function_type`) for a ghost statement that calls a
  `constexpr` spec-only function (`GH-spec-only-constexpr-ok` 2): the same code without `ghost`, an unused `constexpr`
  spec-only function and a called one that is not `constexpr` compile. The macro of the configuration was not bisected;
- **an upstream defect, to be filed on its own** (reproduced on unmodified upstream 6c9d69db9f built with
  `RECORD_MACROS_IN_IL=1`): the text of a macro record whose replacement list ends in `__VA_OPT__(...)` lacks the last `)`.
  `cpfe-cp` writes `#define VA(...) 0 __VA_OPT__(+ __COUNTER__)` as `#define VA(__VA_ARGS__...) 0 __VA_OPT__(+ __COUNTER__`,
  and compiling the generated file is the error "missing closing parenthesis for __VA_OPT__".

| configuration | new mismatches | output only | IL-listing regex | diagnostics differ, still refused | the shift defect | `fn` accepted | `fp` refused | crash |
|---|---|---|---|---|---|---|---|---|
| `edg_x86_32` | 41 | 18 | 1 | 6 | 8 | 0 | 8 | 0 |
| `edg_x86_32_cp` | 25 | 3 | 0 | 6 | 8 | 0 | 8 | 0 |
| `edg_macos_like` | 17 | 15 | 0 | 1 | 0 | 0 | 1 | 0 |
| `edg_macos_like_cp` | 2 | 0 | 0 | 1 | 0 | 0 | 1 | 0 |
| `edg_windows_like` | 18 | 14 | 2 | 1 | 0 | 0 | 1 | 0 |
| `edg_windows_like_cp` | 2 | 0 | 0 | 1 | 0 | 0 | 1 | 0 |
| `edg_variants` | 16 | 14 | 2 | 0 | 0 | 0 | 0 | 0 |
| `edg_variants_cp` | 15 | 0 | 0 | 0 | 0 | 0 | 15 | 0 |
| `edg_legacy` | 40 | 19 | 2 | 2 | 0 | 16 | 0 | 1 |
| `edg_legacy_cp` | 26 | 4 | 0 | 2 | 0 | 15 | 5 | 0 |

No `REQUIREMENTS NOT MET` line is missing in any `_cp` configuration (they are inherited from `edg_x86_64_cp`).

The tests added for the structured-binding, implicit-declaration, own-text and overload-set rules (17 files, 76 cases,
at `26e955d4da`, with their recordings) were measured again in the five other configuration pairs, on an x86-64
workstation in the pinned `dev-env` image: all 76 pass in `edg_x86_32`, `edg_macos_like`, `edg_windows_like` and
`edg_variants` (each with `_cp`). In `edg_legacy` and `_cp` 66 pass and 10 do not, none of them a missing refusal:
- four are an internal error (`missing default rescan info`, `exprutil.c`, `get_expr_rescan_info`) in Sun mode, which
  unmodified upstream has with `--sun` (and with `--microsoft`) on a requires-expression in a function template that
  calls an ordinary function (the same programs without spec-only code);
- the other six are Sun mode's missing scan of template definitions: the set is not bound as its one program function,
  so a call is refused that is otherwise accepted, or a second diagnostic follows the expected one.
In the 32-bit configurations the signed shift into the sign bit is now reported (`GH-pp-wrap`, all cases; line 68 of
`GH-pp-wrap-c`).

To fix before upstreaming: a `//match_regex:` (or `//require:`) line after a test's description comment is not read by
EDG's harness, so under `edgy` only the recording checks these (11 lines in 8 files of `tests/tests/changes`, not touched):
`GH-pp-events-attributes.sft.cpp`, `GH-pp-events-attributes-c.sft.c`, `GH-pp-events-attributes-ms.sft.cpp`,
`GH-pp-events-attributes-ok.sft.cpp`, `GH-pp-events-attributes-scan.sft.cpp`, `GH-spec-only-alone.sft.cpp`,
`GH-spec-only-alone-c.sft.c`, `GH-spec-only-alone-ms.sft.cpp`.

After the fixes to the set rules (a friend or block-scope member that normal lookup does not see; no function or extern
declaration in a block of spec-only code; a using-declaration that names only spec-only entities), at `3518413b56`: their
7 test files (33 cases) pass in all five other configuration pairs, `edg_legacy` included. The fork also builds with
`MICROSOFT_EXTENSIONS_ALLOWED`, `CPPCLI_ENABLING_POSSIBLE`, `CPPCX_ENABLING_POSSIBLE` and `READ_CPPCLI_PORTABLE_ASSEMBLIES`
all 0 (no preset has that; 0 warnings).

After the last fixes (hidden friends of a using-declaration, friends of a local class, generic lambdas), at `9a224d16f2`: of
the 7 new test files (26 cases), all pass in the other configuration pairs except in `edg_legacy` and `_cp`, where
`GH-spec-only-using-friend-ok` 3 is refused and `GH-spec-only-using-friend` 2 and 3 gain a "detected during instantiation"
line, because Sun mode does not scan template definitions (a `requires`-expression in a function template body is then no
substitution failure, with or without spec-only code); with `--parse_templates` they behave as elsewhere.
