# Re-read M2 (Opus), session a1: the amend 789b19d6a7..e22b6a13d3 and bug 0044 (c614f4d7a4), as merged in kw-snap-4 = 5c4f87e028

05:39Z to 05:52Z of a 45-minute box. Probes, listings, tools: S/auditor-m2/ (d.py = compact dump by source line; full.sh =
listing completed under gdb by m-a4's own cerastes-fe, copied as cerastes-fe-ma4; ma4 sources read from 5c4f87e028).

## Verdict: approve. No blocking finding.
F3 is closed, F2 is closed for every arm that is a constant operand, N1 to N5 are answered. Two should-fix items belong in the
amend that is still open for its recordings (S1, S2); S1's other half needs a home in half B.

## Should fix
- **S1. `__generic` still hands on arms that are not constant operands, with their marks, and leaves no trace** [run p1.c, p9.c, --c23, m-a4].
  `expr.c` 19838 clears only `if (is_constant_operand(result))`, after `do_operand_transformations` has decayed a string:
  `const char *p = __generic(1.0,,, "ghi", "jk", "l",,,);` -> address, expression `array_to_pointer({cno_literal "ghi"})`;
  `use(__generic(1.0f,,, "u1", "u2", "u3",,,))` -> the same with "u2";
  `n + __generic(1.0,,, (int){8201}, 1, 2,,,)` -> `enk_temp_init({cno_literal 8201})`; with `(int){}` -> `{cno_empty_initializer 0}`;
  `struct P v = __generic(1.0,,, ((struct P){1,2}), ...)` -> `enk_temp_init({cno_literal [1 2]})`; `__generic(1.0,,, n, a1[0], a2[0],,,)` -> the variable `n`.
  C1 accepts each, though the arm was picked. No wrong binary exists: gcc and clang-21 reject the keyword [run q1.c], which is why
  this is not blocking. The field cannot close it. Either the fork does not enter the keyword in our configuration (`fe_init.c` 1006-1009,
  entered in every C99-or-later mode) or cerastes refuses the token; nothing in W/src, include or tests names it today [run grep]. Record 0084 D's last
  sentence ("does the same and clears the field") is true of constant operands only.
- **S2. Rules of the amend without a test** [run git grep over tests/tests at 5c4f87e028]: no fork test contains `__generic` (F2, a form of M5's list);
  none has a string literal operator (the new mark; GH-constant-origin-birth has only `12_w`); none has a form for the N2 sites. The record
  promises a test for each form of Table C. t20.c, t24.c and p5.cpp lines 32 to 44 are ready-made. The two string-pool tests have no recordings yet (known to the lane).

## Notes
- N-a. [run p5.cpp 23] One site still pools the lexer's string without a value: the argument of a literal operator *template* with a class-type
  parameter (`expr.c` 45049-45050, `tap->variant.constant->expr = make_node_from_operand(&arg_op)`). `S a = "x21"; int v = "x21"_t;` -> the literal
  "x21" shows no field. Fail closed (every "x21" of the file is refused); mark it or do not share it.
- N-b. [run p4.c, p4.cpp, t9 c21/c22, t11b w03] An aggregate operand never remembers a range, so M9's comparison at the class sites (`overload.c` 24360, 29492;
  `exprutil.c` 20515, 21515; `expr.c` 58027) can only clear. New refusals: `P s1 = (P){11, 12};`, `Q s2 = {(P){13, 14}, 15};` at file scope in C++, and the
  nested form at file scope in C. Block scope and `P{..}` everywhere keep value 1 (p3.cpp, 32 forms, no difference to kw-snap-3). The repository has static
  compound literals only in reject tests [run grep]. Say it in M9 or Table O.
- N-c. [run p11.c q1, q2, q4; older than the amend] M5's "where M4 or M5 clears a container, it clears its members too" does not hold for shallow copies:
  `struct Q q1 = { __builtin_choose_expr(sizeof(long) == 8, (struct P){8, 9}, (struct P){10, 11}), 12 };` -> container without a field, with its
  expression, members {cno_literal 8} {cno_literal 9}; `_Generic` the same. Safe only if a reader that takes a folded member has
  also had the container's expression judged. Half B must not read C1 (e)'s last sentence as "the member alone is enough".
- N-d. [run t30 b08, p2 line 31, p13] `__real__ B` is still B's definition, in bounds and expressions. Harmless (it cannot choose), but
  `src/pending_changes/gh-enumerator-kept-expression.txt` says `__real__` now keeps its expression: wrong, correct the note. `__real__` over a selection keeps the selection.
- N-e. [read] The `?:` of the old substitution path (`il.c` 21812) clears the origin on a copy but not `is_named_constant_definition`, and does nothing for an arm
  whose origin is already 0 (an enumerator without `=`): D asks for both. Not reached: p7.cpp, 20 dependent selections, with and without `--no_c++11_sfinae`, all keep `question`.
- N-f. [read] `template_arg_operand_constant` (`il.c` 17627) has one caller, the printer `il_to_str.c` 547: the comparison there guards nothing in the IL.

## The questions
1. **F3 / D: yes** [run t26, t27, t29, t30, t31, t33 (t34 = t33 with a main), t25b, p2, p7, p11, p13, p14]. `_Generic`, `?:`, GNU `?:`, comma, unary plus, casts, `__builtin_choose_expr`, statement
   expressions, constexpr calls, member selections keep their node over an enumerator in: expressions, arguments, subscripts, returns, `case`, initializers, lists,
   enumerators, bit-field widths, bounds (file, block, static local, typedef, member, parameter, pointer to array, `sizeof` type, compound literal, `new`), in instances of
   templates, C23 and C++20, nested, parenthesized, under `__extension__`, `__real__`, comma, cast; for enumerators with and without `=`. In a block-scope bound whose selection names a local
   variable the constant has only the scope's reference (p11 w1, p2 lines 61, 69), name kept, no definition flag.
   *Readers of the flag* [read; the two generators' printers only where they test it]: `constant_is_shareable` (with `declarator.c` 5222 behind it), `cast_operand_full` 10887, `is_enumerator_definition`, `is_enum_constant`, the orphan list, `unwrap_if_tpck_expression`,
   the printers. None hands out the symbol's constant for a constant with an expression of its own. Of the sites that write a constant's `expr` [read, the folded builtins of folding.c by sample], those that can hold an enumerator's copy clear the flag; the rest build a new constant or go through `alloc_unshared_constant`, which clears it.
   *Ordinary uses* unchanged: Audit M's 43 probe files on kw-snap-3 and m-a4 (5 of them do not compile on either: t7, t7b, t11, t21, t25.cpp), plain listings, and the six files with bounds (t24, t25, t25b, t26, t27, t30) in completed listings: apart from N-b only selections, `__extension__` and the comma differ; `case B:`, `int a[B]`, `n + B`, `(B)` = the definition, whole initializers = value 3.
   *`(B)`*: `expr.c` 30762, only with `PARENS_IN_IL`, i.e. cpfe-cp; ours has 0 [run --dump_configuration]. There it printed `int a1[B]`, `E x = B`, `n + (B)`, now `int a1[(B)]`, `E x = (B)`, `n + ((B))` [run p8.cpp on up and m-a4].
   0044's two tests [run on `up` and `m-a4`]: the generated text holds the expected lines on m-a4 and lacks them on upstream (compared by eye, not by the suite's runner).
2. **F2: yes for constant operands** [run t20, t24, t25, p1, p9]: literal, enumerator, `(int){}`, floating, `nullptr`, in an initializer, list, enumerator, bit-field, `case`, argument, every C bound: no field, no definition. Not for the arms of S1.
3. **N2: yes** [read by search]: every `copy_constant` / `alloc_*` of an operand's constant; the 45 pointers taken to one, by a script for what each feeds and by reading where it feeds the IL. Compared: `expr.c` 21672, 49044, 54697, 57684, 58027, 58370; `exprutil.c` 6224, 6994, 7012, 20515, 21515;
   `overload.c` 24360, 29492; `il.c` 17642; `decl_inits.c` 1824. `cast_operand_full` has M5's carry. Not compared and rightly so: `expr.c` 53134 (interpreter's result), `overload.c` 5771/5809 (values for `enable_if`). Microsoft only: `decl_inits.c` 2507 explodes a string.
   Still marked [run p9, p10, t25b, t16]: `int a[SZ]`, `[(8104)]`, `['a']`, `[8103u]`; `new int[61]`, `[(62)]`; `D1<int, 1001>`, `D1<long, 1002>`, `D2<(1102)>`, `D2<B>`, `D2<nullptr>`, a pack's elements.
4. **The marks (A1): sound** [run p5.cpp]: value 1 only on the string, never on its address, the length, or the argument of `38_i`, `'c'_c`, `40.5_f`, `361_r`; `"x31" "y31"_s`, `"x" "32"_s`, `L""`, `u8""`, `R"()"`, `""` hold the joined text.
   Not shared: `static_assert`, deprecated, nodiscard, unavailable, warning, error, section, alias, visibility, target, annotate, abi_tag, no_sanitize, diagnose_if, enable_if, tls_model, availability; asm labels, asm text and constraints, `extern "C"` never took a mark. One site left: N-a.
   The message stays in the assertion's region [run p12.cpp: local classes, lambdas, instances]; redeclarations with equal attribute strings give no new diagnostic [run p6.cpp].
5. **A value where none belongs: none found** [run]: M4 holds on the 4,508 constant records of my listings (2,345 / 27 / 17 with value 1 / 2 / 3, none with an expression or a reference; no definition holds 2 or 3).

## Not reached
T-V and the six suites; the M5-less build (M9's bite) at the new sites; Microsoft mode (`ms_attrib.c` read only), modules, C++23/26; what cerastes does with each finding (half B). The merges after 5c4f87e028 (0036 to 0039, 0045) were not read.
