# edg-fork-i report 1: T-I done; no code yet. No blocking question; one finding for the orchestrator (F1/F2)

Table: `build/m5b/s2/i/table-TI.md` (full per-operator and per-operand table). Parent build of `088182e8b1`:
`$S/i/stock`, its binaries copied to `$S/i/base-bin`. No source changed.

## Outcome [R]
Today a wrap in `#if` is mostly silent. Nothing at all for: every unsigned `+ - * <<` and unary minus; signed `<<`
into the sign bit or of a negative value; `INTMAX_MIN % -1`; `~0 > 0u` (no #68: the `~` result is "non-arithmetic");
literals above their type in C and clang modes (`18446744073709551616u`, kept out of range); 32-bit wraps of
character constants (`U'\x10000' * U'\x10000' == 0` is true). Signed `+ - * /` give #61 (C: a warning cerastes
suppresses; C++: an error). In cerastes's clang mode a shift count >= width is only warning #63, also suppressed.

## Decisions the table takes (fail-closed; overturn if you disagree)
1. One new number for every case, `es_remark`; raised to `es_error` when a `--diag_error` would make it one (as
   #61/#68 are), because a discretionary error is dropped in system headers (measured).
2. Includes: a literal that does not fit its type; signed `<<` overflow and negative left operand (cerastes 0010 item 8,
   both languages); a shift count >= width that the front end only warns about; `#embed` / `__has_embed`
   `limit`/`offset`.
3. A conversion is flagged when it changes the value, whatever #68 says; the operand of `?:` that is not selected gets
   none (today #68 does warn there; left as is).
4. A case that is already a hard error gets nothing new.

## Finding for you (not a wrap; Part I cannot cover it) [R]
`#if U'a' > -1`, `u'a' > -1`, `u8'a' > -1` are true in EDG (C23, C++20, clang mode) and false in gcc and clang;
`#if ~U'a' > 0xFFFFFFFF` is false in EDG, true natively. EDG computes unsigned character constants at int / 32 bits
instead of uintmax_t. cerastes would read a different program than clang compiles (contrived, but that direction).
Whether unmodified upstream does the same: not run [I: the code is unchanged by the fork].
Options: (a) a separate fork commit that types char8_t/char16_t/char32_t constants as uintmax_t in `#if`
(`adjust_pp_int_constant` is where integer literals get this) plus an `edg_bugs` draft; it changes which branch stock
EDG takes; (b) refuse them under the new diagnostic; (c) leave it, draft the bug only. My recommendation: (a), small;
it also removes the character-constant wraps that native compilers do not have. I do **not** build it unless you say.

## Risk to watch
Under `--diag_error=<n>` a system header whose `#if` wraps refuses every includer. Step 2 compiles the standard
library headers in clang 21 mode with the diagnostic as an error and reports the count.

## Next
Step 2: code (`folding.c`, `expr.c`, the message), tests `GH-pp-wrap*`, note, `ext_intf.rst`, upstream section.
