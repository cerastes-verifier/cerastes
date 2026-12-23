# T-I: where `#if` arithmetic wraps today, and what the rule gives

Measured: stock cpfe built from `m5b-i` = `088182e8b1` (`$S/i/base-bin`), gcc base, `--c23`, `--c++20`, and both with
`--clang_version=210108`. Probe generator `$S/i/probes/gen.py`, outputs `$S/i/out/table-base.txt`, `gen-*.txt`; single
probes `$S/i/probes/p/`. "nothing" = no diagnostic of any severity, with `--remarks`. "W61" = warning #61 (cerastes
suppresses #61 #62 #63 #68 #69 in verify mode: `verify_main.cpp` 593, so a W is silent for cerastes), "E" = error.
"NEW" = the new diagnostic (one number). Types: `#if` computes in intmax_t/uintmax_t (C99, C++11; long in C89, C++03),
but operands of character or (C++) bool type are computed in int / unsigned int.

## Operators

| operator | case | C23 | C++20 | clang 21 (C / C++) | rule |
|---|---|---|---|---|---|
| + - * | unsigned wraps (`0u - 1`, `UMAX * UMAX`) | nothing | nothing | nothing | NEW |
| + - * | signed overflow (`MAX + 1`, `MIN - 1`, `MAX * 2`) | W61, wraps | E61 | W61 / E61 | NEW where the value is kept (beside W61); E61 stays alone |
| / | signed `MIN / -1` | W61 | E61 | W61 / E61 | NEW |
| % | signed `MIN % -1` | **nothing** | **nothing** | **nothing** | NEW |
| / % | by zero | E39 / E179 | same | same | nothing new (already an error) |
| / % | unsigned, other signed | nothing | nothing | nothing | none |
| << | unsigned, a one shifted out (`2u << 63`, `UMAX << 1`) | nothing | nothing | nothing | NEW |
| << | signed, into or past the sign bit (`1 << 63`, `2 << 62`, `true << 31` and `(1<2) << 31` in C++) | nothing | nothing (defined by C++20) | nothing | NEW: cerastes's rule (0010 item 8: `shift` in both modes) |
| << | negative left operand (`-1 << 1`) | nothing | nothing | nothing | NEW: same rule |
| << >> | count >= width | E63 | E63 | **W63-D**, folded / W63-D | NEW when the value is kept; E63 stays alone |
| << >> | count negative | E62 | E62 | E62 | nothing new |
| >> | negative left operand (`-1 >> 1`) | nothing | nothing | nothing | none (arithmetic; 0010 item 8 accepts) |
| unary - | unsigned nonzero (`-1u`, `- UMAX`, `-(defined X + 0u)`) | **nothing** | nothing | nothing | NEW (0022: negating a nonzero unsigned value) |
| unary - | signed `-MIN` | W61 | E61 | W61 / E61 | NEW where kept |
| unary - | `-0u` | nothing | | | none |
| ~ + ! | any | nothing | nothing | nothing | none (`~` on a char32_t operand: finding F2) |
| < <= > >= == != & ^ \| + - * / % | a signed operand converted to unsigned changes value (`-1 > 0u`, `-1 + 1u`, `'\xff' > 0u`) | W68 | W68 | W68 / W68 | NEW (the briefing's default) |
| same | the same, value from `~`, unary minus or other "non-arithmetic" constants (`~0 > 0u`, `~0 == UMAX`) | **nothing** (`non_arithmetic` suppresses #68) | nothing | nothing | NEW: compare the values, never rely on #68 |
| && \|\| | operands go to bool, no arithmetic conversion (`-1 && 0u`) | nothing | nothing | nothing | none for the operator itself |
| ?: | the selected operand converted to the result type (`(1 ? -1 : 0u) > 0`) | W68 | W68 | W68 | NEW |
| ?: | the operand **not** selected is converted (`(0 ? -1 : 0u)`) | W68 | W68 | W68 | **none** (not evaluated); #68 left as it is |
| , | in parentheses or at top level | E57 / E14 | same | same | nothing new |

## Operands

| operand | today | rule |
|---|---|---|
| literal above its type: `18446744073709551616u`, `99999999999999999999999`, `0x10000000000000000` | C23, clang modes: **nothing** (the value is kept outside the type; a later conversion truncates it mod 2^64: `99999999999999999999999 == 200376420520689663u` is true). C++20 without clang, C89: E23 | NEW when evaluated (E23 stays alone) |
| decimal without `u` above INTMAX_MAX (`9223372036854775808`) | nothing: a signed constant holding 2^63 | NEW when evaluated |
| character constants (plain `'a'`, `L'a'`) | an `int` in the program and, by [cpp.cond], an `intmax_t` in `#if`, but EDG computes in `int`: `'z'*'z'*'z'*'z'*'z'` (122^5 = 27027081632) is W61 in C23 and E61 in C++20, and the C value is wrapped; gcc and clang see no wrap | NEW where the value is kept: the front end's value is not the mathematical result, although the compilers' is. No wrap of EDG's is excused by its width |
| `u`, `U`, `u8` character constants | the same at int / 32 bits: `U'\x10000' * U'\x10000' == 0` is **true, nothing** (gcc, clang: false); `-U'\x1'` nothing | NEW by the general rule (cerastes refuses these constants on `#if` lines today, record 0011 item 4 (c)); F1, F2 |
| `true`, `false`, C++ results of comparisons, `!`, `&&` | computed in int in C++ (`(1<2) << 40` E63 in C++, no diagnostic in C) | general rule |
| `_BitInt` literals (`7wb + 1wb`) | computed in intmax_t | general rule |
| `defined`, `__has_include`, `__has_c_attribute`, `__has_cpp_attribute`, `__has_builtin`, `__has_feature`, `__COUNTER__`, `__LINE__`, macros, `-D` | plain constants; arithmetic on them wraps silently (`defined(X) - 2u`) | general rule, at the operator |
| `__has_embed(... limit(0u - 1))` | nothing (limit read as huge) | NEW; also in `0 && __has_embed(...)`: the query is answered before the condition is evaluated, so its parameter is evaluated |

## Not evaluated: no NEW
`0 && x`, `1 || x`, the unselected operand of `?:`, nested in any depth (`0 ? (1 ? 0u-1 : 2) : 3`): the folding already
gets `evaluated_context == FALSE` there (`expr_stack->evaluated`), except for the `?:` result conversion above, which
the code change must handle. `#elif` after a taken group and skipped groups are never scanned. `defined X` has no
arithmetic.

## Where expressions are evaluated
- `scan_pp_expression` (`expr.c` 54163) has one caller, `scan_if_expr` (`preproc.c` 460), called from `proc_if`
  (`preproc.c` 947) and the skip loop's `#elif` (`preproc.c` 770). `#elifdef`, `#ifdef` and `#line` evaluate none.
- `#embed` `limit` / `offset` (`preproc.c` 2300 to 2342, also `__has_embed`): `scan_integral_constant_expression` with
  `in_pp_if_expression` TRUE (expression kind is not `ek_pp`). `#embed "f" limit(0u - 1)` embeds the whole file
  silently. Rule: NEW (cerastes refuses `#embed` in verified files today, record 0075 item 10 (h)).
- So the predicate is `in_pp_if_expression && evaluated`, not `ek_pp`.

## Severity
- Default `es_remark`, as the neighbour #193 ("zero used for undefined preprocessing identifier"): nothing is printed
  unless `--remarks`; stock verdicts and exit codes do not change.
- `--diag_error=<n>` alone would give a *discretionary* error, which EDG **drops in a system header** (measured: with
  `--diag_error=193` an undefined name in a `--sys_include` header prints nothing; `--diag_error=68` there is reported,
  because `issue_folding_diagnostic` raises it to `es_error` through `is_effective_sfinae_error`). So the new code
  does the same: if `is_effective_sfinae_error(n, es_remark, pos)`, issue at `es_error`. Then `--diag_error=<n>` is a
  hard error everywhere, system headers included; `--diag_suppress=<n>` and `#pragma diag_suppress` still silence it
  (cerastes refuses diagnostic pragmas in verified files).
- Risk to measure in step 2: a system header whose `#if` wraps would then refuse every program that includes it
  (cerastes's case). Step 2 compiles the C and C++ standard library headers in clang 21 mode with `--diag_error=<n>`.

## Findings outside Part I (not wraps; to Part U, `$S/i/char-constants.md`, no fork commit)
- **F1** [R]: `#if U'a' > -1`, `u'a' > -1`, `u8'a' > -1` are **true** in EDG (C23, C++20, clang mode) and **false** in
  g++, gcc, clang++-21, clang-21: EDG promotes char8_t/char16_t to int and keeps char32_t at 32 bits; [cpp.cond] wants
  uintmax_t. No conversion and no wrap happens in EDG, so no wrap diagnostic can see it. cerastes then reads another
  branch than clang compiles.
- **F2** [R]: `#if ~U'a' > 0xFFFFFFFF` is false in EDG, true natively (32-bit complement). Same cause.

## The audit's question, as a rule for a brute force
NEW (or an existing hard error) exactly when an evaluated operation or conversion has a value that is not its mathematical result on the operand values the front end has, or (signed `<<`) a negative left operand, or a shift count outside `[0, w)`, or an evaluated literal outside its type; `w` is the width the front end computes in. The operand values themselves are the front end's: where they differ from the compilers' (F1, F2) no wrap diagnostic says so.
