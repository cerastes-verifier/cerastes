# edg-fork-745, report 1: which form is possible (step 1; no fork code committed)

## Outcome

- **Recommend (P) (place only).** It is small, it binds every name where the contract is written, and on the function form I
  probed its IL is the IL of the same contract written after the completion. I found no program whose meaning differs.
- **(L) (late) is not sound as described.** A late scan sees declarations that follow the contract. In C++ that silently
  changes which function a contract calls. It can be bounded only for C, at several times the size. I recommend not building it.
- **(P) does not give `self->n > 0`.** A predicate declared before the contract and defined after the structure already
  passes the front end today (below). Whether cerastes verifies that idiom I did not run.
- **The briefing's premise is wrong in one point [R]:** this fork does not scan in-class contracts late. In
  `struct S { void m() [[edg::requires(k > 0)]]; static constexpr int k = 1; };` the error is `identifier "k" is undefined`.
  So there is no existing late-scan machinery of attributes to reuse.
- **No IL layout change** for either form [I].

Tip probed: `7ca74c058a`, stock build in `$S/745/stock`; probes in `$S/745/probes`. All probes use `[[edg::requires]]` /
`[[edg::r_tpre]]` (typedef flag) and a local `_Bool cerastes_owns(...)`. The fork worktree is clean; the binary was rebuilt
from the clean tree after the experiment.

## Evidence

### Today [R]

| Program | Result |
|---|---|
| C typedef or function, `cerastes_owns(*self)` before `struct w {...}` (also with no completion at all) | `incomplete type "struct w" is not allowed`; on the typedef also `attribute does not apply here` |
| the same after the completion | accepted |
| `self->n > 0` before the completion | `pointer or reference to incomplete type "struct w" is not allowed` |
| C++ `cerastes::owns(*p)` (`template <class T> bool owns(const T&)`), `w` incomplete | **accepted already** |
| C++ `cerastes_owns(*p)` (`(...)`), incomplete; also `cerastes_owns(*this)` in a class | error, as C |
| `a[0]` of incomplete element type | `expression must be a pointer to a complete object type` |
| typedef contract `inv(self)`, `_Bool inv(struct w *);` declared before and defined after the struct (`b_pred.c`) | accepted |

So (P) is needed only for the `(...)` spellings, which is every C program.

### (P): experiment (throwaway, reverted)

The error comes from two places: `conv_glvalue_to_prvalue` (`exprutil.c:23239`, the lvalue-to-rvalue conversion) and the
`arg_type->incomplete` arm of `arg_default_promote_operand` (`exprutil.c:11734`). I let both pass for a class type inside a
registered attribute's argument [R]:

- `b_fwd.c` (contract before the struct) and `a_after_fn_c.c` (after it): `--il_display` differs only in file names, sequence
  numbers and the order of two pragma entries. The argument's tree is the same: `eok_call` of `enk_routine cerastes_owns` and
  `eok_indirect` (type `struct w`, not an lvalue) over `enk_param_ref` 1.
- Typedef form, and the same typedef declared twice before the completion (must-match): accepted.
- C++ with `struct w` later given a deleted copy constructor and a virtual destructor: accepted. The after-completion form is
  accepted too, also for an abstract class.
- Never completed: accepted by the experiment, so the end-of-unit error has to be added.

### (L): why names are the problem

"Late" equals the same text moved down the file. Pairs I compiled [R]:

- `ok(long)`, contract `ok(p->n)`, then `ok(int)`: at its place the contract calls `ok(long)` (line 2 in the IL); written
  after `ok(int)` it calls `ok(int)` (line 3). **Both are accepted, with different meanings.**
- `p->e == A`, then `bool operator==(E, E) = delete;`: accepted at its place (built-in `==`), an error when late. A
  non-deleted operator would silently take over [I]. The operator has no identifier token in the argument, so a check of the
  argument's tokens cannot see it.
- A later `enum { LIMIT = 5 };` makes `p->n < LIMIT` acceptable where it is `undefined` today (accepts more).

EDG does have a lookup boundary (`decl_seq`, used to replay template definitions; `lookup.c:2316`, `:3780`), but: the C fast
path of `normal_id_lookup` (`lookup.c:4420`) does not test it; ADL and C++ operator lookup are by design not bounded by it for
templates [I]; and it hides later *symbols*, not later changes of an earlier one (array bound completed, composite type, added
attributes, default arguments) [I]. A late scan also has to keep alive the declarator's state (`a_decl_parse_state`, on the
stack; the prototype scope and `param_id_list`), defer the must-match and #3607 comparisons, and run before
`attribute_trans_unit_wrapup` (`fe_wrapup.c:776`) [I].

