# M9 and M5: which edit each case catches (test-mutator-A2, 2026-12-27 ~04:00Z)

Builds (old computer, lane labels): **m85** = M5 on (field, sizeof/alignof/typeof paren fix, snapshot kw-snap-2 6903acd70c as
edg-backend-A2 names it); **m84off** = `forget_constant_origin` compiled out (`-DCONSTANT_ORIGIN_M5_OFF`; M5's
operand-level clears: E2, E4, E5/E6, E7, E8, E13, E16). m84off's source is older than m85's (no paren fix, fewer M4 clears).
The IL-node clears (E1, E9, E11, E12, E17, E18, E19, E22, E23) are direct assignments and stay **on** in m84off: a case that
rests on one of them is NOT shown to bite here. Stock = the lane's `cpfe` (two position coordinates:
FULLY_RESOLVED_MACRO_POSITIONS is off); cerastes-fe = cerastes's configuration (four). "in a macro" = the same template
argument written as one object-like macro's text (table.py). `-` = no field (the case passes), KEPT = the field is shown.

## The cases that bite (fail on a build with M5's operand-level clears out, in the fork test's own configuration: stock)
| case (test) | edit that it catches [inferred from the form] |
|---|---|
| operand f11 `__extension__ 2012`; enum a21 `__extension__ V21` (value 3); zero-operand f6 | E16, `__extension__` |
| operand f19 `#define F (1 ? 2 : 3)`; f28 `LIMIT (L2050 ? L2050 : L2050)`; zero-operand f4, f10, f12 | E13, `do_question_operation` |
| zero-operand f2 `Z2(Z2{})`, f3 `static_cast` | E2, `type_change_constant_full` |
| zero-operand f7 `+long{}`; zero `+LL{}`, `+UL{}` | E4, end of `unary_operation` |
| zero-operand f8 `__real char{}` | E16, `__real` |

The paren fix (`set_trapped_paren_position`, expr.c, three sites: sizeof, alignof, typeof) is bitten by the birth test
(`sizeof((1054))`, `sizeof (((1058)))`, `alignof((1055))`, `__alignof__((1056))`, `__typeof__((1059))`) and the c test
(`sizeof((7121))`, `_Alignof`, `__alignof__`): all 5 + 3 fail on m84off's older source.

