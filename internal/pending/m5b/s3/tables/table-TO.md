# T-O (M5b session 3, edg-fork-o; fork at 707518db46; [R] run or read this session, [I] inferred)

Probes: `o/pr/*.cpp` and `o/pr/pos/*.cpp` (each: ghost declaration, or `-DERASED`), runner `o/run_pairs.py [bindir] files`
(cpfe clang mode = CM, cpfe --g++, erased also clang++-21 and g++).  Before: `o/base-bin` (parent); after: `o/stock/bin`
(parent + `o/proto.patch`, uncommitted in m5b-fork-o).  Outputs: `o/pos-before.txt`, `o/pos-after.txt`, `o/pairs-after.txt`.

## (a) Where a resolution ends, or a routine is chosen by name

| Site | Spec-only routine possible? | Today | Under the hooks |
|---|---|---|---|
| Calls: unqualified, qualified, `(h)(x)`, argument-dependent lookup, operator() and surrogates, explicit ctor calls: `select_overloaded_function` -> `select_best_candidate_functions` | yes | all-spec-only set refused at the name (b5a); mixed set silent in requires/SFINAE when ambiguous (b5b, b5c) or when a deleted spec-only one is selected (deleted) [R] | H1: name error |
| Overloaded operators: `select_overloaded_operator` | no: (xii) refuses every operator function, literal operators, operator new/delete [R probed] | - | none |
| Constructors, copy/default ctor, copy assignment, conversion functions: `conversion_to_class_possible`, `conversion_from_class_possible`, `select_overloaded_{default,copy}_constructor`, `select_overloaded_assignment_operator`, `try_conversion_function_match*`, `cli_handle_..` | no: members; spec-only code declares no class member (a class definition is refused [R]) | - | none |
| new/delete, `select_coroutine_new` | no: operators | - | none |
| range-for `begin`/`end` (ADL) -> `select_overloaded_function` | yes (non-operator names) | better ghost: name error at the node; ambiguity: hard "more than one instance" (rangefor, rangefor2) [R] | H1 |
| expansion statements: `adl_finds_viable_begin_or_end_function` -> `overloaded_function_match_possible` (a boolean) | yes | not probed | a ghost that changes the classification leads to a selection (H1 or the node check) [I] |
| `overloaded_function_match_possible` in expr.c (new, parenthesized aggregate) | no (operator new, constructors) | - | none |
| structured bindings `get`, coroutines, CTAD guides, user-defined literals | no: template-id `get<i>` (no spec-only template) / members / guides not declarable / operators | - | none [I] |
| Address of a set for a target type: `find_addr_of_overloaded_function_match` (casts, initializers, template arguments); deduction from a set: `indefinite_function_can_be_template_arg` | yes | silent in SFINAE, or another answer (apply*, addr*, decl_sizeof, init) [R] | H2 refuses at the name, before either runs |
| partial ordering `select_best_partial_order_candidate` | no (templates) | - | none |
| `__attribute__((cleanup(h)))`: own `normal_id_lookup` in attribute.c | yes | **mixed set: warning "invalid cleanup routine", the attribute is DROPPED; the erased program runs the cleanup** (cleanup) [R] | H3: name error |
| `__attribute__((overloadable))` in C (clang mode has it) | yes: mixed C sets exist (over.c, over2.c) [R] | target type: "more than one instance" | H1/H2 (same code) |
| explicit instantiation / specialization / friend | templates only; a friend naming a spec-only signature is the existing redeclaration error (exinst ok [R]) | - | none |
| using-declaration | yes | `using N::g;` of ONLY spec-only names (function or variable) is accepted; erased does not compile (usingghost*, usingone, usingvar) [R] | not hooked: question 3.  A mixed one stays accepted: the uses are checked (using) |
| `alias("g")`, `#pragma weak f = g` (lookup by string) | one name | alias of a ghost accepted; erased: undefined entity [R] | not a set; not hooked |
| Microsoft `__if_exists` | - | not probed (Microsoft mode only) | - |

## (b) A name of a set used other than as a callee

49 positions, one file each in `o/pr/pos/` (mixed set: real `h(long)`, ghost `h(S)`): argument (plain, `&h`, `(h)`, by
reference), `&h`/`*h`/`&N::h`/`N::h` initializers, static_cast / C cast / functional cast, reference and braced and array
initializers, default argument, default member initializer, mem-initializer, designated, new-initializer, return, assignment,
comparison, template arguments (value, `&h`, reference, auto), decltype, sizeof, noexcept, typeid, conditional arm, comma,
init-capture, lambda body, throw, expression statement, asm operand, `__builtin_addressof`, condition, `!`, unary `+`,
requires-expression, concept argument, auto, template definition / dependent / return type, deduction, CTAD.
Today: erased accepts all; the ghost program is **accepted in 42**, gives an unrelated "cannot determine which instance" in 6
and an internal assertion for `__builtin_addressof` (1) [R].
With H2: **all 49 give the name error at the use** [R].  `_Generic`: C has sets only with `overloadable`; same scan [I].
`decltype(h)`, `sizeof(h)`, `noexcept(h)` of a bare set are errors in both programs today.

Why H2 is complete: an expression of real code names a function only through `scan_identifier`, whose `sk_overloaded_function`
case (C and C++, qualified or not, forced there for argument-dependent lookup) sees the whole looked-up set.  It refuses a mixed
set unless (i) `(` follows the name, (ii) it is a template-id, or (iii) the name is the whole content of grouping parentheses;
(iii) is checked at the `)` (`(` follows: callee; `)` of an enclosing grouping parenthesis: passed out; else error).  A rescan
replays a name scanned before (exempt).  Lookups by string outside the scanner: cleanup (H3), alias/weak (one name), begin/end
(a call).

