# edg-backend-l2 report 1 (M4.5f3 session 4, Part L reader): the `is_spec_routine` call-site table and every refusal's message

Written 2026-12-14. **Nothing under `src/`, `include/`, `tests/`, `scripts/`, `doc/` was edited; nothing was built; no process of mine is running.**
I ran only `build/m4.5f3/s4/frozen/base/cerastes verify` (sequentially, one at a time, rejecting before Silicon: no `java`, no `z3`) on the 62 `lemma_reject_*`
drafts (`build/m4.5f3/s4/edg-backend-l2/basedrafts/*.out`) and `cerastes-fe --il_display` on one probe (`edg-backend-l2/probes/ec.cpp`).
Line numbers are the working tree of 2026-12-14 with round 7's edit to `annotation_checks.cpp` pending (they move). [R] read/produced this session, [I] inferred.

## Outcome

- The call-site table (section 1) shows **a lemma outside `is_spec_routine` is safe at all 8 sites** provided the three nets of the answer to Q1 (ii) exist; two sites
  need an explicit rule (section 1, rows 5 and 8): `reject_unread_function_markers` (a lemma's routine-level marker would be *read*: R8 is its only net) and the
  block-scope `static_assert` sweep (a `static_assert` in a lemma body is no longer exempt: `lemma_statement` must refuse it and insert it into `block_sa_seen_`).
- **Structural fact that shapes every message** [R: `back_end.cpp:36-47`]: the encoder runs only when the front end's checks (`check_annotations`, "S1") reported
  **nothing**. So every S1 refusal preempts the encoder ("E"): no S1/E double reports; and `README` counts the (tag, line) multiset, so **one S1 refusal = one expected
  line**, and a program with two S1 causes has two lines.
- **Deviations of the first run's drafts from what I will print** (section 3): 4 differ (`auto_parameter`, `redefinition`, `call_later_lemma`, two warnings to check),
  the rest agree in tag (`cerastes-ghost`) and line.
- **Questions for the orchestrator:** section 4 (Q-A to Q-D, each with the default I build if not told otherwise).

## 1. Every call site of `is_spec_routine` and `is_spec_function_name`

`is_spec_routine(r)` = `marked(r, pure) || marked(r, predicate) || is_spec_function_name(rname(r))` (`il_query.cpp:85-88`). `is_spec_function_name` is called **only** from
there (`il_query.cpp:87`; the only other mention is a comment, `annotation_checks.cpp:3561`); `is_spec_name` (`annotation_checks.cpp:230`) is a separate, name-only
test of the `cerastes::` names used by the namespace checks (`:354`, `:682`, `:707`), it never sees a lemma. A lemma has none of the three conditions **unless it is
also marked `pure`/`predicate` (R8 refuses that in S1, so the encoder never runs) or its name is one of the reserved spec names (R3 refuses: the header declares them).
"Gets" = the verdict for a lemma that is `routine_is_spec_only(r)` and nothing else.

| # | Site (working tree) | What `is_spec_routine` decides there | A lemma gets | Why that is right / the net |
|---|---|---|---|---|
| 1 | `il_query.cpp:85` (definition), `:87` (`is_spec_function_name`) | the predicate | false (R8/R3 cases above: true, but unreachable past S1) | the lemma is encoded; the predicate means "never run, body never encoded" (`encode.cpp:38153`) |
| 2 | `annotation_checks.cpp:2788` `note_spec_address_constant` (also reached from `note_spec_template_arguments`, `:2799`): a `ck_address` constant of a spec routine in a code body => `spec_call_in_code` | `&lem` or `f<&lem>` in a code body is **not** `spec_call_in_code` | EDG refuses the name in code (#3628) and net 2 below (new) refuses it wherever it stands |
| 3 | `annotation_checks.cpp:2863` `body_on_expr`: an `enk_routine` node in a body that is not a spec caller => `spec_call_in_code`, marks `g_handled_nodes` | a lemma callee node in a code body: **no report here** | as row 2. In a lemma's own body every node is a ghost-value node (`g_ghost_value_nodes`, `:2840`) and returns before this test: nothing changes |
| 4 | `annotation_checks.cpp:3583` `is_spec_routine_cached`, used at `:3610` (all `g_c.routine_nodes`), `:3633` (all `g_c.address_constants`), `:3659` (every class instance's template arguments, the "flagged" set): the "R4a/R4b" sweep of every node the body walks missed | no `spec_call_in_code` for a lemma at any of the three loops | as row 2: **net 2 is these three loops with `routine_is_spec_only(r)` in place of the predicate, minus the callee set of accepted lemma calls, and with NO `g_exempt_nodes`/`g_exempt_constants` excuse** (a contract, a `check`, an invariant, a ghost value and a lemma's body are exempt today: that is the hole). It also covers `V<&lem>` (class-instance template arguments) and a routine instance's `template_arg_list` (`note_spec_template_arguments`), neither of which has a callee node to exempt |
| 5 | `encode.cpp:5095` `reject_unread_function_markers`: a routine-level `owning`/`ref_to_uninit`/... marker on a spec routine is refused ("markers on specification functions") | the marker would be **read** (a lemma is a plain function there): no refusal | **R8** (S1: any attribute other than `requires`/`ensures`/`decreases` and the one ghost copy, on the lemma or on a parameter) is the only net; its must-fail: a lemma with `CERASTES_OWNING`/a `not_invalidating` parameter (no draft yet, section 3) |
| 6 | `encode.cpp:22214` `call()`, code mode (after the `cx_.contract \|\| cx_.annotation` branch): `is_spec_routine(callee)` => `spec_call_in_code` | falls through to `heap_shape_of`, `callee_for_call`: **would build a call of the lemma in code** | **net 3 (new, in front of this test): `routine_is_spec_only(callee)` => `ghost` "a lemma is called only by a ghost call statement"**. The lemma-call statement never goes through `call()`. In annotation mode the existing `reject_call_in_annotation` branch already refuses a lemma (not `pure`/`predicate`). Unreachable by a program that passed S1 (net 2 and EDG's #3628 come first): no program-level must-fail; pinned by the code read and the `ghost_calls` counters only |
| 7 | `encode.cpp:38153` `Encoder::run` loop: a spec routine's body is never read (`spec_routine_clean`, `read_pure`), `continue` | the lemma goes through the ordinary path: `check_attributes`, `check_signature`, `function_of`, `to_verify_`, `encode_body` | intended (record 0074 item 16 (a)). **The lemma branch is placed before this `if`** (`if (routine_is_spec_only(r)) { lemma_routine(r); continue; }`), so a lemma also marked `pure` cannot be read as a pure function (R8 stops it in S1 anyway) |
| 8 | `encode.cpp:38306` block-scope `static_assert` sweep: `spec = is_spec_routine(r) && pure_.count(r)==0` exempts the region of an unread spec routine | a `static_assert` in a lemma's body is **not exempt**: it is reported "a static assertion this version does not check" unless `block_sa_seen_` holds it | `lemma_statement` refuses a `static_assert` declaration (B1) and `block_sa_seen_.insert`s it, so there is one report at its line, not two (the first run confirms; a draft is owed) |

What a lemma gets at the other ghost-related decision points (not `is_spec_routine` sites, listed so the table is complete): `mark_ghost_values` (`annotation_checks.cpp:4030`) marks every node of
a lemma body a ghost-value node and exempt (scans none: **new: every root of a lemma body is `scan_ghost_value`d**, so `annotation_side_effect` fires as for a ghost value);
`ghost_home` (`:3838`) returns `lemma = true` for a statement in a lemma (skipped silently today: B5 now reports a ghost statement or local there);
`check_ghost_references` (`:4141`) exempts every node under a registered attribute's argument and every marked statement: net 2 narrows exactly that for spec-only routines.

**Net 2's messages and lines** (the test-mutator's per-position must-fails; tag `ghost` = `cerastes-ghost`; S1, so one error per use and no encoder run):
`a lemma is named anywhere but as the called function of a ghost call statement or of a lemma's statement (record 0074 items 16 (a) and 18)`; the line is the line of the
lemma's name token (the node's `position`, the address constant's `decl_position`, the variable's/type instance's position for a template argument). Positions covered: a
`requires`, an `ensures`, a loop `invariant`, a `decreases`, a `check`, a ghost initializer, the lemma's own contract, a `fold`/`unfold` argument, any sub-expression of a
lemma body's statement (an `if` condition, a local's initializer, an argument of a lemma call), `&lem`, `lem` as a value, `V<&lem>`. In a statement or variable that step 1
already refused (a comma of two calls, a ghost local of a bad type) net 2 **skips** the nodes under it, so a refused statement is one error, not one per node.
Baseline evidence that no other S1 pass reports the same line [R: `basedrafts/lemma_reject_call_in_requires.c.out`, `..._in_check`, `..._in_ghost_initializer`, `..._in_invariant`,
`..._two_in_one_ghost`]: each prints only the routine's line-10 error today, so the new report is the only one at the use's line.

## 2. The reader's placement, in one paragraph (what each message below belongs to)

S1 = `check_annotations` (`refuse_misplaced_ghost_code`, `check_ghost_references`; every mode, walk mode too); E = the encoder (`run`'s lemma branch, `lemma_routine`,
`lemma_statement`, `lemma_call_statement`); S2 = `sweep_unread_ghost_code`. S1 decides everything the IL record alone decides (R1 to R9, R-unnamed, R-extern-C, B5, net 2),
through one shared pure function `lemma_shape_refusal(r)` (so E skips a lemma S1 refused without a second report; E normally never sees one, row 7 above). E decides what
needs types and the VIR (parameter types, the body, the call, R11). Step 1 of the sweep accepts a placed marked statement whose expression is `eok_call` of an `enk_routine`
naming a spec-only routine (replacing the unconditional `kGhostLemmaCallText`); a call of anything else is E's B7.

## 3. Every refusal: tag, message, position, stage, draft that pins it

Tag is `ghost` (printed `cerastes-ghost`) everywhere unless stated. "(0074 16)" abbreviates "record 0074 item 16" in the printed text. Position: the lemma's declarator line
(`ghost_position(decl_position, attributes)`, the macro's line for a one-line `CERASTES_LEMMA(...)`) unless stated.

**Routine rules, S1:**
- R1 `a lemma that does not stand at file scope in no namespace, or that is a member, a template, an instance or a lambda (a lemma is an ordinary named function at file scope, in no namespace: 0074 16)`. Draft: `lemma_reject_namespace.cpp` (L11 agrees; template and member forms are EDG's #3617).
- R2 system header: `kGhostSystemText` (existing). No draft (a `#pragma GCC system_header` header; Part E's pin exists).
- R3 `the name "N" of a lemma is declared by something else in the program (another function or overload, a variable at file, namespace or class scope, or an implicit declaration: a lemma's name is declared once, 0074 16 (b))`, at the **lemma's** line (never the other declaration's). Drafts: `overload_before_real.cpp` (L10), `overload_after_real.cpp` (L15), and `call_later_lemma.c` (L18, below).
- R4 `a lemma named "main" (0074 16)`. Draft `lemma_reject_main.c` (L10; baseline also prints discretionary #951-D, ignored by the harness).
- R5 one message per flag: `a lemma declared %s (a lemma has external linkage and is not inline, constexpr, consteval, deleted or noreturn: 0074 16)`, %s in `static`, `extern`, `inline`, `constexpr`, `consteval`, `= delete`, `_Noreturn or [[noreturn]]`. Drafts: `static`, `extern`, `inline`, `constexpr`, `consteval`, `delete`, `underscore_noreturn`, `attribute_noreturn_declarator` (all L10, agree; `attribute_noreturn_first` is EDG #3625 at L10 plus a discretionary #169-D, agrees).
- R6 `a lemma with %s (0074 16)`, %s in `a noexcept specification`, `a trailing return type`, `a default argument`, `a variable argument list`, `a function-try-block`. Drafts: `noexcept`, `trailing_return`, `default_argument`, `variadic`, `function_try_block` (all L10 agree; variadic keeps tag `ghost` because S1 refuses first, not `unsupported_declaration`).
- R7 `a lemma that returns a value (a lemma returns void: 0074 16)`. Draft `non_void.c` (L10 agrees; the `return x;` inside is not read: the routine is skipped).
- R8 at the attribute's position: `an attribute other than a contract clause on a lemma or on one of its parameters (0074 16 (f))` (positive identification: exactly `requires`/`ensures`/`decreases` and one `ghost`). **No draft.**
- R9 `a lemma without a body in the verified file (0074 16)`. No draft (reachable only as `= delete`, which R5 reports first, or a header lemma).
- R-unnamed (item 16 (f)) `a lemma parameter without a name (0074 16 (f))` at the parameter. **No draft.**
- R-extern-C (item 16 (f), C++ only) `a lemma inside an extern "C" block (0074 16 (f))`. **No draft.** [R: `probes/ec.cpp`: the lemma's `name_linkage` and its function type's `routine_name_linkage` are `C++` inside `extern "C" {}`, so neither field tells it. The `a_linkage_spec_block` entity (`il_def.h:2388`, `name_linkage C`, `position`..`end_position`, "only pointed to from source sequence entries") brackets the lemma's `decl_position`.] I will test the lemma's position against the source sequence's linkage-spec blocks; **if the walk cannot reach them I stop and report before building** (the alternative, accepting, is harmless but contradicts 16 (f)).

**Routine rules, E:**
- P1 per parameter, at the parameter: `a lemma parameter of the type T (a lemma takes integers, object pointers and sequences: 0074 16)`; T printed by the type renderer. Drafts: `bool`, `float`, `struct`, `function_pointer`, `reference`, `volatile`, `array` parameters (`array_parameter.c`: the IL's `declared_type` is `tk_array`: refused as "an array parameter"). `auto_parameter.cpp`: **see deviation D1.**
- R11 `a lemma over a node predicate that cerastes writes (a list or a cerastes_owns_block site): M8 (0074 16 (f))`, at the lemma (contract) or the statement (B10: a `fold`/`unfold` of such an instance in the body). `tests/memory/negative/lemma_nodes_no_*.c` are twins of a positive; **no must-fail draft for R11/B10.**
- R13 (a lemma calling a later lemma) `a lemma that calls a lemma defined after it (mutual recursion: M8; 0074 16 (b))`: **unreachable** (C++: EDG #20; C: the callee is the implicit real routine, B7); kept as an internal second net, no program-level test is possible.

**Body rules, E** (position: the statement, or the expression where named; each tested in a lemma body):
- B1 `a %s in a lemma's body (the body is if/else, blocks, declarations of locals with an initializer, fold, unfold, check, calls of lemmas and return;: 0074 16)`, %s in `while loop`, `do loop`, `for loop`, `range-based for loop`, `goto`, `label`, `switch`, `case label`, `try block`, `asm statement`, `if constexpr`, `static_assert`, `typedef`, `local type`, `local function declaration`. Drafts: `loop_for`, `loop_while`, `goto`, `switch` (L13 agree), `local_class_operator.cpp` (L13: a local class makes implicit member routines; the E run loop's member-function skip may add a second report at the class; **the first run decides**).
- B2 `a write in a lemma's body (a lemma writes no memory, parameter or local: 0074 16)` (assignment, compound assignment, `++`/`--`, `*p = e`, `p->f = e`); `an expression statement in a lemma's body that is not a call of a lemma (0074 16)`. Drafts: `write_local`, `write_parameter`, `write_memory`, `expression_statement` (`(void)x;`) (L13/L14 agree; baseline prints a discretionary #550-D at L13 for `write_local`).
- B3 `a lemma's local "y" %s (a local of a lemma is one declarator with an initializer of an integer, pointer or sequence type, never assigned: 0074 16 (c))`, %s in `has no initializer`, `is static`, `is extern, thread_local or register`, `has the array type T`, `has the reference type T`, `has the type T, which is not an integer, a pointer or a sequence`, `is qualified`, `is constexpr`, `carries an attribute`. Drafts: `local_without_initializer`, `local_static`, `local_array`, `local_reference.cpp`, `local_struct`, `local_volatile` (L13 agree; discretionary #177-D printed at L13 for some).
- B3b (item 16 (f)) `a declaration of more than one variable in a lemma (one declarator per declaration: 0074 16 (f))`. **No draft.**
- B4 pointer local initializer (item 16 (c)): `a lemma's local pointer must be initialized from a pointer variable, a pointer member read or null (an address or pointer arithmetic: M8, 0074 16 (c))`, at the initializer. Draft `local_address.c` (`int *q = &y;`, L14 agrees). No draft for `p + 1`, and none for the accepted shapes (a pointer variable, `n->next`, `NULL`).
- B5 (S1) `a CERASTES_GHOST statement or local inside a lemma (a lemma's body is ghost already: write it without CERASTES_GHOST: 0074 16 (c))`, at the statement. Drafts: `ghost_local_in_lemma.c` (L13), `call_nested_ghost.c` (L18; baseline shows EDG accepts the nested mark, so this is B5's).
- B6 `a lemma's if whose condition declares a variable or is not an integer or pointer expression (0074 16)`. No draft.
- B7 `a call of "f" in ghost code that is not a call of a lemma (a lemma calls itself and the lemmas defined before it; a ghost statement calls a lemma: 0074 16)`, at the call. Covers a real function, `pure`, `malloc`, a `[[noreturn]]` function, a call through a pointer, the implicit real `b` of C. Drafts: `call_ordinary` (L18), `call_pure_statement` (L20), `call_malloc` (L14), `call_noreturn` (L19) agree. (A `_Noreturn` callee needs no separate rule: every non-lemma callee is refused.)
- B8 `a call of the lemma "f" whose form this version cannot read (the whole statement is f(a, ...): 0074 16)` (cast, `?:`, assignment of its value); `an argument of the call of "f" whose type is not the parameter's type (0074 16 (d))`; `a pointer argument of a call of "f" that is not a pointer variable or null (0069 item 4, 0074 16 (d))`; wrong arity is EDG's. Drafts: `call_argument_address.c` (`peek(&v)`, L19 agrees), `call_two_in_one_ghost.c` (L18: that is S1's `kGhostShapeText` for the comma, one error). **No draft** for the argument-type and the cast form, and none for (d)'s `lem(n, node_values(n))` must-fail (an argument that reads through the instance the lemma consumes), which item 16 (d) requires.
- B9 = net 2 (above). Drafts: `call_in_requires` (L16), `call_in_ensures` (L17), `call_in_invariant` (L19), `call_in_check` (L18), `call_in_ghost_initializer` (L18: one error, net 2 at the `lem` token).
- `lemma_reject_call_in_code.c` (a real call): EDG #3628, tag `spec_only_name_in_code` @ L17, agrees (net 2 would add a second error at the same line only if the front end let it through; EDG's error stops the back end: README "Limitation").

**S2:** R12 `kGhostUnreadText` / `kGhostNoVerifyText` for a placed spec-only routine the encoder did not read (verify) or that no encoder reads (walk mode). No draft by construction (it is the backstop).

## 3b. Where my output differs from a draft (send these to the test-mutator)

- **D1 `lemma_reject_auto_parameter.cpp`:** draft `cerastes-ghost @ L10`; the baseline prints **EDG #3617 `spec_only_bad_form` @ L10** [R: `basedrafts/lemma_reject_auto_parameter.cpp.out`] (an abbreviated function template; the owed refusal is met by EDG, and the reader never sees it). Expect `rejected spec_only_bad_form @ L10`.
- **D2 `lemma_reject_redefinition.c`:** draft `already_defined @ L11` only; the baseline prints **two EDG errors at L11**: #3369 `already_defined` and #3618 `spec_only_redeclares` [R: `...redefinition.c.out`]. Expect both lines.
- **D3 `lemma_reject_call_later_lemma.c` (C23):** draft has one `cerastes-ghost @ L15`. R3 (S1) refuses the lemma `b` at **L18** (its name is also an implicit declaration made by the call), and because S1 preempts the encoder, B7 at L15 (the call names the implicit real routine) is **not printed**: the program prints **one error, `cerastes-ghost @ L18`** (the draft's `here2` marker), plus its two warnings. Expect L18, not L15. (Same effect everywhere: an S1 error preempts every E error in the file.)
- **D4** drafts in which an E rule fires at the same line as an S1 rule do not exist; but note the converse for the first run: for `local_class_operator.cpp` and the other `local_*` pins, E runs only if S1 is clean, and S1 is clean for them (the baseline prints only the lemma's line-10 error and discretionary warnings), so E's B-rules decide.
- **Pins with no draft yet** (each rule needs a must-fail, invariant 2): R8 (an `owning`/marker on a lemma or its parameter, also row 5 of section 1), R-unnamed, R-extern-C, B3b (multi-declarator local), B4's `p + 1`, B6 (`if (int y = x)`), B1's `static_assert` (row 8 of section 1), R11/B10 (a lemma holding a list instance or a `fold` of one), B8's argument type, B8's cast form, item 16 (d)'s `lem(n, node_values(n))`, an `owns` atom in a lemma's `if` (`if (cerastes_owns(*p))`: read by the annotation reader's default [I]), net 2 at `&lem`, `lem` as a value and `V<&lem>`, net 2 in a lemma's own contract and in a `fold` argument, R3 for a variable (`int lem;`) and for a C implicit declaration reached by a **real** function calling the lemma before its definition (`pr/u01`).

## 4. Questions for the orchestrator (default if no answer)

- **Q-A (R3's variables).** Record 0074 16 (b) says "every routine and variable". Taken literally it includes every local and parameter of the program (a lemma named `sum` and a parameter `sum` elsewhere would be refused). **Default I build: every routine (implicit ones included) and every variable whose scope is a file, a namespace or a class (a static member); locals and parameters are excluded.** Reason: a local named like the lemma only hides it in its own scope, where a call of the lemma name resolves to the variable (EDG error or a call through a pointer, B7). This is narrower than the letter; say so if you want the letter.
- **Q-B (extern "C").** R-extern-C needs the source sequence's linkage-spec blocks (above). Default: build it; stop and report if the IL entities do not reach them.
- **Q-C (R8 strictness).** Positive identification of the routine's attributes refuses a trailing GNU attribute (`__attribute__((unused))`, probe `pr/r04`) too. Default: refuse (item 16 (f) names markers; a GNU attribute is also "an attribute other than a contract clause").
- **Q-D (a deviation to record).** `lemma_shape_refusal` being shared by S1 and E is internal; but "S1 decides the routine record" means R1 to R9 print in `cerastes-fe --cerastes_walk` too (they print today as the single "built with Part L" line); the walk-mode goldens of any existing program do not change (no existing program has a spec-only routine); no question, listed for the record.

## 5. Next step and what I need

Report 2 (the build and the proofs) waits for: the orchestrator's go for `src/`/`include/` (round 7's frozen build and snapshot cut), the `annotation_checks.cpp` go (round 7 committed), the build go (round 7's runs ended), answers to Q-A to Q-C, and the il-analyst's VIR (`GhostCall`, `Function::lemma`, `ghost_call`) in the tree. Until then I compile-check nothing (no edit exists). State: `build/m4.5f3/s4/edg-backend-l2-state.md`.
