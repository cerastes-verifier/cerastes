Everything below was read from source at 9a224d16f2; nothing was compiled or run. [R] = read, [I] = inferred. Paths are relative to `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork/src/`.

## Surprises

1. **`is_simple_zero` is not a mark that EDG keeps correct.** [R]
   - It survives `(int)0` (`folding.c:2299`), `+0` (`folding.c:3643`), `(1,0)` (`folding.c:6638`) and `c ? 0 : 1` (`exprutil.c:17342`), because each result starts as a copy.
   - No one notices, because both readers look at the token's constant: `class_decl.c:18258` and `expr.c:45968`.
   - The only later clear is for enumerators (`decl_spec.c:5768-5770`), whose value is then incremented in place.
2. **The expression is often dropped by a copy that keeps the flags.** A mark that sits beside an `expr` can therefore end up alone.
   - A use of an enumerator or a template parameter sets `expr = NULL` (`exprutil.c:8726`). [R]
   - `interpret_expr` on a constant node copies without `expr` (`interpret.c:37147`, `il.c:7084-7090`). [R]
   - `CMP ? 1 : 0` is a copy of the literal `1`. With a naive mark, its uses would pass as literals. [I]
3. **In cerastes's configuration, template arguments outside a template keep no expression at all.** `BACKING_EXPR_FOR_NONTYPE_TEMPL_ARG` is FALSE (`host_envir.h:1543`, `exprutil.h:1388-1397`). [R]
4. **Microsoft extensions are on in the Linux build.**
   - `cmake_defines.h:3923` sets 1 and `EdgFrontEnd.cmake` does not override it. macOS defaults to 0 (`defines_macosx.h:148`). [R]
   - The layout of `a_constant` therefore differs per platform. [I]
5. **Sharing does not lose a position.** Only constants without a position and without an expression are ever pooled (`il.c:9868`). [R]

## 1. Birth sites

All literal tokens fill the global `const_for_curr_token`.

| Token | Built at [R] |
|---|---|
| one-digit integer | `lexical.c:18130` |
| other integers, `_BitInt` | `literals.c:777`, `literals.c:417` |
| float, imaginary | `literals.c:1124`, `literals.c:1114` |
| character | `literals.c:2167` |
| string | `literals.c:2517` |
| string concatenation | `literals.c:2729` (`clear_constant` drops the position) |
| `true`, `false` | `lexical.c:13219` |
| `#embed` bytes | `lexical.c:11213` |
| `nullptr`, `__null` | not from the token: `make_zero_operand`, `expr.c:45937`, `expr.c:45917`; no position |
| undefined name in `#if` | `macro.c:2904`, flag at `lexical.c:18660` |

- **Positions:** start and end are set for every token at `lexical.c:18875` and `lexical.c:18889`. [R]
- **Into the IL:** the primary-expression scanner calls `make_constant_operand`, a struct copy (`expr.c:45873`, `45893`, `45964`). A user-defined literal passes the constant as a call argument (`expr.c:45231`). [R]
- **Predefined macros:** `__LINE__`, `__COUNTER__` and `__INCLUDE_LEVEL__` write digits into the replacement text (`macro.c:6835-6846`, `6960`, `6991`); `__cplusplus` is an ordinary macro (`macro.c:12571`). [R] All of them are then scanned as ordinary number tokens. [I]

## 2. Sharing

- **Functions:** `alloc_shareable_constant` (`il.c:9922`), `constant_is_shareable` (`il.c:9819`), key comparison `compare_constants` in its strict form (`il.c:8885`). [R]
- **Key for integers:** type by pointer, value, `non_arithmetic`, `nullptr_keyword`, `native_nullptr_keyword`, `null_keyword` (`il.c:9019-9025`). [R]
- **A new flag outside the key:** the first constant pooled would give its flag to all later ones. The flag must go into the strict comparison, for all kinds. The hash can stay. [I]
- **Constants pooled without a position:**
  - `nullptr` and `__null`
  - zeros the compiler makes itself
  - a cast of a constant node (`exprutil.c:10106`)
  - folded lvalue reads (`exprutil.c:22704-22991`)
  - concatenated strings [I]