## (c) "If a real function is selected, the erased program selects the same one"

Ranking: a unique best of a set is the best of each subset that holds it.  EDG extras: the anachronism and initializer-list
filters drop constructors or anachronisms only; the builtin-operator filter is operators only; the g++ extension
(`select_best_gpp_candidate`, g++ mode, empty intersection) takes the unique least-bad worst conversion, which restricted to a
subset is still unique and least; a ghost that empties the intersection where the erased program had a best gives that one,
the ghost, or nothing [I; gpp_claim: ambiguity in both modes, H1, R].
- (i) only a ghost found by ordinary lookup, a real one by ADL: refused at the name before any resolution (single: adl_hide;
  two: adl_hide2; template definition: dep_later) [R].  Deferred parsing with a later real overload at the same level makes the
  symbol mixed while only ghosts are visible: H1 looks at the whole set [I].
- (ii) ADL suppression: a namespace-scope function never suppresses it; a block-scope ghost function declaration is refused
  (blockdecl) and a ghost variable's name is refused [R].
- (iii) a ghost better than reals that are ambiguous between themselves selects the ghost: H1 must cover a SELECTED ghost,
  not only "no function" (deleted: silent today and under the rule's literal words) [R].  Undecidable because of an error: an
  error exists.  H1 creates no diagnostic record, so no note pass; it is `pos_sy_error`, as the other name errors.
- (iv) the candidate list holds only viable functions, so H1 asks the looked-up SET.  Cost: with a mixed set whose ghost is not
  viable and no real one is, `static_assert(!C<Z>)` is an error though the erased program compiles (nomatch) [R].

## (d) Hooks and cost

- H1 (overload.c, `select_overloaded_function`): remember a spec-only routine of the set (both branches); after selection,
  outside spec-only code and not for a template-id: none, ambiguous, or a spec-only one selected -> the name error, no other.
- H2 (expr.c): the check above (scan_identifier and scan_cast_or_expr; one file-static token number).
- H3 (attribute.c, cleanup): any spec-only routine in what lookup finds -> the name error.
- A helper `spec_only_function_in_symbol` (attribute.c) replaces `spec_only_overload_set`.
Prototype: 4 files, +125 -36, 119 added lines with comments.  Limit: 240.

## Answers to the orchestrator's (a) to (d), and the final hooks (commits on m5b-o) [R unless marked]

**Hooks as built.** H1 `649fef21d8` (also a SELECTED spec-only function).  H2 `e9d95bf775`: no parenthesized-callee
exemption, **no rescan exemption**; template-id exempt.  H3 `eca3cf4e09` (cleanup).  `060146232f` (using).
B `98cce6083a` (bind the one program function in a template definition).

**(a) Rescan exemption: unsafe, removed.**  `o/pr/re/deduce_two.cpp` (two reals, then a ghost, deduction in a
requires): silently false where erased true.  The front end does NOT filter later declarations out of a set in a
rescan (deduction, target type, dependent calls).  With the check in rescans: every `o/pr/re` case is the name error
or identical.  Cost: a template that names a set as a value and is instantiated after a later ghost is refused.
A single real function at the definition is bound as a routine and never sees the later ghost.
Dependent call with a later ghost (same scope, or by argument-dependent lookup): H1, name error.

**(a') Found by the differential: the ghost exposes later REAL functions.**  `o/pr/vis/ghost.cpp`: one real and one
ghost at the definition make a set; a later real `h(double)` is then visible in the rescan and selected, where the
erased program (a single routine) does not see it.  No refusal hook sees it (a real function is selected), so claim
(c) was false; closed by B.  Without any ghost, `two.cpp` (two reals, a later third) differs from clang and g++:
upstream behaviour.  With B, `ghost.cpp` gives the erased answer in all four modes (CM, clang, g++, default).

**(b) A ghost that hides a type, class template or concept** (`o/pr/hide`, `o/pr/hidesf`; one and two ghosts, in
code and in SFINAE signatures): every use is a hard error (the name error, or "not a type name" / "not a class
template" / "expected a concept name" from the declaration parser, also in SFINAE signatures), except the
elaborated `struct h x;`, which skips functions in both programs (same meaning).  Nothing silently other.

**(c) "(" after a name that is no call:** none found (`o/pr/paren`: macros that end in the name or pass it, `requires
h (x)` [error in both], `new (h) T`, asm operands, array bounds, template arguments, alignas, initializers).

**(d)** `o/pr/ends`:
- GNU `malloc(deallocator)`: the argument is an expression, so H2: name error (g++ and clang modes).
- `enable_if` / `diagnose_if` (clang mode): arguments are expressions: H2 for a value, H1 for a call.
- `__builtin_launder`, `__builtin_constant_p`, `__builtin_addressof` with the set: H2.
- `#pragma redefine_extname h x` on a set: "overloaded function must have external C linkage", a hard error where the
  erased program may compile (fail closed; lookup by string, not hooked).
- `#pragma weak h`: by string; same outcome in both.

**Differential** (`o/diff.py`, one probe per program): 3600 programs, seeds 1,2,3,5 (CM) and 4,6 (g++): 1152 same
accept, 145 same reject, 2303 refused (1265 of them where the erased program compiles), **0 differences, 0 crashes**.
Before B: 1 difference in 600 (seed 1).
