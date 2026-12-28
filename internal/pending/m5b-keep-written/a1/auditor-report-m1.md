# Audit M (Fable), session a1: the field `a_constant::origin` in the fork, snapshot kw-snap-3 (d95d9a74d6 against af87a2a638)

Started 04:26Z, time box 120 minutes. Probes: S/auditor-m/. Front end used: S/il-analyst-3/s3/out/cerastes-fe
(its src/{il_def.h,il.c,exprutil.c,expr.c,folding.c,decl_inits.c} are byte-identical to d95d9a74d6: [run] cmp).

## Verdict: fix first
The field itself is set and cleared soundly wherever I could drive it (several hundred forms in C23 and C++20, the in-place
writes searched by hand): no computed value got a field through M2 to M5 in a form that gcc or clang know.
Three paths remain on which a constant that C1 would accept stands for more than it says; none is a wrong write of
the field by M2 to M5 in a compilable form, all three defeat "acceptance is positive".
- **F3 (blocking, unsound today, older than the field):** `_Generic` that selects an enumerator (C, and C++20 as the
  front end and clang++ take it) leaves the enumerator's definition constant, `cno_literal`, and no `_Generic` node:
  in plain expressions, array bounds and bit-field widths. A fork fix of a few lines; an owner question, since main has it.