## 3. Precedent flags and choke points

| Flag | Set at [R] | Through a fold |
|---|---|---|
| `non_arithmetic` | `lexical.c:13224`, `literals.c:423`, `literals.c:796`, bit operations `folding.c:3198-4340` | lost, unless the result is a copy |
| `null_keyword`, `nullptr_keyword` | `expr.c:45918`, `expr.c:45938` | same |
| `from_undefined_preproc_id` | `lexical.c:18660` | cleared on use (`expr.c:45962`) |
| `null_pointer_constant_ruled_out` | the three folder exits (`folding.c:3678`, `6697`, `2743-2777`), `exprutil.c:7662`, `interpret.c:36018`, `expr.c:35754`, `expr.c:54928`, `decls.c:7394` | the one flag set at every derivation |
| `is_result_of_constexpr_call` | `interpret.c:36002`, `interpret.c:36283`, `expr.c:30233`, `overload.c:26663`, `decl_inits.c:7259` | copied |
| `folded_statement_expression` | `expr.c:5445`, `expr.c:30229`; merged by hand at `exprutil.c:15849-15907`, `exprutil.c:16915`, `folding.c:2835` | merged |

`null_pointer_constant_ruled_out` cannot serve as the "computed" mark. It is also TRUE for `const int x = 55;` (`decls.c:7394`), and implicit casts leave it alone. [R]

**Copy sites** (`copy_constant`, plus the full-copy variants): folding 43+3, exprutil 10+4, expr 8+1, interpret 1+6, il 23+5. These counts include definitions and internals. [R]

**There is no single choke point.** `clear_constant` starts nearly every computed result (`folding.c:3605`, `6339`, `2258`; `interpret.c:35988`), so a literal mark is lost there without extra code. The exceptions are results that start as a copy of an operand:

- unary plus `folding.c:3643`; comma `folding.c:6638`; GNU min/max `folding.c:4266-4275` and `4835-4844`
- same-type cast `folding.c:2299`
- `?:` at `exprutil.c:17342`, `exprutil.c:22671` and, on template rescan, `il.c:21652-21660`
- builtins: `abs`, `fabs` and `ceil` copy the argument and may then change the value (`folding.c:11878-11965`)
- enumerators: increment and trim in place (`decl_spec.c:5643`, `5666`, `6102`)
- names: `exprutil.c:8726`; the value of a `const` variable, `exprutil.c:23142-23155`

**Which mark is reliable:** the literal mark. A forgotten birth site refuses, and only the copies above can go wrong. A "computed" mark is accepted wrongly at every forgotten fold. [I]

## 4. `end_position`

- **The comment in `il_def.h` is out of date.** `unshared_constant_from_operand` stamps the operand's start and end on every scalar initializer, folded or not (`overload.c:27423-27439`). `case` labels get the same (`expr.c:58324`). That is why a dropped initializer has both. [R]
- **It is not reliably null for a fold.** The copies in section 3 keep the literal's own positions. [R] In the other direction, a literal converted to another type loses them. [R]
- **Position plus text is not enough without a flag:**
  - `(55)` is stamped with the range of the parentheses. [I]
  - Concatenated strings and `nullptr` have no position. [R]
  - A macro name spans one token whatever it expands to, so the text would have to be followed through the macro tree. [I]
  - The token cache is not in the IL. [I]

## 5. What a cast or sign does

"Clears" assumes the clears listed in section 7.

