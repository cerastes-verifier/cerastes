# vlibc after M4.6: `abs`, `labs`, `llabs`, `strncpy` and `strncmp`; what the pin move owes, and a question on ctype and stdbit

For the session that moves `third_party/vlibc` to a vlibc with these functions. Written on 2026-12-23 in a vlibc session,
on cerastes branch `vlibc-more` (from `main` 37b53ac6) and vlibc branch `more-functions` (from `main` 3e4dd7b). **Neither
branch is merged or pushed.**

## 1. The handover

**What there is.** vlibc's `<stdlib.h>` gains contracts on `abs`, `labs` and `llabs`, its `<string.h>` on `strncpy` and
`strncmp`, each with its `vlibc_` twin. The bodies are in `src/stdlib.c` and `src/string_n.c`. Two new
helpers, `__vlibc_byte_same_below` and `__vlibc_byte_zero_from`. Every existing line of the two headers kept its place.

**Done on this branch:**
- `scripts/vlibc_contracts.py`: `strncpy` in `PARENTHESIZED_NAMES` (Apple's `<secure/_string.h>` makes it a macro; without
  this the build refuses the header), and the lists of `scripts/test_vlibc_contracts.py`.
- The source tests, the caller tests and their must-fail twins, under `tests/vlibc/` (`abs_call*`, `stdlib_src*`,
  `string_n_src*`, `string_strncpy_*`, `string_strncmp_*`). Built with `CERASTES_VLIBC_SRC`, since the pin has none of it.

**The two halves move together.** `test_vlibc_contracts.py` reads `~/Documents/cerastes/vlibc`'s working tree by default and
expects its exact names. Merging `more-functions` into vlibc's `main` turns `check.sh` red in every cerastes worktree without
this branch's script change; a script with it is red against vlibc's `main` of today.

**Owed with the pin move:**
1. `tests/vlibc/trusted_contracts.txt`: twelve new lines, below. A golden change: the soundness audit reads it.
2. **Existing tests whose `expect:` lines or subject the owner decides** (invariant 1):
   - `abs_user_contract.cpp` and `negative/abs_user_contract_post.cpp` give `abs` a user's contract, and `abs` is now a
     reserved name. They pin record 0046 item 7 (a platform attribute skipped by position), so they need another
     function vlibc does not cover whose platform declaration has such an attribute.
   - `negative/string_cxx_reject_overload_strlen.cpp` gets two more refusals, at `string.h` L124 and L130 (`strncpy` and
     `vlibc_strncpy`): their contracts name `cerastes_strlen` and are encoded, called or not, for their `must_init`
     parameter, as `strcpy`'s are. Its L66, L72 and L95 are unchanged.
   - No other test of `tests/vlibc` changed. The whole area ran on this branch (657 passes, with five of the new twins
     corrected and run again); apart from the three above, it fails only in three tests that name the header by the pin's
     path (`string_cxx_reject_overload_helper_ref.cpp`, `string_cxx_reject_overload_reads_range.cpp`,
     `string_reject_fortified.c`), at the lines they expect: an override build prints another path. glibc's fortified
     `strncpy` adds no refusal to the last. `check.sh` as a whole did not run here: it needs items 1 and 2.
3. **Record 0075 item 14, "macOS":** it argues that `-D_FORTIFY_SOURCE=0` is sound for the three fortified calls, and says
   that no other name of `<secure/_string.h>` has a contract. `strncpy` now has one. The argument extends, from Apple's
   published `secure/strncpy_chk.c`: `__strncpy_chk` aborts when the object has fewer than `n` bytes, which
   `owns_range(dest, n)` excludes, or when `dest[0..m)` overlaps `src[0..m)`, `m = min(strlen(src) + 1, n)`, which the
   string atom beside the owned range excludes. The item's text also names three parenthesized names, now four.
4. **The user documentation** (invariant 8): `verifying.adoc` ("six functions of `<string.h>`", the list of covered
   functions, the macOS paragraph) and `annotations.adoc` (the reserved names). Worth telling users: `strncpy` and
   `strncmp` ask for terminated strings, more than C23 does; `strncmp`'s contract says nothing about the sign, as
   `strcmp`'s; `abs` of a constant is refused in C++, where the front end folds the call
   (`negative/abs_call_constant_cxx.cpp`).
5. `internal/notes/m8.md`, "`<string.h>` beyond the six": without `strncpy` and `strncmp`.
6. macOS has run none of this. See the timings.

**Timings** (this workstation, other sessions running):
- `string_n_src.c`: 64 s, beside `string_src.c` at 46 s (43 s alone, record 0075 item 15). At the factor 6.7 that record
  gives for macOS this is past the driver's 300 s, so expect to need the long tier or a longer limit there. A file of its
  own for each body would not help: `strncmp` alone took 66 s.
- `stdlib_src.c`, `abs_call.c`: seconds. Callers of `strncpy` and `strncmp`: 16 to 45 s for one function.
- A unit that only includes the headers costs what it did (`array_shim.cpp`, `abort_shim.c`, `string_strlen_sites.c`, each
  timed twice beside the same test on the old pin: no difference beyond noise).

**Findings for whoever writes the next contract:**
- `strncpy`'s clause `n <= strlen(src) || dest[strlen(src)] == 0` follows from the quantifier before it, but a caller's
  `strlen(dest)` fails without it (as question 616 for `strcpy`).
- `strncmp`'s first contract applied `__vlibc_bytes_equal` twice, one arm for each case. An equivalent one that applies it
  once, to `n <= strlen(s1) ? n : strlen(s1)` characters, took 76 s beside 171 s for a `?:` of two applications and more
  for the original. `strcmp` applies it once already.

**The lines for `trusted_contracts.txt`** (generated by `vlibc_contracts.py list`, not committed there):

