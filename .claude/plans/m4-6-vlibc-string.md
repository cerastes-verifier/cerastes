# vlibc's `<string.h>` for cerastes M4.6: the vlibc repository's half (a side session)

Sliced out of `.claude/plans/m4-6-chars-and-strings.md` on 2026-12-15 at the owner's request, so that it can run
outside the main cerastes sessions and beside them. This file stands alone: an agent that reads it and vlibc's own
`CLAUDE.md` has what it needs.

## Context

cerastes's milestone M4.6 (Chars and strings) gives vlibc a `<string.h>`: contracts on `strlen`, `memcpy`, `memcmp`,
`strcmp`, `strcpy` and `memset` (the owner's answer 584), and implementations `vlibc_strlen`, `vlibc_memcpy`,
`vlibc_memcmp`, `vlibc_strcmp`, `vlibc_strcpy`, `vlibc_memset` that cerastes will verify against those contracts
(cerastes records 0030, 0046 and 0048).

**What can run now, with no cerastes session:** everything an ordinary compiler sees. With an ordinary compiler
every `CERASTES_*` contract macro expands to nothing and `CERASTES_PURE` expands to `inline`
(`../cerastes/include/cerastes.h`), so the header, the six bodies and their run tests build and run today with
vlibc's own check. That is this session's work.

**What cannot, and stays in the cerastes sessions:** the final contract text (cerastes's record 0075 fixes it after
its Step 0 probes), the loop annotations, `cerastes verify` of anything, every file of the cerastes repository
(`scripts/vlibc_contracts.py`, `tests/vlibc/`, the submodule pin), vlibc's `main`, and every push. cerastes's Part V
(session 3 of M4.6) takes this branch over; from then on only that session's vlibc-owner touches it.

**When:** any time from now; most useful before M4.6 session 1 starts (its Step 0 probes then read this branch's
header and source as their drafts), and it must be handed over before M4.6 session 3.

## Start

- **Where:** the working clone `/home/mborland/Documents/cerastes/vlibc`, on a new branch `m4.6-string` from `main`
  (`git switch -c m4.6-string`). **Not on `main`** (a departure from vlibc's `CLAUDE.md`, for this work only): the
  contracts below are drafts that no tool has read, and cerastes audits a contract before it pins it. Commit to
  the branch without asking; never push; no Claude attribution on any commit (vlibc's `CLAUDE.md`).
- **Read first:** vlibc's `CLAUDE.md` (all of it: the header's shape, the code style, the requirements for every
  function), `include/vlibc/stdlib.h` (the model for the header), `test/CMakeLists.txt` and `test/stdlib_run.c`
  (the model for the tests), `CMakeLists.txt`.
- **Where this file and vlibc's `CLAUDE.md` differ, this file wins, for this work only,** on three points the
  owner approved with cerastes's M4.6 plan: the branch (above); six functions, not the four `CLAUDE.md` names;
  and the specification functions `cerastes_string` and `cerastes_strlen` and the `__vlibc_` helpers of the draft
  contracts below, which come from that plan and are copied as given: they are not inventions of this session
  and are not to be questioned or redesigned here.
- **Touch nothing outside the clone.** In particular nothing under `/home/mborland/Documents/cerastes/cerastes`
  (the main sessions own it) and nothing of vlibc's allocator.
- **Machine:** native builds and tests only. Keep to about 8 parallel jobs while a cerastes session is running
  (it runs many verifier processes; the workstation was once driven out of memory).

## The work

**1. `src/string.c`: the six functions**, added to `libvlibc` in `CMakeLists.txt`.

Signatures (pointers on the type, vlibc's style; C linkage; no `restrict`, no attributes):
`size_t vlibc_strlen(const char* __s)`, `void* vlibc_memcpy(void* __dest, const void* __src, size_t __n)`,
`int vlibc_memcmp(const void* __s1, const void* __s2, size_t __n)`, `int vlibc_strcmp(const char* __s1, const char*
__s2)`, `char* vlibc_strcpy(char* __dest, const char* __src)`, `void* vlibc_memset(void* __s, int __c, size_t __n)`.
Each behaves as C23 7.26 says of the standard function, for every argument the standard allows.

They are written so that cerastes can verify them later. Each rule below is a cerastes limit, not a taste:
- Plain C23. Index loops with a `size_t` index (`while (s[i] != '\0')`, `for (size_t i = 0; i < n; ++i)`). No
  pointer stepping (`*p++`), no pointer difference, no word-at-a-time reads, no `goto`, no recursion, no call of a
  platform string function.
- A `void*` parameter is converted exactly once, at the top of the function, to `char*` or `const char*` (plain
  `char`, not `unsigned char`: cerastes reads a byte range as plain `char` in M4.6), and only that pointer is used
  after it.
- **No conversion that changes a value: no such cast, and no such assignment or initialization either**
  (cerastes has no wrapping conversion: its record 0022 item 7; plain `char` holds -128 to 127 on every supported
  target). `memcmp` and `strcmp` must order by the bytes as `unsigned char` (C23 7.26.4): compute the unsigned
  value arithmetically (an `int` that gets 256 added when the `char` is negative). `memset` stores `c` converted
  to `unsigned char`: compute that byte from `c` arithmetically, for every `int`, and store it as the `char`'s
  own value (a byte of 128 or more has 256 subtracted before the store).
- **No `return` inside a loop** (a cerastes limit on loops that hold memory): set a result and `break`; one
  `return` at the end.
- No `CERASTES_INVARIANT`, `CERASTES_DECREASES` or other annotation in the bodies yet. Above each loop write one
  comment line saying what holds at its head, in words (as `alloc_core.c` keeps its invariants as comments); the
  cerastes session turns them into annotations when its forms exist.

**2. `include/vlibc/string.h`: the header and shim**, in `stdlib.h`'s shape: the guard `VLIBC_STRING_H`,
`#include_next <string.h>`, `#include <cerastes.h>`, then inside `extern "C"` under `__cplusplus` the six
redeclarations of the standard names and, after them, the six `vlibc_` declarations. Signatures in the common
subset of C23 and C++20: no `restrict` (a redeclaration without it is compatible with the platform's), no
attributes, no `noexcept`. Every declaration on one line under its own tag line, as `stdlib.h` has them (cerastes
cites lines and columns).

It must compile in all five forms that `test/CMakeLists.txt` generates for every header (alone, after the
platform's header, before it, through the shim, through `<cstring>`), as C23 and C++20, with gcc-16 and with
clang-21 over libc++, under `-Wall -Wextra -Werror`. **Fortified and macro forms:** where a platform turns a name
into a macro or an inline body (`_FORTIFY_SOURCE`), find the least intrusive spelling that still compiles, in this
order: (a) the plain redeclaration; (b) the name in parentheses, `void* (memcpy)(…)`, which no function-like macro
expands; (c) an `#undef` of exactly that name. Build the header checks once more by hand with optimization and
`-D_FORTIFY_SOURCE=2` and say what you saw. cerastes's `scripts/vlibc_contracts.py` refuses every `#undef` today
and has never seen a parenthesized name, so (b) and (c) are findings for the report, not things to hide.

**The draft contracts.** Copy these as they are; each `vlibc_<name>` repeats its standard name's contract token
for token apart from the name, under its own tag. With an ordinary compiler they vanish, so nothing here can
check them: cerastes's Step 0 and Part V do, and will change them. Do not spend time on them beyond keeping
vlibc's rule that every identifier in a contract is reserved (`__name`, `__r`, `cerastes_*`, `NULL`, `true`,
`false`). `cerastes_string` and `cerastes_strlen` do not exist in `<cerastes.h>` yet; that is expected.

```c
// The helper functions of the contracts below (cerastes decision 0075 item 14): draft.
CERASTES_PURE bool __vlibc_byte_same(size_t __k, const char* __a, const char* __b, size_t __n)
{
    return !(__k < __n) || __a[__k] == __b[__k];
}

CERASTES_PURE bool __vlibc_byte_is(size_t __k, const char* __s, int __c, size_t __n)
{
    return !(__k < __n) || __s[__k] == (__c > 127 ? __c - 256 : __c);
}

CERASTES_PURE bool __vlibc_bytes_equal(const char* __a, const char* __b, size_t __i, size_t __n) CERASTES_REQUIRES(__i <= __n && cerastes_reads_range(__a, __n) && cerastes_reads_range(__b, __n)) CERASTES_DECREASES(__n - __i)
{
    return __i == __n || (__a[__i] == __b[__i] && __vlibc_bytes_equal(__a, __b, __i + 1, __n));
}

// cerastes:trusted-contract vlibc: memcpy copies n bytes from src to dest, which do not overlap, and returns dest (C23 <subclause>)
void* memcpy(void* __dest CERASTES_MUST_INIT, const void* __src, size_t __n) CERASTES_REQUIRES(cerastes_owns_range(__dest, __n) && cerastes_reads_range(__src, __n)) CERASTES_ENSURES(__r, cerastes_owns_range(__dest, __n) && cerastes_reads_range(__src, __n) && cerastes_forall(__vlibc_byte_same, __dest, __src, __n) && __r == __dest);

// cerastes:trusted-contract vlibc: memset stores c, converted to unsigned char, in each of the n bytes of s and returns s (C23 <subclause>)
void* memset(void* __s CERASTES_MUST_INIT, int __c, size_t __n) CERASTES_REQUIRES(-128 <= __c && __c <= 255 && cerastes_owns_range(__s, __n)) CERASTES_ENSURES(__r, cerastes_owns_range(__s, __n) && cerastes_forall(__vlibc_byte_is, __s, __c, __n) && __r == __s);

// cerastes:trusted-contract vlibc: memcmp returns zero exactly when the first n bytes of s1 and s2 are equal (C23 <subclause>)
int memcmp(const void* __s1, const void* __s2, size_t __n) CERASTES_REQUIRES(cerastes_reads_range(__s1, __n) && cerastes_reads_range(__s2, __n)) CERASTES_ENSURES(__r, cerastes_reads_range(__s1, __n) && cerastes_reads_range(__s2, __n) && (__r == 0) == __vlibc_bytes_equal(__s1, __s2, 0, __n));

// cerastes:trusted-contract vlibc: strlen returns the number of characters before the terminating zero of s (C23 <subclause>)
size_t strlen(const char* __s) CERASTES_REQUIRES(cerastes_string(__s)) CERASTES_ENSURES(__r, cerastes_string(__s) && __r == cerastes_strlen(__s));

// cerastes:trusted-contract vlibc: strcmp returns zero exactly when the strings s1 and s2 are equal (C23 <subclause>)
int strcmp(const char* __s1, const char* __s2) CERASTES_REQUIRES(cerastes_string(__s1) && cerastes_string(__s2)) CERASTES_ENSURES(__r, cerastes_string(__s1) && cerastes_string(__s2) && (__r == 0) == (cerastes_strlen(__s1) == cerastes_strlen(__s2) && __vlibc_bytes_equal(__s1, __s2, 0, cerastes_strlen(__s1))));

// cerastes:trusted-contract vlibc: strcpy copies the string src with its terminating zero to dest, which does not overlap it, and returns dest (C23 <subclause>)
char* strcpy(char* __dest CERASTES_MUST_INIT, const char* __src) CERASTES_REQUIRES(cerastes_string(__src) && cerastes_owns_range(__dest, cerastes_strlen(__src) + 1)) CERASTES_ENSURES(__r, cerastes_string(__src) && cerastes_owns_range(__dest, cerastes_strlen(__src) + 1) && cerastes_forall(__vlibc_byte_same, __dest, __src, cerastes_strlen(__src) + 1) && __r == __dest);
```

Take each `<subclause>` from the C23 text, as `stdlib.h`'s tags do. The helpers are the first function bodies in a
vlibc header: check that they draw no diagnostic with either compiler in either language, in two translation
units of one program (an `inline` function that no ordinary program calls), and report any spelling you had to
change.

**3. Run tests:** `test/string_run.c` on `stdlib_run.c`'s model (a case per function chosen by the argument; built
as C and as C++, through `<vlibc/string.h>` and through the shim), with their `vlibc_expect_end` lines in
`test/CMakeLists.txt`, named `string.<case>.<explicit|shim>.<c|cpp>`. For each `vlibc_` function: its result
against stated values and against the platform's function on the same input, over the cases that find bugs: the
empty string and `n == 0`; bytes of 0x80 and above (the unsigned ordering of `memcmp` and `strcmp`, on both
sides); a difference at the first and at the last byte; a prefix that is a shorter string; buffers of every
length from 0 to 64 and one of several thousand; `memset` with `c` of 0, -1, 127, 128, 255, 256 and 0x1FF; an
exact-fit destination for `strcpy` and `memcpy` (the sanitizer configurations catch one byte too many); the
returned pointer of `memcpy`, `strcpy` and `memset`. Also one case that calls each standard name through the shim
(it must compile and reach the platform's function).

**4. Documents in vlibc:** `CLAUDE.md`'s status and its M4.6 line (six functions; `src/string.c`). Leave `ci.yml`'s
`CERASTES_COMMIT` alone: every macro the draft uses (`CERASTES_PURE`, `CERASTES_MUST_INIT`, `CERASTES_REQUIRES`,
`CERASTES_ENSURES`, `CERASTES_DECREASES`) exists at the commit it names (checked at the planning). If you come to
need a newer one, say so in the report instead of moving it.

## Verification

`scripts/check.sh all` in the clone, green on this machine (Linux x86-64: gcc-16, and clang-21 over libc++; the
plain, address-and-undefined and thread configurations). macOS cannot be run here: vlibc's CI runs it when the
owner pushes the branch as a pull request or dispatches the workflow on it; say in the report that macOS is
untested and which fortify spelling you prepared for it.

## Hand-over

- Commits on `m4.6-string`, the tree clean, nothing pushed, `main` untouched.
- A report at `build/m4.6-string-report.md` in the clone (untracked), repeated as your last message: what was
  built; `check.sh all`'s result per configuration; the fortify finding (which of (a), (b), (c) each compiler and
  platform needed, and with which options); every place you departed from the draft contracts or helper
  spellings and why; anything in a body that you think cerastes may refuse; what is untested.
- The cerastes orchestrator reads that report at M4.6's Step 0 if it is there, and its vlibc-owner takes the
  branch at Part V: it fixes the contracts to record 0075, adds the loop annotations until the six bodies verify,
  fast-forwards vlibc's `main`, and cerastes pins it.

**Stop and say so, rather than work around:** a body that cannot meet one of the rules of part 1; a header form
that compiles with no spelling of (a) to (c); a need to touch the allocator, vlibc's `main` or the cerastes
repository.