| Written | Path | Mark | `expr` |
|---|---|---|---|
| `3u`, `'a'`, `true` | token | stays | none |
| `(1)` | `PARENS_IN_IL` is FALSE (`targ_def.h:4754`) | stays | none |
| `int x = 3;` | same type, implicit | must stay | none |
| `-1`, `1 + 0` | fold | lost | kept |
| `+1` | copy | survives unless cleared | kept |
| `(int)3` | copy at `folding.c:2299` | survives unless cleared | cast kept |
| `long x = 3;`, `char c = 65;`, `double d = 1;` | new constant (`folding.c:2258`) | lost | implicit cast over the marked `3`; `orig_type` set |
| the same, static, element of a braced list past 1000 elements | `exprutil.c:10733`, `expr.c:48085` | lost | **none**, only `orig_type` |
| `sizeof(int)` | an expression node, not a constant (`expr.c:14502`) | never | kept, or dropped at `interpret.c:36855` |
| enumerator `E` | copy, `expr` cleared (`exprutil.c:8726`) | inherited unless cleared | name reference |
| `N` from `const int N = 3;` | copy (`exprutil.c:23142`) | inherited unless cleared | the variable |
| `nullptr` | zero made by the compiler | not needed: `nullptr_keyword` | none |
| `T()` | `expr.c:31674-31683` | never | kept |
| `{}` | value initialization | never | none [I] |
| `f<3>` to an `int` parameter | same type | stays | none |
| `f<3>` to a `size_t` parameter (`std::array<int, 3>`) | conversion | lost | **none** |
| `f<-1>` | fold | lost | **none** |

The last two rows are everyday code. The mark needs one deliberate carry in `cast_operand_full` (`exprutil.c:10720-10745`): a marked operand, an implicit conversion, and no expression recorded. The reader then judges it by `orig_type`. `f<-1>` needs the kept expression instead. [I]

## 6. Layout and readers

- **Bits:** 34 used on Linux (31 one-bit flags plus `character_kind:3`), 31 with Microsoft off. [R, counted]
- **Room:** the run starts 8-aligned after a pointer, and `kind` (one byte) and an 8-aligned union follow. One more bit should change neither size nor offsets on Linux; with Microsoft off it makes exactly 32. [I]
- `cerastes` must still be rebuilt with the same headers.

| File | A new flag needs |
|---|---|
| `il_def.h`, `il_alloc.c:984`, `il_display.c:1358` | field, clear, display |
| `il.c:9019` | the sharing key |
| `il_write.c:683`, `trans_copy.c:467` | nothing: they copy the whole entry [R] |
| `il_read.c`, `il_walk.c`, `walk_entry.h`, `pch.c` | nothing: none of the three model flags appears there for `a_constant` [R] |
| `ifc_modules_read.c` | nothing: starts from `alloc_constant` |
| `cp_gen_be.c`, `il_to_str.c` | nothing: model uses there are printing logic only |

- **Origin:** `folded_statement_expression` is upstream's: commit 82826e50a37, 2026-05-14, 6 files, +94/-3, of which the flag itself is about 10 lines. It is the best model for the diff. [R]
- **The fork's series adds no `a_constant` flag and no IL field.** Its only change to `il_def.h` is the enumerator `ak_registered` (ae98d79a22). [R]

## 7. Judgement

1. Use a literal mark, never a computed one. It complements kept expressions and does not replace them.
2. Set it in the scanner (`expr.c:45873`, `45893`, `45964`), not in the lexer, so that `#if`, pragmas and attributes stay out.
3. Keep the invariant "mark implies no `expr`". The cheapest guard is for `copy_constant` (`il.c:6286`) to clear the mark when the source has an `expr`, plus explicit clears at the copy sites in section 3 and the flag in the sharing key.
4. `cerastes` should accept only: mark set, `expr` NULL, `local_expr_ref` FALSE, and `orig_type` NULL or a conversion it judges.
5. Size: about 15 small edits in 8 files [I].

**The three places most likely to go wrong:**

- **`?:` and names:** `exprutil.c:17342`, `il.c:21652`, `exprutil.c:8726`. A miss here accepts a wrong program.
- **`type_change_constant_full` (`folding.c:2299`):** it must clear for an explicit cast and keep for an implicit same-type one. Clearing too much refuses `int x = 3;`.
- **Implicit enumerators (`decl_spec.c:5643`, `6102`):** `enum { A = 1, B }` would mark `B`. Clear beside `is_simple_zero` at `decl_spec.c:5770`. `B` then has no positive sign, so `cerastes` needs a rule for it.