- **F1 (blocking for C3 and Table O's last row):** a template instance's argument constant is the first naming's; a
  later computed naming of the same instance is read through it (values 1, 2 and 3; type arguments' bounds; deduced
  arguments copy it).
- **F2 (fix with F3):** `__generic`, EDG's own selection keyword, is missing from M5: value 2 everywhere, value 1 in
  every C bound that M9 does not guard (N2), an enumerator's definition as in F3.
Notes N1 to N5 change no verdict.

## Findings

### F1 (blocking for the rule that reads template arguments, C3 / Table O's last row): the argument constant of a template instance is the FIRST naming's; every later naming of the same instance, computed or not, lands on it  [run]
Probe S/auditor-m/t1.cpp (listing t1.il):
```cpp
template<int N> struct S { int a[N]; };
template<class T> struct X { T t; };
template<int N> int g() { return N; }
S<5> a;                 // line 4: one token
X<int[7]> xa;           // line 5
int k = g<9>();         // line 6
int f()
{
    S<sizeof(long) - 3> b;            // the same instance S<5>
    X<int[sizeof(long) - 1]> xb;      // the same instance X<int[7]>
    return (int)(sizeof(b.a) / sizeof(int)) + (int)sizeof(xb) + g<sizeof(long) + 1>();
}
```
In the IL, `b` (line 9) has `type` and `declared_type` = the one type `S<5>` (same address as `a`'s), whose only
template-argument constant is the one made at 4:3 and prints `origin: cno_literal`; nothing in f's region records
`sizeof(long) - 3` (no constant, no expression node, no local-expr-node-ref at line 9 or 10). The same for
`X<int [7]>` (the bound of the array type inside the type argument is line 5's literal 7) and for `g<9>`.
So "1 for one token -> (b), else refused" (Table O, last row; C3 "the template arguments of every type that it names")
accepts `S<DIFF + 4> b;` whenever some earlier naming, in the file or in a header, wrote `S<5>`
(`std::array<int, 5>` in a header, `std::array<int, DIFF + 4>` in the verified function). The field on that constant is
true of the token at 4:3; it says nothing of the naming that the verified function wrote, and no field on a per-instance
constant can. The order decides: with the computed naming first the constant holds 0 and the literal naming is refused too.
Not a fault of M2 to M5 (the constant IS one literal token where it was made); it is the sharing of M6 one level up
(instances are shared by value, without the field). Fix, either side: (fork) a constant that becomes a template
argument of an instance, and the bound of an array type that becomes a type argument, hold 0 (fail closed: `S<5>` is then
refused until M5's planning keeps something per naming); or (cerastes, C3) no template argument is accepted by (b), (c)
or (f). Until one of them, Table O's last row is unsound as written.
F1 is also what a probe set runs into by itself [run, t6.cpp]: `SE<B> r01;` then `SE<true ? B : C> r04;` shows
`cno_enumerator` for r04's type; `SL<__null>` then `SL<long{}>`, `SL<int{}>` show `cno_literal`; `S<int{}>` then
`S<int()>` shows `cno_empty_initializer`. Each is the earlier naming's constant. With one template per naming
(t7b.cpp, 156 namings) every one of those forms shows no field.

### What held (no finding)  [run unless marked]
- t7b.cpp, one template per naming, C++20, kw-snap-3: values 1, 2, 3 survive only on a bare token, parentheses, a
  qualified enumerator name (`E::B`, `::B`, `M::ME::K`, `decltype(ms)::K`), `T{}` / `(T){}` / `decltype(0){}` /
  `Id<int>{}`, and M5's carry (`SL<2001>`, `SC<71>`, `SL<'f'>`, `T<long>(4294967295u)`, `T<long>('\xff')` = -1L,
  `T<char>(0)`). No field on: `?:`, GNU `?:`, comma, unary plus, `x + 0`, `x | 0`, `x << 0`, every cast spelling
  (`(T)x`, `T(x)`, `T{x}`, `static_cast`, to a reference), `(int){5}`, `__extension__`, `__real__`,
  `__builtin_expect`, `__builtin_expect_with_probability`, `__builtin_bit_cast`, `__builtin_fabs`, `__builtin_copysign`,
  a named constant, an element or member of one, `*p`, `s.K`, `(&s)->K`, a `constexpr` call, a lambda call, a user-defined
  literal, a conversion function, bool from an integer, an integer from `true`, a pointer from `nullptr`,
  `true ? nullptr : nullptr`, `T<long>(int{})`, `T<bool>(int{})`, `G{G{}}`, `G(G{})`.
- M5's carry: `cmp_integer_constants` compares mathematically (sign taken from each constant's own type, then the full
  representation), so no carry survives a change of value [read const_ints.c 284-352]; bool and enumerations are shut out.
- The interpreter: every result is built by `copy_interpreter_object_to_constant` after `clear_constant` [read 35993];
  the two shortcuts (`interpret_expr` and the bool assertion on a constant node) copy the node's own constant.
- Value 2 in `aggr_init_class_remainder_if_needed`: only where `init_con == NULL` after the member-initializer and
  constructor branches, under `check_assertion(!fp->has_initializer)` [read decl_inits.c 3018-3076].
- Enumerators: the three in-place writes of `decl_spec.c` (5634, 5667, 5720) clear; `change_enum_constants_type` retypes
  before it asks `in_range_for_integer_kind`, harmless while the integer representation is wider than `long long` [read].
- Array designators with a computed index (`[sizeof(long) - 7] = 51`, `[0 ... n] = 53`, nested, a count deduced from
  one) leave a `ck_designator` in the aggregate, so C1 (e) sees them [run t4.c].
- Aggregates [run t9.cpp, 39 forms; t10.cpp, 30 forms; t11b.c]: a copy of a named aggregate, `COND ? q : q`,
  `COND ? Q{..} : Q{..}`, `q.p`, `pa[COND]`, a `constexpr` call, `Q{q}`, `Q c(q)`, a cast to `Q&&`, a read through a
  reference all show no field at the top (and none on the members of a deep copy). A member of a list that is such a
  read (`{ pa[COND], 41 }`) has no field at its own top under a list that has one: C1 (e) refuses it member by member.
  Parenthesized aggregate initialization (`P c(87, 88)`, `int c[2](92, 93)`) leaves the top without a field.
  `= {}` / `{}` / `T{}` of a class whose members have default member initializers never makes an empty aggregate with
  value 2: the member's initializer is there with its expression (`In`, nested `Out`, a base, a union member, a
  bit-field, arrays of them, at file and block scope).
- Enumerator definitions initialized from an enumerator (`B = A`, `C = (A)`, `G = E::A`, `Z = M::U`, C and C++, a
  fixed type too) all keep an expression and hold no field: none holds 3 [run t15].

### Notes on the fork's code (none shows a wrong field)
- N1 [read, not reachable with `--c++20`]: `il.c` 21795-21801, the `?:` of the old substitution path, clears
  `constant->origin` but returns `*alloc_con = alloc_con_3` (or `_2`) when the arm has an allocated constant: the arm's
  own IL constant, field included, is the result. Reached only when `cpp11_sfinae_enabled` is off or the node is not
  rescannable; `S<sizeof(T) == 1 ? 45 : 46>` with `--no_c++11_sfinae` still shows no field [run t3.cpp] (cleared
  further down). Clear on the constant that is returned (copy first), or say in Table C that this arm is dead.
- N2 [read]: M9 compares at four places only (`exprutil.c` 6220/6228, 7003, 7021; `expr.c` 49022). The record names
  "every initializer, label, bound, enumerator and template argument", but these take an operand's constant with no
  comparison: `scan_nonconstant_dimension_expression` (`expr.c` 54675: every array bound of C, of `new`, and of C++ where a
  run-time bound is allowed), `template_arg_operand_constant` (`il.c` 17635: a non-type argument kept as an operand),
  the class-type template argument from a list (`overload.c` 29490), the class copy from a constant (`overload.c` 24362),
  `expr.c` 53112 and 58003 (the last is in Table C). They rest on M5 alone. In the bound's case an expression is recorded,
  so M4 is behind it; in `template_arg_operand_constant` nothing is. No form got through [run]; the record's sentence is
  wider than the code.
- N3 [read]: `alloc_node_for_constant_operand` holds the same block twice (`exprutil.c` 6218-6234; the first with a
  redundant `con->origin != cno_unknown`). Harmless; delete one before the commit.
- N4 [run t9.cpp]: `{ static_cast<P>(P{51, 52}), 53 }`, `{ P(P{54, 55}), 56 }`, `{ P{P{57, 58}}, 59 }` and
  `{ __extension__ P{67, 68}, 69 }` keep `cno_literal` on the inner aggregate (the class prvalue is an expression operand,
  so E16/E2 never see a constant; the interpreter hands back the list's own constant). The value is the list's in each;
  no form of this kind can choose. M1's "nothing applied but parentheses or braces" is not literally true of an
  aggregate; say so in the record, or clear in the interpreter's `dik_constant` shortcut.
- N5 [run t10.cpp]: a member of class type that a list leaves out, whose class has default member initializers, is an
  aggregate that holds `cno_literal` though no list was written for it (`Out d = {};` -> `in` = {7}). Its members carry
  their own initializers' expressions, so C1 (e) reads the right values; M1's wording ("the braced list that was written,
  or the part of one whose braces were left out") does not cover it.

### F2 (fix first, with F3; fork): `__generic(...)`, EDG's type-generic operator, is a selection form that M5's list lacks; value 2 goes through it everywhere, value 1 where M9 does not stand (see "F2, more" under F3)  [run t20.c, t18.c, t24.c, t25.c, `--c23`, kw-snap-3]
`scan_type_generic_operator_trailing_arguments` (`expr.c` 19834) does `copy_operand(&operand, result)` for the argument
that the type of the first operands picks, and nothing clears. The keyword is on in every C99-or-later C mode of the
front end, cerastes's `--c23` included; no expression node records the selection.
```c
int z14 = __generic(1.0,,, (int){}, 1, 2,,,);                                             // cno_empty_initializer, 0
int z15 = __generic(__builtin_choose_expr(sizeof(long) == 8, 1.0, 1.0f),,, (int){}, 1, 2,,,);   // the same: a computed condition picks the arm
struct S { int x; int y; } z16 = { __generic(1.0,,, (int){}, 1, 2,,,), 5 };              // cno_literal list, member cno_empty_initializer
enum { Z18 = __generic(1.0,,, (int){}, 1, 2,,,) };                                        // an enumerator's definition holds 2
enum E z19 = __generic(1.0,,, (enum E){}, B, C,,,);   double z20 = ...(double){}...;   int *z21 = ...(int*){}...;   // all cno_empty_initializer
```
Each is a constant that C1 (c) accepts as zero, with no expression and no reference, and which arm it is was computed
(in z15 by a `sizeof`). With a literal or an enumerator in the arm the field is gone (`int v1 = __generic(1.0f,,, 7001,
7002, 7003,,,);` shows none): that is M9 alone, since the operand's range becomes the whole form; value 2 has no M9.
g++ and clang do not know the keyword, so no binary disagrees today, and no header on cerastes's include path uses it
[run grep]; but it is a grammar form "whose result can be an operand's own constant", the list of M5 is said to be
closed, and the selection leaves no trace for cerastes to refuse. Fix: `forget_constant_origin` on the constant result
at 19834 (a row E16 of Table C, a fork test with the four operand kinds); for cerastes, a refusal of the keyword is the
only way to see the form at all (the call form `__generic(x,,, sin, sinf, sinl)(x)` picks a callee the same way).

### More that held  [run]
- t16.cpp: an argument converted late (`template<class T, T N>`), function templates, a pack, a default argument: the
  same as class templates (1/2/3 only for a bare token; `?:`, `__extension__` none). An alias template's argument and a
  class-type argument (`C<P{11, 12}>`, `C<{13, 14}>`, a named constant) hold none. Deduced arguments: from an array
  bound none; **from another instance's argument the field is copied** (`template<E e> void g3(XE<e>); g3(XE<B>{})` ->
  `g3<B>` holds `cno_enumerator` though nothing names `B` at the call): F1's constant, one step on. A default template
  argument that is one literal gives `cno_literal` to every instance that uses it (true of the default).
- t13.cpp: in an instance, `RA<T::A>` with `T = K` gives `cno_enumerator` (the rescan names `K::A`); a template
  parameter used as an argument (`RA<N>`, `RI<(N)>`), `N == 61 ? K::A : K::B` and a static member's value give none.
- t17.cpp: a literal that shares its bytes with a computed string (`"fn1"` beside `__builtin_FUNCTION()`, `__FILE__`
  beside `__builtin_FILE()`) shows no field on the shared constant; `__func__`, `__FUNCTION__`, `__PRETTY_FUNCTION__`
  are variables whose strings hold none and are not shared with an equal literal.
- t19.cpp, t21.cpp, t22.cpp: value 2 is gone after `(true ? int{} : throw 1)`, `int{} ? int{} : int{}`, both GNU `?:`,
  the comma, `__builtin_launder`, `__builtin_expect`, every cast spelling (`auto(x)`, `auto{x}` under `--c++23`,
  `decltype(0)(x)`), a statement expression, `P{}.x`, `(int[1]){}[0]`, `*(int[1]){}`; a read of a subobject that a list
  left out (`a[3]`, `a[COND ? 3 : 0]`, `qq.p.y`, `pa[2]`) has no field, as M2 says of `folding.c` 12546.
- t23.c, lists of over 1,000 elements (no expression is recorded there): the carry keeps 1 exactly where the value is
  the same integer (`255` and `'A'` to `unsigned char`, `4294967295u` to `long`, `'\xff'` to `long` and to `signed char`,
  `18446744073709551615ull` to `unsigned long`) and nowhere else (`300`, `256`, `'\xff'` to an unsigned type,
  `4294967295u` and `0xffffffff` to `int`, `2147483648` to `int`, `18446744073709551615ull` to `long`, `255` and `128`
  to `char`, anything to `_Bool`, to `double`, to an enumeration, from `true`).

### F3 (blocking; older than the field, and the field does not close it): in C, `_Generic` that selects an enumerator leaves the enumerator's own definition constant in the IL and no `_Generic` at all  [run t26.c, t27.c on kw-snap-3; t27.c on the pin: the same]
```c
enum E { A = 1, B = 2 };
typedef __SIZE_TYPE__ size_type;
int f1(int n) { return n + _Generic((size_type)0, unsigned long: B, default: A); }
int f4(int n) { return n * (_Generic((char (*)[sizeof(long) - 6])0, char (*)[1]: A, default: B)); }
int f(void)   { int a10[_Generic((char (*)[sizeof(long) - 6])0, char (*)[1]: A, default: B)]; return (int)(sizeof a10 / sizeof a10[0]); }
```
IL of `f1` (whole expression): `eok_add(n, [constant 2, expr = compiler-generated eok_cast of an enk_constant node ->
file-scope constant B])`: that node's constant is B's **definition** (`cno_literal`, `is_named_constant_definition`), and
there is no `enk_c11_generic` node in the region (the literal twin `_Generic(..., unsigned long: 20, default: 10)` keeps
its `enk_c11_generic` and its type operands). The same for a call argument, a subscript, and every array bound:
t26.c has eleven array types (file scope, a typedef, a member, a parameter, block scope, a static local, a pointer to
an array, a `sizeof` type operand, a compound literal's type, parenthesized, `(B)` in the arm) whose `bound_constant`
is `cno_literal 2 name="B" DEFINITION`, and a bit-field whose `bit_size_constant` is that constant. An initializer, an
enumerator and a `case` label keep their expression.
Why [read]: `scan_c11_generic_selection` makes the result from the arm's node constant, which for an enumerator is the
definition's constant with its name and `is_named_constant_definition`; `constant_is_shareable` (`il.c` 9986) says of a
named constant only "shareable if it is the definition" and never looks at `expr`; `alloc_shareable_constant` then
returns the symbol's constant, and `declarator.c` 5221 says in words that the backing expression is not copied onto a
definition. So `forget_constant_origin` at `expr.c` 20358 (E16) clears a copy that never reaches the IL, M9 has nothing
to compare, and C1 meets "the use of an enumerator as an operand: as the definition" (Table O), i.e. (b).
A selection by a type that the front end computed (the bound `sizeof(long) - 6` above; with the session's `DIFF` in its
place: `B` for the front end, `A` in the binary) or that a library header names is thereby verified with the front
end's arm. `__generic` does the same (t25.c b032, b033). `__extension__ A` and `(A, C)` collapse the same way in C and
C++ (t25b.cpp b033, b039) but cannot choose; `?:` and `__builtin_choose_expr` keep their nodes (t27.c f6, f7).
This is "an expression lost at a site that part 2 lacks" (the briefing's item 3), not a wrong write of the field.
Fix in the fork, small: a constant that has a backing expression is not the definition (in `constant_is_shareable`:
a named constant with `expr != NULL` is not shareable; or `break_constant_source_corresp` on the result in
`scan_c11_generic_selection`, in `__generic`, and wherever E16 forgets), with a fork test for each form over an
enumerator in a bound and in a plain expression. Until then C1's "as the definition" must not be relied on in C.
F3 in C++20 too [run t29.cpp, t31.cpp]: the front end takes `_Generic` in C++ (as clang++ does). `int f1(int n) { return n
+ _Generic(n, int: B, default: A); }` is `eok_add(n, [2 = eok_cast of the node of B's definition])`, no
`enk_c11_generic`; a block-scope bound `int a[_Generic(0, int: B, default: A)]` and a bit-field width are B's
definition constant (`cno_literal`, `DEFINITION`). (A variable's initializer keeps the node.)
Other arms that collapse the same way [run t30.c]: `_Generic(0, int: +B, default: A)`, a nested `_Generic`,
`__extension__ _Generic(...)`, `(_Generic(...))`; `__real__ B` alone. Arms that do not: `(int)B`, `B + 0`.
F2, more [run t24.c, t25.c, completed listing]: where M9 does not stand (N2: a block-scope bound, a static local's, a
pointer to an array, a parameter, a `sizeof` type operand, all in C) `__generic` keeps **value 1**:
`int a1[__generic(1.0f,,, 7041, 7042, 7043,,,)];` has `bound_constant` 7042 `cno_literal`, no expression, and
`int a3[__generic(__builtin_choose_expr(sizeof(long) == 8, 1.0L, 1.0f),,, 7061, 7062, 7063,,,)];` has 7063 `cno_literal`.
So N2 is not only a difference of wording: the first form that M5 misses goes straight through at those sites.
F3, a case with no computed constant in it [run t33.c for the front end; the compilers not run]:
`struct S { unsigned bf : 3; }; int f(struct S s) { return _Generic(s.bf, unsigned int: B, default: A); }` is
`return [2 = eok_cast of B's definition]` in the IL: no `_Generic`, no `s.bf`. The front end takes `unsigned int`; gcc is
known to give a bit-field operand of `_Generic` a type of its own and to take `default` (clang takes `unsigned int`).
**Settled [run t34.c, t35.c; a one-file compile into S/auditor-m, the only compiler runs of this audit]:** gcc 15.2 and
gcc-16 print `f = 1`, clang-21 prints `f = 2`; the front end's IL is `return B` (2). So with the project's reference
compiler this is a wrong program of plain C23 with no extension, no library and no computed constant, and nothing in
the IL lets cerastes see it. (t35.c, 25 selections: the front end agrees with clang-21 on all; gcc-16 differs on the
four whose operand is a bit-field, `+s.lb` included.) [inferred, not run: that cerastes verifies `return B` here; a
structure with a bit-field may be refused where it is declared, so put it in a header outside the verified files.]
The comma that collapses is benign [run t28.cpp, t32.cpp]: `(0, A)` and `(g(), A)` with a foldable `constexpr g` become
A's definition, but a left operand with an overflow, a division by zero, a shift out of range or a call that asks
`__builtin_is_constant_evaluated` keeps its `eok_comma` (and a statement expression its `enk_statement`).
F1, completed listing [run t1.full.il]: f's region holds only the nodes of the `return` expression; the call is to the
routine `g` of the instance `g<9>`; no node, constant or local-expr-node-ref stands for `sizeof(long) - 3`,
`sizeof(long) - 1` or `sizeof(long) + 1`.

## Claims of the evidence: reproduced or not
- Reproduced [run]: M4 (no constant with a field and an expression or a reference) on my 30 listings, 12,055 constant
  records, 7,394 / 57 / 34 with value 1 / 2 / 3, none with both, no assertion of `il_display`; the carry's table;
  Table O's rows for a literal, parentheses, `nullptr`, `__null`, strings, `{}` of a scalar, a class and an array, a
  member left out, `T{}`, `T()`, a braced list, the enumerator rows, the long list; M6 for strings (question 2012);
  the `sizeof`/`alignof` trapped parenthesis not checked again.
- Contradicted [run]: "M9 compares at every ... bound" (N2, F2); "M5's list is closed" (`__generic`, F2); Table O's
  "the use of an enumerator as an operand ... as the definition" as a sound row (F3); Table O's last row (F1).
- Not re-run: T-V's second pass (17,344 runs), the fork's ten tests and their recordings, `m9-bites` (read only), the
  six suites. Not read line by line: the 995 lines of the compiler's copy list (I searched the in-place writes myself:
  `integer_value`, `float_value`, a string's length, `type`, `expr`, the operand's kind and constant; nothing found).
- Not reached: modules and IL written and read back (M8); Microsoft, C++/CLI, UPC and fixed-point modes; C++26 pack
  indexing and reflection splices (`copy_operand` at `expr.c` 44917 and 56746 hand a pack element on; not on with
  `--c++20`); what cerastes does with each finding (half B's side: [inferred] from record 0084's C1 and C3).

## Addenda
- F3, where the expression goes [read]: besides `constant_is_shareable`, `cast_operand_full` (`exprutil.c` 10894) says
  "Ignore the expression attached to a named constant" and builds its cast over a node made from the operand, i.e. over
  the definition; so the front end takes for granted that an operand flagged `is_named_constant_definition` carries no
  expression worth keeping. `overload.c` 12826 is the idiom that `_Generic` lacks: where `s.K` records its selection as
  the backing expression it sets `is_named_constant_definition = FALSE` on the operand's constant. The same two lines at
  `expr.c` 20356-20358 (and at 19834 for `__generic`) are the fix; `constant_is_shareable` refusing a named constant
  with an expression is the net behind it.
- t36.cpp [run]: a class-type template argument has no field at its top in every form tried (`{ cp, 7 }`,
  `{ pa[COND], 8 }`, `Q{...}`, `{ P{12, 13}, 14 }`, `{ COND ? P{..} : P{..}, 19 }`, `{ { 20, 21 }, 22 }`, `pa[COND]`).
- Files: probes and listings S/auditor-m/t*.c, t*.cpp, *.il, *.full.il (completed listings, made with the analyst's
  `gdbcomplete.py` on the s3 front end through S/auditor-m/full.sh); tools S/auditor-m/{run.sh,full.sh,sum.py,vars.py,
  tree.py,bounds.py,gen7.py}. The key ones: t1 (F1), t20/t24/t25 (F2), t26/t27/t29/t30/t31/t33/t34/t35 (F3).
- Time: 04:26Z to 05:16Z of the 120 minutes; stopped because the three findings change what commit 2 and half B must
  do, and further forms of the same three kinds would add nothing.
