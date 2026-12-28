# T-O: who makes each constant, which value of the field it gets, which clause of C1 it meets (il-analyst, A0)

Front end 9a224d16f2 (the pin). Sites marked [run] were seen in a gdb backtrace of the pin's `cerastes-fe` on a probe
(`S/il-analyst/tools/bt.sh`, probes in `S/tables/to/` and `S/tables/to/micro/`); [read] were read in the source only.
Field values: 0 not vouched for, 1 a literal, 2 a zero of the front end's own, 3 an address as written (plan §2).
"Held" = a verified or `error` test holds it (T-V first pass, `S/tables/tv1.md`).

## Findings that need the orchestrator (a change of rule text; each is a STOP if §2 goes in as it is)

Counsel read the (g) conditions (`S/counsel-report-il-analyst-1.md`); its wordings are used below. **First, a
candidate wrong verification (O1), NOT run by anybody** (no prover in half A): `sizeof(decltype(__PRETTY_FUNCTION__))`
appears to pass the encoder (E 18766 to 18777, 1380 to 1383) while the count is the front end's own (18 for
`unsigned long f()`; g++ 16 differs: `S/tables/to/micro/pf.cpp`). Needed: `cerastes verify` of
`unsigned long f() CERASTES_ENSURES(r, r == 18) { return sizeof(decltype(__PRETTY_FUNCTION__)); }`.

Two further points of counsel's on the rule text, found by reading, no program known:
- **O2, C1 (a) and (e)** "covers its members" is safe only for a reader that reads the list behind the expression.
  `unfold_aggregate` (E 45177) does that only for an `enk_initializer` over a list; for `c ? S{1} : S{2}` it returns the
  FOLDED list, read under `FrontEndsOwn`. A member taken from a folded list must meet C1 itself.
- **O3, M4 and M5:** a site that clears the field of a container must clear its members' too, or (e) passes a copied or
  selected `S{1, 2}` that lost its expression.

A row below meets no clause of C1 as written, and verified tests hold it:

**F6 comes first: it is the widest.** 20 `verified` test files (42 files in all) hold it.

