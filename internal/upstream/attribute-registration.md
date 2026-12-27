# DRAFT for the owner to file (sessions never open upstream issues, PRs or Discussions: decision 0003 item 6)

CONTRIBUTING.md says feature requests start as a GitHub Discussion, and a
maintainer opens an issue after consensus. So this is written as a Discussion,
now with a working implementation behind it: a series of 13 commits on the
`cerastes` branch of `cerastes-verifier/edg-compiler`, on top of upstream `034385ba`,
proposed for upstream (owner's direction, 2026-10-14: implement on the fork
first, then discuss). cerastes pins that branch (decision 0009), so the code has
been in daily use, but nothing here has been pushed or proposed yet.
Sections 1 to 12 and Appendices A and B are the post. The "For the owner" part
at the end (state of upstream, push order, CONTRIBUTING checklist, probes) is
not part of the post.

Evidence conventions. Statements about the series come from the commits
themselves: `git show <sha>`, the `src/Changes` entry, the section of
`doc/source/ext_intf.rst` and the tests of each commit, at the fork's tip
`23f55e3628` (commit SHAs are those of the local branch at that tip; cerastes
pins them, so the commits are no longer amended). Statements about the unmodified
front end are probes run against EDG `9847356d461d2bef846bf133e16821f0e8b69749`
(`7.0-25-g9847356d46`, the cerastes pin before the series), built in the
cerastes configuration; they are kept in Appendix B, and the probe files are in
`internal/upstream/attribute-registration-probes/`. Source-line references to
VeriFast are to `mborland/verifast` branch `generic2`
(`0fb63506a51cae559ae92348eb54ba7f7be0bf6d`), read only.

Revision notes.
(1) The scope is not the first attributes cerastes needs: it is a general
mechanism that can host a complete deductive-verification specification
language for C and C++, at least at VeriFast's level and beyond. (2) The
specification language is C++ itself, written inside standard attributes. That
is the difference from VeriFast, and it is why EDG needs no new expression
grammar. (3) This version replaces the proposal of the earlier draft
(a phased design, sections 5 and 6 there) with the series as built; the
earlier evidence on the unmodified front end is Appendix B.

---

## 1. Title

**A way for an embedding program to register attribute namespaces and
attributes, so that C++ specification languages can live in `[[ns::name(...)]]`
(placement on every entity and statement, typed arguments with scopes and
binders, template-aware IL, redeclaration matching): a working implementation,
proposed for upstream**

## 2. Summary

cerastes is a deductive verifier for C and C++ (EDG front end, then Viper and
Silicon). We want to replicate everything VeriFast can do, and more: generic
template verification, contracts on concept requirements, and a memory model
with ownership. VeriFast writes its specifications in comments, in a language
that is not C++ (`|->`, `&*&`, `?x`). We want specifications that an ordinary
C++ programmer can read, so cerastes writes them in C++, inside standard
attributes, using spec functions (`owns`, `old`, `forall`) declared in a header.

That choice means EDG does all the parsing, lookup, overload resolution and type
checking of specifications, and we ask for no new tokens, operators or
expression grammar. What we need is a small set of general facilities around
attributes:

1. register a namespace and attributes from outside `attribute.c`;
2. place them on any entity or statement, and keep them across redeclarations;
3. typed C++ arguments, with scopes and binders (parameters, `this`, the result);
4. dependent arguments in template prototypes, substituted ones in instances;
5. a way to mark a declaration as specification-only.

Items 1 to 4 are implemented, as 13 commits (28 files under `src/`, `doc/` and
`dev_tools/`, +3377 -81 lines; 44 new tests), described one by one in section 5.
Item 5 is not implemented and cerastes does not need it yet. We would like
feedback on the design and on the series, and a decision on how to land it
(section 12).

The series also makes the front end stricter for a registered attribute than
for the attributes it defines itself: a registered attribute is never ignored
silently (an error in every language mode if it is misplaced, applies to
nothing, or cannot be substituted), and the namespace can be closed so that a
misspelled name is an error. For a verifier, a contract that is silently
dropped is an unsoundness, so this is the property we care about most.

## 3. The idea in one example

VeriFast:

```c
void bump(counter* c)
//@ requires c->val |-> ?v &*& v < INT_MAX;
//@ ensures c->val |-> v + 1;
{ c->val += 1; }
```

cerastes:

```cpp
void bump(counter* c)
  [[cerastes::requires(cerastes::owns(c->val) && c->val < INT_MAX)]]
  [[cerastes::ensures(cerastes::owns(c->val) && c->val == cerastes::old(c->val) + 1)]]
{
  c->val += 1;
}
```

Everything inside the attribute is C++. `cerastes::owns` and `cerastes::old` are
ordinary function templates declared in a header (`<cerastes.h>`). For an
ordinary compiler the attribute is ignored (and the header's macros expand to
nothing). For cerastes, EDG type-checks the expression like any other, and the
verifier gives meaning to the calls (`owns` is a permission, `&&` is separating
conjunction in that context, `old` is the pre-state).

**Design constraint: no new tokens, operators or expression grammar are asked of
EDG.** If the specification language needs a new construct, it becomes a
function in a header, an attribute, or a lambda, not new syntax.

## 4. What the front end has to provide

The VeriFast annotation language is a good measure of the breadth, because it is
the most complete one for C and C++ that we know. Appendix A inventories it by
category, with the VeriFast source for each feature and one possible C++ form. For EDG,
the breadth reduces to the following requirements, because the arguments are
plain C++. The third column is what the unmodified front end offers (Appendix B
has the probes); the fourth is what the series provides.

| # | Requirement | What unmodified EDG offers (`9847356d`) | In the series |
|---|---|---|---|
| R1 | An external tool registers its own namespace and attribute names, without editing `attribute.c` | Nothing: namespaces are a static list (`attribute.c:970-977`). Unregistered ones can be recorded as raw tokens behind a build macro, with a warning (B.1, B.3) | **B**: `register_attribute_namespace`, kind `ak_registered`, closed namespaces |
| R2 | Placement on every entity and statement kind a specification can attach to (contracts, invariants, ghost statements, spec-only declarations, base class, parameter, lambda) | Mostly. 17 kinds recorded (B.4). Not accepted: attributes on template parameters (misparsed), before or after the word `concept`, or inside a requires-expression | **B** (target check, no silent drop), **C** (null and iteration statements), **D0**, **D** (after the parameter list, on the function). Template parameters, concepts and requirements: not changed. Classes and enumerations: not allowed as targets of registered attributes (section 7) |
| R3 | An attribute survives redeclaration, merged by a per-attribute policy (accumulate or must match) | After the parameter list: the IL keeps one declaration's attribute, on the type, and drops the others (B.2). Prefix: accumulates | **D**: `RAF_ENTITY_ATTACHED` (accumulate) and `RAF_MUST_MATCH`; **F**, **G**, **I** for class-template members and specializations |
| R4 | Arguments are C++ expressions that EDG looks up, overload-resolves and type-checks, with errors at the attribute's own line | Yes, for attributes with an expression signature (`enable_if`, `assume`) (B.3a) | **B**: any signature in the existing notation, including `(Xb)` and `(X)` |
| R5 | Scopes and binders: parameters, `this`, the result, pre-state, quantifier variables | Parameters, `this` and lambdas: yes. Pre-state needs nothing. A binder for the result: no | **E**: signature code `R`; **H**, **I**, **J** for member functions, lambdas and substitution |
| R6 | Dependent arguments in a template prototype, substituted ones in each instance | Yes for expression-signature attributes (B.3b) | **B**, **F** (class parameters), **J** (fails closed) |
| R7 | Spec-only entities: type-checked, in name lookup, flagged so a back end never emits them, without storage | No marker; an attributed field still takes storage (B.4) | **Partly, 5.15 (local series, not pushed):** variables, functions and expression statements written in the argument of an attribute with the signature `(D)`; fields and other declarations: not implemented. cerastes marks predicates and pure functions with attributes and handles them itself |
| R8 | Diagnostics for a misplaced attribute or an attribute on the wrong entity | Descriptor target strings do this for built-in attributes, but in clang and GNU modes only as a warning, and some placements are dropped silently | **B**: always an error for a registered attribute; the attribute account |

The first use (cerastes milestone M2) needs R1, R2, R3, R4, R5 (including the
result binder), R6 and R8. R7 comes with later milestones (predicates, pure
functions, memory model).

## 5. The series as built

