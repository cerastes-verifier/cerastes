# Counsel 2 to the orchestrator: M9, M5's additions, in-place changes, the edit list (2026-12-27)

**Proceed to the advisor after the changes. All five questions are answered; none goes to the owner. No path was found that verifies a wrong program if the wordings below are taken.**
By reading only (F/src at 9a224d16f2); I ran nothing. Correction to my report 1, Q5: your run shows `is_type: FALSE` for `sizeof "ab"` in a bound, so I read expr.c 15462 wrongly (there the region is the function's own); points 1 and 2 and the owner question fall.

## Q1. M9: (i), settled; fails closed. Five points the text needs
1. **Copy and clear do what the rule needs.** `copy_from` copies every byte before `variant` (exprutil.h 577), so the member must stand before that union. `clear_operand` must null it. `make_constant_operand` clears first, so every constant put into a new operand has none. `restore_operand_details` copies field by field: **do not add the member there** (it has over 70 callers, explicit casts and folded builtins among them).
2. **An ordinary program would be refused:** `cast_operand_full` rebuilds the operand (exprutil.c 10802) even for an *identical* type. `int x = 5;` or `enum E y = A;` then loses the mark wherever that function is called for the same type. *Say:* "`cast_operand_full` hands the remembered range on when the conversion is implicit and the field is still 1 or 3 after it."
3. **An enumerator's final range comes after `make_sym_constant_operand`:** `scan_identifier` sets it at expr.c 42064. For `E::A` the range at birth is one token's. *Say:* "for value 3 it is set at the end of `scan_identifier`, after the operand's position". A selection `s.A` (11813) never gets one and is refused: right.
4. **Null equals null.** An operand without a position would pass. *Say:* "survives only if a range is remembered (its `seq` is not 0) and equals ...".
5. **"A form that M5 forgot makes a new operand or widens the range" is not always true.** With `#define ONE 1`, `#define E (ONE == DIFF ? TWO : ONE)`: the first and last token are both `ONE`'s `1`, with the same four coordinates, and the result is that `1`. The ranges are equal, so M9 passes; only E13 stops it. The plan's version has the same blindness. *Say:* "it does not see a form whose first and last tokens come from the same macro's text; M5 is the rule, M9 a net." Tell Audit M.
- **Other losses, all refusals:** a compound literal of *static* storage (`static int q = (int){20};`, expr.c 30397 makes a new operand). No verified test has one by grep.
- **M5 forms that copy whole and do not widen:** `__extension__` (E16 must clear it; it gets an expression except in a template argument) and the automatic compound literal (kept by rule). **One sink more without a comparison:** expr.c 57925 (`whole_array_init_possible`, C: an array initialized from a compound literal). The braces' rule covers it; list it under "M9 does not see".
- *Not taken:* (ii) moves IL positions; (iii) loses the net for `?:`, the comma, `+`, `__real`.

## Q2. The additions and the braces: settled, yours is right; fails closed
- **Your four types:** a braced scalar goes through the same implicit conversion as an unbraced one. `(unsigned char){300}`, `(float){1}`, `(enum E){1}` (C) and `(const char*){"a"}` record a cast or a decay expression, so C1 (a) judges them. Only a long list keeps `orig_type` alone (`reduce_backing_expression_use`, set at decl_inits.c 4840), and there M5's conditions refuse 300 and 1.0. C++ rejects the narrowing.
- **A string in braces** may be cut to the array's length in place (decl_inits.c 218, C's dropped terminator). *Add to M1:* "or its first characters, where the array is shorter".
- `T{e}` with an element is an explicit cast and is cleared (E2). Keep the sentence "the braces of an initializer", not "braces".

