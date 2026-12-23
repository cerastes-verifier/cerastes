# T-Q: the paths that declare a function, and what RAF_FIRST_DECLARATION gives (commit Q)

Base `c7c4769bca`. "[R]" = run with the lane's stock `cpfe` (`q/stock`, probes under `q/p/`), "[I]" = read, not run.

## The mechanism
`first_decl` (the decl parse state's bit) is NOT usable as the test: it is TRUE for an explicit specialization whose instance
already exists (`templates.c` `dps->first_decl = !already_specialized`), for the old-style specialization of an instance and
for a predeclared entity that was used; it is unset on template redeclarations (and `prev_type` is NULL there too) [R].
So the design has the opposite polarity: a new bit `declares_new_routine` in `a_decl_parse_state` (not IL), FALSE by default,
set only where this declaration makes the routine. Where it is FALSE, a flagged attribute that the routine does not already
have is the error. A creation site that is forgotten gives a false error, never a silent acceptance.
The check is in `attach_decl_attributes_to_entity` (`decls.c`), before the member-template-specialization branch and
`reconcile_must_match_attributes`, so it stands on both branches; it covers `id_attributes` and `prefix_attributes`.
"Already has" compares the registration (namespace and name), not the arguments.
Sites that set the bit: `decl_routine`, the new routine entry (two branches: no external symbol; an external symbol with no
routine) and `idlb.is_new_template_instance`; `decls.c` the first declaration of a function template (`rout_ptr == NULL`);
`templates.c` a specialization whose instance this declaration creates; `class_decl.c` the three in-class routine entries
(member function, member function template, dependent class-scope function).
NOT set (deliberate): a superseded external (GNU C implicit declaration displaced), the old-style/guiding specialization,
a predeclared routine, a GNU multiversion version, a member-template specialization found as `sk_function_template`.

Message: `ec_attr_must_also_appear_in_first_declaration`, reused ("attribute \"ns::name\" did not appear on original
declaration"). The attribute is made unrecognized (the idiom of `[[noreturn]]`), not unlinked: the prefix list is shared by
the declarators of one declaration (see "Found beside Q").

## Paths (first = `first_decl` seen where the attribute is attached; new = the new bit)
| # | path | first / new | result | case |
|---|---|---|---|---|
| 1 | namespace function, C++20 and C23: first declaration | 1 / 1 | accepted | ok |
| 1 | the same, redeclaration that adds it | 0 / 0 | error | err [R] |
| 1 | redeclaration that repeats or leaves out | 0 / 0 | accepted | ok [R] |
| 2 | member declared in class, marked in the definition outside (plain, static, `id` and post-parameter position) | 0 / 0 | error | err [R] |
| 2 | ctor/dtor `= default` outside, marked, class unmarked | 0 / 0 | error | err [R] |
| 3 | function template, declaration then marked definition (also after a use) | 0 / 0 | error | err [R] |
| 4 | explicit specialization, template marked (with or without the marker; the instance has the template's) | - | accepted | ok [R] |
| 4 | explicit specialization, template unmarked, instance not referenced, marked | 1 / 1 | accepted | ok [R] |
| 4 | the same, a second declaration of the specialization adds it | 0 / 0 | error | err [R] |
| 4 | the same, instance referenced before (`decltype`, an explicit instantiation; a non-dependent call in a template definition WHERE THE BODY IS SCANNED THERE, see "Template bodies") | 1 or 0 / 0 | error; accepted in GNU and clang modes for the call in a template body (`GH-first-decl-clang-body-ok`) | err, ok [R] |
| 4 | explicit instantiation with the attribute, either position | - | existing error "not allowed on explicit instantiation" | err [R] |
| 5 | member of a class template, marked outside, class unmarked (also `C3<int>::f` specialization, instance used or not) | 0 / 0 | error | err [R] |
| 5 | marked in class, specialization or definition outside repeats or leaves out | - | accepted | ok [R] |
| 6 | friend declaration (definition) first, marked later (also a friend made by instantiating a class template; friend template) | 0 / 0 | error | err [R] |
| 6 | friend definition marked, namespace declaration later | - | accepted | ok [R] |
| 6 | marked namespace declaration first, class instantiated later | - | accepted | ok [R] |
| 7 | block-scope declaration first (also in a member body, an unevaluated lambda; in a template body WHERE IT IS SCANNED THERE, see "Template bodies"), marked later | 0 / 0 | error; accepted in GNU and clang modes for the template body (`GH-first-decl-clang-body-ok`) | err, ok [R] |
| 7 | block-scope declaration first and marked (leading position) | 1 / 1 | accepted | ok [R] |
| 7 | marked at file scope first, block-scope redeclaration with or without | - | accepted | ok [R] |
| 8 | C: implicit declaration by a call, marked later (C17 gnu, C23, gnu, clang) | - / 0 | error | err [R] |
| 9 | predeclared (`operator new/delete`, GNU `__builtin_*`), used before | 1 / 0 | error | err [R] |
| 9 | predeclared, NOT used before | 1 / 0 | **error** (default taken, below) | err [R] |
| 9 | a `__builtin_*` declared with an INCOMPATIBLE type (used or not), and a later declaration of that second routine: the front end only warns and makes a routine (audit F1; was accepted until `aaf0debff5`) | - / set, but `unmatched_routine` | error | `-unmatched-c` [R] |
| + | Microsoft bugs mode: a second definition of an `extern "C"` function in another namespace is a warning and a second routine (found in the fix of F1; was accepted until `aaf0debff5`) | - / set, but `unmatched_routine` | error if the earlier routine lacks it; accepted if it has it | `-unmatched`, `-unmatched-ok` [R] |
| 9 | a library name the front end does not predeclare (`abs`, `labs`, `memcpy`), unused | 1 / 1 | accepted | ok [R] |
| 10 | flag with `RAF_MUST_MATCH`: the first declaration lacks it, a later one has it | 0 / 0 | error (this message, not the mismatch) | err [R] |
| 10 | flag with `RAF_MUST_MATCH`: first has it, later differs | - | the existing mismatch error | err [R] |
| 10 | flag with `RAF_NO_CONSTANT_EVALUATION`: `constexpr` function (plain, template) evaluated, then marked | 0 / 0 | error | err [R] |
| 10 | marked first: evaluation is refused (P, unchanged) | 1 / 1 | error | err [R] |
| 11 | declared through a typedef of its function type, marked later | 0 / 0 | error | err [R] |
| 11 | marked first through the typedef | 1 / 1 | accepted | ok [R] |
| 12 | C17 old-style definition marked after a prototype / after an implicit declaration | 0 / 0 | error | err [R] |
| 12 | old-style definition marked, the first declaration | 1 / 1 | accepted | ok [R] |
| 13 | explicit specialization of a member template of a class template, member template unmarked | 1 / 0 | error | err [R] |
| 13 | the same with the member template marked | - | accepted | ok [R] |
| 14 | leading position, `[[using ns: ...]]`, prefix shared by declarators (`id_attributes` and `prefix_attributes`) | per declarator | per declarator | ok, err [R] |
| + | `extern "C"` declared again in a second namespace, strict and clang modes (one routine) | 0 / 0 | error if the first is unmarked | err [R] |
| + | the same in GNU and Microsoft modes: a routine of its own, so the bit is SET; the check also looks at the other C routines of the name (fork commit 3c2c9532db; missing in fe010cf33c, where it was accepted [R]) | 1 / 1 | error if no other routine has it; accepted if one does | err, ok [R] |
| + | using-declaration, then a qualified redeclaration | 0 / 0 | error if the first is unmarked | err [R] |
| + | lambda `[] [[a]] () {}` | - | existing "does not apply to any entity" (no change) | - [R] |
| + | GNU target multiversioning (g++ mode): a second version marked, also when the first is marked | - / 0 | error (fail closed; a false error when both are marked) | not tested by a case [R] |
| + | superseded external other than the implicit one (SVR4/Microsoft C) | 1 / 0 | error | not run [I] |
| + | C++20 modules (an imported function redeclared) | ? / 0 | error by the default | not run [I] |
| + | several translation units (attribute merge of corresponding entities, `trans_corresp.c`) | - | no check across units | not run [I] |

Test files: `GH-first-decl.sft.cpp` (rows 1-7, 9-11, 13, 14 and `using`; its 32 cases are titled by path),
`-ok`; `-c`, `-c-ok` (7, 8, 12); `-gnu`, `-gnu-ok` (6 in g++ mode, 9, `extern "C"`).
Not in a test case: the lambda, multiversioning, SVR4 superseded external, modules, several translation units, the
non-dependent call of row 4 is case 12, the `decltype` one case 11.

## Every place that attaches a registered attribute to a function
`attach_decl_attributes_to_entity` (all declarations: its callers in `decls.c`, `class_decl.c`, `func_def.c`, `templates.c`)
is checked. The others give a routine what a checked routine has: `templates.c` instance creation and
`attach_registered_attributes_to_existing_instances` (from the template, whose own declarations were checked);
`decls.c` the copy of the spec-only attribute (no flags). `attach_param_attributes` is not about functions.

## The one default taken (9)
A predeclared routine is never "new", used or not. Reason: the front end declared it before any written declaration
(for `operator new`/`delete` the standard says so), and its `referenced` bit does not see a use in a template definition
(`template<class T> void f() { new int; }` leaves it FALSE [R]), so "not used" cannot be settled. Nothing an embedding
program does needs a flagged attribute on `operator new` or `__builtin_*`.

## Found beside Q (commit D's code; fixed by the fork commit 19d5ffbaba before Q)
`[[edg::r_pre(true)]] void aa(); [[edg::r_pre(true)]] void aa(), bb();` -> `bb` has NO attribute and there is no error [R:
`--il_display`, `q/p/f1.out`: routine bb `attributes: NULL`]. `reconcile_must_match_attributes` unlinks the duplicate from
`dps->prefix_attributes`, which the next declarator copies. A contract written on `bb` is silently lost: see report 1.

## Template bodies (audit F2; settled by edg-fork-q-2)
The verifier runs in clang mode. A function template's body is scanned where it is defined only if
`nonclass_prototype_instantiations` is set or the template is variadic (`templates.c` 6288-6309 [R: read]); strict
`--c++20` sets it, `--clang_version` and `--gnu_version` do not by default. `cpfe-cp` rejects the two cases that
`cpfe` accepts, so a test pins the accepted form with `--no_parse_templates`.
**Can a constant evaluation precede the mark when the mark is after the template's definition and before its
instantiation? No.** An unscanned body is a token cache: no expression in it exists, so nothing in it is evaluated or
references a function until an instantiation scans it. An instantiation that comes before the mark (a constant
expression needs it) declares or references the function, so the later mark is an error; one that comes after sees
the mark and refuses the evaluation [R: `audit-q-probes/m9` (this rule's error), `m10`, `y04` (EDG's own errors at a
specialization after its instantiation) error at the mark; `y05`, `x02d` refuse the
evaluation; `-tused`, clang mode, at `aac8da5bc5`].
The over-refusal that follows (`audit-q-probes/z20`: the first declaration in the TEXT is a marked block-scope one in
a template body, an unmarked namespace definition is scanned before the instantiation: the error at line 1) stays;
fail closed. Cerastes's own configuration (custom back end) was not built: which of the two orders it has is settled
by `GH-first-decl-clang-body-ok`'s two cases through `cerastes-fe.sh` at the pin move.

## After Audit Q (edg-fork-q-2)
Tests added: `GH-first-decl-unmatched` (2), `-unmatched-ok` (1), `-unmatched-c` (9), `-unmatched-c-ok` (3);
`-scope` (7: block scope after file scope, hidden by a local, in-class specialization after a reference, marked friend
definition instantiated late, partial specialization member, `inline`, multiversioning's FALSE error),
`-scope-c` (8); `-clang` (34), `-clang-ok` (5), `-clang-body-ok` (2); `-c` 8 to 16 and `-c-ok` 2 to 4 (clang mode).
The multiversioning and lambda lines above: multiversioning now has a case (`-scope` 7).
A registration with the flag must have a routine-only target (`f663999699`).
Not covered: an overload of a builtin with a different signature in C++ (`record_overload`, a warning): it is a
distinct function by C++'s rules, not a redeclaration, so it stays a first declaration [I].
In Microsoft bugs mode, three definitions of one `extern "C"` function, marked, unmarked, marked, give the error at
the third (the second routine has no mark): fail closed [I].

## Corrections after the scoped re-read (replaces the cause given in "Template bodies" above)
- Cause: a body is not scanned at its definition in GNU and clang modes because the prototype instantiation is
  DEFERRED (`cmd_line.c` 5852-5866), variadic templates included; "the template is variadic" (6288-6309) holds only
  with the deferral off. With it off (`--no_defer_parse_function_templates`, or a build without
  `FUNCTION_PROTOTYPE_INSTANTIATION_DEFERRAL_ALLOWED`, `host_envir.h` 787-797: the embedding verifier's macro set
  [I: read]) rows 4 (the call in a template definition) and 7 (the template body) are the ERROR; with it on they are
  accepted. Both sound: nothing in an unscanned body is evaluated or referenced.
- Tests: `-clang-nodefer` (38: the 34 `-clang` cases, the two `-clang-body-ok` texts and their variadic forms, all
  errors; the verifier's behaviour), `-clang-variadic-ok` (2, deferral on). `cpfe-cp` lines: REQUIREMENTS NOT MET.
- Limit of P (not Q, not fixed, not in clang mode): in GNU (not clang) and Microsoft modes a second `extern "C"`
  routine in another namespace, or a second definition that is only warned about, is asked for its own attributes
  only; stated in `ext_intf.rst` at `RAF_NO_CONSTANT_EVALUATION`.
- Function-template redeclarations (`decls.c` `decl_function_template`, 11300-11500 [R: read]): a mismatch is either
  an error or another template (an overload); no path only warns and makes a second template or routine.
- `microsoft_specialization_redef` (`decls.c` 10082-10101): it reaches the block that records `unmatched_routine`
  (10243) [R: read]; MSVC 6.0 emulation does not parse `[[ns::name]]` at all ("expected an attribute name") [R], so
  no flagged attribute can be written there.
