# M5b: the EDG fork and the pin move, what later sessions read

**Done:** the fork half (three sessions, 2026-12-22 to 24, `.claude/plans/m5b-edg-fork.md`) and the pin move (one session, 2026-12-26, `.claude/plans/m5b-pin-move.md`). This file was cut at the pin move's close; as it stood, with what upstream changed for cerastes, Step 0's table "What the pin move changes" and the fork's commits by session: `git show 9ee8ac2ba2:internal/notes/m5b.md`.
**The series for upstream, commit by commit:** `internal/upstream/attribute-registration.md` 5.17 and after.

## Owed by the pin move

Nothing: its 23 items were done by the pin move's commits, or decided (questions 1037 to 1049, 1600 to 1617). **The rule behind them stays for every later move of the pin:** the fork's tip can need changes in cerastes first. Before a merge of upstream, compare as Step 0 did (the tools: `internal/pending/m5b/p1/tools/proof-c1.sh` and its lists), look for pragmas and attributes that EDG newly knows (record 0017: the closed list refuses what it does not name), and take no event of the front end for granted (record 0074 item 18).

## Open audit findings, with homes

**Closed by session 2's fork commits:** the virtual destructor's override; spec-only code run in a statement expression; the C++ generator's open group; a dependent contract that is not converted to `bool` (the entries below say what each was; the pin move's tests for the statement expression
and "Owed by M5" 1 stay).

- **`--g++` and Microsoft modes only** (cerastes emulates clang, where the call is refused; checked on 2026-12-23): a
  `RAF_NO_CONSTANT_EVALUATION` mark on the first `extern "C"` declaration does not stop the constant evaluation through
  the unmarked definition in a second namespace, or through a second definition that is only warned about. Home: the upstream draft's known limitations; no cerastes consumer.