## Cases that no removed operand-level clear can make fail (noted, record 0084 "Shown to bite")
- cleared by something else even with M5 off (a new constant M3, M4, an IL-node clear, or M9's "nothing remembered"): the casts
  f02-f06, comma f09, `__imag` f27, builtins f12-f15 and zero-operand f9, f5 (comma of two zeros), `CHOOSE` f16, sizeof f17,
  constexpr f18, reads f20-f26, f11/c7/a24 named constants, all of list-operand, enum a11-a18 and a23, `T<V19>`, increment `B20`,
  zero `b2077`/`b2078`, the member's own initializer `O09`. M9 and these are not separated: it takes a build with M9 off too.
- the enum-truncated test (`decl_spec.c` direct clears, E19) and the long-list carry conditions (E3): not `forget_` sites.

## Which forms M9 alone clears
Shown by a column that is KEPT on stock (in a macro) and `-` on cerastes-fe or in plain text: f07, f08 (`?:`), f10 (`__real`),
f19 (`?:` in one macro, cerastes-fe tells its parts apart), enum a15 (`?:` of enumerators), a22 (`__real` of an enumerator).

## Against Table C and record 0084 (differences)
1. **`(ONE == DIFF ? TWO : ONE)` in one macro is NOT kept on m84off** (f16; the record: "kept in M9's run without M5: the limit
   is then on record"). Its computed condition clears it by another route. The limit is real with a literal condition:
   `(L2050 ? L2050 : L2050)` (f28) is KEPT on both configurations with M5 off, `-` with M5 on. Fail closed; rule text only.
2. Table C lists "a builtin that keeps its argument's range" as unseen by M9: f12-f15 show no field on m84off (the builtin's
   result is a new constant in all the cases tried). Fail closed.
3. As the record says: `__extension__` is kept (M9 blind); value 2 is kept wherever M9 alone would guard (M9 is not behind
   value 2); a one-place macro form is kept (f28).
4. The fork tests run on the stock front end, where nothing inside one macro invocation is told apart by M9 (a configuration
   fact, not a fault): f19 and every "in a macro" KEPT row rest on M5 alone there.

## The whole table
| test | case | M5 on, stock (m85) | M5 off, stock | M5 off, cerastes-fe | M5 off, stock, in a macro | M5 off, cerastes-fe, in a macro |
|---|---|---|---|---|---|---|
| operand | `A<+2002> f01;                     // unary plus` | - | - | - | - | - |
| operand | `A<(int)2003> f02;                 // a cast, to the same type too` | - | - | - | - | - |
| operand | `A<static_cast<int>(2004)> f03;    // static_cast` | - | - | - | - | - |
| operand | `A<int(2005)> f04;                 // a functional cast` | - | - | - | - | - |
| operand | `A<int{2006}> f05;                 // a braced functional cast with an operand` | - | - | - | - | - |
| operand | `A<(long)2007> f06;                // a cast that converts` | - | - | - | - | - |
| operand | `A<true ? 2008 : 0> f07;           // the conditional operator` | - | - | - | KEPT | - |
| operand | `A<false ? 0 : 2009> f08;` | - | - | - | KEPT | - |
| operand | `A<(0, 2010)> f09;                 // the comma operator` | - | - | - | - | - |
| operand | `A<__real 2011> f10;               // __real` | - | - | - | KEPT | - |
| operand | `A<__imag 2017LL> f27;             // __imag` | - | - | - | - | - |
| operand | `A<__extension__ 2012> f11;        // __extension__` | - | KEPT | KEPT | KEPT | KEPT |
| operand | `A<__builtin_expect(2013L, 0L)> f12; // a builtin that returns an argument` | - | - | - | - | - |
| operand | `A<__builtin_abs(2014)> f13;` | - | - | - | - | - |
| operand | `A<__builtin_fabs(2015.0)> f14;` | - | - | - | - | - |
| operand | `A<__builtin_ceil(2016.0)> f15;` | - | - | - | - | - |
| operand | `A<CHOOSE> f16;` | - | - | - | - | - |
| operand | `A<F> f19;` | - | KEPT | - | KEPT | - |
| operand | `A<LIMIT> f28;` | - | KEPT | KEPT | KEPT | KEPT |
| operand | `A<sizeof(char[2034])> f17;        // a fold: not vouched for` | - | - | - | - | - |
| operand | `A<cf()> f18;                      // a constexpr function's result` | - | - | - | - | - |
| operand | `A<n> f20;                       // a named constant` | - | - | - | - | - |
| operand | `A<arr[0]> f21;                  // an element` | - | - | - | - | - |
| operand | `A<str[1]> f22;                  // a character of a string` | - | - | - | - | - |
| operand | `A<mm.m> f23;                    // a member` | - | - | - | - | - |
| operand | `A<*arr2> f24;                   // *p` | - | - | - | - | - |
| operand | `A<st.E> f25;                    // a member selection of an enumerator` | - | - | - | - | - |
| operand | `A<st.s> f26;                    // and of a static member` | - | - | - | - | - |
| zero-operand | `A<Z2(Z2{})> f2;                      // a functional cast` | - | KEPT | KEPT | KEPT | KEPT |
| zero-operand | `A<static_cast<Z3>(Z3{})> f3;         // static_cast` | - | KEPT | KEPT | KEPT | KEPT |
| zero-operand | `A<true ? Z4{} : Z4{}> f4;            // the conditional operator` | - | KEPT | KEPT | KEPT | KEPT |
| zero-operand | `A<(0, Z5{})> f5;                     // the comma operator` | - | - | - | - | - |
| zero-operand | `A<__extension__ Z6{}> f6;            // __extension__` | - | KEPT | KEPT | KEPT | KEPT |
| zero-operand | `A<+long{}> f7;                       // unary plus` | - | KEPT | KEPT | KEPT | KEPT |
| zero-operand | `A<__real char{}> f8;                 // __real` | - | KEPT | KEPT | KEPT | KEPT |
| zero-operand | `A<__builtin_fabsf(float{})> f9;      // a builtin that returns an argument` | - | - | - | - | - |
| zero-operand | `A<COND ? unsigned{} : 1u> f10;       // and a named condition` | - | KEPT | KEPT | KEPT | KEPT |
| zero-operand | `S<COND ? int{} : 1> f12;             // and a parameter of another template` | - | KEPT | KEPT | KEPT | KEPT |
| zero-operand | `A<k> f11;                          // a named constant` | - | - | - | - | - |
| list-operand | `C0<{2101, 2102}> c0;                // a braced list as the argument` | - | - | - | - | - |
| list-operand | `C<B9{2119, 2120}> c9;               // a temporary of a written list as the argument` | - | - | - | - | - |
| list-operand | `C<true ? B1{2103, 2104} : B1{1, 2}> c1; // the conditional operator` | - | - | - | - | - |
| list-operand | `C<(0, B2{2105, 2106})> c2;          // the comma operator` | - | - | - | - | - |
| list-operand | `C<(B3)B3{2107, 2108}> c3;           // a cast` | - | - | - | - | - |
| list-operand | `C<static_cast<B4>(B4{2109, 2110})> c4;` | - | - | - | - | - |
| list-operand | `C<__extension__ B5{2111, 2112}> c5; // __extension__` | - | - | - | - | - |
| list-operand | `C<arr[sizeof(int) == 4].s> c6;    // a member of an element, arr[COND].s` | - | - | - | - | - |
| list-operand | `C<k> c7;                          // a named constant` | - | - | - | - | - |
| enum | `E01 v01 = V01;          // a whole initializer` | - | - | - | - | - |
| enum | `A<+V11> a11;              // unary plus` | - | - | - | - | - |
| enum | `A<(int)V12> a12;          // a cast` | - | - | - | - | - |
| enum | `A<(E13)V13> a13;          // to the same type` | - | - | - | - | - |
| enum | `A<static_cast<E14>(V14)> a14;` | - | - | - | - | - |
| enum | `A<true ? V15 : W15> a15;  // the conditional operator` | - | - | - | KEPT | - |
| enum | `A<(0, V16)> a16;          // the comma operator` | - | - | - | - | - |
| enum | `A<V17 + 0> a17;           // a computed value` | - | - | - | - | - |
| enum | `A<__extension__ V21> a21;  // __extension__` | - | KEPT | KEPT | KEPT | KEPT |
| enum | `A<__real V22> a22;         // __real` | - | - | - | KEPT | - |
| enum | `A<__builtin_expect(V23, 0)> a23; // a builtin that returns an argument` | - | - | - | - | - |
| enum | `Lg<V18> a18;              // converted: no literal is carried` | - | - | - | - | - |
| enum | `T<V19> t19;               // T's own argument is the name as written` | - | - | - | - | - |
| enum | `A<k> a24;               // the value of a named constant` | - | - | - | - | - |
| enum | `enum E20 { A20 = 1500 + 1525, B20 };` | - | - | - | - | - |
| zero | `O09 q = {.b = 1109};   // a member's own initializer, folded to 0: not the front end's zero` | - | - | - | - | - |
| zero | `constexpr const char *file = __builtin_FILE();` | - | - | - | - | - |
| zero | `B<+LL{}> second;         // a computed one` | - | KEPT | KEPT | KEPT | KEPT |
| zero | `B<+UL{}> third;          // the other order` | - | KEPT | KEPT | KEPT | KEPT |
| zero | `B<+2077> b2077;` | - | - | - | - | - |
| zero | `B<+2078> b2078;          // the other order` | - | - | - | - | - |
