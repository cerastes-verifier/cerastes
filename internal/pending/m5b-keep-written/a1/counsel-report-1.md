# Counsel 1 to the orchestrator: the rule text after T-O (2026-12-27)

**Proceed to the advisor after the changes. Q1 to Q4 and Q6 settled with new wording; Q5: one part goes to the owner (C3 as written flips two verified tests, and one more form of 2011 has to be run).**
By reading only; I ran nothing. E = W/src/backend/encode.cpp; front-end lines at 9a224d16f2.

## Q1. Value 3: (i), settled; fails closed with the four changes below
- **The draft's lookup cannot be built.** The IL copy has no link to the enumerator: `break_source_corresp_full` (il.c 5547) clears `assoc_info` and `parent_scope`, and every move to the IL calls it (il_alloc.c 1115, il.c 6713). Only the *name string* stays, and only without an expression (il.c 5628).
- **It can be found by type and name.** In all of T-V's rows the bare copy has the enumeration's own type (C++, and C with a fixed type). C's `int` enumerator never arrives bare: stripping its affiliation is a cast with an expression (`cast_identical_types`, types.c 8769). Names are unique in an enumeration; E 51354 `enumerators_of` has the list.
- **Circular as drafted:** a definition names itself, so (f) on a definition that kept 3 accepts itself. Today `B = A` gets an expression (decl_spec.c 5767); (f) must still exclude definitions.
- **Which form could keep 3 with the wrong enumerator?** Only one that *chooses*. `?:` clears the name when it folds (exprutil.c 17360), so a required name is a second net there. `_Generic` and `__builtin_choose_expr` set their own expression (expr.c 20344, 5585). The rescan `?:` (il.c 21652, 21655) keeps the name: M5 alone, mark it for Audit M. The comma (folding.c 6637), `__real` (expr.c 29990), a same-type cast and a constexpr variable's value keep the right enumerator's value: clear them, no wrong value if missed.
- **Template parameters:** the copy inherits the *argument's* field (exprutil.c 8722), so "never set" is not enough: write 0.
- *Wording, M2:* "`make_sym_constant_operand` writes the field on every path: 3 when the symbol is an enumerator, 0 otherwise (a template parameter, whose argument may carry a value, and a non-standard member constant)." *M1:* "...; the copy keeps the enumerator's name and type. An enumerator's definition never holds 3." *M5, add:* a member selection (`s.A`, `p->A`; expr.c 11813).
- *Wording, C1 (f):* "the field says 'an enumerator as named', it has no expression and no reference, it is not itself a definition, its type is an enumeration in whose list exactly one enumerator has its name, that enumerator meets C1, and the two values are equal". Half B reads it on the path of an enumerator node (E 18353: the system-file and `enum_info` refusals).
- *Not taken, (ii):* `add_backing_expression_for_named_constant` (il.c 10143) is a precedent, but made where the constant is extracted it would give a selected copy an expression that (a) accepts, and M5 could not take it back. (iii): address has no consumer.

## Q2. The two carries: settled, narrower; fails closed
- **Enumerator (decl_spec.c 5676):** unchanged value is enough. Out of range is an error there, so the conversion is reached only in range; an enumerator without a fixed type leaves no trace either.
- **`cast_operand_full`:** the draft has no value condition, and it needs one. The old value is gone, so C1 (b)'s "a conversion that cerastes's own check accepts" cannot be checked: `300` to `unsigned char` arrives as 44. Today every reader refuses `orig_type` without an expression (E 18453, 21417, 48241; 0010 item 12), and that stands until half B changes it.
- *Wording:* "Two conversions carry value 1, each only from an integer or character literal to an integer type and only when the value is unchanged: ...". *C1 (b):* "... `orig_type` is NULL, or it and the type are integer types (the carry vouches that the value is unchanged)". *M1:* "the value of one literal token, in its own type or in the one that M5's carries give it".