```
__vlibc_byte_same_below | string.h | CERASTES_PURE bool __vlibc_byte_same_below(size_t __k, const char* __a, const char* __b, size_t __m, size_t __n) { return !(__k < __m && __k < __n) || __a[__k] == __b[__k]; } | pure helper of the contracts, verified like user code; its body is part of what they say (decision 0075 item 14)
__vlibc_byte_zero_from | string.h | CERASTES_PURE bool __vlibc_byte_zero_from(size_t __k, const char* __s, size_t __i, size_t __n) { return !(__i <= __k && __k < __n) || __s[__k] == 0; } | pure helper of the contracts, verified like user code; its body is part of what they say (decision 0075 item 14)
abs | stdlib.h | int abs(int __j) CERASTES_REQUIRES(-2147483647 <= __j) CERASTES_ENSURES(__r, __r == (__j < 0 ? -__j : __j)); | returns the absolute value of j, which is not the most negative int (C23 7.24.6.1)
labs | stdlib.h | long labs(long __j) CERASTES_REQUIRES(-9223372036854775807L <= __j) CERASTES_ENSURES(__r, __r == (__j < 0 ? -__j : __j)); | returns the absolute value of j, which is not the most negative long (C23 7.24.6.1)
llabs | stdlib.h | long long llabs(long long __j) CERASTES_REQUIRES(-9223372036854775807LL <= __j) CERASTES_ENSURES(__r, __r == (__j < 0 ? -__j : __j)); | returns the absolute value of j, which is not the most negative long long (C23 7.24.6.1)
strncmp | string.h | int strncmp(const char* __s1, const char* __s2, size_t __n) CERASTES_REQUIRES(cerastes_string(__s1) && cerastes_string(__s2)) CERASTES_ENSURES(__r, cerastes_string(__s1) && cerastes_string(__s2) && (__r == 0) == ((__n <= cerastes_strlen(__s1) ? __n <= cerastes_strlen(__s2) : cerastes_strlen(__s1) == cerastes_strlen(__s2)) && __vlibc_bytes_equal(__s1, __s2, 0, __n <= cerastes_strlen(__s1) ? __n : cerastes_strlen(__s1)))); | returns zero exactly when s1 and s2 are equal in their first n characters, those after a terminating zero left out (C23 7.26.4.4)
strncpy | string.h | char* (strncpy)(char* __dest CERASTES_MUST_INIT, const char* __src, size_t __n) CERASTES_REQUIRES(cerastes_string(__src) && cerastes_owns_range(__dest, __n)) CERASTES_ENSURES(__r, cerastes_string(__src) && cerastes_owns_range(__dest, __n) && cerastes_forall(__vlibc_byte_same_below, __dest, __src, cerastes_strlen(__src), __n) && cerastes_forall(__vlibc_byte_zero_from, __dest, cerastes_strlen(__src), __n) && (__n <= cerastes_strlen(__src) || __dest[cerastes_strlen(__src)] == 0) && __r == __dest); | copies src's characters up to its terminating zero to dest, at most n, fills the rest of dest's n with zeros, and returns dest, which src does not overlap (C23 7.26.2.5)
vlibc_abs | stdlib.h | int vlibc_abs(int __j) CERASTES_REQUIRES(-2147483647 <= __j) CERASTES_ENSURES(__r, __r == (__j < 0 ? -__j : __j)); | returns the absolute value of j, which is not the most negative int (C23 7.24.6.1)
vlibc_labs | stdlib.h | long vlibc_labs(long __j) CERASTES_REQUIRES(-9223372036854775807L <= __j) CERASTES_ENSURES(__r, __r == (__j < 0 ? -__j : __j)); | returns the absolute value of j, which is not the most negative long (C23 7.24.6.1)
vlibc_llabs | stdlib.h | long long vlibc_llabs(long long __j) CERASTES_REQUIRES(-9223372036854775807LL <= __j) CERASTES_ENSURES(__r, __r == (__j < 0 ? -__j : __j)); | returns the absolute value of j, which is not the most negative long long (C23 7.24.6.1)
vlibc_strncmp | string.h | int vlibc_strncmp(const char* __s1, const char* __s2, size_t __n) CERASTES_REQUIRES(cerastes_string(__s1) && cerastes_string(__s2)) CERASTES_ENSURES(__r, cerastes_string(__s1) && cerastes_string(__s2) && (__r == 0) == ((__n <= cerastes_strlen(__s1) ? __n <= cerastes_strlen(__s2) : cerastes_strlen(__s1) == cerastes_strlen(__s2)) && __vlibc_bytes_equal(__s1, __s2, 0, __n <= cerastes_strlen(__s1) ? __n : cerastes_strlen(__s1)))); | returns zero exactly when s1 and s2 are equal in their first n characters, those after a terminating zero left out (C23 7.26.4.4)
vlibc_strncpy | string.h | char* vlibc_strncpy(char* __dest CERASTES_MUST_INIT, const char* __src, size_t __n) CERASTES_REQUIRES(cerastes_string(__src) && cerastes_owns_range(__dest, __n)) CERASTES_ENSURES(__r, cerastes_string(__src) && cerastes_owns_range(__dest, __n) && cerastes_forall(__vlibc_byte_same_below, __dest, __src, cerastes_strlen(__src), __n) && cerastes_forall(__vlibc_byte_zero_from, __dest, cerastes_strlen(__src), __n) && (__n <= cerastes_strlen(__src) || __dest[cerastes_strlen(__src)] == 0) && __r == __dest); | copies src's characters up to its terminating zero to dest, at most n, fills the rest of dest's n with zeros, and returns dest, which src does not overlap (C23 7.26.2.5)
```

## 2. The design question: `<ctype.h>` and `<stdbit.h>` (for the owner; no number taken)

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
