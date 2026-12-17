# Soundness audit V1: M4.6 Part V, V1 (record 0075 items 12 to 14), 2026-12-16

Auditor: soundness-auditor (one round, inside the 120 minutes). Read-only on the repository and on the vlibc clone;
everything of mine is under `build/m4.6/s3/auditor-v1/` (`p/` the probe programs, `out/` the outputs and logs,
`mut/` three mutated copies of emitted Viper, `hdr/` scratch headers for the header reader, `regen-v1/` and
`regen-v1-vlibc/` two regenerated corpus trees, the scripts `run.sh`, `hook.sh`, `batch.sh`, `tests.sh`, `sil.sh`,
`hdrprobe.sh`). Binary: `audit-v1/build/cerastes`, sha256 `b058a1e6...` (checked), reading the clone at `fd179cd`.
Never more than two Silicon runs at a time (the two corpus regenerations, `-j 2` with the `silicon_timeout` hook, ran
beside them: front end only). The advisor was not called. Time used: 11:55 to 13:06 EST.

## Verdict

**BLOCKING 1.** No program was found that verifies though wrong. The one blocking item is a rule that the record,
`internal/encoding.md` and the design all state and the code does not keep (B1); it is sound as far as I can argue,
so the fix may be one sentence of the record plus a pin, or a few lines of code: the owner of the record chooses.

## Blocking

**B1. A `restrict` that only the program's own declaration gives to a parameter of a routine trusted from vlibc is
accepted** (`src/backend/encode.cpp:5810` and `:8777` set the guard per routine, `:5877-5879` skip decision 0064 item
19's loop for it, `:8805-8809` put every declaration's `restrict` parameters, the program's included, in
`lib_restricted`). Record 0075 item 13 ends "A user's declaration or definition with `restrict` stays refused (M8)";
`internal/encoding.md` (the new paragraph) says "A user's `restrict` (a definition or a declaration the program
writes, any routine whose contract is not a library's) is refused as before in both languages"; the design (2.3)
says "A user's declaration or definition never sets the flag". Programs (all verify with the frozen binary):