## Q3. Containers: settled, with one duty for half B
- **The 9 files:** verified: `memory/struct_init_self.cpp`, `struct_literal_member.c`, `struct_literal_value_cpp.cpp`, `struct_value_cpp.cpp`, `struct_value_literal.c` (the C files in C++ mode); the other four are the `negative/*_check` twins of the last four.
- **Does the reader take the folded element?** `struct_init_self.cpp`: no (variable initializer, `enk_initializer`; `unfold_aggregate`, E 45177, reads the list). The other four, for a temporary (`get(S{1, 2})`): **yes, very likely**: the K report (internal/pending/m5b/p1/edg-backend-k-report-2.md 18) says the exemption exists for these literals, and expr.c 4633 to 4641 shows that outside a variable's initializer the node is an `enk_temp_init`, which `unfold_aggregate` does not open. **As written, C1 (e) then refuses them.** Half B must open `enk_temp_init` (its `dynamic_init`, kinds constant and aggregate) as it opens `enk_initializer`; anything else is refused.
- **The gate must stop at (a).** C3 says "every constant ... meets C1", and the 18 folded elements do not. *Add to C3:* "At a constant that meets (a) the gate walks the expression, not the folded value or its members."

## Q4. (g) and "not walked": settled, fails closed
- Add to the F1 row: "the array type of that variable is passed over with it, there alone": its count has no `bound_constant` either, so C3's array sentence would refuse every `assert()`.
- C3's holder list is right. Add the other half: "an address constant that does not meet (a) is refused".

## Q5. Array types without a written bound: not buildable as written
1. **It flips verified tests (a stop rule, plan §7; the first is also in the plan's end-to-end acceptance):** `scalar/array_bound_accepted_forms.cpp` 43 (`int of_a_string[sizeof "ab"]`) and `annotations/two_readings_stringize.c` 9 and 17 (`char what[sizeof(#msg)]`, both modes). Inside a function the front end drops the operand of a `sizeof` in a bound and records only its *type* (`is_type = TRUE`, expr.c 15461 to 15473). Your grep for type operands could not see it.
2. **Candidate UNSOUND, the same hole in another spelling, not run:** `char a[sizeof __PRETTY_FUNCTION__] = {}; return sizeof(a);`. By the same lines it leaves the same type operand as `sizeof "ab"`, so cerastes cannot tell them apart; E 1380 to 1383 lets both through. No probe in `orch/o1` has it. If it verifies, tell the owner with 2011.
3. **"As the operand of `sizeof`" also hits `sizeof(a)`.** It must say *type* operand.
4. **"The initializer gives the count" must be checked by the declaration's form.** `const __typeof__(__PRETTY_FUNCTION__) s = "unsigned long f()"; sizeof(s)` has an initializer whose count matches by chance.
- *Wording:* "An array type with a count and no `bound_constant` is accepted in three places: the type of a declared object, compound literal or `new` that is written with `[]` (no `typeof`, `decltype`, `auto`, alias or typedef on the way to the array) and whose count is the one that its own initializer, meeting C1, gives; the type of a string literal that meets C1; and the type of an expression over one of these (`sizeof(a)`, a decay, `&a`). Everywhere else a type is written or recorded, a type operand in a bound included, it is refused."
- **To the owner (an EDG change, or `expect:` lines):** (A) the fork keeps the operand at expr.c 15472 when it is a string literal, which refers to nothing in the function: both tests stay and `__PRETTY_FUNCTION__` is refused; (B) refuse all and flip the two tests; (C) accept when the function has no function-name variable: acceptance by absence, not advised. **I recommend (A).** In (A) and (B) `char t[sizeof s];` over a *local* `char s[] = "abc";` is newly refused: ordinary code, no test has it, so tell the owner.
- Other verified tests: `array_typeof.c` (`typeof(a)`, a[3]) and the `sizeof(s)` rows of `char_strinit_*` stay; none has `typedef T[]`. `extern int a[]` and a parameter have no count.

## Q6. Contradictions, and acceptance by absence
1. **(d) accepts by an absence:** a null `enum_value_range` is also what a missing supplement looks like (decl_spec.c 6291). *Say:* "whose position supplement is present and holds a null value range".
2. **M2 against M5:** M5 clears at "a cast", M2 keeps value 2 through `int{}`. *Add to M5:* "(a braced functional cast with an empty list converts no operand)".
3. **"Why sound" omits (d) and (e),** and should say that value 3 has no M9 behind it, only M5 and the name.
4. **Note:** outside templates no template argument records an expression (exprutil.h 1394), so M5 alone guards `S<c ? 1 : 2>`: a fork test for each M5 form belongs there.

## Checked / Needs
Checked: the lines above, T-V's rows, tests/ and doc/ by grep. From the brief, unverified: gdb facts, binaries' values, 2011's run.
Needs: (1) the no-prover hook on Q5.2 in C++, with `= {}`; (2) `S/pin/fe.sh --c++20 W/tests/memory/struct_value_cpp.cpp`: the node kind behind the aggregate of `get(S{1, 2})`; (3) the owner on Q5.