- **A virtual destructor** whose override, and not the named one, has a `RAF_NO_CONSTANT_EVALUATION` attribute is
  evaluated (Audit M1 item 1; `interpret.c` `process_dtor_work` checks the named destructor only, the call path checks
  the override too; older than the merges). Not reachable: cerastes refuses `pure` and `predicate` on a destructor
  (`annotation_checks.cpp` 3324 to 3345). Home: **a fork commit in
  session 2** (the advisor; the fork's own text says that the override is checked, `attribute-registration.md` 483).
- **Spec-only code in a GNU statement expression is run by constant evaluation** (Audit M1 item 2; the rule that
  refuses ghost code in constexpr functions does not see it; older than the merges). cerastes refuses it by its own
  sweep: four forms run on 2026-12-23 at today's pin, all `rejected cerastes-ghost`, and
  eight more forms (a local class's array bound and bit-field, a default member initializer, a template argument: EDG's own
  error #1166; an enumerator, a `case` label, an array bound through an enumerator, an alias: `cerastes-ghost`). Home: **a
  fork commit in session 2** (the interpreter refuses to run a spec-only statement).
  `tests/annotations/negative/ghost_reject_stmt_expr.c` and `ghost_reject_case_label.c` pin the refusal in both languages (an
  initializer, `sizeof`, an array bound, a `static` initializer, a `case` label); the pin move adds the two forms whose
  constant depends on the ghost write (a `constexpr` local, a `static_assert`).
- **C generation only** (Audit M1 item 3; fail closed): a spec-only local of aggregate type with a non-constant
  initializer is an error when EDG writes C (`lower_c99.c` has no spec-only skip). cerastes lowers nothing. Home: the
  upstream draft's to-do.
- **Two crashes in constant evaluation without any attribute** (Audit M1 item 6; fail closed; not checked on
  unmodified upstream): an explicit virtual destructor call of a union member; `delete` dispatched to the destructor
  of a class template's instance. Home: M8's list of EDG differences.
- **A copy done by a constructor template is taken as a trivial copy** (Audit M2 item 2; upstream's; older than the
  merge): with `B(const B&) requires false = default; template<class U> constexpr B(U&&) : v(7) {}` and `struct D :
  B<int> {}`, `D e = d;` copies bitwise in EDG (value 1; clang and g++ give 7), `__is_trivially_copyable(D)` is wrong, and
  a `RAF_NO_CONSTANT_EVALUATION` attribute of the constructor is never asked. Not reachable: cerastes refuses class
  template instances and structs with a base. **Unsound if M5 or M7 accepts such a class.** Home: session 2's Part U
  (reproduce on unmodified upstream, then `internal/edg_bugs/`) and M5's list.
- **An internal error** for a contract behind old-style parameter declarations, `int f(x) int x; [[...]] { ... }`
  (Audit M2 item 4; fail closed; older than the merge). Home: the upstream draft's to-do.
- **The C++ generator leaves a `[[...]]` group open** that ends in a registered attribute (`cp_gen_be.c` 7809, since
  `ae98d79a22`; run T): only code written by `cpfe-cp` is broken; cerastes does not build it. `GH-first-decl-ok` and
  `GH-first-decl-clang-ok` case 4 are recorded as failures for it. Home: **a fork commit in session 2**, which removes the two
  lines of `edg_x86_64_cp/changes.log` and the four `edg_x86_64_cp.4.*` files; its test covers a registered attribute last in a
  mixed group, and a `using` prefix with only registered attributes on a first declaration and on a redeclaration.
- **Upstream's new configuration `edg_variants_cp`** (never run by us) inherits `edg_x86_64_cp`'s recordings but keeps the old
  macros, so `GH-generic-lambda-substitution` 1, 2, 4, 6 and 8 fail there (session 3's measure of the 32-bit pair and of upstream's four new pairs: `internal/upstream/attribute-registration.md`, the to-do at the end of 5; one rule of the fork did not fire in the 32-bit build and is fixed, `268d528b50`; no other refusal is missing).
- **For probes on a stock `cpfe` in clang or GNU mode:** an uninstantiated function template is not scanned there; use
  `--no_defer_parse_function_templates --instantiate=used`, else "no diagnostic" proves nothing (Audit M2 item 1).
- **A contract of a template that depends on a parameter is not converted to `bool`** in the instance (lane R; older
  than M5b): `requires(x)` with `T = double` leaves a `double`, with a class that has `explicit operator bool` the class.
  Not reachable: cerastes verifies no template. Home: a fork commit in session 2 (convert; a failed conversion is the
  substitution error), and the M5 list below whatever the fork does.
- **A concept whose definition holds a lambda that names a parameter of its requires-expression** is folded wrongly, also
  without any attribute (Audit R's re-read, item 2): `template<class U> concept KL = requires(U a) { requires [] { return
  sizeof(decltype(a)) > 0; }(); };`, `static_assert(KL<int>)` fails in EDG, gcc and clang accept it. A contract that names it
  says `false`. Not reachable: cerastes refuses the concept (a template) and every concept-id (`enk_concept_id`): nine programs
  run on 2026-12-23 (the concept in the file or in an included header; a contract, a body, an enumerator, an array bound, a
  `case` label, a type under `sizeof`) and a system concept. **The tip is eligible for the pin on these two named refusals; the
  pin move adds the forms as tests.** Home of the wrong fold: session 2's Part U.
- **Microsoft mode only:** `enum E9;` in a lambda of a contract of a template is accepted and `sizeof` of it stays dependent in
  the instance (Audit R's second read). In cerastes's mode the form is an error. Home: the upstream draft's known limitations.
- **Smaller notes, each with its home.** M5's users meet them, all fail closed: a contract's lambda with `-> T` or `sizeof...` is refused in a template; an error that
  only the instance has is printed twice (Audit R 8, its re-read 5); the type `T (*)[N]` with N = 0 in such a lambda is accepted since R1, as clang and g++ do (Audit R 7: M5's list). M8's list of
  EDG differences: `__attribute__((alias("lem")))` names a lemma in a string (a native build fails to link); the pragmas EDG knows and says nothing about (`STDC FP_CONTRACT`, `FENV_ACCESS`,
  `GCC target`, `push_options`, `pack`, `weak`, `redefine_extname`), the same at the pin (Audit M2 6). Session 2, to read: the function-template twin of `decl_routine` for a mismatch that only warns
  (Audit Q's re-read 7; lane Q read it and found none), an assertion that EDG never matches a registered name itself (note 4); `declarator.h` 216 to 226, a macro between another and its comment (Audit M1 7).
  A user's own `__builtin_abs` with another type (Audit Q F1): the fork refuses the flag there; cerastes refuses the call of the builtin, not run without one.
- **EDG keeps two templates** for `constexpr int f(auto)` and `template<class T> constexpr int f(T)` (Audit Q F3): a mark
  on the second is accepted after an evaluation of the first; every later call is ambiguous. Home: M8's list.

- **Beside question 744's check** (Audit 744, 2026-12-23; `internal/pending/m5b/s1b/auditor-report-744.md`): a C23 redefinition of a tag whose member differs in a contract is silent in EDG, which keeps the first
  definition; cerastes refuses the second one (M8 opens it: with a check of its own). Two dependent template-name types (`TT<F *>`, `TT<int (*)(int)>`) are not compared. An alias template of `W<U, F *>`
  declared twice alike is refused (fail closed). Home of both: M5.
- **`cerastes::owns(*(D *)bp)` with `D` incomplete** (Audit 745 item 1; older than M5b): the cast is a plain reinterpretation before `D` is completed and an adjusting one after it, where `D` has several bases. cerastes refuses a
  structure with a base today. Home: the row that opens base classes.
- **An EDG internal error** (Audit 1010 note 7; fail closed; not drafted): `void aa(), bb(auto x);` and a call of `bb`.
- **To be settled by reading records 0047 item 5 and 0052 item 4** (Audit 1010 note 5; it lets the caller know less, not more): a function with `owning` and `ref_to_uninit` and no written `ensures` is accepted.

- **Session 2's audits** (`internal/pending/m5b/s2/audits/`; none blocking). Fork, for the upstream draft's to-do: three positions of Microsoft mode raise no attribute event; `__builtin_has_attribute` raises one for a query; a precompiled header with events was tried by hand only; modules not at all. M5:
  the conversion of a contract to `bool` counts the expression arguments, right for every signature registered today, unproved for one that mixes kinds (Audit I item 10).

## What the fork's events carry (Parts P and A2)

**The whole chain of macro invocations,** outermost first, in every configuration: name, position, position of the definition (none for `-D` and predefined macros). Its rule: every invocation whose expansion can have contributed, removed or enabled the event's token, or a token of the text that led to it, is in it; it
can hold more. **Not from the IL's macro invocation records:** they give `__COUNTER__` in `#define W(x) ANN(__COUNTER__ >= 0)` the parent `W`, without `ANN`; their *roots* were right wherever looked at (`macro_channel.cpp` uses the roots). The auditor's fuzzer, about 110,000 events: no missing invocation; lane P's own found the one known limit, once in 1,500 programs: a macro that separates a function-like name from its `(` decides whether an event happens and is in no chain (the prevented invocation again: question 1020's comparison).
An attribute's event carries its syntax, namespace and name as written (in C an alignment specifier is `_Alignas` for both spellings) and its position, no chain. An event too many is possible (a text scanned twice), one too few is not known in the modes cerastes uses (three positions of Microsoft mode raise none). The interface, the tables and what the events do not show:
`internal/upstream/attribute-registration.md` 5.17 and after, "Session 2", `internal/pending/m5b/s2/tables/`.

## For M8's list of EDG differences (sessions 2 and 3; not chased)

- Two crashes in constant evaluation, stock code, fail closed: an explicit virtual destructor call on a union member, also through a base reference (a loop instead of a crash with `delete` after it); a C `case` label with `sizeof` of a variable-length array.
- `#if 1 ?: 2` is accepted by EDG and refused by gcc and clang; `__has_warning("-Wall")` is 0 for EDG, 1 for clang. With unsigned plain `char` (no target of ours), gcc and clang make character constants in a condition unsigned, EDG `int`.
- Internal errors, fail closed (session 3): in the fork, a statement expression with a declaration in a contract of a function that is defined there (`decls.c` 3730, `find_linked_symbol`; not minimised); without ghost code, `__builtin_addressof` of a set of overloaded functions, and a requires-expression in a function template in Sun and Microsoft modes (`exprutil.c`, "missing default rescan info"; upstream's own).
- An attribute on an elaborated type specifier before the definition, `struct __attribute__((packed)) Y *p; struct Y { char c; int v; };`: EDG applies it to `Y` (size 5), clang and gcc do not (8). cerastes refuses the attribute (38 programs). A candidate for a bug draft, not written.
- **EDG bugs drafted for the owner to file:** `0032`, `0033` and `0034` (session 3; 0032: the text of a macro record that ends in `__VA_OPT__(...)` loses its last `)`: cerastes reads that text, and nothing hides behind the loss; 0033 binds M5, 0034 M7); `internal/edg_bugs/0025` to `0031` (each reproduced on unmodified upstream `6c9d69db9f`; `0023` and `0024` again). 0027 made question 1021; 0028 to 0031 bind M5 ("Owed by M5" 2 to 4). **A candidate not drafted:** the front end's preprocessed output joins two tokens of an expansion when one of the two characters is outside ASCII or a universal character name (`#define ID(x) x`, `ID(sizeof)ID(é)` prints `sizeofé`): seen in the fork, whose option `--separate_pp_tokens` avoids it; not run on unmodified upstream.

## Owed by M5, from M5b's audits (contracts of templates; each unsound if left out)

1. A contract whose type is not `bool` is refused in the encoder, whatever the fork does.
2. A lambda in a contract of a template is accepted only when the fork's rescan is right for it (the precondition in
   `internal/pending/m5b/record-drafts.md` 3).
3. The refusal of concept-ids and requires-expressions in contracts and code stays until the two wrong evaluations
   (a requires-expression in a rescanned lambda; a concept with a lambda) are fixed in EDG.
4. A class with a constructor template that can copy it, or a base of such a class, is not verified before the trivial
   copy bug is fixed (Audit M2 item 2).
5. **A class template's arguments that differ only in a contract** (found by question 744's lane, 2026-12-23): `S<F *>` and `S<int (*)(int)>`, where `F` is a typedef with a contract, are
   one specialization, and its members carry the type of whichever was written first, without a diagnostic: with the plain one first `d.q` of `S<F *> d;` has no contract, the other way round a plain pointer has one. cerastes refuses every class template
   today (`unsupported_declaration`, run on `main`'s and `m4.7`'s builds). M5 refuses a function type with a contract inside a template argument, or gets a fork rule for it.