| # | What | Held by | What I would do (a (g) row or a wording; counsel's reading: `S/counsel-report-il-analyst-1.md`) |
|---|---|---|---|
| F6 | **A use of an enumerator that is a whole initializer, element or `case` label, with no conversion** (`enum E y = A;`, `enum color a[2] = {RED, BLUE};`, `case U0:`): a copy of the enumerator's constant that keeps only its NAME: no expression (`make_sym_constant_operand` sets `constant.expr = NULL`, `exprutil.c` 8715 to 8726), no conversion, field 0 by M5 ("the value of an enumerator"). No clause of C1 holds: it is no literal (b) and no definition (d) | rows R-NAMEUSE: 84 constants, 42 files, 20 of them `verified` | the fork keeps at that site what a converted use already keeps: an expression, an `enk_constant` node of the enumerator itself, so that (a) applies and cerastes judges the definition through C1. A rule change for §2 (M5 and a K-like item) and a test. NOT a (g) row by name and value: a computed constant that lost its expression and equals an enumerator would pass |
| F1 | **Function-name strings** (`__func__`, `__PRETTY_FUNCTION__`; every `assert()` in a verified function has one): a `ck_string`, literal kind "not a literal", no expression, no position, not made at a literal scanner site | rows R-FNAME | (g), **C3 only** (the last gate passes over it; no reader accepts by it): the string is computed. (g) condition 1 |
| F2 | **String literals that are not expressions** (`static_assert`'s message, an attribute's string argument): made by the lexer's conversion (`decls.c` 15767, `attribute.c` 2805), so M2's sites do not mark them | rows R-SAMSG, R-ATTRSTR | C3 does not walk, BY HOLDER: `a_static_assertion`'s `error_string`, and constant arguments of the allow-listed attributes (E 66 to 76). `static_assert` conditions and cerastes attributes' arguments stay in. (Marking the two sites would contradict M2: a message is not an expression.) |
| F3 | **Run-time elements, designators, repeats** (`ck_dynamic_init`, `ck_designator`, `ck_init_repeat`): no value of their own, no field | R-DYN, R-DESIG, R-REPEAT | (g) rows below |
| F5 (not a stop: no test holds it) | **An enumerator of an enum with a fixed underlying type whose literal is converted** (`enum F : unsigned { A = 1 }`, `enum class G : unsigned char { R = 1 }`): ordinary C++ and C23, which the rule as written would newly refuse | R-ENUMCONV | M1/M5 carry value 1 through `check_enum_value_for_fixed_underlying_type` (`decl_spec.c` 5676) when the operand is a marked literal and the value is unchanged, as the plan's carry in `cast_operand_full` does; with a test |
| F4 | **The end pointer of a range-based `for` over an array** (`a + N`, N the array's count, made by the front end): a bare, positionless, nonzero `ck_integer` | 2 tests (R-RFOR) | (g), C3 only, condition 5 (the encoder refuses every range `for` it reads, E 49079, so deriving the count has no reader today) |

## The rows

Columns: making function (file:line at 9a224d16f2) | one literal token? | field (and where it must be set) | C1 clause |
held.

| Row | Written form | Made by | One token | Field, set at | C1 | Held |
|---|---|---|---|---|---|---|
| R-LIT | `10`, `0x1F`, `'a'`, `true`, `10` with a suffix | `scan_expr_full` `expr.c` 45964 (`make_constant_operand`) [run] | yes | 1 at 45964 | (b) | yes |
| R-LIT-float | `1.5f` | `scan_expr_full` `expr.c` 45873 [read] | yes | 1 at 45873 | (b) | no [run: no `ck_float` in T-V] |
| R-MACLIT | `INT8_MAX`, `__INT_MAX__`, `__LINE__`, a macro of the program or of a system header | the macro is expanded before the scanner: `expr.c` 45964 [run: `cons.py` o1.cpp 43 to 46] | yes (the token of the expansion) | 1 at 45964 | (b) | yes |
| R-PAREN | `(5)`, `(16)` from a macro | the parenthesis scanner in `scan_cast_or_expr`, `expr.c` near 30729: no expression (`PARENS_IN_IL` FALSE), the constant keeps the token's and the range widens [run: the constant of `(5)` has no `expr`; read] | parentheses only (M1) | 1 carried; M9 compares BEFORE this scanner widens | (b) | yes |
| R-CASE | a `case` label | scanned as R-LIT; `expr.c` 58324 stamps the operand's range on it [read] | yes | 1 (M9 before the stamp) | (b); `case 'b'` over an `int` is a cast with an expression: (a) | yes |
| R-BOUND | a literal array bound, bit-field width, `alignas` argument | scanned as R-LIT (`array_declarator` / attribute argument [run: attr.cpp]) | yes | 1 | (b); C4's list | yes |
| R-NULL | `__null`, `NULL` in C++ | `expr.c` 45917 `make_zero_operand` [run] | yes (a keyword) | 1 at 45917, AFTER `make_zero_operand` (its `type_change_constant` starts at `clear_constant`) | (b); `null_keyword` | yes |
| R-NULLPTR | `nullptr` | `expr.c` 45937 `make_zero_operand` [run] | yes | 1 at 45937, after the call | (b) | yes |
| R-STR | `"abc"`, `"ab" "cd"`, `__FILE__`, `#x` | `scan_expr_full` `expr.c` 45893; concatenation `concat_string_literals` `literals.c` 2568 [run] | yes / the joined tokens M1 names | 1 at 45893 (the constant after concatenation) | (b) | yes |
| R-STR-array | `char s[] = "abc"`, `char s[8] = "abc"` | as R-STR, then `decl_inits.c` about 185 to 199 changes the constant's type in place and sets the partial flags [read] | yes | 1, not cleared by that adjustment (no `copy_constant` from an expression) | (b) | yes |
| R-VALINIT | `int z {};`, `= {}` of a scalar (C23 and C++), `{}` of a member inside a braced list | `value_initialization` `overload.c` 26714 then `make_value_initialized_constant` `il.c` 10568, `make_zero_of_proper_type` 10582 [run] | no token | 2, set in `value_initialization` AFTER the call (the zero is converted: a pointer's `{}` is a converted constant) | (c) | yes |
| R-VALCAST | `int{}`, `E{}`, `P{}` (braced functional cast) | `scan_braced_init_list_cast` `expr.c` 30863 calls `value_initialization` `overload.c` 26714, then the result carries `explicit_cast_applied` [run] | no token | **2 must SURVIVE this cast**: the value initialization is not a copy of an operand, so M5's "a cast" must not clear it here (T-C must list the site as "keeps") | (c) | **yes** (`constant_front_end_made_values.cpp`): a stop if T-C clears it |
| R-VALINIT-T() | `int()`, `T()` | `scan_functional_notation_type_conversion` `expr.c` 31674: an expression is kept [run: o1.cpp 16] | no | 0 | (a) | yes |
| R-VALAGG | `{}` of a class or array (`S s = {};`, `int a[3] = {};`) | `aggr_init_class` `decl_inits.c` 3803, `aggr_init_array` 2358, `make_value_initialized_constant` `il.c` 10592 [run] | no | 2 on the aggregate, at those sites when the list is empty | (g) condition 6 | yes |
| R-OMITTED | a member or element with no initializer of its own, when a later member has one | `aggr_init_class_remainder_if_needed` `decl_inits.c` 3015 (`make_zero_of_proper_type`; flag `implicit_aggr_element` set at 3031) [run] | no | 2 at 3015, NOT by the flag (3031 also marks a member's own initializer) | (c) | yes |
| R-OMITTED-plain | `P p = {7};` with no member initializer anywhere | no constant at all for the rest [run] | n/a | n/a | (e) | yes |
| R-MEMINIT | a member with a default member initializer, used | `aggr_init_constant_from_field_initializer` `decl_inits.c` 1586, the interpreter [run]: the element keeps an expression | n/a | 0 | (a) when recorded; a dropped one is refused (K keeps what 20f4cc541d dropped) | yes |
| R-MAINRET | the `return` added to `main` (also `return;` in `main`) | `check_void_return_okay` `statements.c` 8293 [run] | no | 2 at 8294 | (c) | yes |
| R-TEMP | elements of a temporary `S{1, 2}`, of `P{21, 22}` as an argument | literals, scanned as R-LIT; the aggregate has `explicit_cast_applied` [run] | yes | 1 | (e) with (b) | yes |
| R-AGG | any braced list | the aggregate constant of `decl_inits.c` | n/a | n/a | (e), or (a) as a whole | yes |
| R-FOLDELEM | the elements of an aggregate that the front end folded (`(struct S){.x = 8, .y = 9}` in C++, a `constexpr` member read) | the interpreter: no expression, no position, COMPUTED | no | 0 | covered by the (a) of their container (e's parenthesis): every one in the 9 test files has one [run: `elemcover.py`]. Half B: cerastes must then read the container's EXPRESSION, never these elements | yes |
| R-DYN | a run-time element `{x, k}` | `alloc_constant(ck_dynamic_init)` `decl_inits.c` 1045, 1508, 1630 [read] | n/a | 0 | **(g)**: its `dynamic_init` is `dik_expression` or `dik_constant`; what it holds is judged as an expression or as a constant | yes |
| R-DESIG | `[2] = 5`, `.b = 2` | `decl_inits.c` 1690, 2953 and the designator scanner [read] | n/a | 0 | **(g)**: a designator is part of its container and holds no value; its index is a plain number (T-N: every array designator is refused) | yes |
| R-REPEAT | the implicit rest of an array of a class | `aggr_init_array_remainder_if_needed` `decl_inits.c` 2065 [read] | n/a | 0 | **(g)**: meets when its `constant` meets C1 | (not in T-V) |
| R-ADDR | `&x`, the decay of a named array or function, `&a[2]`, `a + 2` | `scan_ampersand_operator` `expr.c` 13429 and the static initializer's interpreter copy [run] | n/a | 3 where a `&name` / decay is written (offset zero), cleared by M5 | (a): **every address constant in the tests has an expression**; no bare one is held (only the targets of `__FILE__`-like strings) | no bare one |
| R-ADDR-long | an element under a conversion of a braced list over 1000 elements (static) | `exprutil.c` 10733 keeps `orig_type` only [read] | no | 0, or the carry the plan names for `cast_operand_full` | (b) with the carry, else refused (M8, long lists) | no |
| R-PTM | `&U::n`, `&P::g` | `scan_ampersand_operator` `expr.c` 13666 [read]; bare and positioned in the probe | name, not a token | 0 | refused (M7, pointers to members) | no |
| R-ENUMEXPL | `A = 2`, `A = 'y'` in an `enum : char` | `scan_enumerator_list` `decl_spec.c` about 5764 (`scan_fs_integral_constant_expression`), copied at 6198 [read] | yes, same type | 1 carried from 45964 by the copy | (b) | yes |
| R-ENUMCONV | an explicit literal initializer of another type in an enum with a FIXED underlying type (`enum F : unsigned { A = 1 }`, `enum class G : unsigned char { R = 1 }`, `enum E : int { P = 'y' }`): converted | `check_enum_value_for_fixed_underlying_type` `decl_spec.c` 5676 `type_change_constant` [run]: a new constant, no `orig_type`, no expression, no end position | yes, converted | 0 under M1/M5 (no `orig_type` is recorded) | **refused: F5** | no [run: T-V has no enumerator with an initializer and without an end position] |
| R-ENUMPLAIN | the same literals in an enum WITHOUT a fixed type (`enum { TAB = '\t', U = 2u }`) | no conversion at the scan [run: en2.cpp] | yes | 1 carried (the type is set in place) | (b) | yes |
| R-ENUMEXPR | `B = A`, `C = (B)`, `G = -1`, `F = kk` | the same, with an expression [run: enumf.cpp] | no | 0 | (a) | yes |
| R-ENUMIMPL | an enumerator without `=` | `decl_spec.c` 6102 increments in place [read] | no | 0: M5 must clear it (the value starts as a copy of the previous one) | (d) | yes |
| R-ENUMUSE | a use of an enumerator as an OPERAND | the node of the IL refers to the enumerator constant itself [run: o2.cpp, enuse.cpp: operands of an operation; a converted use is a cast over it] | n/a | the definition's | the definition's (or (a) of the cast) | yes |
| R-NAMEUSE | a use of an enumerator as a whole initializer, element or `case` label without conversion | `make_sym_constant_operand` `exprutil.c` 8715 to 8726 [run: enuse.cpp, enuse.c; 9 hits of the line] | no | 0 (M5) | **none: F6** | **yes** |
| R-CONSTVAR | a use of `const int N = 3;` in a constant | `conv_glvalue_expr_to_prvalue` `exprutil.c` 23142 [read]; an expression is kept [run: o2.cpp 20] | no | 0 | (a) | yes |
| R-SIZEOF | `sizeof`, `alignof`, `offsetof`, `noexcept(e)`, a cast, a fold, `1 + 0` | folder or interpreter | no | 0 (M3) | (a) | yes |
| R-SACOND | a `static_assert` condition | scanner (literal: `expr.c` 45964) or folded with an expression [run] | yes / no | 1 / 0 | (b) / (a); C2's library exception | yes |
| R-SAMSG | a `static_assert` message | `static_assert_declaration` `decls.c` 15767, `alloc_shareable_constant` of the lexer's token [run] | yes | 0 under M2 | **F2** | yes |
| R-ATTRSTR | `[[deprecated("x")]]` | `scan_attr_string_arg` `attribute.c` 2805 [run] | yes | 0 under M2 | **F2** | yes (1 test) |
| R-FNAME | `__func__`, `__PRETTY_FUNCTION__`, `__FUNCTION__` | `make_function_name_operand` `expr.c` 43001 (the variable branch, `compiler_generated`) [run] | no (a keyword whose text the front end makes) | 0 | **F1**, (g) | yes |
| R-BFILE | `__builtin_FILE()` (C++ `assert`) | `do_constexpr_builtin_source_pos_func` `interpret.c` 13525 [read] | no | 0 | (g) condition 7: the target of an address constant that keeps an expression | yes: in all 35 runs each of the 48 address constants that name such a target has an expression [run: `targets.py`] |
| R-BLINE | `__builtin_LINE()` | the same | no | 0 | (a): the constant keeps the call | yes |
| R-RFOR | `for (int v : a)`: the end `a + N` | `check_range_based_for_array_case` `expr.c` 51657 to 51668 [run: rfor.cpp; read] | no | 0 | **F4** | yes (2 tests) |
| R-SYSNX | `noexcept(true)` in a system header's declarations | the scanner or a fold | | | not at a position of a verified file: C3 does not walk it | yes (held, not verified) |
| R-ORPHAN | constants of the file region that nothing holds (the C `_Static_assert(1, ..)` anchor of `CERASTES_LEMMA`) | scanner | yes | 1 | held by no entity: C3 does not reach them | yes (held, unread) |
| R-UDL | the operand of `12_w` | `make_implicit_operands_for_literal_operator_call` `expr.c` 45231 [run] | yes | 0 under M2 (fail closed) | refused (M8: user-defined literals; no test holds one) | no |
| R-EMBED-blob | `#embed` kept as one string | `make_string_constant_for_embed_expansion` `lexical.c` 11098 [run: embed.c: `ck_string`, not a literal, `embed_expansion`] | no | 0 | refused (M8, `#embed`) | no |
| R-EMBED-byte | `#embed` read as integer tokens | `lexical.c` 11213 then `expr.c` 45964 [read] | a token that the front end makes from the file | 1 (cold read's point): compilers read the same bytes | (b), or clear it at the site if the orchestrator wants the narrow reading | no |
| R-DEFARG | a class-valued default argument `D d = D()` used by a call | `fold_constexpr_ctor` and the argument's copy [run: defarg.cpp: a BARE `ck_aggregate` with a bare element 7, `is_result_of_constexpr_call`] | no | 0 | **refused** ((e) fails): a call that takes a defaulted class argument of a `constexpr` type | no |
| R-TMPL | a non-type template argument, a value of a template parameter | `exprutil.c` 8726 and the template argument paths (no expression outside a template) | | 0 / 1 for one token | templates are refused by cerastes; a template argument of a named type is judged by C3 | |

## The `ck_*` kinds the encoder reads

`ck_integer`, `ck_float`: R-LIT and kin. `ck_string`: R-STR, R-FNAME, R-SAMSG, R-ATTRSTR, R-BFILE, R-EMBED.
`ck_address`: R-ADDR. `ck_aggregate`, `ck_init_repeat`, `ck_designator`, `ck_dynamic_init`: R-AGG, R-REPEAT, R-DESIG,
R-DYN. `ck_ptr_to_member`: R-PTM. `ck_template_param`: a dependent constant; the template is refused. `ck_complex`,
`ck_imaginary`, `ck_label_difference`, `ck_void`: every use is a refused construct or a refused type [read E 11442,
22762]; no row (C1 refuses them, fail closed). No verified or `error` test holds one [run: T-V].

## Coverage

`S/tables/tv1.md` assigns every one of the constants of every verified and `error` test to one of the rows above
(`S/il-analyst/tools/torows.py`): none is left unassigned. Rows of T-V that are not forms a program writes: R-ORPHAN,
R-SYSNX, TMPL (prototype instantiations of templates, which cerastes does not verify).

## (g) conditions, stated (counsel's wordings)

"C3 only": the last gate passes over the constant; no reader accepts a value by this row.

1. **R-FNAME (C3 only):** the `initk_static` initializer of a variable that is `compiler_generated`, `sc_static`,
   `is_local_to_function`, nameless and not `is_compound_literal` (compound literals have all the others: `exprutil.c`
   23511 to 23545); a `ck_string` with no expression and no reference. The variable of `__PRETTY_FUNCTION__` shows
   exactly these fields [run: assert.cpp].
2. **R-DYN:** a `ck_dynamic_init` holds no value of its own; it is walked through by the kind of its `dynamic_init`
   (the kinds listed in the counsel report: what each holds meets C1), any other kind refused.
3. **R-DESIG:** a FIELD designator inside a container has no value. (An array designator is refused: T-N.)
4. **R-REPEAT:** a `ck_init_repeat` whose `constant` meets C1.
5. **R-RFOR (C3 only):** found by structure: a `stmk_range_based_for`, its `end` variable's initializer, the second
   operand of that `eok_padd`; it equals the `number_of_elements` of the range's array type, which is not a VLA.
6. **R-VALAGG, an empty aggregate:** NOT vacuously (counsel): the field says 2 on the aggregate itself. Makers that T-O
   names for that value: `aggr_init_class` `decl_inits.c` 3803 and `aggr_init_array` 2358 (a written `{}`: global,
   local, `new S{}` [run: empty.cpp, empty.c]); `aggr_init_class_remainder_if_needed` 2886 and 3013 (omitted base or
   member); `make_value_initialized_constant` `il.c` 10592 and 10599 (value initialization). Other makers of a
   `ck_aggregate` in the front end, not reached by a probe: `decl_inits.c` 1136, 1225, 1343, 1669, 1767, 2658, 5332,
   6979, 7242, 8908; `expr.c` 43618; `overload.c` 27053, 29338 [read: grep]; T-V's second pass lists any empty one left
   without value 2. The interpreter's empty aggregates stay 0 (refused).
7. **R-BFILE, an address target:** covered when the address constant meets (a); a reader of the target's bytes asks C1 of
   the target itself. Without an expression on the address, the target meets C1 itself.

**R-PTM** (`&U::n`, `&P::g`): counsel: refused (M7) unless a verified test holds it; T-V finds none [run].

## Not decided here
`sizeof(__PRETTY_FUNCTION__)`: the front end (and clang) give 18 for `unsigned long f()`, g++ 16 does not
(`S/tables/to/micro/pf.cpp` [run]: the front end accepts `static_assert(sizeof(__PRETTY_FUNCTION__) == 18)`, g++ 16
rejects it). It is a constant with an expression, so C1 (a) accepts it. Whether cerastes's `sizeof` arm accepts this
operand today was **not run** (no prover in half A): it needs one run in half B (a candidate wrong program).