## The two forms

| Question | (P) place only | (L) late |
|---|---|---|
| Scanned when, in which scope | as today, at the contract, in the prototype scope with parameters and `result` [R] | tokens cached; rescanned at the completion or end of unit in a rebuilt prototype scope [I] |
| Names, `#define`, `#pragma`, shadowing, typedef names | those of the contract's position; nothing moves [R: it is the same scan] | macros expanded at caching; **later declarations visible** unless bounded; bounding possible for C only, and not for later changes of an entity [I] |
| Readers between place and completion (redeclaration, #3607, a use of the typedef, a definition of the function, a second typedef) | see a complete expression tree [R: the twice-declared typedef]; the only gap is the completeness of one type | see an unscanned argument: each comparison and copy has to be deferred [I] |
| Spec-only code `(D)`, lambdas | untouched: (P) applies to the argument's own scope only (proposed) | lambdas in a rescanned argument are a new case of the lambda-rescan problems [I] |
| Diagnostic positions | today's, except the never-completed error is issued at end of unit, at the operand's position | tokens keep positions [I] |
| Never completed | the same error, at the operand, at end of unit (new list) | same |
| Functions declared, typedefs | both [R] | typedefs and declarations need separate state [I] |
| Members (C++) | `cerastes_owns(*this)` in a class becomes accepted [I: the experiment's condition covers it] | would need complete-class context, which does not exist here [R] |
| Templates (C++) | keep today's error in a template context and for a class template instance (proposed) | not attempted |
| `self->n > 0` | stays an error | works |
| C23 / C++20 | both | C only, if sound |
| IL layout change | none | none [I] |
| Size | about 60 to 100 lines in `src/`, plus tests, `ext_intf.rst`, `pending_changes` [I] | about 600 to 1000 lines and a larger soundness surface [I] |

## Proposed design of (P)

1. A registration flag, say `RAF_INCOMPLETE_PLACE_OPERANDS`, with its feature macro.
2. It applies to an argument passed to `...` that is an lvalue of an incomplete class, structure or union type, when the scan is
   directly in the argument of an attribute with the flag (not in a lambda or requires-expression inside it), outside templates,
   and the type is not a class template instance (`complete_type_is_needed` would otherwise have to be repeated later).
3. The conversion then builds the node it builds after completion.
4. Record position and type; in `attribute_trans_unit_wrapup`, a type still incomplete gives
   `ec_incomplete_type_not_allowed` at that position. No accepted program ever holds a never-completed operand.
5. Only the argument itself: `c ? *a : *b`, `(x, *p)`, `a[0]`, `->` keep today's errors.

**Question for the orchestrator: flag alone, or a marking of functions too?** The fork ask wants a function "that the
registration marks as taking places". I would use the flag alone: any `(...)` function in such an argument already takes the
same operand with the same IL once the type is complete, so a marking changes no meaning; it only keeps a user's own variadic
call from being accepted early. A marking costs a list of names in the registration (or an attribute on the declarations in
`cerastes.h`) and about 40 to 60 lines [I]. cerastes's side is one flag in `register_attributes.cpp` and the pin, plus the list
if you want the marking.

## Soundness questions

1. (P): is there a program whose meaning differs from the after-completion text? None found: the scan is at the contract's
   position and only completeness is deferred. Not probed: typedef-form IL comparison (same expression scanner [I]); a
   `volatile` or `const` qualified pointee; a type completed in another translation unit of one run.
2. (P): it accepts one thing the after-completion text would too, only earlier; a contract is never evaluated, so no
   copy or destructor diagnostic is lost that the after form issues [R for deleted copy and abstract class].
3. (L): yes, such programs exist (the `ok(long)` / `ok(int)` pair). A late form would need C only plus a refusal of any later
   redeclaration of what the argument names.
4. Not the fork's to answer: that cerastes reads every contract after all structures are complete (M4.7 session 4 Part C, per
   the briefing), and that the predicate idiom verifies (check before the Memory page suggests it).

## Commands

`$S/tools/edgbuild.sh .../m5b-fork-745 $S/745/stock` (three builds: tip, experiment, tip again); `$S/tools/pr.sh <probe>`
with `CPP=1`, `CG=1 --il_display`. No cerastes build, no Silicon, no `run_tests.py`, no EDG suite.