## Q3. In-place changes: advice, one edit closes most of the class
**New edit E22: `set_constant_kind` (il_alloc.c 785) sets the field to 0.** It covers every converter and folder that writes a value through it (`trunc_and_set_integer` folding.c 375, `conv_integer_to_integer` 445, float and bool conversions 589, 815, 2338, the results at 3230 to 5991, the interpreter 36012 to 36620, `change_enum_constants_type` through 375, `explode_string_initializer` il.c 6458, 6603). Every birth sets the field after `clear_constant`, so none is lost.
**What it does not cover, with my verdict:**
| Site | Verdict |
|---|---|
| decl_spec.c 5643, 6102 (increment); 5662, 5666 (Microsoft) | E19 needed: they write the value directly |
| folding.c 11885 (`abs` negates in place), 11918 (`fabs`), 11965 ff. (`ceil`) | after `copy_constant`: E8 needed |
| folding.c 255 `implicit_or_explicit_cast` (type changed in place) | clear for implicit too: E7 without its condition; no carry goes to a pointer |
| folding.c 2435 (vector), exprutil.c 15258 (`-` for a warning), il_to_str.c 4338, 4357 | never reach a constant that is read |
| decl_inits.c 195, 218 (string's type and length) | keep (Q2) |
| decl_spec.c 5698, 6237 (an enumerator's type) | keep: value unchanged; the changed one goes through 375 |
| expr.c 17254, 60654; exprutil.c 18538, 22411; folding.c 8210 to 10849; il.c 10426 ff. | the constant was just cleared or allocated |
| lexical.c and literals.c on `const_for_curr_token` | never holds the field (E21) |
**C1 (b) needs a kind:** an exploded string would be an aggregate that still says "a literal". *Say:* "(b) it is a `ck_integer`, `ck_float` or `ck_string`, the field says ...".
**What I could not see:** writes through a pointer to the value (`fp_*(..., &x->variant.float_value)`: I read the list by name, not each caller), macros that expand to a write, template instantiation (templates.c, il.c copies: E17), lowering and the module reader. Audit M should take these.

## Q4. The edit list
- **E1 has a gap:** `var_constant_value_full` (exprutil.c, its copy step) and `prep_default_arg_expr` (expr.c 53285) set `expr` to NULL, copy, and put it back, so `copy_constant` sees no expression and hands the mark on. **Close it at the root, E23:** `move_local_constant_to_il`, `alloc_unshared_constant_full` and `alloc_shareable_constant` set 0 when the constant has an expression or a reference. Two sites attach an expression *after* the allocation and must clear it themselves: exprutil.c 23142 (in E12) and 23399 (C, a `const` variable's value; in no edit). *M4 then says:* "a constant of the IL never holds both an expression and a value of the field" (T-V's second pass checks it and shows a site that I missed). Keep E1.
- **E2:** I found no explicit cast that arrives as implicit; `dynamic_cast` yields no literal. Simpler and stricter: clear unless the cast is implicit *and* the types are identical; E3 alone sets 1 again.
- **E3 as tc.md writes it is the wrong direction:** it has no condition on the value, so `300` to `unsigned char` would be a marked 44. The briefing must carry M5's text: integer or character literal, integer type (no enumeration, no pointer), value equal before and after.
- **E4:** right. Both functions have one exit; no `return` or `goto` skips it (the error path runs to the end too). The static folders are called only from there; `do_padd` and `do_pdiff` are the exceptions, and E5 has them. The vector case calls `binary_operation` per element.
- **E11:** no caller compares the constant's address. With `copy_for_reuse` FALSE the result is read only, or copied at a site that clears (E9, E12) or records an expression (exprutil.c 23381 ff.). *Advice:* copy and clear only when `copy_for_reuse` is TRUE, and clear in folding.c 7618 and il.c 21829, which copy it. A copy on every call would leave orphans in the IL and move recordings.
- **E12:** right; clear on a copy. The recorded branch copies already (`alloc_unshared_constant`), so there only the field is written.

## Q5. What an implementer could build in the wrong direction
1. E3 without the value condition (Q4).
2. The field on `const_for_curr_token` (Table C has it); its copy in a token cache is the same trap.
3. **`#embed` bytes:** M2 excludes them, but at expr.c 45964 nothing tells such a token from a written number (lexical.c 11213). Either a flag there, or drop the exclusion: the byte is the file's and every compiler reads the same. Fail-closed default: the flag.
4. M6: compare the field for *every* kind, before the `switch` in `compare_constants`, under `strictly_identical`; inside the `ck_integer` arm strings would share a marked and an unmarked constant.
5. M9's comparison clears on the *copy* (exprutil.c 6905, 6132), never through `sym->variant.constant`: an enumerator operand resolves to its definition.

## Checked / Needs
Checked: the lines above, all direct writes of `integer_value`, `type` and `kind` by grep. From the tables, unverified: every [run], the four coordinates of joined strings.
Needs from T-V's second pass on commit 2: `int x = 5;`, `enum E y = E::A;`, `"a" "b"`, `static int q = (int){20};`, and a fork test for point 5 of Q1.
