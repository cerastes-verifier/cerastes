# 0006 — Annotation language v0: the eight M2 attributes

- **Status:** accepted for M2 (owner decisions 2026-10-14 on loop invariants and `forall`)
- **Milestone:** M2 (2026-10-14)

## Context

plan.md M2 defines the first slice of cerastes's specification language:
- `requires`, `ensures`, `invariant`, `check`, `fold`, `unfold`, `predicate`
  and `pure`;
- the spec functions `owns`, `reads`, `old`, `forall` and `owns_range`.

The owner's scope is VeriFast parity and beyond, with specifications written
as C++ expressions inside standard attributes, never in VeriFast's syntax
(2026-10-14).

M2 gives these annotations no verification meaning yet. M3 and later
milestones do that. This record fixes what M2 does give them:
- their spelling and where they may be written;
- what their arguments are, and which names are in scope;
- what the parameters mean in a postcondition (plan.md asks for this record);
- how redeclarations combine;
- how templates behave;
- which layer diagnoses what.

EDG facts it relies on are in 0007. The header and macros are in 0008.

Probe evidence (M2 Phase 1, il-analyst; probes in the session scratchpad,
summarized here):
- **F1.** `requires` is a C++20 keyword. It is accepted as an attribute name,
  because the standard treats a keyword in an attribute-token as an
  identifier, and EDG's scanner does too, in C++20 and C23.