Thirteen commits on `cerastes-verifier/edg-compiler` branch `cerastes`, in this order, on
upstream `034385ba0a` (the fork's tip is `23f55e3628`). Each commit has its own
`src/Changes` entry, its documentation in `doc/source` where it changes the
interface, and its own tests under `tests/tests/changes/` with their recordings.
Every subject carries `[GH #?]` (FILT carries `[]`), to be replaced when the
issues exist. Each commit builds on those before it in this list, except A, FILT
and D0, which are independent. The "files" counts are `src/`, `doc/` and
`dev_tools/` only (insertions and deletions).

| Letter | SHA | Subject | Files, lines | New tests |
|---|---|---|---|---|
| A | `822c8f35f8` | Recognize an attribute namespace only on an exact name match | 2, +14 -1 | 1 |
| FILT | `86b5465978` | Normalize the addresses printed for non-file-scope pointers in test output | 1, +3 | 0 |
| B | `ae98d79a22` | Add attributes and attribute namespaces registered by the embedding program | 22, +1215 -24 | 9 |
| C | `0dfcd606d8` | Add statement properties to attribute target constraints | 5, +134 -6 | 4 |
| D0 | `5acfa7f720` | Skip attributes after the parameter list of an abbreviated function template | 2, +19 -1 | 1 |
| D | `5d53cc9a91` | Attach registered attributes after a function's parameter list to the function | 9, +428 -16 | 10 |
| F | `8b4d48ff56` | Substitute the template arguments of a class in the attributes of its members | 5, +152 -31 | 1 |
| E | `0687d72bb2` | Let a registered attribute name the result of a function | 7, +478 -21 | 5 |
| G | `f1d201885f` | Make explicit specializations match the registered attributes of their template | 8, +452 -6 | 2 (+1 changed) |
| H | `fa150e01c7` | Fix the result-name scope of an attribute of a member function defined outside its class | 5, +89 -5 | 2 (+1 changed) |
| I | `207da5dffd` | Reject explicit specializations of member templates with must-match attributes; pack, lambda and duplicate-error fixes | 14, +394 -96 | 5 (+2 changed) |
| J | `88916714e6` | Make the substitution of the arguments of registered attributes fail closed | 10, +172 -61 | 3 (+1 changed) |
| K | `23f55e3628` | Initialize the template symbol of an explicit specialization whose template is not known yet | 7, +43 -1 | 1 |
| P | `b9519388ea` | A registered attribute can forbid the evaluation of a function at compile time (`RAF_NO_CONSTANT_EVALUATION`) | see 5.14 | 2 (29 + accepted cases) |

(L `3b97dcf3eb` and M `45954e8d6d`, lambdas that name template parameters in the attributes of function templates and
of member templates of class templates, and N `2c423db33d`, tests for explicit specializations of members of
templates with attributes, come between K and P on the branch and sit on EDG bug 0020's fix; they are not described
in this draft yet.)

(F comes before E in the branch because E's scope work needed F's
substitution; the letters are our names from the audit, not an order.)

### 5.1 A `822c8f35f8`: exact namespace match

`attribute_namespace_is_recognized` compared only the first `length` characters of
each known namespace, so a namespace that is a prefix of a known one (`cl`, `g`,
`ms`, `_Cl`) was taken as known and got no "attribute namespace is unrecognized"
warning. The comparison now also requires the known name to end there (one
condition in `attribute.c`). This is the adjacent issue 1 of section 11; it is
in the series because a registered namespace must be recognized exactly.
Test: `GH-ns-exact.sft.cpp` (`[[cl::x]]`, `[[gn::y]]`, `[[g::z]]`, `[[ms::w]]`,
`[[_Cl::v]]` warn; `gnu`, `__gnu__`, `clang`, `msvc`, `_Clang` do not, checked
with a negative regular expression).

### 5.2 FILT `86b5465978`: test-output filter

`il_display` prints `**possible non-file-scope ptr** (0x...)` for pointers to
entities outside the file-scope region (the names of the parameters of a
function, for example). The address differs from run to run, so the recorded
output of any test that displays such an IL was never stable. The filter in
`dev_tools/pylibs/edgtest/filter/__init__.py` now replaces the address with
`0xXX`, like the other addresses it normalizes (3 lines). Needed by the tests
of B and later that use `--il_display`. No test of its own.

### 5.3 B `ae98d79a22`: registration

The core commit (22 files: `attribute.c` +815, `attribute.h` +91, `ext_intf.rst`
+123, `il.rst`, `templates.c`, `scope_stk.c`, `decls.c`, `class_decl.c` and
smaller edits).

- **API** (`attribute.h`, tested for with the macro `EDG_ATTRIBUTE_REGISTRATION`):
  `register_attribute_namespace(an_attr_namespace_registration_ptr)`. A
  registration is a namespace name, flags (`RANF_CLOSED`) and a table of
  `an_attr_registration` (name, signature `sig` and target `target` in the
  notations `attribute.c` already uses for the attributes it defines, and
  `RAF_...` flags, none yet). The tables belong to the caller. Registering
  allocates nothing, may happen any time before `edg_main` (and again if
  `edg_main` is called again), and registering the same entry twice has no
  effect.
- **Scanning and IL.** A registered attribute is a standard-syntax attribute
  (`[[ns::name(...)]]` or `[[using ns: name(...)]]`). Its arguments are scanned
  as typed expressions, types or constants as the signature says (instead of raw
  tokens), and it is recorded with the new kind `ak_registered` (`il_def.h`,
  `il_display.c`; documented in `il.rst`). An expression argument is
  dependent in a template declaration and substituted in each instance.
  `__has_cpp_attribute(ns::name)` is 1; the registered namespaces are listed by
  `--dump_configuration`; a registered namespace gets no "unrecognized" warning.
- **Closed namespaces.** With `RANF_CLOSED` an unregistered name in the
  namespace is the error `unknown attribute "ns::name"`.
- **Never dropped silently.** A registered attribute that is on the wrong kind of
  entity, on a class or a template, or on nothing (an empty declaration, in
  front of a linkage specification or `static_assert`, after a type specifier,
  on an alias, and other places) is an error in every dialect, clang and GNU
  modes included, and `-w` does not hide it. The attribute account
  (`attribute_trans_unit_wrapup`, called from `fe_wrapup.c` for C and after the
  instantiations for C++): every registered attribute
  scanned in the translation unit is accounted for once, however many times it
  is scanned (a template and each of its instances, say), as applied or
  diagnosed, and at the end of the translation unit, after the template
  instantiations, one that is neither is the error "attribute does not apply to
  any entity". In C the account is only a backstop: no construct reaches it.
  After an error in one argument, the others are skipped (no cascade).
- **Packs.** An attribute in a declaration cannot refer to a function parameter
  pack, or be a pack expansion, or refer to a parameter that follows a function
  parameter pack: the substitution of the attributes of a declaration does not
  substitute function parameter packs and the later parameters get other numbers
  in an instance. New errors `ec_attr_function_parameter_pack`,
  `ec_attr_pack_expansion`, `ec_attr_parameter_after_pack`. Adjacent issue 2 in
  section 11.
- **Validation.** Registrations are checked when the front end starts; an invalid
  one is an internal error in the embedding program: names that are not
  identifiers or are over 100 characters; the namespaces `gnu`, `__gnu__`,
  `clang`, `_Clang`, `msvc`; a duplicate namespace or attribute, or one the front
  end already defines in that namespace; a malformed signature; an empty target,
  the codes `T`, `0`, `t`, `c` or `e`, the `W` prefix, or a property switch
  without `!`. (The `t`, `c`, `e` codes are excluded because the attributes of a
  class template are kept one per attribute kind, so a second registered
  attribute would be lost.)
- **Test namespace.** Under `INCLUDE_EDG_TEST_ATTRIBUTES` the front end registers
  the closed namespace `edg` (`r_fn`, `r_stmt`, `r_expr` and `requires`), so the
  tests need no external program. Registered attributes of corresponding
  entities in several translation units are merged (kept, not compared), like
  the optional-matching attributes the front end defines.

Tests (9): `GH-reg.sft.cpp` (registered attributes, with `--il_display`),
`GH-reg-err.sft.cpp`, `GH-reg-err-c.sft.c`, `GH-reg-err-compat.sft.cpp` and
`GH-reg-err-compat-c.sft.c` (misplacement in clang and GNU modes),
`GH-reg-err-pack.sft.cpp` (no cascade), `GH-reg-err-after-pack.sft.cpp`,
`GH-reg-account.sft.cpp` (neither applied nor diagnosed) and
`GH-reg-account-ok.sft.cpp` (applied ones are not reported).

### 5.4 C `0dfcd606d8`: statement properties

The target of an attribute can say that a statement must be, or must not be,
a null statement (`s:+n`, `s:-n`) or an iteration statement (`s:+i`, `s:-i`:
`while`, `do`, `for` or range-based `for`). Like the other property switches, a
switch followed by `!` is an error when it is not met (`ec_attr_requires_null_statement`,
`ec_attr_disallows_null_statement`, `ec_attr_requires_iteration_statement`,
`ec_attr_disallows_iteration_statement`). In C99 and later an attribute in front
of an iteration or selection statement used to be attached to the block that the
front end generates around the statement; it is now attached to the statement
itself (`statements.c`, 8 lines), so the constraint sees the statement the
attribute was written on. The names in the arguments of an attribute in front of
a `for` statement are looked up before its init-statement is scanned, so they
never denote its variables (documented).
Tests (4): `GH-stmt.sft.cpp`, `GH-stmt-err.sft.cpp`, `GH-stmt-c.sft.c`,
`GH-stmt-err-c.sft.c`.

### 5.5 D0 `5acfa7f720`: abbreviated function templates

Independent of registration. When the declaration of a function with an `auto`
parameter is first parsed, the rest of the declarator is not scanned (a trailing
return type may refer to the `auto` parameters), and an attribute after the
parameter list was not skipped either: the front end took its `[[` for an array
declarator and gave the error "two consecutive left square brackets always
introduce an attribute list". The attribute is now skipped there and scanned when
the declaration is parsed again as a template (`declarator.c`, 5 lines).
Reproduces without any registration:
`void f(auto x) [[gnu::noinline]];` with `--c++20 --gnu_version=150000`.
Test: `GH-abbr-attr.sft.cpp`.

### 5.6 D `5d53cc9a91`: entity attachment and must-match

A registered attribute with the flag `RAF_ENTITY_ATTACHED` (its target must
include `r`), written after the parameter list of the top-level declarator of a
function declaration, is attached to the function, with syntactic location
`al_post_func`, instead of to the function type. The attributes of every
declaration are therefore kept, in order, and a function template gives them to
its instances, including instances that exist when a later declaration has them.
The parameters of the function are in scope, denoted by position (so a
redeclaration can rename them), and so is `this` in a member function. After any
other function declarator the attribute is an error: pointer to function,
typedef or alias, a returned function type, lambda, requires-expression
parameters, deduction guide, template argument, a block-scope declaration, and the
identifier list of an old-style (K&R) function definition. (Members of a class
defined in a function body are not block-scope declarations and get the
attribute.)

With `RAF_MUST_MATCH` as well, the attributes with the flag on a declaration form
an ordered list. The first declaration that has such a list gives it to the
function; every later list must be equivalent to it, element by element (same
attributes, same order, equivalent arguments, a parameter being its position),
or it is an error that names the earlier declaration
(`ec_attr_redeclaration_mismatch`); an identical list is not attached again, and
a declaration with none is fine. Other flagged attributes accumulate. The commit's
`Changes` entry also says an explicit specialization of a function template must
have the same attributes as the template, whichever is declared first (made
complete in G). Files: `attribute.c` +211, `declarator.c` +41, `templates.c`
+72, `decls.c`, `attribute.h`, `templates.h`, `ext_intf.rst`.
Tests (10): `GH-postfunc.sft.cpp`, `-inst`, `-gnu` (C language linkage declared
in two namespaces, GNU mode), `-c`, `-err`, `-err2`, `-err-c`, `-err-knr`,
`-err-after-pack`, `-account-ok`; it also adjusts `GH-reg-err-c.sft.c`.

### 5.7 F `8b4d48ff56`: class-template members

The arguments of an attribute of a member of a class template (a registered
attribute after the parameter list of a member function, say) were substituted
with the template parameters of the member only, so the parameters of the
enclosing class stayed in the expression of an instance. The substitution now
also does the parameters of the enclosing class (and its enclosing classes),
first, as it already did for the types of the attributes. A registered attribute
of the declaration of a member of a class template that is attached after an
instance of the class was created, or that is written on the definition outside
the class, now reaches the members of those instances, and an attribute the
member already has is not attached twice. This is the adjacent issue 3 of
section 11. Files: `templates.c` +55, `attribute.c` +91 (net), `decls.c`.
Test: `GH-postfunc-cls.sft.cpp` (with `--il_display`).

### 5.8 E `0687d72bb2`: naming the result

A signature that starts with the new code `R` (`"(R,Xb)"`, for a postcondition)
lets the attribute name the result of the function. The name is optional: when
the arguments start with an identifier followed by a comma, the identifier names
the result and is in scope in the arguments that follow, in which it denotes the
result (the type the function returns, a reference if it returns one). Otherwise
there is no name, and what follows is the condition (an identifier that is not
followed by a comma is the start of the condition), so `ensures(r, r > 0)` and
`ensures(x > 0)` use one descriptor. Such an attribute must be entity-attached.
A name for the result is allowed only after the parameter list of a function
declaration that is not in a function body, for a function whose return type is
neither `void` nor deduced; it is an error (`ec_attr_result_name_not_allowed`,
`..._void_function`, `..._deduced_type`, `..._no_result_type`) after any other
declarator, for a trailing return type, a constructor, a destructor or a
conversion function, when the name is that of a parameter, and when the type is
dependent and `void` in an instance. The name is the first argument (an
`aak_token`) and is not compared when must-match attributes are compared.
In the IL the result is a parameter reference (`enk_param_ref`) with
`param_num` 1 and `levels_up` 0, and the parameters of the function are one level
further out (`levels_up` 1), with or without a name; `this` is as without a
result name. The result type is substituted in instances like the parameter
types. Files: `attribute.c` +302, `declarator.c` +102, `attribute.h`, `ext_intf.rst`
+31. Once an error has been issued for a registered attribute that is then
ignored, no other error is issued for it.
Tests (5): `GH-result-name.sft.cpp` (with `--il_display`), `-unnamed`, `-modes`,
`-c`, `-err`.

### 5.9 G `f1d201885f`: explicit specializations

The must-match attributes of a member of a class template are those of any
declaration of the member, including a definition outside the class. They now
reach the member of every instance of the class when the member is created, not
only when its definition is instantiated, so a member that is only declared (an
explicit instantiation declaration) has them, and so does an explicit
specialization of the member that has none of its own. The attributes of an
explicit specialization of a function template or of a member of a class
template (a member function or a member function template) are compared with
the template's when the specialization is declared and again when the template
gets them later, whatever the order of the declarations, also when the template
has them only on an out-of-class definition. A specialization that has such an
attribute when the template has none at the end of the translation unit is an
error (`ec_attr_specialization_without_template_attribute`). Files:
`templates.c` +360, `decls.c`, `ext_intf.rst`.
Tests: `GH-postfunc-spec.sft.cpp`, `GH-postfunc-inherit.sft.cpp` (members of
instances that have the contract only on a definition); `GH-postfunc-cls.sft.cpp`
is extended.

### 5.10 H `fa150e01c7`: result-name scope for out-of-class members

The scope pushed while the arguments of an `R`-signature attribute are scanned
(whether it names the result or not) is a copy of the function prototype scope
of the declarator. Looking up `this` for a member function defined outside its
class, which is not yet known to be nonstatic, took it for the scope of the
declarator and failed an assertion (`variable_this_exists_full`) whenever the
arguments used a member of the class or `this` and the function had no
cv-qualifier. The scope is now marked and skipped by that lookup (`overload.c`,
`scope_stk.h`, `class_decl.c`). Also: a lambda that captures `this` (`[this]`,
`[*this]`) in an attribute after the parameter list of a member function was an
internal error in `make_field_for_lambda_capture`; it is now the error that
`this` cannot be captured. The error that an attribute cannot name the result of a
function that returns `void` is issued once when the declaration of a function
template is scanned again for an instance. Example from the `Changes` entry:
`struct counter { int val; int bump(); };
int counter::bump() [[mine::post(val >= 0)]] { return val; }`.
Tests: `GH-result-name-member-cases.sft.cpp`, `GH-result-name-member-err.sft.cpp`;
`GH-result-name-err.sft.cpp` is extended.

### 5.11 I `207da5dffd`: member-template specializations rejected, and fixes

An explicit specialization of a member template of a class template for one
instance of the class (`template <> template <class U> ... S<int>::g(U)`, and
`template <> template <> ... S<int>::g<long>(long)`) is an error
(`ec_attr_member_template_specialization`) when the member template has a
must-match attribute on any of its declarations, whether the specialization has
the attribute or not and whichever comes first. The attributes of such a
specialization and of the member template could not be compared reliably, and a
copy of the template's could not be inherited without breaking the instantiation
of the specialization (this replaces the approach of G for this one case).
Other fixes in the commit: a reference to a function parameter pack in an
attribute after a parameter list is one error (it was reported again for each
instance, and a reference to the pack was taken for a reference to a parameter
after a pack); a pack or parameter declared in the argument itself (the pack of
a generic lambda) is not one of the declaration; a registered attribute for which
the `void` result error was issued no longer also gets "does not apply" (a friend
defined in a class template); and a lambda in the attribute of a function template
whose parameter has the type of a template parameter could be copied to an instance
(J removes this again). Files: `templates.c` +242, `il.c`, `scope_stk.c`, `decls.c`.
Tests: `GH-postfunc-spec-membertemplate.sft.cpp`, `-pack-ok`, `-pack-once`,
`-lambda-t`, `GH-result-name-void-once.sft.cpp`; `GH-postfunc-spec` and
`GH-postfunc-inherit` are changed.

### 5.12 J `88916714e6`: substitution fails closed

An expression that is an argument of a registered attribute and has an error in
it after the substitution for an instance (a lambda in it is scanned again with
its diagnostics suppressed, and a failure left an error expression without the
error flag) is now the error `bad attribute argument substitution`, whatever the
cause. Before, the instance had an attribute with an error expression and no
diagnostic. Changes made to get there: the way I made a lambda with a
template-parameter-typed parameter work in the attribute of a function template is
removed (the attribute is an error, `T` is undefined, as before it) because it
caused internal errors and crashes for some generic lambdas; a generic lambda in
the expression of an attribute copied for an instance of a function template is an
error instead of a crash (this applies to attribute expressions only; a generic
lambda in any other substituted expression is handled as before, and a test checks
it); an `auto` parameter of a lambda scanned again outside the template parameters
is the error `ec_generic_lambda_not_scanned_again` instead of an assertion; an
expression without rescan information, in the attribute of a member of a class
template for an instance that could not scan it itself, is an error after another
error instead of an assertion (`missing default rescan info`); and the `void`
result error is remembered for every attribute that got it. The tests that need
IL lowering off run with `--no_il_lowering`. Files: `attribute.c`, `il.c`,
`expr.c`, `decl_spec.c`, `templates.c`, `il.h`, `ext_intf.rst`.
Tests: `GH-postfunc-subst-error.sft.cpp`, `GH-generic-lambda-substitution.sft.cpp`,
`GH-result-name-void-two.sft.cpp`; `GH-postfunc-lambda-t.sft.cpp` is rewritten.

### 5.13 K `23f55e3628`: a crash fix for G and I

`prototype_routine_of_template_instance` set its out parameters (the template's
symbol and supplement) only when it found the template. G records an explicit
specialization whose template is not known yet, and stored the uninitialized
symbol. That is an explicit specialization of a member template declared in its
class template (valid since CWG 727, and in Microsoft mode). I then read the
symbol. On x86-64 with AddressSanitizer the front end crashed on
`edg/cmeerw/gnats-23971*`, `edg/daveed/d00244a`, `edg/rma/ms_cpgen01` and
`EDGcpfe9529`, whether the class template was instantiated or not. Both out
parameters are now set to NULL when NULL is returned. The crash was found by the
full `imported,edg,cwg,stdlib` run, which the per-commit `changes,regressions`
runs had not covered. Files: `templates.c`, `Changes`. Test:
`GH-spec-in-class.sft.cpp` (four modes; it crashes the parent commit).

### 5.14 P `b9519388ea`: `RAF_NO_CONSTANT_EVALUATION`

What it does. A registered attribute with the flag `RAF_NO_CONSTANT_EVALUATION` (which also requires
`RAF_ENTITY_ATTACHED`) makes the front end's interpreter refuse to call a function that has the attribute on any of
its declarations (the instances of a template get the template's attributes). A call in a context that needs a
constant is then not a constant expression: error "expression must have a constant value", with the note "cannot call
function ... in a constant expression: an attribute of the function does not allow it" (new message
`ec_constexpr_call_of_function_with_attribute`). Nothing else changes: the function is called at run time, appears in
unevaluated operands (`decltype`, `sizeof`, `noexcept(...)`) as any function does, a constexpr function that calls it
is accepted while it is not evaluated at compile time, and a program that registers no such attribute is not
affected. A function that is defaulted cannot have the attribute (a defaulted special member can be trivial, and the
evaluation of a call of a trivial function calls nothing: the new error
`ec_attr_no_constant_evaluation_on_defaulted_function`). A call of a virtual function is refused if the function that
the call names has the attribute or the override it is dispatched to has it.

Why a tool needs it. An embedding program that gives an attribute the meaning "this function is a specification, not
code" (a verifier's predicate or pure function, a contract-language helper) must make sure that it never runs: not at
run time, which the tool controls, and not in the compiler's constant evaluation, which only the front end can stop.
A `constexpr` specification function used as an array bound, a template argument, a `static_assert`, an enumerator, a
`case` label, an `if constexpr`, a `noexcept` or `explicit` operand, an `alignas` or a bit-field width would
otherwise be evaluated by the front end, and the program would be accepted with a value that the tool's own model of
the function may not share. Several of those contexts leave no trace in the IL (the call is folded into a constant), so
the embedding program cannot find them by walking the IL; the interpreter is the one place that sees all of them.

Files: `attribute.c` (`routine_has_no_constant_evaluation_attribute`, `check_defaulted_function_attributes`), the
interpreter's callee checks, `error_msg.txt`, `ext_intf.rst`, `Changes`. Tests: `GH-no-constant-evaluation` (29
cases that must be errors, each anchored to the note or to the defaulted-function error) and
`GH-no-constant-evaluation-ok` (run-time calls, unevaluated operands, the address of the function, constexpr
functions that are not evaluated, and the same functions without the attribute or with a flagless attribute).

