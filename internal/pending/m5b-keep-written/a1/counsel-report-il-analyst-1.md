# Counsel to il-analyst, 1 (T-O's (g) rows; Q1 to Q4): 4 answered, 3 matters sent to the orchestrator

E = W/src/backend/encode.cpp; front end at 9a224d16f2. All by reading; I ran nothing.

## To the orchestrator (put these at the top of your report)
- **O1. Possibly UNSOUND, older than this row; the owner's if the run confirms it.** `sizeof(decltype(__PRETTY_FUNCTION__))` (C++; also `__typeof__`, also as a bound).
  The variable form `sizeof(__PRETTY_FUNCTION__)` is refused (E 18780, "an array type"). The TYPE form takes the branch E 18766-18777: `array_type_reason(t, true)` lets a
  `const char` array pass (E 1461-1481), and `check_one_type_bound` returns true for a null `bound_constant` (E 1380-1383). So the front end's length would be used: 18 against g++'s longer
  one for `unsigned long f()` (your F1). T-N's "a count without `bound_constant` comes only from an initializer" misses it: this count comes from a string the front end composes.
  *Run needed (the orchestrator assigns it):* `cerastes verify` on `unsigned long f() CERASTES_ENSURES(r, r == 18) { return sizeof(decltype(__PRETTY_FUNCTION__)); }`.
  *Fail-closed close:* refuse an array type reached through `decltype`/`typeof` of an expression that names the function-name variable; must-fail test; correct T-N.
- **O2. Rule text, C1 (a)/(e).** "One that meets (a) as a whole covers its members" is safe only if somebody judges the expression. `unfold_aggregate` (E 45177) goes behind it only when it is an
  `enk_initializer` over a list (45191-45199); for any other (`constexpr S s = c ? S{1} : S{2};`: interpret.c 37584-37606: the expression itself, or an `enk_initializer` over a `dik_expression`) it returns the FOLDED list, whose bare members `init_element_value`
  reads under `FrontEndsOwn` (E 45210). The array readers also take the folded elements (E 21874, 4827). Wanted text: *a reader may use the cover only if it reads the list behind the
  expression; a member's value taken from the folded list meets C1 by itself.* An aggregate with another expression is then refused.
- **O3. Rule text, M4/M5 with C1 (e).** Clearing the field on an aggregate says nothing while (e) looks only at members: a copied or selected `S{1, 2}` that lost its expression keeps members
  marked 1 and passes. I found no such path (the interpreter makes new members, field 0), but the text permits it. Wanted: M4 and M5 clear the members of a container too; and an aggregate
  with NO members needs the field's value 2 itself (Q3). T-C and Audit M should list the copies of aggregates.

## Q1. Function names. Fails closed as below. Advice
The string IS computed (O1), so no condition makes it "written". State the row as **C3 only**: *the last gate passes over it; C1 at a reader never accepts it by this row.* Condition, all of:
initializer (`initk_static`) of a variable with `compiler_generated`, `sc_static`, `is_local_to_function`, no name, **not `is_compound_literal`**; a `ck_string` without expression or reference.
- Your proposal lacks `is_compound_literal`: exprutil.c 23511-23545 makes the same kind of nameless static for a compound literal, whose initializer can be a computed constant.
- The others do not match: range-for and structured-binding temporaries are automatic; template parameter objects (exprutil.c 8672) and reflection variables (interpret.c 15453, 19179) are named, not `compiler_generated`.
- (i) no: value 1 would be a lie. (ii) no: it would skip the compound literals.

## Q2. static_assert messages, attribute strings. No soundness content. Advice: (a)
Exclude by the **holder**, never by the constant (one that an expression also reaches is judged there). The list: `a_static_assertion.error_string` (nobody in src/backend reads it); the `aak_constant`
arguments of the attributes on the allow-list (E 66-76; every other one is refused). Not excluded: an argument of a cerastes attribute, and a `static_assert`'s condition (C2's exception, 0024 item 3, stands).
Not (b): M2 says "not in the lexer (`#if`, pragmas, attributes)"; more marking sites widen what Audit M must trust, for no reader.

## Q3. Containers and address targets
- **`ck_dynamic_init`: advice, wider than yours.** It holds no value; walk through it. `dik_none`, `dik_zero`: nothing. `dik_expression`, `dik_class_result_via_ctor`: the tree. `dik_constant`,
  `dik_nonconstant_aggregate`: the constant by C1. `dik_constructor`: its arguments. Any other kind: refused. Which kinds an element may have stays the encoder's rule (E 4037-4047).
- **`ck_designator`: yes for a FIELD designator, part of its container.** Array and generic designators do not meet the row (refused at E 4024, 4966). The interpreter also makes field designators, for a
  union's active member (interpret.c 36480ff): computed, but the member beside it has field 0 and is refused.
- **Empty aggregate: not vacuously.** Nothing in it could show that it was selected or computed. M1 already names `{}` under value 2: require field 2 on the aggregate (clause (c), "value zero" = no
  members) and list its makers as T-O sites (`make_value_initialized_constant`, il.c 10558; the braced-list sites in decl_inits.c). A missed site refuses. A partial list with members needs nothing more.
- **Address target: yes, with one condition.** Covered when the `ck_address` meets (a), because the expression is judged; a reader that takes the target's bytes or value asks C1 of the target.
  Without an expression, the target of `abk_constant` or `abk_temporary` meets C1 itself (`const int& r = 2 + 1`).
- **`&U::n`:** list it as refused (home M7), unless T-V finds it in a verified test: then it is a stop.

## Q4. The count in a range `for`. Fails closed. Advice: your (g) row, C3 only
- The encoder refuses every range `for` that it reads (E 49079, 41147); the test holds it in a `pure` body that nothing reads. So "derive it from the type" has no consumer today; whoever builds the loop does that.
- Find it by structure, not by the look of a `+`: `stmk_range_based_for` -> `extra_info->end` -> its initializer's `eok_padd` -> second operand, a `ck_integer` without expression or reference, equal to
  `number_of_elements` of the range's array type, which is not a VLA (expr.c 51588-51668). No hole: the value is the type's count, and C3 judges the type.
- Not taken: exempting unread `pure` bodies from C3 (precedent E 53210-53240). It would accept more than this one constant.

## Checked / Needs
Checked: the lines above. From the brief, not verified: the gdb facts, 18 against g++, the test counts. Needs: O1's run; for O2 a must-fail probe with a `?:` of two `S{...}` and a 1616-kind condition.
All (g) conditions here go into 0084's text, so they pass through the orchestrator before Commit R and the advisor's read.