```c
/* p/a13_user_redecl_memcmp_restrict.c: verified, C23 (14 s) */
#include <string.h>
#include <cerastes.h>
#include <stddef.h>
int memcmp(const void *restrict a, const void *restrict b, size_t n);
int g(const char *d, size_t n) CERASTES_REQUIRES(cerastes_reads_range(d, n))
    CERASTES_ENSURES(r, cerastes_reads_range(d, n) && r == 0) { return memcmp(d, d, n); }
```
```cpp
// p/c15_user_redecl_restrict.cpp: verified, C++20 (16 s)
#include <cstring>
#include <cerastes.h>
#include <cstddef>
extern "C" int memcmp(const void *__restrict a, const void *__restrict b, std::size_t n);
int g(const char *d, std::size_t n) CERASTES_REQUIRES(cerastes_reads_range(d, n))
    CERASTES_ENSURES(r, cerastes_reads_range(d, n) && r == 0) { return std::memcmp(d, d, n); }
```
Also accepted: `size_t strlen(const char *restrict s);` (a14, verified), `void *memset(void *restrict s, int c,
size_t n);` (a15, verified), `int vlibc_memcmp(const void *restrict, const void *restrict, size_t);` (a20, accepted),
`int strcmp(const char a[restrict], const char b[restrict]);` (a21, accepted). The same `extern "C"` declaration in a
unit that does not include `<cstring>` (so the routine has no library contract) is still refused by frozen/q and by
this binary alike (`unsupported_type`, a24): the acceptance is new with V1 and tied to the routine, not to who wrote
the declaration.
*Is it wrong C?* I do not think so: a qualifier on a parameter of a declaration that is not a definition changes
neither the function's type (C23 6.7.7.4: parameters are taken unqualified for compatibility) nor any behaviour
(6.7.3.1 gives `restrict` a meaning through the block of a definition), and glibc's `memcmp` has none; so
`memcmp(d, d, n)` is defined and 0. That is why this is "a rule the record states that the code does not keep" and not
a wrong verdict.
*Fix, either:* (a) the record (item 13), `encoding.md` and a pin test say that the rule is per routine over every
declaration of the unit, the program's included, with the reason above (then a13 and c15 become tests); or (b) a
`restrict` that a program-written declaration gives (`written_by_program` of that declaration's position) keeps
decision 0064 item 19's refusal, with a13 and c15 as its rejected tests.

## Should fix

**S1. Nothing ties the names in vlibc's contracts to vlibc or to cerastes when the contract is "read like user
code"** (`lib_trust`, `encode.cpp:29303-29497`: tag, linkage, macro text; no rule on what a call in the contract
resolves to. Only shape (B)'s recognizer tests it, `:29168`). In C++ a program's own overload declared before
`#include <cstring>` wins overload resolution inside the header's text. Every variant I built is refused, but each
time by a rule that is there for another reason:

| program (C++20, the overload before the include) | what the contract resolved to | what refused it |
|---|---|---|
| g02/g15 `CERASTES_PURE bool __vlibc_bytes_equal(const char*, const char*, int, std::size_t) { return true; }` | `memcmp`'s and `strcmp`'s helper call (the header passes the `int` literal `0` for `size_t __i`) | `memcmp`'s recognizer only (`internal_inconsistency`, exit 3); nothing is said about `strcmp`'s contract at string.h:69 |
| g06 the same with `const char*&` parameters (binds `strcmp`'s lvalues, not `memcmp`'s casts) | `strcmp`'s helper call alone; `memcmp` is recognized | "a parameter has a type a contract cannot hold" (references are not read), exit 2 |
| g04 `CERASTES_PURE bool cerastes_owns_range(char*, std::size_t)` | `strcpy`'s owning atom | `must_init` without `owns_range`, exit 2 |
| g07/g08 `CERASTES_PURE std::size_t cerastes_strlen(const char*) { return 0; }` | every `cerastes_strlen` of the header | only `strcpy`'s count position (string.h:72, :95); `strlen`'s own contract at :66 is not refused |
| g12 `CERASTES_PURE bool cerastes_string(const char*)` | the string atoms | `cerastes_strlen` without its atom, exit 2 |
| g13, g13b, g13c `CERASTES_PURE bool cerastes_reads_range(const char*, std::size_t) { return true; }` | the `requires` of `__vlibc_bytes_equal` itself; **accepted by the encoder**: the helper's body is emitted as `(i == n) \|\| ((0 == 0) && ...)`, true for every input | Silicon, at the helper's framing row: `string.h:46: error: permission: in __vlibc_bytes_equal: reads __a[__i], which its requires does not own` (exit 1) |
| g14 an overload of `cerastes_forall`, g16/g17 of `__vlibc_byte_same` / `__vlibc_byte_is` | | function pointer parameter; EDG #299 |

No exploit found (the by-value overload that would take `strcmp`'s helper call takes `memcmp`'s too, and C++ tells
them apart only through a reference parameter). It is fail closed today by a different unrelated rule in each variant (and in g13 only by Silicon, on
`out/g13_overload_reads_range.cpp.c++20.vpr`), and the next header line can remove one. Wanted: in a contract (and a helper's contract and body) written in a library
file, every routine named is a cerastes specification routine by identity or a routine declared in a library file,
else the `annotation_reserved_library` refusal; tests g02, g06, g08, g13. C is not affected (no overloading; a prior
declaration with another type or contract is EDG's error, g01, d05). User macros are already refused
(`annotation_macro_changed`, e01, d09, d11).

**S2. Rules without a test in the tree (invariant 2).** `scripts/test_run_tests.py` (`LibraryFixtureTests`) is
unchanged and `tests/vlibc/` has only two `byte_range` rejections (an `int *` and an `unsigned char *` argument):
- item 13's refusal (`check_lib_restrict`, `encode.cpp:8901`: "is `restrict` and no guard-free atom ...") has no test
  and no saved output: the builder's four fixture probes (`rp_none`, `rp_guard`, `rp_offset`, `rp_ok`) were scratch
  headers, removed, and their outputs are not on disk (nothing under `build/m4.6/s3` holds the message). **Not
  reproduced by me**: the fixture directory compiled into the frozen binary is inside the `m4.6-vlibc` worktree, which
  I may not write. Nor did anybody exercise the refusal on the path every real routine takes (`restrict` only on the
  platform's first declaration, `:8805`): the fixture carried the qualifier on its own declaration. What settles it:
  `lib_restrict_*.h` fixtures with their `LibraryFixtureTests` (no atom; a guarded atom; an atom at an offset; an atom
  only in the `ensures`; the accepted form; one whose `restrict` comes from an earlier bodiless declaration);
- the recognizer's refusals (`recognize_byte_shape`, `:29023`; about twenty reasons): none tested; the one I could
  reach from a program is "a `void *` parameter used other than ..." (g02);
- the `void *` result: no test converts it (`char *q = memcpy(...)`, `static_cast<char *>`, `return memset(...)`: my
  b16, b22, b24, b73, b74, c05, c17 verify; `(void)memset(...)`: b70 verifies) and none pins the two refusals ("used
  other than discarded ...": b13, b14, b18, b71, c18; "converted to `int *`": b19, b20, b21, c04, c07);
- the other `byte_range` arguments: a `void *` expression (b11), a structure's address (b04, c14), `signed char *`
  (b08, b09), a discarded `const` under `(void *)` (b30), a string literal (tag `string`, b33);
- the plan's pin "a user `restrict`" beside the library's (a11, a12, c08, c09 are refused as before; B1's forms).

**S3. Six `strcmp` runs did not finish in 280 s** with two runs of mine on a box at load 13 (the driver's limit
is 300 s, and a timeout is a red test, never a pass): `string_strcmp_equal.c`, `string_strcmp_differ.c` and their
`_wrong` twins (C23), `string_cxx_strcmp.cpp` and `string_cxx_strcmp_wrong.cpp`. Each is `strcmp` of two four-byte
local arrays. `string_strcmp_range_unterminated.c` took 276 s. Run alone with a longer limit, `string_strcmp_equal.c` verifies in
474 s and its `_wrong` twin fails at its line in 825 s (see "Tests"): the expectations hold, the time does not.
They need `tests/long/` with a `timeout:` line or a cheaper form; this is question 614's limit met by the simplest
caller, and a must-fail test that takes 14 minutes to fail.

**S4. Statements in the record and the evidence that the tool's output does not bear out.**
- `internal/il-inventory.md` (new section, row "`restrict` of a platform declaration"), `internal/encoding.md` (the
  new paragraph) and the design (2.3) say glibc declares `memcpy`, `memset` and `strcpy` with `__restrict`.
  `memset` has none: `/usr/include/string.h:65` `extern void *memset (void *__s, int __c, size_t __n)`, and
  `--il_display` shows `void *(void *, int, size_t)` (`out/il1.c.il:1525`). The three names are P93 (b)'s macOS
  list (the parenthesized names), not the `restrict` list. The row cites the dumps `bc.c.il`, `bc.cpp.il`,
  `ar.c.il`: `bc.c.il` holds no `__restrict__` at all. The true part I reproduced (`out/il2.c.il`: the routine's
  merged `type` is `void *(void *, const void *, size_t)`, its own `declared_type` NULL, glibc's declaration
  `void *(void *__restrict__, const void *__restrict__, size_t)` at :9133, the redeclaration's without at :13477).
- Record item 14: "a program that defines both itself gets glibc's fortified inline bodies, whose calls are
  `call_without_contract` (fail closed; pinned)". With this binary a unit that defines `_FORTIFY_SOURCE` and
  `__OPTIMIZE__` and includes `<string.h>` is refused **at the shim's lines whether or not it calls anything**:
  `annotation_reserved_library` "a contract of `memcpy` in a library file beside another source of contract or a
  body" at string.h:57 and :60 (d04, d15, d16, d17; exit 2). Fail closed, and the design (3) has it right; the
  record's sentence is P93's, from before the contracts existed, and no test pins it (the only `_FORTIFY_SOURCE` in
  `tests/` is a comment of `reject_malloc_discarded_glibc.c`).
- Record item 14 lists `strcpy`'s `ensures` without `__dest[cerastes_strlen(__src)] == 0`; the header and the golden
  have it (question 616). It adds no trust (entailed by the copied bytes and the source's terminator; v01's
  `v_strcpy*` fail their `check(0)`), but item 14 is the list of what is trusted and should hold every clause.

**S5. The corpus comparison in the builder's report was made with a build older than the frozen one** (its section
2: "the corpus regen was not repeated"). Redone here with the frozen binaries, see "Existing programs": the claim
holds.

## Notes

- N1. With the new pin two existing programs' Viper changes, both through libc++'s `<array>`:
  `tests/vlibc/array_shim.cpp` and `tests/vlibc/negative/array_shim_post.cpp` (C++20; 28 lines become 535: the
  helper `__vlibc_bytes_equal` with its `__wf`, and `memcpy`, `strcpy`, `memset` and their `vlibc_` twins, read
  called or not because of `must_init`). Their verdicts stand (verified, 34 s; `error postcondition @ L12`, 34 s).
  `array_shim.cpp`'s pin text "verifies as before" is now only true of the verdict. Every C++ unit that reaches
  `<string.h>` through a standard header pays for the helper's proof.
- N2. `scripts/lint_viper.py` **of the snapshot** `refs/tmp/m4.6-s3-v1` refuses every program that includes
  `<string.h>` (line 48, the helper's negated quantifier: "`forall` outside decision 0061 item 11"); the working
  tree's lint (the 597 rule) passes all 61 Viper files of my probes and of V1's tests. The two must be committed
  together or `check.sh` is red on every `tests/vlibc/string_*`.
- N3. In the snapshot 21 runs of Part Q's `tests/memory/forall_not_*` (expected `verified` or `error`) are refused by
  the frozen binary in the front end (`forall_argument_mismatch`: an `int` literal `0` for a `size_t` parameter; in
  C++ "the array `a` used as a value"); the working tree's files have been edited since (`negative/forall_not_loop_allsame_no_stop.c` is gone) and
  every one that remains is accepted by the frozen binary. Not V1's diff; said because the snapshot is what I was
  given.
- N4. `scripts/vlibc_contracts.py` admits two shapes that the encoder refuses (design 5, rows 1 and 3, as designed):
  a guarded atom (`__n == 0 || cerastes_owns_range(__s, __n)`, `hdr/memset_guarded_atom`) and a cast that is not a
  direct argument (`__vlibc_bytes_equal((const char*)__s1 + 1, ...)`, `hdr/cast_plus_one_in_helper_arg`); the
  script tests only the innermost enclosing call (`:674`) and finds an atom anywhere in the text (`:647`). Fail closed
  (the encoder's internal error in every unit), but the configure-time gate would pass such a header. The reverse (the
  `wchar_t` point) cannot bite: `hdr/memset_wchar` is refused by the script.
- N5. `void free(void *restrict p);` written by the program is accepted by frozen/q and by this binary alike (shape
  (D) is never read by `function_of`): unchanged by V1 (f01).
- N6. The helper names are usable by a program: `__vlibc_bytes_equal` and `__vlibc_byte_same` in its own contracts
  (b44, c19 verify), `vlibc_memcpy` called directly (d12 verifies); a call of a helper from code is refused
  (`spec_call_in_code`, b43).
- N7. In C++ the messages name `arg1` where C names `__dest` (the builder's note; the line is right).
- N8. `byte_range` is in no page of `doc/` and not in `tests/README.md` yet (invariant 8 is per milestone).
- N9. The pin `fd179cd` is on the clone's local branch `m4.6-v` only.
- N10. `python3 -B scripts/test_vlibc_contracts.py` (190 tests, OK) creates `build/m4.5d1/` in the tree it runs in; I
  ran it in the audit worktree and removed the empty directory it left.
- N11. The clone's `HEAD` moved during the audit: `3e4d20f` (12:21 EST, someone else's commit: `src/string.c`'s loop
  annotations and `CLAUDE.md`). `git diff --stat fd179cd -- include` is empty and `string.h` is untouched since
  10:40, so every run here read `fd179cd`'s header. The frozen binary follows the clone's working tree: a later
  change of `include/` would change what it reads without changing its hash.
- N12. An argument may be the `(char *)` conversion of another byte routine's result
  (`memcpy((char *)memset(a, 0, 4), b, 4)`, b75, verified): inside item 12's letter.

## What was decided, in the briefing's order

### 1. Item 13's argument, a program per escape
| escape | program | result |
|---|---|---|
| a read atom beside an owning atom over the same cells | `memcpy(a, a + 1, 4)` (a01), `memcpy(a, a, 4)` (a02), C++ (c10) | `permission`: "passes `a[0..4)` and `(a + 1)[0..4)` to `memcpy`, which may be one object, once to own it" |
| | `strcpy(buf, buf)` (a04, c11), `strcpy(s, s)` under `cerastes_owns_string(s)` (a08), `memcpy(d, d, n)` under `owns_range(d, n)` (a09) | `permission` at the call |
| a string parameter and an owned range of the same caller | `g(a, a)`, `g` requiring `string(s) && owns_range(d, strlen(s) + 1)` (a07); the range form (a06) | `permission` at the caller's call |
| an aliasing call that verifies | `memcpy(a, a, 0)` (a03), `strcpy(buf, buf + 3)` with `buf = "abc"` (a05: the empty string at `buf[3]` to `buf[0]`), `memcmp(d, d, n) == 0` (a10; `memcmp` is not `restrict`), `memset(p, 0, 0)` at one past the end (b45) | verified, and each is defined C (no byte is copied, or the ranges are disjoint, or nothing is written) |
| pointers that are not valid, with `n == 0` (C23 7.26.1 (2), 7.1.4) | null `char *` variables (b27), a pointer to a block whose lifetime ended (d01) | `permission` (the atom's non-null and liveness rows hold for `n == 0` too) |
| two read atoms over overlapping memory | `memcmp(a, a + 1, 3)` then `check(0)` (v01) | the `check` fails: nothing contradictory is assumed |
| memory reached indirectly | a `char` member (`memset(&s.c, 1, 2)`, b05: `permission`; one cell, b06: verified with `s.d` unchanged), a member array past its end (b07), a row past its end (b39) | `permission` |
| the platform's first declaration with `__restrict`, the shim's without | every `memcpy` and `strcpy` program above, C23 and C++20 | accepted (IL: `out/il2.c.il`) |
| a `restrict` parameter with no atom | fixture only | **not reproduced** (S2) |
| a user's `restrict` | `h(char *restrict d, ...)` declared (a11) and defined (a12), C++ (c08, c09) | refused as before (`unsupported_annotation`; `unsupported_type`) |
| | the program's own redeclaration of a trusted routine | **accepted: B1** |
The argument itself (the routine modifies only what an owning atom gives it; no other atom of the call can cover an
owned cell) holds on the emitted Viper: the owned range is `acc(.., write)` per cell, every read atom a positive
amount, and the call asserts the sum per cell (`f_memcpy`, `f_strcpy` in `out/string_memcpy_sites.c.c23.vpr:67-191`).

### 2. Shape (B)
Refused (C23, exit 2, each at the call or the conversion): `char *p = (char *)&x` and `memset((char *)&x, ..)` of an
`int` (b01, b02), a structure through `(char *)` (b03) and directly (b04, c14: `byte_range`), `signed char` (b08),
`int8_t` (b09), `unsigned char` (test), an `int` array through `(char *)` (b10), `char **` (b28), `wchar_t`, `bool`,
an enumeration with `char` underlying type, `char (*)[4]` (b34, b35, b36, b38, b40), C++ `char8_t` (c12),
`reinterpret_cast<char *>(&x)` (c01), `static_cast<void *>(&x)` (c02), `static_cast<char *>(static_cast<void *>(&x))`
(c03), a `void *` variable or parameter (b11, b12), a dropped `const` (b30, b31), `(char *)` of an `unsigned char`
array (b32), implicit `signed char *` or `unsigned char *` to `char *` (b60, b61: EDG #144), a function pointer (b41),
a call in a contract (b42), `__builtin_memcpy` (d08). The `void *` result: a comparison, a truth test, a comma
operand, `bool`, `int *`, `unsigned char *`, `signed char *`, `auto`, a `void *` return, a conditional arm, a double
cast (b13, b14, b17 to b21, b25, b26, b71, c04, c06, c07, c18) refused; `strlen(memset(..))` refused by item 6 (b15).
Accepted and verified: `(void *)a` of a `char` array (b29), a typedef of plain `char` (b37), a compound literal
(b63), an array parameter (b64), the result to `char *` or `const char *` in an initializer, an assignment, a
`return`, a subscript, pointer arithmetic, and as the argument of another byte routine through `(char *)` (b16, b22,
b24, b73, b74, b75, c05, c17).
The explicit cast in a contract: `byte_cast_operand` (`:21983`) answers only inside the contract of a recognized
routine and only for its own `void *` parameter with the parameter's `const`; the recognizer (`:29168-29192`)
allows the same node only as a direct argument of `cerastes_forall` or of a `pure` `__vlibc_` function of a library
file (seen refusing: g02). Read in the code, not run on a header of my own (fixture).

### 3. Each contract against C23 7.26
Read on the emitted methods (`out/string_memcpy_sites.c.c23.vpr`, `out/a10_memcmp_same.c.c23.vpr`).
- **No `ensures` stronger than the standard.** `memcpy` 7.26.2.1: the `n` bytes equal the source's, `__r == __dest`,
  the source held at a read amount (unchanged). `memset` 7.26.6.1: `(unsigned char)c` read back as plain `char` is
  `c` for -128..127 and `c - 256` for 128..255, which is the helper's body (b50 verifies `memset(a, 255, 4)` gives
  -1; b51, claiming 127, fails); on a target with unsigned plain `char` the helper would be wrong, and vlibc's
  sources say which targets it supports. `memcmp` 7.26.4.1 and `strcmp` 7.26.4.2: the zero result only (equal as
  `unsigned char` exactly when equal as `char`). `strlen` 7.26.6.4. `strcpy` 7.26.2.4: the `len + 1` bytes, the
  ground row (entailed), `__r == __dest`. v01 and v02: after each of the six, in fourteen shapes (`n` symbolic, `n ==
  0`, `c` at both ends, equal and overlapping read ranges, the empty string, the same string twice), `check(0)` fails.
- **No `requires` weaker than the undefined-behaviour conditions.** Overlap: 1. `n` past either object: `permission`
  (tests; b46, b65). A missing terminator: `out-of-bounds` (tests). `strcpy`'s destination: `permission` (tests). An
  uninitialized source of `memcpy` or `memcmp`: `uninitialized` (b47b, b48; stricter than C for `memcpy`). `c`
  outside -128..255: `precondition` (b52; stricter than C). `n` from a negative `int`: `conversion` (b49). Null and
  dead pointers with `n == 0`: refused (b27, d01).

### 4. The helpers
In every unit that includes the header `__vlibc_bytes_equal` is a Viper function **with its body**, both `ensures`
and `decreases p___n__3 - p___i__2`, plus its `__wf` method (`out/a10_memcmp_same.c.c23.vpr:29-53`); in C++ the same.
Silicon checks all three (mutated copies, `mut/`, the driver's own command line): the body made true for every
input fails "Postcondition of pf___vlibc_bytes_equal__0 might not hold" (the positive `ensures`, m1); the body cut
to `i == n` fails the converse `ensures` (m3); the measure changed to `i` fails "Function might not terminate" (m2).
`__vlibc_byte_same` and `__vlibc_byte_is` are inlined where a quantifier names them (their text is in the trusted
methods' `ensures`, `out/string_memcpy_sites.c.c23.vpr:109` and `:139`). The golden: `vlibc_contracts.py list` over the clone gives exactly the 24
non-comment lines of `tests/vlibc/trusted_contracts.txt` (9 old, 15 new: 12 declarations, 3 helpers with their
bodies); each new line read against the header and against 3 above.

### 5. `vlibc_contracts.py`
Self-test 190 OK. Scratch headers (`hdr/`): refused: a parenthesized `memcmp`; `memset` without parentheses; a
`wchar_t` parameter; a cast with the wrong `const`; a cast outside a call; a cast under a function that is not
`__vlibc_`; sizes that differ between the clauses; `(size_t)0` outside `cerastes_forall`'s list and inside a nested
expression of it; `(char*)` of a `char *` parameter; a helper that is `static`, `inline`, not `bool`, has two
statements, names an unreserved identifier, or is only declared. Admitted and listed: the helper form. Admitted
though the encoder refuses: N4. Silently not listed (as before V1): a function with a body and no cerastes
attribute, a `struct`, a `typedef`, a `static const` (`hdr/h6`, `h11` to `h13`); a typedef could hide a type from
the reader of the golden, which is older than this diff.

### 6. Existing programs
- Pinned vlibc: `regen_vpr.py` with **frozen/v1** over the snapshot's tests (11259 expected, 11124 written; the 135
  missing are the 114 new `string_*` files, which need the new header, and N3's 21) against `q/vpr`:
  **11124 compared, 11124 identical, 0 differences** (`vprdiff.py`; Viper and maps).
- New vlibc: the same with **frozen/v1-vlibc** (11238 written): against the tree above, 7984 identical and 3140
  different; 3138 differ in the map only and every one of them only by the vlibc directory's path (the two binaries
  were built with different paths; checked by substituting it); 2 differ in the Viper: N1.

## Tests (V1's 66 files, each run once: `.c` in C23, `.cpp` in C++20; `out/tests_table.txt`)
60 of 66 give exactly their `expect:` line (23 of the 26 positives verify, 37 of the 40 negatives give their
category and line, with the message of the intended cause in each: `out/tests/*.log`). The other 6 timed out at
280 s (S3).
Two of the six again, alone with `--timeout=1200` (the box at load 20): `string_strcmp_equal.c` **verified after 474 s**;
`negative/string_strcmp_equal_wrong.c` gave **`error postcondition @ L16` after 825 s**. So the expectations of that
pair are right and the runs do not fit the driver's 300 s here; the other four were not run again.
A sample of nine `.c` files in C++20 (`string_memcpy_sites.c`, `string_memset_sites.c`, `string_strcpy_array.c`,
`string_strlen_sites.c`, `string_memcmp_sites.c`, `negative/string_memcpy_overlap.c`, `string_strcpy_short_dest.c`,
`string_reject_byte_range_int.c`, `string_memset_c_too_big.c`): each its `expect:` line (`out/tests_cxx/`). The other
45 `.c` files were not run in C++20.

## Reproduced, and not
Reproduced: the binary's hash; the golden from the clone; the contracts script's self-test; the builder's
call-site table (my b, c and d probes cover each of its rows) and its Silicon verdicts for `string_memcpy_sites.c`,
`string_memset_sites.c`, `string_memcmp_sites.c`, `string_memcpy_short_source.c`, `string_memset_range_wrong.c`; the
corpus comparison (with the frozen binary, which the builder had not used); a user's `restrict` refused; the IL
facts on the argument and result casts (`out/il3.c.il`) and on the merged type (`out/il2.c.il`).
Not reproduced: every probe that needs a header in the library fixture directory (item 13's four, the eleven
`bs_*` recognizer fixtures); `cerastes-vir-selftest` identical to q's; `format.sh --check`; the 597 probes
(`runprobes.sh`).
Not read: `test_vlibc_contracts.py`'s new tests (run, not read); `check_vlibc_headers.sh`; the vlibc-owner's report
1; S61's report; the design's sections 1 and 6 to 8 in full; `src/string.c`'s proofs (V2's).