### 5.15 S1 to S6: spec-only code, the signature code `D` (branch `cerastes-ghost`, from `f0ed5525af`; local, not pushed)

What it does. A registered attribute whose signature is `"(D)"` has as its argument *spec-only code*: a declaration of
variables, an expression or a function definition, written between the parentheses and not part of the program that is
compiled (the feature macro is `EDG_SPEC_ONLY_ATTRIBUTES`, the test attribute `edg::r_ghost`). A program that embeds
the front end uses it for code that exists for a tool and that another compiler must never see (a verifier's ghost
variables and lemmas, written inside `[[tool::ghost(...)]]` and macros that are empty for another compiler):

    [[edg::r_ghost(void lemma(int n) { })]];      // a function definition, at file or namespace scope
    void f(int x) {
      [[edg::r_ghost(int g = x + 1)]];            // a variable, a null statement in a block
      [[edg::r_ghost(g = g + 1)]];                // an expression
      [[edg::r_ghost(lemma(g))]];
    }

The mechanism (approach 1 of the probe, the argument's tokens kept): while the attribute is scanned its tokens up to the
closing parenthesis are kept in a persistent token cache (real tokens, with their own positions), a `;` and an
end-of-source token are appended (as `scan_top_level_generated_code` does), and the attribute is listed as pending
(`scan_attr_spec_only_arg`). Where the attribute stands alone (an attribute-declaration at file or namespace scope, in C23
as well as in C++, and a null statement directly in a block) the cache is queued on the scope's `injections`, the list
that reflection's `queue_injection` uses, whose loops rescan it and call `declaration()` or `statement()`: the code
is parsed by the ordinary parsers, once, in the scope where the attribute stands, never in lookahead. What it declares is
the ordinary function, variable or expression statement, at the positions of its own tokens, marked by a copy of the
attribute (a ghost local's declaration statement and its initializing `stmk_init` carry none: a reader finds the
variable). Anywhere else the attribute does not apply (the error that it does not apply here, or one that names the
cause: a template, the body of an `if` or a loop, two such attributes on one declaration, code that starts with an
attribute). No IL layout, enumeration or `il_display` change.

| Letter | SHA | Subject |
|---|---|---|
| S1 | `15af2b5ec6` | The signature code `D`: the tokens are kept, the attribute does not apply anywhere yet |
| S2 | `3510e8a8c8` | Scanned at file and namespace scope: one function definition or one variable, nothing else |
| S3 | `70d2d27ea0` | Scanned in a block: one expression or one variable, nothing else (counted at the scan depth) |
| S4 | `d9496832c3` | The name of a spec-only entity can only be used in spec-only code and in registered attributes' arguments |
| S5 | `6870aec6d5` | No unreferenced or jump-over-initialization diagnostics for spec-only variables |
| S6 | `142bd33bd4` | Left out of IL lowering and of both generating back ends; no class type that is not trivial |
| S7 | `a3c80c9391` | A class type (or an array of one) is accepted exactly when its destructor is trivial, whatever its constructors |
| S8 | `01eea56abd` | A variable in a block has automatic storage duration (static, thread-local, extern: an error) |
| S9 to S11 | `4e922fe558`, `0850010ef5`, `6362a02403` | The tests as the harness runs them (types, mode, line numbers; test-only) |
| S12 | `a338c80771` | The recordings (`.rto`) and the expectation lines of `edg_x86_64_cp` |
| merge | `53fc340af0` | The merge of `cerastes-ghost` (S1 to S12) into the fork's `cerastes` (`92cf5497f3`); two conflicts, both of lines that the two sides appended (`error_msg.txt`, `edg_x86_64_cp/changes.log`: both kept). Local, not pushed |
| S13 | `152555af3c` | No tag first declared by spec-only code in a scope of the code around it (a lemma's parameter in C++, an initializer, a statement); no enumerator of an unnamed enum that an expression defines |
| S14 | `38a85133ab` | Test fix (tag-c case 4 without the lowering of the IL) |
| S15 | `bb9ef9f8ec` | Spec-only code names no entity that exists (a using-declaration) and never marks one |
| S16 | `368ed9eb1a` | No spec-only code in a constexpr or consteval function, or in a lambda |
| S17 | `2c604bfecb` | No statement expression in spec-only code |
| S18 | `bcbba48d0b` | No linkage specification (without braces) in spec-only code |
| S19 | `6676c81c0d` | A spec-only routine named by `cleanup`, or selected for a new or delete expression, outside spec-only code is an error in the front end proper |
| S20 | `0ffd5e9b1f` | Code that spec-only code instantiates is checked as code that is not spec-only (and its statements are not counted) |
| S21 | `96f48e0d2f` | Test fix (the contracts of templates need `DO_IL_LOWERING`: `-inst-attr-ok`) |
| S22 | `2d8cebaf05` | S17 narrowed: not in the arguments of other registered attributes (the cerastes corpus has a test that the program's back end rules on) |
| S23 | `ce8d30fb63` | The recordings (`.rto`) of S13 to S22's tests (24 directories) and the expectation line of `-inst-attr-ok` |
| S24 | `f9d171a3bb` | A guard: no name noted for a tag or an enumerator with no symbol header (S13 crashed on erroneous declarations; found by the suites) |
| S25 | `f00111ac97` | B5: a set of overloads that are all spec-only cannot be named by code that is not spec-only (as a single function) |
| S26 | `1e03d5fa9b` | The recordings of S25's tests |
| S27 | `0d814cfd06` | S25 reads only a symbol that is an overloaded-function symbol (a wrong-member read crashed the embedding program's front end on libc++ headers) |
| S28 | `22814699e6` | N1 (Audit F2): no spec-only operator function (literal operators, `operator new` and `delete` too): an operator is not looked up by a name, so S25's check never applied and one in a namespace hid the operators of the scopes around it |
| S29 | `c579a36ebc` | N2 (Audit F2): a using-declaration in spec-only code is refused by what it is (a new `is_using_declaration` in the declaration state), not only by the position of the entity, which one macro expansion makes equal |
| S30 | `c2dafa0fd4` | Test comment: `-stmtexpr-ok` case 2 aborts `cpfe-cp` outside faster mode (checking pragma + IL write-read check; older than the series) |
| S31 | `0fa3058b43` | The recordings (`.rto`) of S28's and S29's tests and of the changed `-implicit` |
| S32 | `40a3fe7915` | Audit F3 n3: a using-declaration of an operator gets the using-declaration's error (the check order of S28 and S29 swapped) |
| S33 | `f6ef17b29e` | The recording of S32's test |
| merge | `f60b5cabed` | The second merge of the series into the fork's `cerastes` (on `53fc340af0`) |

Why each piece. The shape checks are positive (accept exactly a function definition or a variable; a type definition in
the specifiers, a second declarator, a structured binding, a label, a statement that is not an expression are errors).
The name check is where the front end builds the expression (the primary expression and the six node builders of
`il.c`), so that no context (`sizeof`, `decltype`, an array bound, a `case` label, a default argument, a lambda capture,
overload resolution, argument-dependent lookup, the instance of a template) can reach a name without it. The arguments of
registered attributes count as spec-only code, so a contract can name a ghost variable. IL lowering does not lower a
spec-only statement (otherwise it would build code for the names in it, and for the constructor and destructor of its
variable), and `cp_gen_be` follows the source sequence list and so generates spec-only things to a discarded temporary file
(its position in the list and its checks stay the same).

What a variable's type and storage may be (S7, S8; measured, session 2 of the embedding project). S6 first refused every class
type that is not trivial. A class with a constructor that its author writes is not trivial, and the constructor is no problem:
the variable's construction is in the statement that initializes it, which is spec-only and is lowered and generated by
neither back end. What cannot be omitted is the destructor: the front end builds a call of it at the end of the variable's
scope, naming the variable outside spec-only code, and the cleanup of the scope (an exception frame in the generated C). So S7
decides by the destructor (`type_has_nontrivial_destructor`): a class with constructors and a trivial destructor is accepted,
at block, file and namespace scope, and a lemma may take one by value or by reference. Measured with both generators on
such classes (constructors declared and never defined, with a body, a template with a constraint, a polymorphic class
without a destructor of its own): no ghost declaration, initialization or call in the generated function; the C generator
also writes the ordinary routines that the spec-only code references (an inline function that a lemma calls, a constructor
with a body), which it always did. S8: a `static` or `thread_local` variable of a block with a dynamic initializer made the
front end that generates C read freed memory in the end-of-file walk of the IL (`prune_needed_flag_il_walk`: its
`a_dynamic_init` lies in the function's memory region, freed when the body is done; the statement that would keep it is not
lowered), a crash; the rule is automatic storage alone, whatever the initializer. A build in which every freed block is made
inaccessible, run over the series' tests with both generators, finds no other read of freed memory; the statics in the body of
a function that spec-only code defines are fine (an ordinary function body).

Tests (C++20 and C23 each; recorded with `edgy -W`, S12): `GH-spec-only-signature`, `-file`, `-file-ok`, `-block`, `-block-ok`,
`-names`, `-names-ok`, `-quiet`, `-quiet-ordinary`, `-gen` and `-gen-class` (type `rp`: the program that is generated returns
zero only without the spec-only code), `-class-type` and `-class-type-ok`, `-storage` and `-storage-ok`; every error case is
anchored to its line and to the count of errors. **The tests were first checked with a minimal runner in the clang mode;
the harness runs them in its own default mode and checks the return code of the type** (`fn` needs a non-zero code, so a test
that expects no error is `fp`); S9 to S11 fix that: `--clang_version=210108` where the second diagnostic or the source
sequence numbers differ between the modes, `fp` for the positive tests, `DO_IL_LOWERING` for `-names-ok` (the C++
generator writes the arguments of a registered attribute, and a spec-only name in one is not in the code it writes), and the
`has_associated_pragma` line optional (the field is not printed in every configuration).

Audit F's fixes (S13 to S23; session 2 of the embedding project, 2026-12-11). An independent audit of the series at S12 found
six ways in which ghost code changed what real code means, or was accepted where the rules say error; each is a commit above,
with tests in C23 and C++20, proved with `edgy` in the container (the real harness), with the front end alone (`--no_code_gen`:
the embedding program does not lower the IL), and through the embedding program's own front end. B4 (S13): the tag of an
elaborated type specifier that is not declared declares it in the innermost enclosing namespace or block scope (C++; in C,
in the prototype for the function), so a lemma's parameter `struct T *q`, a file-scope initializer `sizeof(struct T *)` or a
ghost statement declared `T` for the code around it, and a real `struct T *p; struct T { int a; };` after it meant another type
than in the program without the code; the error is issued when the code is finished and no other error was (so a type declared by
the code's own specifiers keeps its older error); the scopes that the code pushes itself are allowed. B1 (S15): a using-declaration
named an entity that exists and the attribute was attached to it, so a real function or variable became spec-only; the code must
now create its entity (its declaration position is the declarator's), and the attribute is never attached to an existing entity
(also not by a block `extern`). B6 (S16): constant evaluation executed ghost statements in constexpr functions and in lambdas
(implicitly constexpr). S1 (S17, S22): the statements of a statement expression are the function's statements. S3 (S18): `extern
"C" decl`. B3 (S19): `cleanup(lemma)` and the `operator new`/`delete` that overload resolution selects hold a routine that no
expression node names, so only the lowering of the IL checked them; they are checked where they are chosen. B2 and S5 (S20): the
check of the names was off while ghost code instantiated a template (a call that argument-dependent lookup resolves to a ghost
overload was accepted, and the real code that used the instantiation next called it); `in_spec_only_code` is false while an
instantiation scope that was pushed after the code was entered is on the scope stack (for every kind of entity and whoever asks
first), which also ends the false refusal of a ghost statement that instantiated a constexpr or deduced-return template (its body's
statements were counted as the code's). B5 (S25): a set of overloads that are all spec-only hides a function of an enclosing scope from real code; when resolution finds no viable function in the set no function is selected and nothing was refused; the name of such a set is now refused as a single one is. **Not built:** the mixed set (a function of the program and a spec-only overload of one name in one scope, an ambiguity between them): the general rule would be in overload resolution; the embedding program closes it by giving a spec-only function a name that nothing else declares.

### 5.16 T1 to T5: a contract on a typedef of a function type (branch `cerastes-fntype`, from `f6ef17b29e`; merged into the fork's `cerastes` as `c7c4769bca`, pushed 2026-12-22)

What it does. A registered, entity-attached attribute with the new flag `RAF_TYPEDEF_FUNCTION_TYPE` (the feature macro is
`EDG_TYPEDEF_FUNCTION_TYPE_ATTRIBUTES`, the test attributes `edg::r_tpre`, `edg::r_tpost`, `edg::r_tany`) can also stand
after the parameter list of the function declarator of a typedef declaration:

    typedef bool int_predicate(int x) [[ns::pre(x > 0)]] [[ns::post(r, r || x < 9)]];

The attribute stays on the function type (the `tk_routine` entry that the typedef names, location `al_post_func`), its
arguments are scanned with the parameters in scope, and a signature that starts with `R` names the result with the levels
a function's has (the result `{1,0}`, the parameters one level up in such an attribute). A program that embeds the front
end uses it to give a function type a contract: what a call through a pointer of that type may assume, and what a
function converted to it must meet.

The accepted position is identified positively: a typedef declaration at file or namespace scope (not class, function or
template scope) with one declarator (it is followed by `;`), whose function declarator applies to the declarator-id
itself, with no parentheses of its own, and whose function type has a prototype. Everything else is the error it was:
a pointer or reference to function, a pointer to member, an alias-declaration, a member or block typedef (in a template
too), several names, a returned or parenthesized function declarator, a parameter of function type, a type-id, the
attribute in front of the declaration or after the declarator-id, and any attribute without the flag. A later
declaration of the typedef must have equivalent attributes of this kind, in order (a parameter is its position), or it
is the redeclaration mismatch error, also when one of the two has none: the typedef keeps its first type, so they would
be lost.

The mechanism (no IL layout, enumeration or `il_display` change): `r_declarator` gives a typedef no `func_info`, so it
passes a new declarator flag `DI_IS_TYPEDEF_FUNCTION_DECLARATOR` to `function_declarator`; a field of the declaration
state (`on_typedef_function_declarator`) is set while the attributes are attached, and `check_target_entity_match`
accepts the target `r` on a `tk_routine` then; `decl_typedef` calls `check_typedef_function_type_attributes`. A flagged
attribute's target cannot have a property switch for `r` (there is no routine to check).

| Letter | SHA | Subject |
|---|---|---|
| T1 | `8449abf52e` | The flag: accepted on a file-scope or namespace-scope typedef, everything else refused |
| T2 | `b79f89bc56` | A signature that starts with `R` names the result |
| T3 | `3e793816f6` | A later declaration of the typedef must have the same attributes; the feature macro |
| T4 | `59c521cb6e` | The pending-change notes: shorter titles and `allowed_words` (notes only) |
| T5 | `0fb5ec0fc8` | Tests only, of refusals that hold: the flagged attribute on a declarator that is not a typedef's, and later declarations whose attributes read the same and bind differently |

Tests (C++20 and C23; recorded with `edgy -W`, both 64-bit configurations): `GH-typedef-fn`, `-c`, `-err`, `-err-c`,
`-result`, `-result-c`, `-result-err`, `-redecl`, `-redecl-c`, `-redecl-err`, `-redecl-err-c`, and (T5) `-decl-err`,
`-decl-err-c`, `-redecl-bind-err`.

Not built, and where the attributes can be lost afterwards (a reader must rest on the typedef, not on a type that the
front end composed): the composite type of a redeclared variable or function, or of the arms of `?:`, can name another
typedef of the same function type (each arm or declaration wins in some order) or be a plain function type without
attributes, with no diagnostic (`extern F *p; extern int (*p)(int);`); two function types with different contracts are
the same type to the language, so a conversion between them is silent; a template substitution that rebuilds a
function type copies no attribute of it (a namespace-scope typedef's type is never dependent); a non-member function
declared with the typedef and then defined does not keep them. Modules (IFC) and the correspondence of several
translation units were not examined.

Copies of the routine entry that KEEP the attributes, so a reader can reach them without the typedef that wrote them
(it has to look at the attributes of every routine entry it reaches, and to take a contract only from the typedef
whose own declarator wrote them): a GNU attribute of the function type (`noreturn`, `const`, `warn_unused_result`,
`nonnull`, `alloc_size`, `[[gnu::const]]`) on a declarator copies the function type with them, so the variable's type
is over a new `tk_routine` entry with no typedef on the way; the same on a second typedef
(`typedef F NF __attribute__((noreturn));`) gives a second typedef whose own entry carries them; a member function
declared with the typedef has them on its type; and the composite type of a redeclared variable, parameter or result
can be the typedef's own entry without the typedef (`extern int (*v)(int); extern F *v;`).

Lookups that merge two typedefs of one name with different attributes, with no diagnostic (the variable's type names
one typedef, so a program that reads it cannot tell that there was another): a using-declaration that follows a typedef
(the typedef wins); two using-directives (the last one's is taken); two using-declarations in one scope (the first
wins); an inline namespace and its parent (the inline namespace's wins).

**M5b's commits (5.17 to 5.41; 2026-12-22 to 24).** They follow T1 to T5 on the fork's `cerastes`, up to its tip `9a224d16f2`, which cerastes pins since 2026-12-26. The commit names are the lanes'; the assembled ones are in `internal/pending/m5b/s2/reports/edg-fork-m-report-2.md` and in the fork's log.
**Session 1**

### 5.17 Q `fe010cf33c`, `3c2c9532db`, `aaf0debff5`, `f663999699`, `aac8da5bc5`: `RAF_FIRST_DECLARATION` (and `19d5ffbaba` with its note `190caa2499`, before them)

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

### 5.18 R1 `5a68cb29c4` + `37a500b974`: one failed substitution is one error

With upstream's expansion statements (`e88c89dc43`) the call of a lambda in an attribute of a template is
dependent at the declaration, so the lambda is scanned again for each instance also when its declaration had an
error, and a body error issued by that scan was followed by "bad attribute argument substitution" (one error
more than recorded in three cases of `GH-postfunc-subst-error`). A lambda whose declaration issued an error is
no longer scanned again for a registered attribute (the substitution fails at once), and the substitution error
is left out when the substitution of that argument has just issued an error of its own. Files: `class_decl.c`
(`scan_lambda`), `exprutil.[ch]` (the set of such lambdas), `il.c`, `attribute.c`, `error.h`
(`reported_error_count`). Tests: `GH-postfunc-subst-error`, recordings unchanged.

### 5.19 R2 `e1d13e0be3`: an error in a lambda of a registered attribute is never silent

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

### 5.20 R3 `15bc3c9493`, `a33326287d` (tests `37694e3910`): what a copy of an attribute's lambda leaves undone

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
### 5.21 A contract inside the type of a redeclared typedef (branch `m5b-744`, from the fork's `cerastes` `7ca74c058a`; question 744)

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
### 5.22 U1 to U5: in C, a place of a type that is completed later (branch `m5b-745`, from `7ca74c058a`; not merged, not pushed)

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

**Session 2 (Parts P, A, I and four small commits; base `088182e8b1`)**

### 5.23 P `c759f65083`: preprocessing events (`EDG_PREPROCESSING_EVENTS`)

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

### 5.24 A1 `4ba2fda06e`: an attribute-declaration with spec-only code stands alone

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

### 5.25 A2 `33a35afff8`: each attribute that was not registered raises an event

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

### 5.26 I `b4a40ed591`: a diagnostic for preprocessing arithmetic that wraps or overflows (`pp_value_wraps`)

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

### 5.27 I2 `3243a81f78`: a virtual destructor's override and `RAF_NO_CONSTANT_EVALUATION`

The attribute was checked on the destructor that the call named; now also on the one the virtual call is dispatched to
(`process_dtor_work`, after `adjust_virtual_callee`, as `process_call_work` does): a `delete` or an explicit destructor
call through a base class. All other destructions run the destructor of the static type, which was checked already.
Tests `GH-no-constant-evaluation-dtor`, `-ok`.

### 5.28 I3 `a7de8f7204`: constant evaluation does not run a spec-only statement

The block of a GNU statement expression of a function that is not constexpr can hold spec-only statements, and the
interpreter ran them: `constexpr int k = ({ int r = 1; [[m::ghost(r = 2)]]; r; });` was 2. A spec-only statement met
during constant evaluation now fails it ("statement cannot be interpreted", a note of the interpreter: the messages of
the spec-only series name an attribute and speak of constexpr functions, none fits). Where a constant is not required
the expression is evaluated at run time. In C these expressions were never constants. Tests `GH-spec-only-interp`,
`-ok`, `-c`; a pending-change note; a paragraph of `ext_intf.rst`.

### 5.29 I4 `8dbbb42dd0`: a dependent predicate is converted to `bool` in the instance

An argument of a registered attribute whose signature code has `b` was not converted where it was dependent, and kept
its type in the instance. It is now converted (contextually) after substitution (`convert_predicate_in_instance`,
`expr.c`); a failed conversion is `ec_bad_attribute_template_substitution`. Where the front end also diagnoses the
conversion while it declares the instance, there are two errors, as for other failed substitutions. Tests
`GH-predicate-instance`, `-ok`, `-err`; a pending-change note; a sentence of `ext_intf.rst`.

### 5.30 I5 `c748192499`: the C++ generator closes a group that ends in a registered attribute

`gen_attributes_full` closed a `[[...]]` group only after its last attribute, which a registered one (not rendered) is
not; a `using` prefix that only registered attributes follow is not written now. Test `GH-registered-attr-group` (rp);
the recorded failures of `GH-first-decl-ok` 4 and `GH-first-decl-clang-ok` 4 in `edg_x86_64_cp` are removed.

Also `2efb6202e3` (a test guard) and `21b8c63751` (an assertion that a registration never names an attribute of the
front end; `DI_LAST` and its comment in `declarator.h`).
### 5.31 E `57b3da70b7`: `--separate_pp_tokens`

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

### 5.32 E `602e10f496`: `pp_value_wraps` does not report a literal by itself

A literal of a preprocessing expression that does not fit its type is no longer reported as `pp_value_wraps` (a tool
with a rule of its own for such literals got a second error). An operation or a conversion on it that changes the
value is still reported.
### 5.33 M: the driver and the two new preprocessing options (lane M)

**What.** `util/eccp.sh` passes `--list_preprocessing_events` and `--separate_pp_tokens` to the front end, as
options without arguments.
**Why.** The test harness runs front-end positive and negative tests through the driver, which refuses an option it
does not know (`eccp: unknown option`).  A driver user could not reach the options either.
**Interface.** None beyond the two options themselves.
**Limits.** Neither option implies `-E`.  With the C++ generating back end the driver runs the front end a second
time on the generated code, so a listing of events appears twice; the tests that read one listing require
`DO_IL_LOWERING`.
**Tests.** The `GH-pp-events*` and `GH-pp-separate*` tests (all fail in the harness without the change).

**Session 3 (Parts O and C, three small commits; base `707518db46`, upstream `6c9d69db9f` merged)**

### 5.34 O `bba3d6ac3a`, `4f7c76c78c`, `61be6747a7`, `26e955d4da`: a set of functions with a spec-only one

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

### 5.35 O2 `9b9b68ac0e`, `0905e6a90d`, `0cb1edf820`, `c6f1b39f28`, `c2a98463af`, `3974e59437`, `6cf63d29dd`: the fixes after the audit of O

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

### 5.36 O3 `e6375a92d3`, `6c03b9c99f`, `1f56c0e508`, `db189714a1`: the fixes after the re-read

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

### 5.37 N `1fb8e95a7b`: the front end's own attributes raise no attribute event

**What.** `record_unregistered_attribute_event` records nothing while the front end scans its own text
(`scanning_generated_code`).
**Why.** A builtin function's type string holds `__attribute((noreturn))` and is scanned at the first use of the
function, at that use's position: a program that declared `_Exit` or called `__builtin_trap` got an event for an
attribute it does not hold.
**Interface.** No change: `ext_intf.rst` already says that the attributes the front end makes raise none.
**Limits.** None known: the three places that set the flag scan buffers the front end made.
**Tests.** `GH-pp-events-attributes-own-text(-c)`.

### 5.38 C `ffe55e1e63`: spec-only code cannot declare a name that a declaration out of sight holds (C)

**What.** The spec-only declaration is the error "... was declared before: spec-only code cannot redeclare it" when an
external name of the identifier existed already.
**Why.** Where an undeclared call is only a warning, it declares a real function in its block; a spec-only function of
the name declared later became a second function, and the earlier calls named the real one.  Emulating gcc before 3.4,
a block declaration of an incompatible type did the same, for functions and variables.
**Interface.** No new diagnostic, no IL change (one bit in `a_decl_parse_state`).
**Limits.** C only (C++ has no implicit declaration and finds these by redeclaration).  A block `extern` inside the
body of a spec-only function still declares a real external name (seen by no real code).
**Tests.** `GH-spec-only-implicit-decl(-ok, -old-gcc)-c`.

### 5.39 B `97334f0491`: spec-only code cannot declare a structured binding

**What.** A structured binding at file or namespace scope is the "spec-only code must be a declaration of variables..."
error, as it was in a block.
**Why.** Only the variable that holds the binding was marked; real code could name the bindings, and in a namespace a
binding hid an outer real variable of the same name.
**Interface.** No new diagnostic, no IL change.
**Tests.** `GH-spec-only-struct-binding(-ok)`.

### 5.40 I6 `268d528b50`: `pp_value_wraps` where `an_integer_value` is 64 bits wide

Without 128-bit integers a signed left shift into the sign bit (`#if (1 << 63) < 0`) lost no bit and was not reported. A negative result of a signed left shift of a value that is not
negative is reported now. Proved on a 64-bit-only build and the normal one: 18,528 expressions against Python integers, none missed, none reported without a wrap.

### 5.41 To do before upstreaming: the fork's tests outside `edg_x86_64` (measured on 2026-12-24 at `c0ad499c44`)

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

## 6. What an embedding program writes and what it gets

A program registers its namespace before calling `edg_main` (example from the
`Changes` entry of B; this is also what cerastes does, with its eight
attributes):

```c
static const an_attr_registration attrs[] = {
  { "pre", "(Xb)", "r", RAF_NO_FLAGS },
  { NULL, NULL, NULL, RAF_NO_FLAGS }
};
static an_attr_namespace_registration ns = { "mine", RANF_CLOSED, attrs, NULL };
register_attribute_namespace(&ns);   /* before calling edg_main */

[[mine::pre(true)]] void f();   // recorded as a registered attribute
[[mine::prex]] void g();        // error: unknown attribute "mine::prex"
```

The vocabulary, all of it in the notations `attribute.c` already had except the
flags, the code `R` and the statement properties:

| Piece | Values | From |
|---|---|---|
| `sig` | `""` (no arguments), `(Xb)` (an unevaluated expression converted to `bool`), `(X)`, `?(n)`, and the rest of the existing notation; `(R,Xb)`: an optional result name, then the condition | B, E |
| `target` | `r` routine, `v` variable, `s` statement, `r|v` either; `s:+n!` a null statement, `s:+i!` an iteration statement, `s:-n!`, `s:-i!` the others; no `t`, `c`, `e`, `T`, `0`, no `W` prefix, every switch ends in `!` | B, C |
| `flags` | `RAF_ENTITY_ATTACHED` (after a function's parameter list the attribute goes on the function, `al_post_func`), `RAF_MUST_MATCH` (also required: the declarations' lists must be equivalent), `RAF_NO_CONSTANT_EVALUATION` (the front end never evaluates a call of the function at compile time; requires `RAF_ENTITY_ATTACHED`), `RANF_CLOSED` on the namespace | D, P, B |

What the program sees in the IL:

- kind `ak_registered`, with `namespace_name` and `name`; arguments as the
  signature says (`aak_expression` entries with typed expression trees, `aak_token`
  for the result name);
- for an entity-attached attribute, the attribute on the routine
  (`source_corresp.attributes`) with `syntactic_location` `al_post_func`, once for a
  must-match one however many declarations repeat it, on the template, on every
  instance that exists and on instances created later, with the template
  arguments (also those of an enclosing class) substituted;
- the parameters of the function as `enk_param_ref` with their own `param_num` and
  `levels_up` 1 and the named result as `param_num` 1, `levels_up` 0 when the
  signature starts with `R`; `this` as `param_num` 0, `levels_up` 0;
- attributes on statements on the statement itself, also in C99 and later in front of
  `for`, `while` and `if`;
- every misplacement as an error, so a back end that is called at all (EDG calls the
  back end only when there were no errors) can read the attributes it finds as
  complete.

New diagnostics (all in `error_msg.txt`): `attr_function_parameter_pack`,
`attr_parameter_after_pack`, `attr_pack_expansion` (B);
`attr_requires_null_statement`, `attr_disallows_null_statement`,
`attr_requires_iteration_statement`, `attr_disallows_iteration_statement` (C);
`attr_redeclaration_mismatch` (D);
`attr_result_name_not_allowed`, `attr_result_name_void_function`,
`attr_result_name_deduced_type`, `attr_result_name_no_result_type` (E);
`attr_specialization_without_template_attribute` (G);
`attr_member_template_specialization` (I);
`generic_lambda_not_scanned_again` (J). It reuses `decl_hides_function_parameter`
for a result name equal to a parameter's, `unrecognized_attribute` (an error in a
closed namespace) and `bad_attribute_template_substitution`.

What stays out of EDG: no `cerastes` string anywhere in the source tree. EDG's own
tests use the `edg` test namespace. Nothing in the series changes the behaviour of
an attribute the front end already defines, except what A, C (the C99 block) and
D0 fix, which are bugs on their own.

## 7. Known limitations

From the documentation and `Changes` entries of the series and from cerastes's
decisions 0006 and 0007 (our audits). Each is either rejected with a diagnostic
or documented; none is silent unless it says so.

1. **Member templates of a class instance.** For a member template of a class
   template whose contract is written only on an out-of-class definition, the
   member-template prototype in an instance of the class that exists when the
   definition is seen (`S<long>::g`) does not get a copy; the instances of the
   member template get theirs from the definition when they are created. G's
   `ext_intf.rst` text documented this; I's rewrite of the paragraph removed the
   sentence, but the behaviour is what cerastes relies on a walker cross-check for
   (`warning: contract of <root> missing on <routine>`). Verify at the tip before filing.
2. **Explicit specializations of member templates** of class templates
   (`template <> template <class U> ... S<int>::g(U)` and the specialization of one
   instance of it) are an error whenever the member template has a must-match
   attribute on any declaration (I). Three earlier rounds of fixes did not make the
   comparison and the inheritance right. Specializations of function templates and
   of member functions of class templates are supported (G). Members of an explicit
   or partial specialization of a class template are members of another class and
   have attributes of their own.
3. **Lambdas in the contract of a function template** cannot name a template
   parameter (`[](int i, const T* p) ...`, `sizeof(T)` in the body, a `decltype(x)`
   parameter, the enclosing class's `T` in a member template): EDG reports
   `identifier "T" is undefined` when the template is instantiated (J removed the
   attempt in I that made it work, because of crashes), and generic lambdas
   (`auto` parameters, `[]<class V>`) in the attribute of a function template are an
   error. The lambda in the attribute of a member of a class template is not affected.
4. **Function parameter packs.** A reference to a function parameter pack, a pack
   expansion, or a reference to a parameter that follows a pack in an attribute
   outside a function body is an error (B). Inside a function body, such as on a
   statement, they are substituted because the body is scanned again.
5. **Must-match compares expressions with EDG's equivalence**, which gives false
   mismatches for two spellings of the same thing: `this->a > x` against `a > y`,
   and anything containing a lambda (lambdas compare by identity). Such an attribute
   has to be written once (our decision 0006).
6. **GNU emulation.** A function with C language linkage declared in two namespaces
   is one function; in GNU emulation the front end has a routine for each
   declaration and they are not compared (`ext_intf.rst`; test `GH-postfunc-gnu`).
   cerastes refuses GNU emulation because of this.
7. **Targets.** A registered attribute cannot appertain to a class, an enumeration
   or a type (`t`, `c`, `e` are rejected when registering), because the attributes
   of a class template are kept one per attribute kind. So contract-like attributes
   on classes (class invariants as attributes) are not possible with this series; a
   class specification would have to be on a function, a field or a variable.
8. **Only the post-list form is `al_post_func`.** A registered attribute whose target
   includes `r` that is written as a prefix, or after the declarator-id
   (`int f [[...]] (int x)`), is accepted and attached with another syntactic
   location. Its arguments are scanned before the parameters exist, so a prefix
   `requires(x > 0)` that names a parameter fails lookup. A back end that wants only
   the post-list form has to check `syntactic_location` (cerastes does).
9. **The result name** is not allowed for `void`, deduced and trailing return types,
   constructors, destructors and conversion functions; no deferral until the return
   type is known (listed as cut from the series).
10. **Loops.** The names in an attribute in front of a `for` are looked up before the
    init-statement, so they never denote its variables and an outer variable of the
    same name is found instead (documented; a back end can detect the shadowing).
11. **Modules.** Importing a module re-creates only `deprecated` attributes (the
    MSVC IFC reader, `ifc_modules_read.c`), so registered attributes on imported
    entities vanish. Not changed by the series.
12. **Not provided:** printing registered attributes
    from `cp_gen_be` (it skips them); spec-only declarations that are not variables or function definitions (R7: the
    series of 5.15 provides variables, functions and expression statements); a separate IL version bump; per-descriptor
    merge policies beyond accumulate and must-match; a hook macro or
    `--attribute_namespace=` option for registration (the series uses a function the
    embedding program calls). Registered attributes of corresponding entities in
    several translation units are merged, not compared, so contracts written in
    different translation units are not checked against each other.

## 8. Alternatives considered

1. **Hard-code `cerastes` in `attribute.c`.** Smallest EDG change, but a
   tool-specific namespace in the tree, and every other tool would ask for the
   same. Our fallback if the maintainers do not want the general mechanism.
2. **Stay on the unrecognized path and do our own parsing.** We would re-scan
   raw tokens in the back end, with no lookup, no types and no template
   handling, and still lose all but one declaration's contract (B.2). It duplicates the front end.
3. **Specifications in comments with their own grammar, as VeriFast does.**
   This needs a new grammar and a second parser, and cannot reuse EDG's
   lookup, overload resolution or template handling. It is also not C++, which
   is the point we are trying to avoid.
4. **A dynamic plug-in interface.** More general and much larger; EDG has no
   plug-in mechanism today.
5. **Use `[[gnu::...]]`.** It attaches to the routine, but covers almost none of the scope: raw tokens only
   (no types, scopes or binders), no template-aware arguments, and another
   tool's meaning in GCC's namespace. Rejected.
6. **Use `clang::enable_if` and `diagnose_if`.** Only conditions with a fixed meaning; `enable_if` also
   takes part in overloading (the definition of `bump` in `spec_calls.cpp`
   shows up as a second routine); no postconditions or binders.
7. **Write the IL and process attributes outside (`il_read`).** Does not solve
   parsing or the redeclaration loss.

## 9. Open questions for the maintainers

1. Is a general registration mechanism something EDG wants, as built (a function the
   embedding program calls before `edg_main`), or would maintainers prefer a dedicated
   per-tool compile-time descriptor set under a macro, still upstream? (A macro hook
   `ATTRIBUTE_REGISTRATION_FN` and a command-line option were considered and not built.)
2. IL representation: the series adds an attribute kind `ak_registered`, with the
   namespace and name in the existing fields. Is that acceptable, or would a flag plus a
   descriptor index be preferred? What are the consequences for `il_write`/`il_read` and
   the IL version (the series did not bump it, nor touch `il_write`)?
3. The `edg` test namespace under `INCLUDE_EDG_TEST_ATTRIBUTES` (`r_fn`, `r_stmt`,
   `r_expr`, `requires`) is how EDG's own tests exercise the
   interface. Is registering a closed namespace named `edg` acceptable, or should the tests
   use a second namespace? (No public EDG test used `edg::` before.)
4. Spec-only declarations (R7, not built): a flag on the IL entity honored by layout, or
   should tools model ghost state without ghost fields?
5. The result name is a signature code (`R`) for the first argument. Is that the right
   shape, or would a callback be preferred? Is there an existing facility for introducing
   a name into the attribute-argument scope that we missed?
6. Should EDG ship a CMake preset or option for "keep unrecognized attributes and
   prototype instantiations", so reproductions need no hand-set macros? (The series' tests
   need `INCLUDE_EDG_TEST_ATTRIBUTES` and, for the IL ones, `--no_il_lowering`.)
7. Merge policy across redeclarations: the series has two (accumulate, must match), chosen
   by descriptor flag. Is that the right granularity? Must-match uses EDG's own expression
   equivalence, which has false mismatches (limitation 5).
8. Should an unevaluated argument (`X`) instantiate function templates it names? Today it
   does (`cerastes::owns<int>` appears as an instance, B.3a). That is harmless for an
   external back end that filters it, but may not be intended.
9. Attributes on concepts and requirements (our M6 spike): only "after the concept name"
   is accepted (B.4). Do you foresee changing that?
10. Strictness: a registered attribute is an error where a built-in one is a warning or
    silently dropped (B), in every language mode, and `-w` does not hide it. Is that
    acceptable as a documented property of registered attributes only?
11. The substitution of function parameter packs in declaration attributes (adjacent issue
    2): the series rejects them for registered attributes. Would the maintainers rather fix
    the substitution?
12. Member-template explicit specializations (limitation 2) and lambdas that name template
    parameters in function-template attributes (limitation 3) are rejected after several
    rounds of fixes did not make them right. If the maintainers know how EDG intends the
    substitution of a lambda scanned again in an attribute to work, we would like to hear it.

## 10. Testing status

- **Tests.** 43 new `.sft` tests (35 C++, 8 C) under `tests/tests/changes/`, each with its
  recording (`.GH-*.rto`), and 31 new lines in
  `tests/expectations/edg_x86_64_cp/changes.log` (the only expectations file changed).
  Each commit's tests fail on its parent and pass on the commit (checked per commit).
  They are named `GH-<topic>`, to be renamed `gh-<N>-...` when the issues exist (For the
  owner, O.5).
- **Regressions.** Per commit, the `changes` and `regressions` suites, the imported C
  suite and an earlier tip of EDG were run under amd64 emulation. No regression was
  found.
- **Not yet done.** The owner's full `all` run on the x86-64 box with a debug preset.
  `INCLUDE_EDG_TEST_ATTRIBUTES` must be on; some IL tests need `--no_il_lowering`;
  `edg_x86_64_cp` showed load-dependent flaky differences that do not reproduce when the
  tests are run individually. Performance (`benchmarks/`) and memory have not been
  measured.
- **In use.** cerastes builds on the fork and runs its own tests against it: over 700
  harness tests (`tests/annotations`, the documentation examples, IL goldens), in C++20 and
  C23, and checks that Apple clang and GCC accept the same sources without the macro.

## 11. Adjacent issues found

Found while building the series. Draft texts for the owner; each says what is already
fixed by a commit in the series. They are separate from the Discussion. The filing-ready
versions are in `internal/edg_bugs/` (re-checked on upstream on 2026-10-15): issue 1 is
0001 (branch `0001`), issue 2 is 0003 and 0004, issue 6 is 0002 (branch `0002`); issues 3, 4
and 5 did not reproduce on upstream and are not filed (see that README).

### Issue 1: a namespace that only starts like a known one is accepted (fixed by A)

**Title:** `attribute_namespace_is_recognized` accepts a name that is a prefix of a known
namespace

`attribute_namespace_is_recognized` (`attribute.c`) compares `strncmp(*np, name, length)`
with `length` the length of the spelled name, so a name that is only a prefix of a known
namespace is accepted and gets no "attribute namespace is unrecognized" warning.
Reproduction (`--c++17`):

```cpp
[[cl::x]] int a;     // prefix of "clang": no namespace warning
[[gn::y]] int b;     // prefix of "gnu"
[[g::z]] int c;      // "gnu"
[[ms::w]] int d;     // "msvc"
[[_Cl::v]] int e;    // "_Clang"
```

Only the namespace check is bypassed: the front end still warns `unknown attribute`, and
with `RECORD_UNRECOGNIZED_ATTRIBUTES` the attribute is recorded silently. Fix: also
require the known name to end at `length`. Commit `822c8f35f8`, test `GH-ns-exact`.

### Issue 2: a function parameter pack in a declaration attribute is substituted as an empty pack

**Title:** Function parameter pack in an attribute argument on a function declaration is
substituted as an empty pack in template instances

```cpp
template <class... Ts> int f(Ts... args) [[ns::attr(sizeof...(args))]];
template <class... Ts> int g(Ts... args) [[ns::attr(((args > 0) && ...))]];
```

When the attributes of a declaration are copied to an instance, a reference to the
function parameter pack is substituted as an empty pack with no diagnostic: in an
instance `sizeof...(args)` becomes 0 and `((args > 0) && ...)` becomes `true`. (Inside a
function body the same expression is substituted correctly, because the body is scanned
again for each instance.) A reference to a parameter that follows a pack has the same
problem, since it has another number in an instance. The series avoids it for registered
attributes by rejecting these references and pack expansions (B); the general behaviour
for the attributes the front end defines is unchanged. Verified on upstream with clang's
`enable_if` on 2026-10-15 (`internal/edg_bugs/0003`; the parameter-after-pack case is 0004).

### Issue 3: out-of-class definitions of class-template members: attribute arguments are not substituted for the class parameters (fixed by F)

**Title:** Attributes with expression arguments on members of class templates keep the
class's template parameters in an instance

For a member of a class template, the arguments of an attribute (an expression argument
after the parameter list, say) were substituted with the template parameters of the
member only, so the parameters of the enclosing class stayed in the expression of an
instance (`attribute.c` passes no parent class to `substitute_attribute_expr`). An
attribute written on the definition outside the class, or after an instance was created,
did not reach the members of existing instances either. Commit `8b4d48ff56` substitutes
the enclosing class's parameters first and attaches such attributes to the members of
existing instances; test `GH-postfunc-cls`. The draft reproduction in the commit uses a
registered attribute. With the built-in `enable_if`, upstream substitutes the class's
parameters correctly (checked 2026-10-15), so this is not filed as an upstream bug.

### Issue 4: internal error for an expression attribute after the identifier list of an old-style definition

**Title:** Internal error "conv_glvalue_expr_to_prvalue: bad expr" for an attribute with an
expression argument after an identifier list of an old-style definition

```c
int f(x) [[ns::attr(x > 0)]] int x; { return x; }   // --c17 or --c23, clang or GNU mode
```

Correction (2026-10-15): this does **not** reproduce on the unmodified parent. With
`enable_if`, `diagnose_if` or an unknown attribute, upstream reports `identifier "x" is
undefined`, which is right; the internal error was in the series' registered-attribute path. The series makes the registered form an error before it gets
there (D: an entity-attached attribute after the identifier list of an old-style
definition; test `GH-postfunc-err-knr`, `--c17` and `--c23`, plain, clang and GNU modes).
The underlying crash for attributes the front end defines is not fixed.

### Issue 5: several clang and GNU mode paths drop an attribute with only a warning

**Title:** Attributes that appertain to nothing, or to the wrong entity, are dropped
silently or with a warning in clang and GNU modes

In clang and GNU modes an attribute of the front end's on the wrong kind of entity gets
only a warning, and an attribute that appertains to nothing is ignored or dropped: on an
empty declaration, in front of a linkage specification or a `static_assert`, after a type
specifier, on a class or an alias, on an alias template, on an inheriting constructor,
and in other places (the audits of the series found several; none of the list is
exhaustive). B closes this for registered attributes with an account of every attribute
scanned (an error at the end of the translation unit for one that was neither applied
nor diagnosed) and always-error placement; the same class of bug remains for the
attributes the front end defines. This is a general observation, not a single bug, and
may be better as a Discussion than an issue.

### Issue 6: `il_display` prints raw addresses for non-file-scope pointers (the FILT commit)

**Title:** Test output filter does not normalize `**possible non-file-scope ptr** (0x...)`

`il_display` prints the address of a pointer to an entity outside the file-scope region
(the names of the parameters of a function, for example), which differs between runs, so
the recorded output of a test that displays such an IL is never stable. Commit
`86b5465978` makes `edgtest`'s filter replace it with `0xXX`, like the other addresses.

## 12. What we propose

1. Open this Discussion with sections 1 to 12 (and the appendices) as the text.
2. After agreement on the shape (open questions 1, 2, 3 and 10 matter most), open the
   issues and land the series as pull requests in the order of section 5, one commit
   per pull request where they are independent (A, FILT, D0) and B, C, D, F, E, G, H, I,
   J as a chain, or squashed into fewer pull requests if the maintainers prefer. Each
   keeps its own `src/Changes` entry, documentation and tests.
3. Until then, cerastes runs on the fork branch (decision 0009), so nothing blocks on the
   outcome.

## Appendix A: what a VeriFast-class specification language needs

This is a working inventory for the Discussion, not the full language-support
inventory (cerastes milestone M8). It is for judging the breadth of the
requirements, and is not meant to be exhaustive.

### A.1 Sources

All from `mborland/verifast` `generic2` `0fb63506`, read only: the grammar in
`src/frontend/parser.ml` and `src/frontend/ast.ml`; how annotations enter the
C++ front end, `src/cxx_frontend/annotation_parser.ml:11-45` (the parser's
interface lists what C++ needs: `parse_func_contract`, `parse_functype_contract`,
`parse_loop_spec`, `parse_decls`, `parse_stmt`, `parse_functype_ghost_params`,
`parse_struct_members`, `parse_include_directives`) and `decl_translator.ml:54,94,120,353-362`,
`stmt_translator.ml:76,119`; `src/cxx_frontend/Readme.md`; `intro-c.md`;
`soundness.md`; the tests in `tests/cxx/` (templates, instance_preds,
virtual_methods, references, ghost_field.cpp); the library headers
`bin/list.gh` and `bin/threading.h`; examples (`examples/concurrent_cell.c`,
`examples/barrier.c`, `examples/decreases.c`, `examples/chat.c`); the tutorial
outline (`examples/tutorial/tutorial.docx`, `ecoop-tutorial.pptx`). Facts about
VeriFast's C++ front end: annotations reach it as raw comment text; it has no
exceptions (no `throw`, `try` or `catch` in `src/cxx_frontend/`, although
`ast.ml:887-888` has `Throw` and `TryCatch` for Java) and no concurrency tests
in `tests/cxx/`.

"One possible C++ form" is illustrative only. It is not a cerastes design
decision unless the third column says plan.md fixes it (plan.md M2's attribute
table, the spec functions in `<cerastes.h>`, M4.5, M6 and M7).

### A.2 Features by category

| Feature | VeriFast form (source) | One possible C++ form | Status |
|---|---|---|---|
| **Contracts** | | | |
| precondition, postcondition | `//@ requires A; ensures B;` (`parser.ml:1598-1606`) | `[[cerastes::requires(p)]]`, `[[cerastes::ensures(p)]]` after the parameter list | plan.md M2 |
| result name | `result` in `ensures` (`parser.ml:2251`) | `ensures(r, p)` | plan.md M2 |
| pre-state values | `?v` bound in the precondition, scope extends into the postcondition (`intro-c.md`) | `cerastes::old(e)` | plan.md M2 (`old`) |
| termination | `terminates;` (`parser.ml:1590`), `decreases e;` (`parser.ml:1074, 2112`) | `[[cerastes::terminates]]`, `[[cerastes::decreases(e)]]` | not in plan; open |
| restrict callers to non-ghost | `nonghost_callers_only` (`parser.ml:1584`) | n/a (ghost code is not a separate caller in the C++ form) | open |
| **Assertions** | | | |
| points-to | `e |-> v`, `e |-?-> v` (maybe uninitialized) (`parser.ml:2304`) | `cerastes::owns(e)`, `cerastes::reads(e)` | plan.md M2/M4.5 (`owns`, `reads`) |
| separating conjunction | `A &*& B` (`parser.ml:2293`) | `&&`, given separating meaning by the verifier | owner's example |
| pattern binders | `?x`, `_` (`parser.ml:2257, 2271`) | the value is `e` itself or `old(e)`; existential choice (`?x` matched against the footprint) has no obvious C++ form | **open design point for cerastes, not EDG** |
| fractions | `[f]p` (`parse_asn0`) | an extra spec-function argument | open |
| conditional, switch assertions | `c ? A : B`, `switch (xs) {case nil: ...}` over inductive values (`ast.ml` `WSwitchAsn`) | C++ `?:`; `switch` has no expression form, use a pure function | open |
| quantifiers | `forall_(T x; e)` (`parser.ml:2238`) | `cerastes::forall([&](T x) { return e; })` | plan.md M7 (lambda-bound `forall`; M4.5e designs a C form) |
| `emp` | `emp` | `true` | open |
| **Ghost declarations** | | | |
| predicates with input/output parameters | `predicate nodes(struct node *n; list<...> nodes) = ...`; `;` splits inputs and outputs (`PredTypeExpr`, `ast.ml:417`) | `[[cerastes::predicate]]` function; the input/output split has no obvious C++ form | plan.md M4.5f (predicate); split is open |
| predicate families, constructors | `predicate_family_instance`, `predicate_ctor` (`parser.ml:991-1005`) | overloads or templates plus the attribute | open |
| instance predicates in classes | `InstancePredDecl` (`ast.ml:937`); `tests/cxx/instance_preds/Stack.cpp` | member function marked `[[cerastes::predicate]]` | plan.md M7 |
| fixpoint (pure) functions | `fixpoint` (`parser.ml:1066, 1498`) | `[[cerastes::pure]]` function | plan.md M2 (`pure`) |
| inductive data types | `inductive list<t> = nil \| cons(t, list<t>);` (`parser.ml:973`, `bin/list.gh:19`) | an ordinary C++ type; pattern matching has no obvious form | **open for cerastes** |
| abstract types | `abstract_type` (`parser.ml:1062`) | opaque struct or template parameter | open |
| lemmas, auto lemmas | `lemma`, `lemma_auto(trigger)` (`parser.ml:1014-1043`; `bin/list.gh:42, 57, 61`) | `[[cerastes::lemma]]` function, proof as an ordinary body with attributed statements | not in plan; open |
| ghost fields, variables, globals | `//@ int y;` in a struct (`tests/cxx/ghost_field.cpp:3`); `Global` (`ast.ml`) | declaration marked spec-only (R7); or ghost state modelled outside the object | open (question 4) |
| ghost includes | `//@ #include "list.gh"` (`examples/mergesort_and_binarysearch.c:3`) | ordinary `#include` of a header | fits `<cerastes.h>` |
| type predicates, `typeid` | `type_pred_decl` (`parser.ml:1150`), `typeid` (`parser.ml:2624`) | type traits and `typeid` | open |
| **Ghost statements** | | | |
| open, close | `open P(...)`, `close P(...)` (`parser.ml:1746, 1759`) | `[[cerastes::unfold(P(...))]]`, `[[cerastes::fold(P(...))]]` on a null statement | plan.md M2 |
| assert | `assert A;` | `[[cerastes::check(p)]]` on a null statement | plan.md M2 |
| leak | `leak A;` (`parser.ml:1742`) | `[[cerastes::leak(...)]]` | open |
| split, merge fractions | `split_fraction`, `merge_fractions` (`parser.ml:1772, 1786`) | spec-function calls | open |
| lemma calls | ordinary calls in ghost code | an attributed null statement holding a call | open |
| ghost assignment | `this->y = 6;` in ghost code (`tests/cxx/ghost_field.cpp:9`) | attributed null statement | open |
| function-pointer chunks | `produce_lemma_function_pointer_chunk`, `duplicate_...`, `produce_function_pointer_chunk` (`parser.ml:1829-1858`; `examples/barrier.c:256`) | open | open |
| shared boxes, handles, actions | `box_class`, `handle_predicate`, `perform_action`, `create_box` (`parser.ml:1030, 1194, 1170, 1986, 1804`) | none | outside plan.md (concurrency is a non-goal) |
| **Loops** | | | |
| invariant | `invariant A;` after the loop header (`parser.ml:2085-2105`) | `[[cerastes::invariant(p)]]` on the loop | plan.md M2 |
| loop requires/ensures, decreases | `requires`/`ensures` loop spec, `decreases e;` (`parser.ml:2095-2117`) | attributes on the loop | open |
| **Callbacks** | | | |
| function-pointer specifications | function type with contract, `: ft(args)` clause (`parser.ml:1042, 1596`); `typedef lemma void f(...)()` (`examples/concurrent_cell.c:69`) | attributes on a function type or typedef | open |
| **C++ specifics** | | | |
| constructors, destructors | contracts on `Foo()` and `~Foo()` (`tests/cxx/ghost_field.cpp`, `instance_preds/Account.cpp`) | the same attributes on a constructor or destructor, with `this` in scope | plan.md M7 |
| class invariants | an instance predicate plus open/close in each method | predicate member plus fold/unfold | plan.md M7 |
| virtual functions | spec override check, `A_vtype`, `this->valid(&typeid(A))()` (`tests/cxx/virtual_methods/spec_override_check.cpp`) | not designed | plan.md M7: rejected for now |
| references | `tests/cxx/references` | encoded as pointers | plan.md M7 |
| exceptions | none in VeriFast's C++ front end | not designed | plan.md M7: rejected for now |
| templates | generic function verified once; integral type parameters (`src/cxx_frontend/Readme.md`, `tests/cxx/templates`) | the same attributes on a template; dependent arguments | plan.md M5 |
| concurrency, global invariants | `bin/threading.h`: `mutex`, `lock`, `locked`, lock predicates; fractions | none | outside plan.md |
| **Beyond VeriFast (plan.md)** | | | |
| generic template verification | n/a | contracts on a template's prototype, checked once; integral `T` axioms | plan.md M5 |
| contracts on concept requirements | n/a | M6: three candidate syntaxes (attribute on a compound requirement, a requirement-spec declaration, an attribute on the concept); the spike in B.4 shows only "after the concept name" is accepted | plan.md M5 |
| ownership memory model | n/a | `owns`, `reads`, `old`, `owns_range`, lambda-bound `forall` | plan.md M4.5 (C), M7 (C++) |

### A.3 What each category requires of the front end

These are the properties asked for in R1 to R8, per category.

| Category | Where it is written | Arguments | Names in scope | Declares ghost entities? | Templates | Redeclaration |
|---|---|---|---|---|---|---|
| contracts | after a function's parameter list (also constructor, destructor, method, function type) | C++ expressions | parameters, `this`, `result` (binder), `old(...)` is a call | no | dependent in the prototype, substituted in instances | accumulate or must match; contracts of a declaration and its definition |
| assertions | inside contract, invariant and `check` arguments | C++ expressions with calls to spec functions | as above; quantifier variables via lambda parameters | no | as above | n/a |
| ghost declarations | on a function, class, field, variable, typedef, enum or namespace declaration | usually none; sometimes expressions (e.g. a trigger) | as for the declaration | yes: entities that take part in lookup and type checking but are never emitted (R7) | dependent, and per instance | accumulate (a predicate or lemma may be declared, then defined) |
| ghost statements | on a null statement (and on a declaration statement for ghost variables) | C++ expressions, calls | locals and parameters at that point | possibly (ghost locals) | dependent in the prototype | n/a |
| loop specifications | on a loop statement | C++ expressions | locals and parameters at that point | no | dependent | n/a |
| function-pointer and callback specs | on a function type or typedef | C++ expressions | the function type's parameters | no | dependent | must match |
| class specifications | on class members, constructors, destructors | as for contracts | `this`, members | yes (instance predicates, ghost fields) | per instantiation | member defined outside its class |
| concept requirement contracts (M6) | on a requirement (syntax undecided) | C++ expressions | the requirement's parameters | no | dependent by construction | n/a |

---

## Appendix B: what the unmodified front end does (evidence)

All of this is the behaviour of EDG `9847356d` (the cerastes pin before the series), built
in the cerastes configuration, and was the motivation for the series. For a registered
attribute much of it no longer applies: the attribute loss in B.2 is fixed by D (and F, G),
the lack of a result binder by E, the silent drops listed in B.4 by B, and the namespace
prefix match in B.1 by A. The probes themselves are kept as evidence and are marked in
O.4. The references `(B.x)` elsewhere in this document point here.

### B.1 Configuration

The cerastes configuration is the macros in our `edg_config` CMake target; the
stock presets do not set them:

```
$ build/cerastes-fe --dump_configuration 2>&1 | grep -E '#define (RECORD_UNRECOGNIZED_ATTRIBUTES|PROTOTYPE_INSTANTIATIONS_IN_IL|ALL_TEMPLATE_INFO_IN_IL|EXTRA_SOURCE_POSITIONS_IN_IL|INCLUDE_EDG_TEST_ATTRIBUTES|DO_IL_LOWERING|BACK_END_IS_C_GEN_BE) '
#define ALL_TEMPLATE_INFO_IN_IL 1
#define BACK_END_IS_C_GEN_BE 0
#define DO_IL_LOWERING 0
#define EXTRA_SOURCE_POSITIONS_IN_IL 1
#define INCLUDE_EDG_TEST_ATTRIBUTES 1
#define PROTOTYPE_INSTANTIATIONS_IN_IL 1
#define RECORD_UNRECOGNIZED_ATTRIBUTES 1
```

(`--dump_configuration` writes to stderr, hence `2>&1`.) The stock
`macos-arm-clang-debug` build (`build/edg/bin/cpfe --dump_configuration 2>&1 | grep ...`)
prints `RECORD_UNRECOGNIZED_ATTRIBUTES 0` and `ALL_TEMPLATE_INFO_IN_IL 0`, so it
drops them with a warning: for `[[cerastes::x]]` stock `cpfe` prints
`attribute namespace "cerastes" is unrecognized` (`prefix_ns.cpp`; the
`unknown attribute "cl::x"` warning in adjacent issue 1 of section 11 is a different case). We
have NOT re-run the reproduction below on a stock preset rebuilt with only
`-DRECORD_UNRECOGNIZED_ATTRIBUTES=1`; to reproduce, set the macros above (question 6
of section 9). `scripts/cerastes-fe.sh` runs that front end plus a back end that
prints a listing of the IL (`--cerastes_walk`); it adds `--clang_version=210000`
and the system include paths. `--il_display` is EDG's own dump.

### B.2 Reduced reproduction (12 lines): of several declarations' contracts after the parameter list, the IL keeps one

`postfunc_redecl.cpp`:

```cpp
// Reduced reproduction: attributes written after a function's parameter list.
// Compile as C++20.
int g(int x) [[cerastes::req(x > 0)]];     // line 3: declaration
int g(int x) [[cerastes::req(x < 100)]];   // line 4: redeclaration
int g(int x) { return x; }

template <class T>
T f(T v) [[cerastes::req(v > 0)]];         // line 8: template declaration
template <class T>
T f(T v) [[cerastes::req(v < 100)]] { return v; }  // line 10: definition

int use() { return g(1) + f(2); }
```

```
$ scripts/cerastes-fe.sh --c++20 --cerastes_walk postfunc_redecl.cpp
...postfunc_redecl.cpp, line 3: warning: attribute namespace "cerastes" is unrecognized
...                       (the same warning for lines 4, 8 and 10)
routine g plain body @ L5:5
  returns int
  param 1 x: int
routine f prototype body @ L10:3
  returns T
  param 1 v: T
  attr [[cerastes::req(v > 0)]] on type @ L8:12
routine f instance body @ L10:3
  returns int
  param 1 v: int
  template f args <T=int>
  attr [[cerastes::req(v > 0)]] on type @ L8:12
routine use plain body @ L12:5
  returns int
end walk: 4 routines reported, 0 routines with bodies in non-system files outside the primary file
```

- Four attributes were written; two are in the IL. `g` has none, because its
  defining declaration (line 5) has no attribute and the earlier declarations'
  are not kept. `f` has only the first declaration's (line 8), on the function
  **type**, not on the routine. The line-10 attribute on the definition is gone.
- `--il_display` agrees: exactly two `attribute` entries, both
  `syntactic_location: post func` (`al_post_func`, `il_def.h:2889`),
  `namespace_name: "cerastes"`, `name: "req"`, `position.seq: 8`,
  `position.column: 12`; each hangs off a `kind: tk_routine` type's
  `source_corresp.attributes` (`il_def.h:3610`), not off the routine.
- The argument is recorded as raw tokens (`v`, `>`, `0`): no lookup, no types.
- Which declaration's attribute survives depends on the case. `postfunc_matrix.cpp`
  writes an attribute on each declaration (`d` first declaration, `r`
  redeclaration, `f` definition) and the walker shows what is kept:

  | Case | Written on | Kept |
  |---|---|---|
  | non-template, declaration then definition | `c1d`, `c1f` | `c1f` (the definition's) |
  | non-template, definition has none | `c2d` | none |
  | non-template, declaration, redeclaration, definition has none | `c3d`, `c3r` | none |
  | non-template, declaration, redeclaration, definition | `c4d`, `c4r`, `c4f` | `c4f` |
  | member declared in the class, defined outside | `m1d`, `m1f` | `m1f` |
  | template, declaration then definition | `t1d`, `t1f` | `t1d` (the first declaration's) |
  | template, first declaration has none | `t2f` | none |
  | template, declaration, redeclaration, definition | `t3d`, `t3r`, `t3f` | `t3d` |

  So the IL keeps at most one declaration's attribute, always on the type and not
  on the routine: the defining declaration's for a non-template function or an
  out-of-class member, the first declaration's for a template. Every other
  declaration's attribute is dropped. A contract split between a declaration
  (the usual place for a header's contract) and a definition cannot be read back.
- A prefix attribute on the same declarations is kept and accumulates across
  redeclarations (`tests/il/inventory/attr_prefix_redecl.cpp` in the cerastes
  repository), so only this placement is affected. Contracts are conventionally
  written after the parameter list, as in the example in section 3.

### B.3 What already works, one built-in attribute at a time

**(a) Typed expression arguments with parameters, `this`, lambdas and spec
functions in scope.** Clang's `enable_if` takes an expression (`sig` `"(X,sn)"`,
`attribute.c:270`) and is applied to the function type (`apply_enable_if_attr`,
`attribute.c:5954`, with a deferred check at `attribute.c:5988`). Using it as a
stand-in for our attributes, with the example from section 3 (`spec_calls.cpp`,
12 lines):

```cpp
namespace cerastes { template <class T> bool owns(const T&); template <class T> T old(const T&); }
struct counter { int val; };
void bump(counter* c)
  __attribute__((enable_if(cerastes::owns(c->val) && c->val < INT_MAX, "pre")))
  __attribute__((enable_if(cerastes::owns(c->val) && c->val == cerastes::old(c->val) + 1, "post")));
```

```
$ scripts/cerastes-fe.sh --c++20 --cerastes_walk spec_calls.cpp     # exit status 0, no diagnostics
routine cerastes::owns prototype nobody @ L4:25
  returns bool
  param 1 _: const T &
routine cerastes::owns instance nobody @ L4:25
  returns bool
  param 1 _: const int &
  template cerastes::owns args <T=int>
routine cerastes::old prototype nobody @ L5:22
  returns T
  param 1 _: const T &
routine cerastes::old instance nobody @ L5:22
  returns int
  param 1 _: const int &
  template cerastes::old args <T=int>
routine counter::operator= plain implicit nobody @ L7:8
  returns counter &
  param 1 _: const counter &
routine counter::operator= plain implicit nobody @ L7:8
  returns counter &
  param 1 _: counter &&
routine bump plain nobody @ L9:6
  returns void
  param 1 c: counter *
  attr [[enable_if(<aak_expression> <aak_constant>)]] on type @ L10:18
  attr [[enable_if(<aak_expression> <aak_constant>)]] on type @ L11:18
routine bump plain body @ L12:6
  returns void
  param 1 c: counter *
end walk: 8 routines reported, 0 routines with bodies in non-system files outside the primary file
```

Both attributes are on the function type, and `cerastes::owns<int>` and
`cerastes::old<int>` were instantiated. `bump` appears as two routines (the
declaration at line 9 and the definition at line 12) because `enable_if` takes
part in overloading, so the definition without the attributes is a distinct
function.

Must-fail twins, in `spec_calls_fail.cpp` (same declarations of `cerastes::owns`
and `old`). EDG diagnoses them at their own lines and exits with status 2:

```
$ scripts/cerastes-fe.sh --c++20 --cerastes_walk spec_calls_fail.cpp     # exit status 2
"spec_calls_fail.cpp", line 8:
          error: namespace "cerastes" has no member "owns_all"
  void bad1(counter* c) __attribute__((enable_if(cerastes::owns_all(c->val), "undeclared")));
                                                           ^

"spec_calls_fail.cpp", line 9:
          error: no instance of function template "cerastes::owns" matches the
          argument list
            argument types are: (int, int)
  void bad2(counter* c) __attribute__((enable_if(cerastes::owns(c->val, 1), "wrong arity")));
                                                 ^
"spec_calls_fail.cpp", line 4:
          note: number of parameters of function template "cerastes::owns" does
          not match the call
  template <class T> bool owns(const T&);
                          ^

2 errors detected in the compilation of "spec_calls_fail.cpp".
```

(Paths in the real output are prefixed `internal/upstream/attribute-registration-probes/`.)

The same redeclaration behaviour shows for `enable_if` (`enable_if.cpp`): for
the non-template `g` the attribute of the defining declaration (line 2) is kept,
for the template `f` the first declaration's (line 4) is kept and the
definition's (line 6) is not.

`expr_args.cpp` shows `this->val > 0` in a member function and a lambda call
(`[](int i) { return i > 0; }(n)`) accepted in the argument, with no diagnostic.
The lambda becomes an ordinary closure type and routine in the IL
(`routine <lambda@L7:41>::operator() plain body @ L7:43`), so a back end has to
know it belongs to a specification.

**(b) Dependent arguments in the prototype, substituted ones in the instance.**
For a template (`expr_args.cpp`, `enable_if(v + 1 > 0, ...)`), `--il_display`
shows two different expression trees: the prototype's is `eok_bool_cast` with
`operation.type_kind: tk_template_param`, the instance's is `eok_gt` with
`operation.type_kind: tk_integer`. The same file's walker output lists the
attribute on both the prototype and the instance routine.

**(c) Entity-attached, accumulating post-declarator attributes.**
`declarator.c:98-118` moves a GNU attribute written after a function declarator
to the entity (`dps->id_attributes`, `syntactic_location` set to
`al_postfix`/`al_id_equivalent`) when `is_gcc_attribute(ap)` holds
(`attribute.h:112`: `af_gnu`, or a std-syntax attribute in the `gnu` namespace).
Probe `gnu_postfix.cpp` (same shape as B.2, `__attribute__((cr_req(...)))`):

```
routine g plain body @ L3:5
  attr [[cr_req(x > 0)]] on routine @ L1:29
  attr [[cr_req(x < 100)]] on routine @ L2:29
routine f prototype body @ L7:3
  attr [[cr_req(v > 0)]] on routine @ L5:25
  attr [[cr_req(v < 100)]] on routine @ L7:25
routine f instance body @ L7:3
  attr [[cr_req(v > 0)]] on routine @ L5:25
  attr [[cr_req(v < 100)]] on routine @ L7:25
```

`[[gnu::cr_req(...)]]` (`gnu_std_postfix.cpp`) behaves the same, with no
diagnostics.

**(d) A standard-syntax expression attribute on a statement.** C++23
`[[assume(expr)]]` on a null statement inside a template shows
`stmt stmk_empty @ L5:3 attr [[assume(<aak_expression>)]]` in both the prototype
and the instance (`assume_stmt.cpp`, `--c++23`). It is the closest existing
analogue to a registered `check(p)`.

### B.4 Where an attribute can be placed today, and what it cannot do

`placements.cpp` puts one unrecognized `[[cerastes::a_...]]` on each kind of
entity or statement. The walker records all of these (rc 0):

namespace-scope variable, typedef (see below), enum, enumerator, namespace, class
(after the class-key), derived class, base class, field, method, constructor,
destructor, static data member, parameter, local variable declaration, return
statement, lambda (on its type). Together with the placements in the cerastes IL
inventory (function declaration prefix, loop and null statements, class-template
members), this covers every placement in Appendix A, with the exceptions below.
None of them is a placement a specification language needs, except possibly the
concept ones (question 9 of section 9).

- **Typedefs.** `placements.cpp`'s form (`typedef int [[x]] t;`) is recorded as
  `on typedef <unnamed>`: it attaches to the attributed type. `typedef_forms.cpp`
  shows which spellings attach to the named typedef:

  ```
  $ scripts/cerastes-fe.sh --c++20 --cerastes_walk typedef_forms.cpp     # exit status 0
  attr [[cerastes::ty1]] on typedef t1 @ L2:3
  attr [[cerastes::ty2]] on typedef t2 @ L3:18
  attr [[cerastes::ty3]] on typedef <unnamed> @ L4:15
  attr [[cerastes::ty4]] on typedef t4 @ L5:12
  attr [[cerastes::ty5]] on typedef <unnamed> @ L6:18
  end walk: 0 routines reported, 0 routines with bodies in non-system files outside the primary file
  ```

  `[[x]] typedef int t1;` (prefix, ty1), `typedef int t2 [[x]];` (after the
  declarator-id, ty2) and `using t4 [[x]] = int;` (ty4) attach to the named
  typedef. `typedef int [[x]] t3;` (ty3) and `using t5 = int [[x]];` (ty5)
  attach to the type.
- **Template parameters.** `template_param_attrs.cpp` (`--c++20`, 13 errors, exit
  status 2). On a non-type parameter (`template <[[cerastes::np]] int N>`) EDG
  warns `attributes may not appear here` and drops the attribute, with no error.
  On a type parameter (`[[x]] class T`, `class [[x]] T`, `[[x]] typename T`) EDG
  warns or errors the same way and then misparses the parameter as a non-type
  parameter of class type:

  ```
  line 6: error: a template parameter of class type must be of structural class type
  line 6: error: function "f2<<unnamed>>(T)" returns incomplete type "T"
  line 10: error: a class or namespace qualified name is required
  ```

  (`class [[x]] T` gives `error: attributes are not allowed here` instead of the
  warning.) Apple clang also rejects them: `error: an attribute list cannot
  appear here` for the non-type form, `non-type template parameter has
  incomplete type 'class T'` for the two `class` forms, and `expected a
  qualified name after 'typename'` for the `typename` form.
- **Concepts.** `concept_placements_rejected.cpp`: before a concept's `template`
  header, after the word `concept`, on a simple requirement and on a compound
  requirement inside a requires-expression are rejected, 6 errors covering all 4
  placements (the grammar has no attribute position there);
- accepted: after the concept's name (`concept C3 [[cerastes::p2]] = true;`,
  recorded as `attr [[cerastes::p2]] on template C3`), and on a constrained
  function template, before or after the parameter list
  (`concept_placements.cpp`: `on routine` and `on type`).

Missing today, with evidence:

- **Spec-only fields.** `ghost_field_layout.cpp`:
  `struct S { int x; [[cerastes::ghost]] int y; };
  static_assert(sizeof(S) == sizeof(int));` fails with `the final comparison was 8 == 4`.
  An attributed field is an ordinary field.
- **Silent drop of an attribute that appertains to nothing.** `[[cerastes::x]]
  struct S {};` is not in the IL. Today only the unrecognized-namespace warning
  betrays it (cerastes inventory 5b-class). After registration nothing would,
  unless the descriptor's target check applies (R8).
- **A result binder** and **deferral** until the return type is known (R5).

---

## For the owner (not part of the post)

### O.1 State of the code and of upstream

- **The code** is 13 commits on the local clone's `cerastes` branch (`~/Documents/compiler`),
  on top of upstream `034385ba0a` ("Fix Python 3.6 compatibility issues"), tip
  `23f55e3628`. cerastes pins that tip (decision 0009). Until you push the branch, the pin
  names commits that exist only in the clone (remote `fork-local`), and `scripts/check.sh`
  prints "NOT YET PUSHED".
- **Upstream** was at `034385ba0a` when this was last checked (2026-10-14, by the compare
  of `9847356d...main`: 8 commits, none touching `src/`). Re-check before filing: the
  series changes `attribute.c`, `templates.c`, `decls.c`, `declarator.c` and others, and
  line numbers in Appendix B are for `9847356d`.
- **CONTRIBUTING.md** (read at the fork's tip) says feature requests start as a
  Discussion and a maintainer opens an issue after consensus, that AI-assisted
  contributions are accepted if you can explain and defend them, and that every commit
  is tagged `[GH #n]`. Every commit of the series has a `Co-Authored-By: Claude Sonnet 5.5`
  trailer; decide whether to keep it.

### O.2 Push order

1. Push the fork's `cerastes` branch (`cerastes-verifier/edg-compiler` since 2026-12-04, decision 0066; it was
   `mborland/compiler`) first.
2. Then push cerastes `main`, whose submodule pin names a commit of that branch.
   Otherwise a clean clone of cerastes cannot fetch its pin (decision 0009 item 3, which
   also says the handoff lists the pushes in this order).
3. Then open the Discussion with sections 1 to 12 and the appendices.
4. After consensus, a maintainer opens the issues, and the series is rebased with the
   issue numbers (O.5) and proposed as pull requests (section 12).

### O.3 CONTRIBUTING.md checklist, as far as it can be filled now

For each commit of the series, unless a line says otherwise:

- [ ] There is an open issue the pull request addresses. (`[GH #?]` in every subject but
      FILT's; the Discussion comes first.)
- [x] Commits are tagged `[GH #?]` (placeholder).
- [ ] You understand your code:
  - [x] The high-level design is explained: sections 5 and 6, with the alternatives in
        section 8. (Open for the owner: be ready to defend the design decisions.)
  - [ ] No major performance or memory change: NOT measured. Registered tables are
        consulted only when a name or namespace is not found in the static tables, and
        the attribute account adds a field per scanned registered attribute; check with
        `benchmarks/`.
  - [ ] Changes are localized: the files are `attribute.c`, `attribute.h`, `declarator.c`,
        `decls.c`, `templates.c`, `templates.h`, `il.c`, `il.h`, `expr.c`, `decl_spec.c`,
        `class_decl.c`, `scope_stk.c`, `scope_stk.h`, `symbol_tbl.c`, `symbol_tbl.h`,
        `statements.c`, `overload.c`, `il_def.h`, `il_display.c`, `cmd_line.c`,
        `cp_gen_be.c`, `fe_init.c`, `fe_wrapup.c`, `error_msg.txt`, plus `doc/` and one
        `dev_tools` file. That is wider than "localized" suggests; B is the large one.
- [ ] Code quality:
  - [ ] EDG style: followed by imitation of the surrounding code; not reviewed by a
        maintainer.
  - [x] Comments are present on the new functions and in `attribute.h`.
  - [x] A `src/Changes` entry exists for every commit except FILT (a `dev_tools` change,
        which does not need one). Format: a `10/14/26  [GH #?]` heading, a title, a
        paragraph, an example.
- [ ] `edg-docker-test`:
  - [x] Every commit has tests that FAIL before and PASS after (checked per commit, under
        amd64 emulation).
  - [ ] No regressions: the `changes` and `regressions` suites, the imported C suite and
        an earlier tip were run; the full `all` run on the x86-64 box with a debug
        preset is NOT done (section 10).
  - [ ] Recordings updated with `edg-docker-test -W` after reviewing the differences: the
        recordings are in the tree (`.GH-*.rto`, `changes.log`); the review of every
        diff with `edg-test-run-diff` was not done by hand.

### O.4 Probes

`internal/upstream/attribute-registration-probes/` holds the probes of Appendix B. They
describe the unmodified front end and are kept as evidence, not as tests (the harness
does not scan `internal/`). Re-run any of them with
`scripts/cerastes-fe.sh --c++20 --cerastes_walk <probe>` (or `--il_display`; `--c++23`
for `assume_stmt.cpp`); a registered attribute in them would behave as in section 5.

| Probe | Used in | Result on the unmodified front end | Status now |
|---|---|---|---|
| `postfunc_redecl.cpp` | B.2 | 2 of 4 attributes kept, on types | superseded by D for a registered attribute with `RAF_ENTITY_ATTACHED` (test `GH-postfunc`) |
| `postfunc_matrix.cpp` | B.2 | one declaration's attribute kept, on the type: the definition's for non-templates and out-of-class members, the first declaration's for templates | superseded by D, F, G |
| `spec_calls.cpp` | B.3a | the bump example type-checks, exit 0; two `bump` routines (the definition is a distinct overload) | still valid for `enable_if`; for a registered attribute the definition is not a distinct overload |
| `spec_calls_fail.cpp` | B.3a | 2 must-fail twins, each diagnosed at its own line, exit 2 | still valid |
| `typedef_forms.cpp` | B.4 | prefix, after-declarator-id and `using t [[x]] =` attach to the named typedef; the other two to the type | unchanged by the series |
| `template_param_attrs.cpp` | B.4 | non-type parameter: warning and drop; type parameter: misparsed, 13 errors | unchanged by the series |
| `expr_args.cpp` | B.3a, B.3b | `this`, a lambda and a dependent expression in `enable_if`; prototype `eok_bool_cast`/`tk_template_param`, instance `eok_gt`/`tk_integer` | still valid; J makes substitution failures errors for registered attributes |
| `enable_if.cpp` | earlier draft | same redeclaration behaviour as B.2 | superseded for registered attributes |
| `gnu_postfix.cpp`, `gnu_std_postfix.cpp` | B.3c | accumulates on the routine, in prototype and instance | the model for D |
| `assume_stmt.cpp` | B.3d | `[[assume(expr)]]` on a null statement in a template, both prototype and instance | the model for C |
| `placements.cpp` | B.4 | 17 placements recorded; template-parameter attribute not accepted | superseded in part: registered attributes on the wrong entity are errors (B) |
| `concept_placements.cpp`, `concept_placements_rejected.cpp` | B.4, question 9 | only after the concept name is accepted; 6 errors on the other 4 placements | unchanged by the series |
| `ghost_field_layout.cpp` | B.4, R7 | `sizeof(S)`: `8 == 4` | unchanged (R7 not implemented) |
| `prefix_ns.cpp` | adjacent issue 1 | no warning for `cl`, `gn`, `g` | fixed by A |

### O.5 Placeholders and renames to do before proposing

- **`[GH #?]`** appears in the subject of 11 commits (not FILT's), in the heading of 11
  `src/Changes` entries, and in the `//remark:` line of each of the 43 tests. Replace each
  with the number of the issue the maintainers open.
- **Test names.** The tests are `tests/tests/changes/GH-<topic>.sft.{cpp,c}` with recordings
  in `.GH-<topic>.rto/` and lines in `tests/expectations/edg_x86_64_cp/changes.log`. EDG's
  convention for a regression is `gh-<N>*.sft.cpp` (see
  `tests/tests/regressions/gh-176.sft.cpp`), so each test, its `.rto` directory and its
  recording lines are renamed when the numbers are known (and re-recorded, since the
  recordings contain the test name).
- **SHAs** in this document change when commits are reworded or reordered by that rebase.
- **Section 12** and open questions 1, 2, 3 and 10 should be re-read after the
  maintainers' first response.

*2026-10-20: cerastes milestone numbers follow the renumbering of that date (plan.md: old M4 → M5, M5 → M6, M6 → M4.5 for C and M7 for C++, M7 → M8).*
