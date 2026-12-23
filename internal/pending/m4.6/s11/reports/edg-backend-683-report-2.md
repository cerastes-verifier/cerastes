# edg-backend-683 report 2 (M4.6 session 11): c3b

All [R]. No commit; no process of mine is running. S = build/m4.6/s11.

**Built.** Clause (f) also refuses an `#if`/`#elif` line that reaches a macro of any origin whose replacement list pastes two of its own
parameters to each other. `__VA_ARGS__` and `__VA_OPT__` count as parameters; a `)` on the left (it closes a `__VA_OPT__`) does too.
`frozen/c3b`, sources `c3b-src/` (9 files; 683's commit is c3b minus c2d, `diagnostics.cpp` is already in c2d). Self-test 878, format 141 conform.
encoding.md updated; its residual is now: a system macro that pastes a parameter onto written text of its own, that text being what differs.

**Checks.**
- Your residual `#if __CONCAT(u, 'a') - 98 > 0`: refused at the line.
- In a condition: `UINT64_C(18446744073709551616)` and `INT64_C(9223372036854775808)` refused; `UINT64_C(u'a')` is a front-end error (#1665, #14).
- The 38 C + 73 C++ headers: only three macros in them paste two parameters: `__CONCAT` (sys/cdefs.h), `__stdint_join3` (clang's stdint.h,
  its freestanding branch) and `_LIBCPP_CONCAT_IMPL` (libc++ __config). A condition with `SIZE_MAX`, `SIZE_MAX == UINT64_MAX`, `UINT64_C(1)`,
  `WCHAR_MIN/MAX`, `WINT_MIN/MAX`, `SIG_ATOMIC_MIN/MAX`, `PTRDIFF_*`, `INTMAX_MAX`, `INT64_MIN`, `LONG_MAX`, `CHAR_BIT` is accepted (c23 and c++20).
  A text search over every `#define` of those headers (all conditional branches, so it over-approximates) finds 40 names that could reach one;
  the only ones without a leading underscore are `SIG_ATOMIC_*`, `WCHAR_MIN`, `WINT_*`, all accepted above.
  Not done: a verify run with one condition per header macro name (other rules refuse many of them first).
  No system-header pasting onto a written `u`/`U`/`u8` or onto a piece of `cpu`/`machine`/`system` was found (one `L##__str` in libc++; `L` reads alike).
- Existing tests: base against c3b, 163 runs, 0 differ. New and pp_/config_read_ tests: 384 hook runs, all as their headers say.
- Not run: as report 1.
