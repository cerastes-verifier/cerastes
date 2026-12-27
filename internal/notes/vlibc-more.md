# vlibc after M4.6: `<ctype.h>` and `<stdbit.h>`, and what the last contracts taught

`abs`, `labs`, `llabs`, `strncpy` and `strncmp` are in since M5b's pin move, Commit 4 (`53dd9983f8`, vlibc `3d992b4`; the handover as it stood: `git show 53dd9983f8:internal/notes/vlibc-more.md` §1). macOS has run none of it: `string_n_src.c` takes 64 s here and may pass the driver's 300 s there.

## 1. For whoever writes the next contract

- `strncpy`'s clause `n <= strlen(src) || dest[strlen(src)] == 0` follows from the quantifier before it, but a caller's
  `strlen(dest)` fails without it (as question 616 for `strcpy`).
- `strncmp`'s first contract applied `__vlibc_bytes_equal` twice, one arm for each case. An equivalent one that applies it
  once, to `n <= strlen(s1) ? n : strlen(s1)` characters, took 76 s beside 171 s for a `?:` of two applications and more
  for the original. `strcmp` applies it once already.

## 2. The design question: `<ctype.h>` and `<stdbit.h>` (answered: question 1030 (a), the owner, 2026-12-24; to be built with a vlibc session, record 0048 item 2 amended there)

**The question.** May a `vlibc_<X>` carry a contract when vlibc gives its standard name `<X>` none? Decision 0048 item 2
says no, and `vlibc_contracts.py`'s pairing check refuses it. That rule keeps out two families whose bodies verify today:
`isdigit` and `isxdigit` (3 s together) and `stdc_count_ones_ui` as a sample of `<stdbit.h>` (5 s), each as a user function.

**Why their standard names cannot have a contract in the shim:**

| | glibc 2.43 | macOS |
|---|---|---|
| `isdigit`, `isxdigit` in C | function-like macros over a table, so an ordinary call never reaches the function | plain `inline` functions with bodies |
| `<stdbit.h>` | present; `stdc_count_ones_ui(x)` is a macro over a `static` inline function | not in Apple's Libc `include/` listing |

- Read for macOS in Apple's sources on 2026-12-23, not on a Mac: `_ctype.h` of `Libc`, `__header_inline` in `xnu`'s
  `sys/cdefs.h`, which is `inline` for Clang in C99 and later. The listing was cut off after `tar.h`, past where
  `stdbit.h` sorts.
- **An ordinary build on macOS would break.** In C, a redeclaration without `inline` makes the inline definition an
  external one (C23 6.7.5p7), so each file that includes the header would define `isdigit`, and two of them would not link.
- **cerastes would refuse the header itself** on macOS, called or not: a contract in a library file beside a body is
  `annotation_reserved_library` (as `tests/vlibc/negative/string_reject_fortified.c` pins for glibc's fortified bodies).
  libc++'s `<cctype>` reaches `<ctype.h>`, so C++ programs would meet it too.
- **An `#undef` in the shim is not enough.** It would help C on glibc only, and the script refuses it. Apple's header has a
  switch for plain prototypes (`_DONT_USE_CTYPE_INLINE_`), which the driver could define as it defines
  `_FORTIFY_SOURCE=0`; that would settle verify mode on macOS and leave the ordinary build broken.

**Proposed rule** (amends 0048 item 2; to accept, change or refuse). A `vlibc_<X>` may have a contract with no contract on
`<X>` when its tag says so, for example `// cerastes:trusted-contract vlibc: vlibc_isdigit unpaired: <reason>`, and its
header does not redeclare `<X>`. Then:
- a call of `isdigit` stays what it is today, and a program that wants the contract calls `vlibc_isdigit`;
- the names fragment still gives `isdigit` as the pair, so the encoder's name classes (`vlibc_class_problem`) and record
  0075 item 15's rule for vlibc's sources need no change; `isdigit` itself does not become a reserved name;
- the reviewer of a pin move loses one check: no second declaration to compare the contract with. The contract is still
  verified against vlibc's body, which is the only code it speaks of.

**What `<stdbit.h>` needs besides:**
- a header that works where the platform has none (`#include_next` fails there): one more conditional that the script
  admits, `#if __has_include_next(<stdbit.h>)` around exactly that line;
- helpers with `unsigned` parameters and an `unsigned` result. The count's specification is a recursive function
  (`ones(x, width, acc)`, measure `width`); `HELPER_RE` admits only `bool` results over `size_t`, `int` and `char` pointers;
- a decision on the extent: C23 7.18 has fourteen functions in five types each.

**Not part of the question.** The other `is*` functions and `toupper`/`tolower` depend on the locale, which decision 0030
item 6 keeps out.