6. **An instantiation that a contract or ghost code makes first is kept, and real code uses it** (session 3's audits; silent, and no rule about names can see it): `template<class T> constexpr bool isc = requires { sizeof(T); };`, a contract with `!isc<Y>` before `Y` is complete, and `isc<Y>` is false for the rest of the file (true for every compiler without the contract). The same with trait classes, concepts, `std::is_convertible_v<D *, B *>` before the
   classes are complete, a library concept (`std::ranges::range<Y>`) before `begin(Y)` is declared, partial specializations, friend definitions. **No wrong program is known to verify today** (42 programs at the pin `c8a18a5c47`, 2026-12-24, `internal/pending/m5b/s3/probes/inst*`): what stands in the way is the refusal of templates in the program's files, of a library's global and of a concept-id in code, and record 0024 item 6 (a type with a computed template argument). M5 and M7 lift
   these. **A list of forms is not known to close the class:** each of session 3's three audit rounds found another way in which ghost code reaches real code. **The candidate, not measured:** the front end run a second time over the program without its annotations, and the real code compared, as question 1020 does with the tokens (record 0011 item 4: that reading exists already). Its limits (the advisor, 2026-12-24): it shows only differences between the two programs as EDG reads both, not EDG against clang
   or gcc (bug 0034); the two ILs differ lawfully (instances that contracts make, positions, order), so a canonical form of what real code reaches is the real work; an error in the second run must be a refusal. Weigh it against comparing the VIR of the two runs with the contracts left out, which is what the encoder reads. For M5.0's planning, before it lifts one of these refusals or those of record 0074 item 16.
7. **A requires-expression evaluated for an instance sees functions declared after the template** (EDG bug 0033, upstream's; clang and g++ do not): a concept or a requires-expression can have the wrong value. Refused today with every concept and template.
8. **The other ways that Part O does not see** (`internal/pending/m5b/record-drafts.md` 13, "What still differs silently"): owed before a lemma may stand in a namespace, share its name, or stand beside templates (record 0074 item 16).
9. **A `constexpr` function marked `pure` or `predicate` in a template's substitution** (test-mutator, the pin move's session 1, 2026-12-26; older than the pin move): the front end refuses to evaluate the call, the substitution fails, and another overload than clang's and g++'s is chosen without a word (`static_assert(pick(0, 0) == 1)` holds natively and fails here). Fail closed today, since `verify` refuses every template; unsound once M5 verifies one. Program:
   `internal/pending/m5b/p1/test-mutator-3-report-2.md`.

## At every later merge of upstream into the fork (record 0084; M5b keep-written, half A)

**The compiler-made list of constant copies is made again and its difference is read, before the pin moves.** The field
`a_constant::origin` says that a constant was written as one literal (or is an empty initializer's zero, or a named
enumerator). New upstream code that builds a result by copying an operand's constant, takes the expression off a constant, or
writes a value in place would hand the field on to a computed value, and cerastes would accept it: a wrong verification that
no suite shows.
- **How:** `internal/pending/m5b-keep-written/a1/tools/`: `tc_query.sh` (clang-query over the compile databases of the stock
  build and of `cerastes-fe`: every `operator=` of `a_constant` and `an_operand`, every call of the 23 functions that copy
  or hand on) and `tc_patch.py` (the same by deprecated members: the two lists must agree), `tc_writes.sh` (every write to a
  constant's `expr` and `local_expr_ref`). The list of today's fork and the verdict on each line:
  `internal/pending/m5b-keep-written/a1/tables/tc-compiler-list.md`, `tc-expr-writes.md`, `tc.md`.
- **What the lists do not see:** writes of `integer_value`, `float_value`, `type` in place (`set_constant_kind` clears the
  field, which covers most: record 0084, E22), code that neither build compiles, a union copied whole.
- **The lists in `tables/` are of the pin `9a224d16f2`;** what this row's own field and expression fixes added to them (made at `789b19d6a7`, before the last
  amend) is `tables/tc-diff.txt` and `tc-writes-diff.txt`.
- **The fork's other ten configurations** (`edg_x86_32`, `edg_macos_like`, `edg_windows_like`, `edg_variants`, `edg_legacy`, each with `_cp`) were not
  run by any session of M5b, so nobody knows what the series' tests print there: before the series is offered upstream they are run and recorded (question 2015).
- **Then** T-V's second pass (`tools/il-analyst/`) over the tests and examples: no constant without a clause, and none with a
  field whose text is not what the field says.