- **F2.** A lambda body inside an attribute written after the parameter
  list may not name a function parameter, whatever its capture (a lambda's
  declarator may, in `decltype`; CP2a). EDG reports "a
  parameter is not allowed", and the same holds in a `requires` clause. Clang
  rejects `[&]` and `[=]` there ("non-local lambda expression cannot have a
  capture-default").

  What works in both tools is a lambda with no captures that receives every
  free variable as a trailing argument. In block-scope attributes (`invariant`,
  `check`), lambdas may capture as usual.
- **F3.** An error inside a macro argument is reported at the start of the
  macro invocation (its first line and column), not at the argument. See the
  Consequences section.

## Decision

1. **Namespace.** Everything is `[[cerastes::…]]`.
   - The namespace is closed: any name not listed here is an error, including
     `cerastes::assert`. We never use `assert`, because `<cassert>`
     macro-expands it (CLAUDE.md).
   - Users normally write the `CERASTES_*` macros from `<cerastes.h>` (0008).
     Each macro expands to exactly the attribute below.
   - There is deliberately **no `assume`**.
2. **Placement.** Anything else is an error.

   | Attribute | Arguments | Written |
   |---|---|---|
   | `requires(p)` | `p`: unevaluated, contextually `bool` | after a function's parameter list (and after cv/ref/`noexcept` qualifiers) |
   | `ensures(p)`, `ensures(r, p)` | optional result name `r`, then `p` | after a function's parameter list |
   | `invariant(p)` | `p` | before a `while`, `do`, `for` or range-`for` statement |
   | `check(p)` | `p` | on a null statement: `[[cerastes::check(p)]];` |
   | `fold(e)`, `unfold(e)` | `e`: unevaluated expression, a call to a `predicate` function | on a null statement |
   | `predicate`, `pure` | none | on a function declaration, before the declaration (prefix) or after the parameter list |

   - `requires`/`ensures` apply to functions, member functions, constructors
     and destructors. They are not allowed on function pointers, typedefs or
     lambdas.
   - Written as a prefix (`[[cerastes::requires(…)]] int f(int x);`) they are
     an error. EDG scans a prefix attribute before the parameters exist, and
     the conventional place is after the parameter list.
   - **Loop invariants are prefix-only** (owner, 2026-10-14). EDG scans the
     attribute before a `for` init-statement, so variables declared there are
     not in scope: declare the counter before the loop. A placement on the
     loop body may follow later.
   - Worse, such a name silently binds to an outer variable of the same name.
     In `int i = 5; [[cerastes::invariant(i <= n)]] for (int i = 0; …)` the
     invariant is about the outer `i` (CP3 audit). cerastes therefore rejects
     an `invariant` that names a variable with the same name as one declared
     in the loop's init-statement or range-`for` declaration.
3. **Names in scope.**
   - **Contracts:** the parameters, `this` in members (not in a class's
     members declared later: an attribute is not a complete-class context),
     names visible at the declaration, and the result name.
   - **Statement attributes:** everything in scope at that point of the body.
4. **The result name.** In `ensures(r, p)`, `r` names the function's result,
   with the declared return type. It is an error:
   - when it has the same name as a parameter;
   - on a `void` function, a constructor or a destructor;
   - when the return type is deduced (`auto`, `decltype(auto)`) or trailing.
     This is a restriction of this version, not a design limit.

   `ensures(p)` without a result name is always allowed. The first argument
   is a result name exactly when it is a lone identifier followed by a comma.
5. **Parameters in postconditions denote their values on entry.** C++ lets a
   function assign to its by-value parameters, but in `ensures`, `x` means the
   argument value that was passed. This is VeriFast's and Viper's reading.
   - `cerastes::old(e)` is needed only for state that the function can change
     and that the caller can see: the heap through a pointer or reference,
     fields, globals.
   - Writing `old(x)` for a by-value parameter `x` is allowed and means `x`.
   - A reference parameter `int& x` denotes the same object on entry and on
     exit, because a reference cannot be rebound. In `ensures`, `x` reads
     that object's value **on exit**, and `cerastes::old(x)` reads its value
     on entry. This is the same rule as for `*p` with a pointer parameter `p`.
   - *S17 (2026-12-24):* under the opt-in of 0008, "Amended by S17", an `ensures` runs as a C++26 `post`, which reads a by-value parameter at exit and
     therefore wants it `const`: the same value as this item's entry value. `cerastes_old(e)` is an unknown there (its items 1 and 4).
6. **Redeclarations must match** (owner, 2026-10-14; VeriFast's rule). A
   function's contract is the list of `requires` and `ensures` written on
   one of its declarations. Declarations include:
   - a redeclaration and the definition;
   - a member's in-class declaration and its out-of-class definition;
   - a template's declaration and its definition.

   Any number of its declarations may carry contracts, but every declaration
   that carries one must carry the same one. "The same" means the same
   attributes in the same order, with equivalent arguments; parameters are
   compared by position, so renaming them is fine. A declaration without a
   contract has the function's contract. A mismatch is an error at the later
   declaration (EDG, 0007 item 4).
   - The usual style is to write the contract once, on the declaration in
     the header. Repeating it on the definition is allowed.
   - **What "equivalent" can see** (CP3 audit). The comparison is EDG's
     expression equivalence, so two cases are reported as mismatches even
     though they mean the same thing:
     - `this->a > x` against `a > y`;
     - anything containing a lambda, because lambdas compare by identity.
       That includes every `forall`.

     Such a contract must be written once, not repeated.
     *2026-12-28 (question 2039):* the comparison takes two constants with one value for the same, however they are written
     (`r <= 100` and `r <= 0x64`; an operator against a literal, `2 * 50`, is a mismatch). The front end used to drop the later text then, so that nobody judged it, and a
     compiler can give it another value (`r == (int)sizeof(...)`, record 0084 C7). It keeps the text on the later
     declaration now, and cerastes refuses one that holds an expression it does not judge there.
   - **Explicit specializations** must match the primary template's contract
     (orchestrator, extending the owner's rule). A specialization may repeat
     the contract or carry none, in which case it has the primary's, but it
     may not differ, whatever the declaration order. The reason: callers,
     and a generic proof of the template (M5), rely on the primary's
     contract, but a call with those arguments runs the specialization.
     Letting a specialization have its own, compatible contract would need a
     behavioural-subtyping obligation (M6-style). That can be added later.
     - The rule covers explicit specializations of function templates and of
       members of class templates (`template <> int S<int>::m(int x)`). For
       a member, the primary's contract is the one on any declaration of
       `S<T>::m`, including a definition outside the class.
     - When the primary has no contract, a specialization may not add one.
     - **Unsupported in v0** (invariant 3; CP3 parts 5–6). Explicit
       specializations of *member templates* of class templates are rejected
       whenever the primary member template has a contract on any of its
       declarations. Both forms are rejected:
       - `template <> template <class U> int S<int>::g(U)`;
       - `template <> template <> int S<int>::g<long>(long)`.

       Three rounds of EDG fixes did not get their comparison and
       inheritance right.
     - **Where cerastes takes a contract from.** A template instance or
       specialization takes its contract from its root template, through
       `assoc_template` and `prototype_template`, never only from its own
       attribute list. Some IL routines have an empty list while their root
       has a contract: for example the member-template prototype `S<long>::g`
       of a class instance, which is a documented EDG limitation. If a
       routine whose root has `requires`/`ensures` lacks them after cerastes's
       own substitution, or has different ones, cerastes rejects it with a
       diagnostic. The walker cross-checks this.
     - Members of an explicit or partial *class* specialization
       (`template <> struct S<int> { … };`) belong to a different class and
       carry their own contracts in v0. M5 must not let a generic proof of
       `S<T>::m` cover a call that resolves to such a member, and must fail
       closed on it.
     - An inheriting constructor (`using Base::Base;`) has no contract of its
       own. The inherited constructor's contract applies, and the walker
       prints `inherits <constructor>` so that M3 can map a call to it.
     - Hidden friends of class instances, members of local classes in
       template instances, and lambdas in instances carry their own
       substituted copy of the contract; the IL gives them no link to a root
       template.
     - A template instance never reads "no contract attached" as
       `requires(true)`. A contract written only on an out-of-class
       definition reaches every instance member (0007 item 5). Until that is
       verified for a member, M3 rejects calls to it as calls with no
       visible contract.
   - Within one declaration, several `requires` (or `ensures`) are conjoined
     in source order, and so are several `invariant`s on one loop.
   - **Why not accumulate** (the CP1 audit found this). Translation units are
     verified one at a time. If a definition could add `requires(x > 10)` to
     the header's `requires(x > 0)`, callers in other translation units would
     be checked against less than the body assumes. That is unsound.
   - **Across translation units,** EDG enforces the rule only within one
     unit, so consistency between units is an explicit assumption of a
     per-unit result.
     - Example of what it rules out: unit A defines `f` with
       `requires(x > 10)`, unit B declares `f` itself with `requires(x > 0)`
       and calls `f(5)`.
     - The shared header normally gives every unit the same contract.
     - A unit that declares a function without its contract cannot rely on
       one: M3 rejects a call to a function that has no visible contract (and
       no body to verify in the same unit).
     - M3's driver records each function's contract per unit (a contract
       manifest, as VeriFast keeps). A multi-unit verification fails when two
       units disagree. Until that check exists, a result for one unit says
       that it assumes this consistency.
7. **Templates.** Contracts and statement attributes in a template are
   type-checked in the template definition, with dependent arguments, as in
   any template code. They are checked again, with substituted types, in
   each instance; an error found only in an instance is reported with the
   instantiation context.
   - M5 decides when a template is verified once from its prototype.
   - The walker shows both forms (0007 item 5).
8. **`predicate` and `pure` functions** are ordinary C++ functions, marked as
   specification functions. They are never called by the program.
   - A `predicate` returns `bool`, cannot be `pure` as well, and has no
     `requires` or `ensures` (Viper predicates have no contracts).
   - A `pure` function returns a value (not `void`) and may have contracts.
   - Their bodies are C++ and may use the spec functions.
9. **Spec functions** (`namespace cerastes`, 0008) are declared and
   type-checked like any function. M2 gives them no meaning. The intended
   meaning, for later milestones:

   | Function | Meaning |
   |---|---|
   | `owns(place)` | full permission |
   | `reads(place)` | read permission |
   | `old(e)` | the value on entry; only meaningful in `ensures` |
   | `owns_range(p, n)` | permission to `p[0..n)` |
   | `forall(…)` | quantifier |

   - **`forall`** (owner, 2026-10-14): `cerastes::forall(lambda, free...)`. The
     lambda's first parameter is the quantified variable, and its remaining
     parameters receive the trailing arguments, in order:

     ```cpp
     cerastes::forall([](int i, const int* a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }, a, n)
     ```

     The lambda must have no captures when it is used in a contract (F2). In
     `invariant` and `check` it may capture (`[&]`), but the same form works
     there too, and the docs use it everywhere for uniformity.

     M2 does not check that the lambda takes exactly one more parameter than
     there are trailing arguments: the quantified variable's type cannot be
     deduced. M7, which gives the lambda form of `forall` its meaning (M4.5e
     designs a C form), must reject a mismatch.

     In the contract of a function template, including a member template, the
     lambda may name a template parameter (a parameter of type `const T*`,
     `sizeof(T)` in the body, the enclosing class's `T`).
     - **History.** From M2 to 2026-10-19 it could not: EDG reported
       `undefined_identifier` for the `T` when the template was instantiated
       ("detected during instantiation of"), because the lambda copy made for
       the instance was rescanned without the template's parameters (the
       fork's commit J; CP3 part 8). The limitation is lifted by EDG bug 0020
       (`internal/edg_bugs/0020-*`) and the fork series L and M (lambdas in
       registered attributes, in function templates and in member templates
       of class templates), pinned 2026-10-20 at `b9519388ea`. So `forall` can
       quantify over an array of `T` in a function template's contract: the
       walker shows a dependent tree in the prototype (`const T *` lambda
       parameter, `eok_subscript` of dependent type) and a substituted tree in
       each instance (`const int *`, `int`), and the trees agree with
       `--il_display` operation by operation (probes of 2026-10-20 at P).
     - **Still rejected at P** (each fails closed; handoff 5 item 2; tests
       `tests/annotations/negative/forall_*`):
       - a lambda that depends on `T` only through `decltype` of a function
         parameter (valid C++): `cerastes-annotation_substitution_error`
         ("erroneous after template substitution (error expression)") and
         `cerastes-unsupported_annotation_expression`, both from cerastes at
         the contract's line, at instantiation (the parameter is rejected
         whether or not the lambda's body uses it);
       - packs: a contract that names a function parameter pack is refused by
         EDG (`ec_attr_function_parameter_pack`), and a lambda that names a
         template parameter pack (`sizeof...(Ts)`) gets "the sizeof...
         operator can be used only in a variadic template" at instantiation;
       - a nested deduction of the same template: a lambda in `h`'s contract
         that calls `h` gets `identifier "h" is undefined` at instantiation
         (a call of a different template deduces and is accepted);
       - EDG bug 0021 (a lambda *called* in a constant template argument or
         array bound of a function template's *signature*, in std mode) does
         not arise: cerastes reads C++ in Clang emulation, where the call
         folds (probe: accepted by `cerastes-fe.sh`, rejected by the same
         binary in plain `--c++20`), and a lambda call as a template argument
         inside a contract is accepted in plain mode too.
     - Contracts of class-template members were never affected.
   - `old` is meaningful only in `ensures`. Using it elsewhere is an error
     from cerastes.
   - *S17 (2026-12-24):* what the functions of this item answer in a program built with the run-time opt-in (atoms, `old`, `forall`): 0008, "Amended by S17", items 4 and 5.
     It changes none of the meanings here.
10. **Who diagnoses what.**
    - **EDG** (0007): unknown name, wrong entity or statement kind, an
      attribute that appertains to nothing, wrong number of arguments,
      ill-typed or undeclared argument expressions, every result-name error,
      references to function parameter packs or pack expansions in an
      argument (EDG would otherwise substitute them as empty packs), and
      references to parameters that follow a pack (whose numbering changes
      in instances).
    - **cerastes** (the back end, in EDG's diagnostic format, at the C++ line,
      exit status 2):
      - `requires`/`ensures` anywhere but directly after the parameter list
        (`syntactic_location` exactly `al_post_func`): as a prefix, or after
        the declarator-id (`int f [[…]] (int x)`, where `x` would bind to an
        outer declaration);
      - side-effecting operators anywhere in an annotation argument: the
        built-in assignment, compound assignment, `++`/`--`, `new`/`delete`
        and `throw`. This includes the bodies of lambdas written in the
        argument, so that `[&]{ x = 1; return true; }()` in a `check` is
        rejected, and reads or writes of `volatile` objects. GNU statement
        expressions (`({ … })`) are rejected outright in annotation
        arguments.

        Calls are left to M3. That covers explicit calls to functions that
        are not `pure`, `predicate` or spec functions, and implicit ones:
        overloaded operators, conversion functions, constructors and
        destructors. M3's encoder rejects them;
      - (a registered attribute in a namespace other than `cerastes` cannot
        occur: cerastes registers only `cerastes`, and EDG's test attributes
        are compiled out, 0002);
      - an `invariant` that names a variable shadowed by the loop's own
        init-statement or range-`for` declaration (item 2).
        - **It fails closed.** Any variable, function or named constant with
          the loop variable's name counts, qualified or not (`Cfg::i`,
          `Mode::i`), because the IL does not record how a name was written.
          A narrowing to "the function's own class and its bases", tried
          after CP7, missed enclosing classes, lambdas, local classes,
          in-class friends and `using enum` (CP8) and was reverted.
        - Members reached through `this` count too, also through casts,
          base-class conversions, `(*this).i` and anonymous members.
        - The only exemption is a member function called through an object
          other than `this` (`v.size()`).
        - Calls of member functions count inside lambdas that capture
          `this`, `*this` or `[=]` (CP8b).
        - **Not detected:** a data member accessed inside a lambda that
          captures `this` or `*this`. Its object is a placeholder constant in
          the IL.
      - `contract_name_hides_member` fires when the class declares the
        member at or after the name's own position (not the routine's; CP8).
        It is a usability check: the contract keeps its C++ meaning, the
        outer entity. **Not detected:** members of enclosing classes; a base
        member hidden by a later derived member; static locals used in a
        local class; in-class friends; later enumerators of the class's
        enumerations; later anonymous-union or anonymous-struct members.
      - a cerastes attribute on a lambda (`[] [[cerastes::requires(…)]] () {}`
        attaches to the closure's `operator()`) or on a deduction guide, since
        neither can carry a contract in v0;
      - C++20 modules (`import`, module units): contracts on imported entities
        are not carried through module files, so they are rejected until that
        is checked (invariant 3);
      - generic lambdas (`auto` parameters, `[]<class…>` template lambdas) in
        any annotation argument. Their call operators are never instantiated
        there, so an ill-formed body (`y.foo()` on a `long`) would be accepted
        silently (CP3 part 7). Lambdas with concrete parameter types, as the
        `forall` form uses, are fine. In a template's contract, a lambda whose
        parameters have template-parameter types may fail at instantiation
        (EDG); that fails closed;
      - any annotation argument whose tree contains an EDG error node or an
        error type. A substitution that went wrong without a diagnostic must
        never reach the verifier;
      - any annotation expression the walker cannot represent exactly
        (`unsupported_annotation_expression`, CP4 audit). That includes a
        dependent requires-expression, an expression nested too deeply, a
        parameter reference it cannot map, and a lambda whose body is not a
        single `return <expression>;` (a `forall` body is one expression in
        v0). What the listing cannot show, the verifier cannot encode;
      - a `fold`/`unfold` argument that is not a call to a `predicate`
        function;
      - a `predicate` that does not return `bool`, or a `pure` function that
        returns `void`;
      - both `predicate` and `pure` on one function;
      - a contract on a `predicate`;
      - `old` outside `ensures`;
      - a use of a `predicate`, `pure` or spec function from ordinary code
        (a call, or taking its address; implemented in M2).

      Each diagnostic has one owner, either EDG or cerastes, and a must-fail
      test.
    - **Known gap.** Every cerastes-side check of a dependent construct is
      made in each instance: a `fold`/`unfold` callee, a predicate whose
      return type is dependent, and a dependent call of a predicate or pure
      function from ordinary code. (A dependent built-in assignment such as
      `v = 0` on a `T` is an `eok_assign` in the prototype and is rejected
      there; CP6.) In a template that is never
      instantiated, these constructs are not checked in M2. M5's eligibility
      checker must fail closed on them.
    - **Spec functions are identified by entity,** never by spelling.
      - **Resolved calls** (instances, non-templates) are recognized by the
        `cerastes::` declarations from `<cerastes.h>`.
      - **Dependent calls** in templates fail closed (CP7). Once namespace
        `cerastes` is declared in the translation unit:
        - an unqualified `old`/`owns`/`reads`/`forall`/`owns_range` is
          taken to be the spec function;
        - a qualified one is a spec function unless qualified lookup in its
          namespace cannot reach `cerastes` (through using-directives and
          using-declarations, transitively), or it is a class member.

        An earlier version that searched for using-directives silently
        missed directives at block and namespace scope.
      - A user's `algo::forall` or `mine::old` (qualified) is ordinary code,
        and so is anything in a file without `<cerastes.h>`. An unqualified
        call meant to reach a user function by argument-dependent lookup must
        be qualified in annotated code: a documented limitation.
    - **No file is exempt.** Every routine, statement and body that carries
      a `cerastes::` attribute is checked, in whatever file it is, including
      a header marked as a system header, a linemarker, a `--sys_include`
      directory, or a C redeclaration of a library function (CP5 audit). The
      walker warns about such attributes outside the primary file.
    - **`__CERASTES__` is the front end's.** Defining, undefining or
      redefining it, on the command line or in the source, is refused, and
      `back_end()` checks it as a backstop. Otherwise a single
      `#undef __CERASTES__` would silently drop every contract.
    - `old` in the body of a `pure` or `predicate` function is rejected
      (`old_outside_ensures`, M3 re-look R4e, 2026-10-16): Viper functions
      have no `old`. Spec functions reached through a function pointer are
      left to M4.7 (function pointers).
    - **M3 re-look additions** (2026-10-16; the probes are in
      `internal/il-inventory.md`, "R4a", P13–P15):
      - **Compile-time uses of `constexpr`/`consteval` spec functions**
        (owner: `constexpr` stays allowed on `predicate`/`pure`). The gap is
        closed for what the front end evaluates (2026-10-20): cerastes
        (since 2026-12-26, M5b's pin move, Commit 2, also `RAF_FIRST_DECLARATION`: record 0007's last section)
        registers `predicate` and `pure` with `RAF_NO_CONSTANT_EVALUATION`
        (`register_attributes.cpp`; fork commit P, pinned at `b9519388ea`), so
        EDG refuses to evaluate a call of such a function at compile time
        **once it has seen the marker**: a use that comes before the marker,
        when the marker is only on a later redeclaration, was open until
        2026-12-26 (the first-declaration rule: such a marker is an error). Probes at P (`cerastes-fe.sh --c++20`): an array bound outside a
        function body (global and member), `static_assert` (namespace, class
        and function scope), a class template argument, an explicit function
        template argument, a `case` label, an enumerator, a `constexpr`
        variable, a bit-field width, a default template argument that is
        used, `explicit(bool)`, `alignas`, the `noexcept(…)` specifier and
        `if constexpr` each get EDG's `expression must have a constant value`
        with the note `cannot call function "f" … in a constant expression:
        an attribute of the function does not allow it` (the explicit
        function template argument also gets `no instance of function
        template matches`); a marker on a defaulted constructor or comparison
        gets `an attribute that forbids constant evaluation cannot be applied
        to a function that is defaulted` (a `= delete` marker is accepted).
        **cerastes, not EDG, rejects** (`spec_call_in_code`, from the IL pass
        over every expression node; probe `ce/w1.cpp` of 2026-10-20, no EDG
        error): `decltype` and `sizeof` operands, the `noexcept(…)` operator
        (as opposed to the specifier), an array bound in a function body
        (a variable-length array under Clang emulation, so EDG does not
        evaluate it; also inside `sizeof`), a default template argument that
        no instantiation uses, the body of a `constexpr`/`consteval`
        function, and any of these inside a template that is never
        instantiated (dependent forms EDG does not evaluate). The IL pass
        also stays as defense in depth for the contexts EDG now refuses; it
        is still reached, and pinned, by the never-instantiated-template and
        unevaluated forms (`tests/annotations/negative/constant_context_` c1b,
        c8, c11, c12, c13, c16, c17).
      - **More `spec_call_in_code`:** initializers of block-scope `static`
        and `thread_local` variables, and pointers to member functions
        (`&S::ok`), also as template arguments.
      - **Changing the names annotations depend on** is rejected
        (`annotation_macro_changed`; 0008 item 2), and `<cerastes.h>` fails
        closed under the cerastes front end.
      - **`<cerastes.h>` included inside a namespace** is rejected
        (`cerastes_header_in_namespace`) where its spec functions are named.
      - **In-class explicit specializations of member templates** (CWG 727)
        with a contract, or whose primary has one, are rejected
        (`in_class_specialization_contract`), extending item 6's v0 rule to
        the in-class form. EDG checks nothing about them when the class
        template is never instantiated (G/I/K review, 2026-10-16).
    - **Positions.** A cerastes diagnostic, like EDG's own under
      `FULLY_RESOLVED_MACRO_POSITIONS`, points at the original position of
      the offending text (`orig_seq`/`orig_column`) when that position lies
      in a user file. Otherwise it points at `seq`/`column`, the start of the
      macro invocation. Both layers then report the same line for the same
      problem. The walker's annotation trees follow the same rule, so each
      node of a `CERASTES_*` argument shows its own column. The rest of the
      walker output keeps `seq`/`column`.

## Consequences

- **Errors inside a macro argument.** In EDG's default configuration they
  point at the first line and column of the macro invocation (F3): a C++
  line (invariant 7), but not the exact one.
  - With `FULLY_RESOLVED_MACRO_POSITIONS=1` they point at the argument's own
    line and column. The probe showed identical output on all 42 existing test
    files, and only an addition (`orig_seq`, `orig_column`) to source
    positions in the IL.
  - cerastes adopts it in `edg_config` (decision 0002, M2 amendment).
  - The walker prints the original positions for annotation trees as well
    (item 10). Tests still keep each `CERASTES_*` invocation on one line, for
    readability.
- **Contracts that quantify are wordier than with `[&]`.** The free-variable
  form is what C++ allows after a parameter list. It is also what Viper's
  quantifiers need: an explicit bound variable.
- **Contracts must match across declarations.** The header's contract is
  the contract; a definition may repeat it but cannot strengthen or weaken it.

*2026-10-20: milestone numbers follow the renumbering of 2026-10-20 (plan.md: old M4 → M5, M5 → M6, M6 → M4.5 for C and M7 for C++, M7 → M8).*

*2026-10-27, amended by 0029 (M4.5a, effective from M4.5e1): item 9 — `forall`'s body may also be a named `predicate` or `pure` function whose first parameter is the quantified variable (`cerastes_forall(f, free...)` in C, `cerastes::forall(f, free...)` in C++; 0029 item 4); `owns_block` and `live` join the spec functions (0029 item 3).*

*2026-11-24, amended by 0061 (M4.5e1c): item 9 and its `old` rule — C's quantifier is `cerastes_forall(f, free...)` with a `pure` function whose one `return` is inlined at the site; `cerastes_old` may stand in such a body named by a `forall` in an `ensures`; `cerastes verify` rejects every `cerastes::forall` (the lambda form: M7) (0061 items 2, 3, 8).*

*2026-11-24, amended by 0062 (M4.5e1d): item 8 — a `pure` function that an annotation calls, or that carries a contract, is read by `cerastes verify`: its body is checked and its calls in annotations are applications (0062 items 2-4); item 10 — `call_in_annotation` admits `pure` functions, and a `pure` function that breaks 0062 item 3's rules is `pure_function`.*
