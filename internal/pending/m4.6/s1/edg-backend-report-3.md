# edg-backend report 3: P93 (probes a to f), 2026-12-15, build at b646f329 (baseline binaries; `src/` and `include/cerastes.h` untouched by me)

Marks: [R] read in code or output produced this session (command or file:line given); [I] inferred.
Scratch and every probe file: `build/m4.6/s1/p93/` (tools in `p93/tools/`: `v.sh` = today's `cerastes verify` through the
regeneration hook, `il.sh` = `--il_display`, `fe3.sh` = the header-check configuration, `v2.sh` = the second build below).

## 0. Outcome in one table

| Probe | Outcome row it selects | STOP? |
|---|---|---|
| (a) literals | Bytes and length are positively identifiable at every value site (`ck_string`, fields below); every non-value site is told apart by IL position. Rows: items 2, 8, 10 as written. Two facts differ from the plan's text: **`"abc"[1]` is NOT folded** (a subscript on the literal; item 10's "subscripted, with the bound row" covers it), and C truncates `char s[2] = "abc"` in the front end (the constant already has length 2). | no |
| (b) `<string.h>`, `<cstring>` | Plain declarations: item 14 as written. **No asm label, redirect, `noexcept`-less spelling problem or builtin fold on any of the six.** Fortified forms are not active under the driver's options; `-D_FORTIFY_SOURCE` is refused by the driver already (reserved identifier), and a program that `#define`s `_FORTIFY_SOURCE` and `__OPTIMIZE__` itself gets `call_without_contract` (fail closed). The macOS spelling `(memcpy)` is needed by the side session: `vlibc_contracts.py` must admit it. | no |
| (c) conversions | Each of the six forms is an `eok_cast` node naming both types. Items 12 and 15 as written. C++ needs a cast in the shim's contract text (EDG error #167): see finding F3. | no |
| (d) `main` | `main(int, char **)`, `char *argv[]`, `main(int)` and the three-parameter form are ordinary parameters (`p_argc: Int, p_argv: Ref` ...), none of them the entry. Item 17 as written. | no |
| (e) helpers | The recursive helper with a body in the shim is accepted, encoded and verified silently in C23 and C++20 under the driver's library-file rules. `inline` suffices for the header (native: clean, 2 compilers, 2 languages, -O0/-O2, two units); only a native CALL of a helper in C needs `static inline`. | no |
| (f) the draft through today's driver | Every refusal is one of items 12 to 15's lifts **except one: F1 below (a Part A finding)**. | **F1 is a finding to fix in Part A; no STOP** |

## 1. Findings the orchestrator must see (loudest first)

**F1. A form item 1 says is "accepted today" is refused: a two-class `cerastes_forall` over a narrow integer element in a loop invariant (or `check`).**
`cerastes_forall(byte_same, dest, src, i)` with `const char *` (also `signed char`, `unsigned char`, `short`, `unsigned short`) in a `CERASTES_INVARIANT`
gives `error #cerastes-unsupported_annotation: a quantifier in a loop invariant or a check whose function does arithmetic on a read of a class other than
the first ... (decision 0061 item 3) ... question 261`. The same function over `int`, `unsigned` or `long` elements verifies (`tests/memory/forall_copy_loop.c`
is the `int` form). The same quantifier in a `requires`/`ensures` is accepted. [R] Minimal pairs in `p93/f/min/`: `m_int_int.c` and `t_uint.c`, `t_long.c`
accepted; `m_int_char.c`, `t_char.c`, `t_schar.c`, `t_uchar.c`, `t_short.c`, `t_ushort.c` refused; `one_class_char.c` (one class) and
`two_class_char_cmp_mixed.c` (contract only) accepted. `size_t` indices and counts are NOT the cause (`m_sz_sz.c` accepted).
Cause [R]: `forall_later_class_arithmetic` (`src/backend/encode.cpp:20977`, called at `:21346-21353`, the refusal text at `:21359`) counts a
`Expr::Kind::Convert` over the second class's read as arithmetic (`:20993`-`:20999`); the integer promotion `char -> int` of `b[k]` is such a conversion. `src/vir/check.cpp`
has the same rule ("as check.cpp" in the comment) [I: not read]. This blocks every copy-loop invariant of `memcpy`, `memcmp`, `strcmp`, `strcpy` (4 invariants in
my user-form bodies, lines 46, 60, 88, 111 of `p93/f/strfn.c`). Fix in Part A (plan item 1 says "encodes nothing new"; this one does): a widening conversion
of a plain read is not arithmetic. Without those four `forall` conjuncts the whole user-form file is accepted (section 5).

**F2. `"abc"[i]` and `"abc"[1]` are not folded.** The plan, the notes and the briefing assume the constant subscript folds. In both C23 and C++20 the IL is
`eok_subscript` over `eok_array_to_pointer` over `enk_constant` (a `ck_string`, type `char [4]` / `const char [4]`), the index an `ck_integer` 1
[R: `p93/a/cases/index_const.c23.il`, `index_const.c++20.il`]. Today's refusal: `an element of an array that is not a local, a global or a static local array ... (a string literal: M4.6, decision 0063 item 1)`.
Item 10's "subscripted, with the bound row" is therefore the only route; there is no fold to lean on.

**F3. In C++ the draft shim's contract text does not compile**: `__vlibc_bytes_equal(__s1, __s2, 0, __n)` passes `const void *` to a `const char *` parameter:
`error #167: argument of type "const void *" is incompatible with parameter of type "const char *"` at the draft header lines 60 and 83 (memcmp and vlibc_memcmp),
in both the header-check and the driver configuration [R: `p93/tools/v2.sh p93/b/decl.cpp`]. C accepts it. Item 12 says the encoder reads the `void *`
parameter "in its atoms, quantifier and helper arguments" as plain `char`; that is not enough: the FRONT END refuses the call in C++. Either the shim spells
a cast (`(const char *)__s1` or `static_cast`) in the contract and the encoder accepts that explicit `eok_cast` void*->char* in a helper argument of a trusted
contract (probe (c): the node names both types), or the helper takes `const void *` and casts inside its body (a body cast in a `pure` function: M8-ish). This is a record item
for the orchestrator's advisor; I would take the first.

**F4. Today's `scripts/vlibc_contracts.py` refuses the side session's draft header five ways** (it is run at configure time; the configure of any build against the draft FAILS):
`#define` in a shim (my stand-ins; the draft itself has none); `(memcpy)`/`(memset)`/`(strcpy)` ("the tag names `memcpy` but the declaration below it declares `(no function)`");
`void *` contracts of shapes other than (A)/(D) (item 12); helper functions with a `CERASTES_PURE`/contract and a body but no tag ("a contract without a cerastes:trusted-contract tag");
`vlibc_strcpy` "tagged trusted but vlibc has no trusted `strcpy`" (the same parenthesis cause). [R: `p93/cmake2-configure.log` first attempt]. Part V must lift all of them.

**F5. A `cerastes_*` macro cannot be defined in a shim**: `error #cerastes-annotation_macro_changed: the macro "cerastes_string" cannot be defined here` [R]. So the atoms
`cerastes_string`/`cerastes_strlen` must be builtins of `<cerastes.h>` (they will be: item 3) and no stand-in macro in vlibc is possible while record 0075 is not built.

**F6. `__func__`/`__PRETTY_FUNCTION__`** are `enk_variable`s of an implicit `static const char[N]` function-local (refused today: `an element of "?", which is not an array local of this function`),
not literals. After Part C item 11(b) they become `static const` char arrays: a read-only block with a content: [I] check that the plan wants them accepted.

## 2. Probe (a): string literals

Commands: `p93/tools/v.sh` on 48 case files in `p93/a/cases/` (output `p93/a/verify-today.txt`), `p93/tools/il.sh` (il_display per file), `p93/tools/strsites.py`, `p93/tools/fn.sh`. [R]

**The value constant.** `a_constant` kind `ck_string` (`il_def.h:5055-5110`): `variant.string.length` (bytes, terminator included "if any"), `.value` (target bytes, **unsigned**: `"\xff\x80"` prints `"\377\200"`;
plain char is signed so the encoder must map 255 to -1, 128 to -128), `.literal_kind` ("ordinary string literal", "UTF8 string literal", "wide string literal", "char16_t ...", "char32_t ..."), `character_kind` (`chk_char`,
`chk_wchar_t`, `chk_char8_t`, `chk_char16_t`, `chk_char32_t`, `il_def.h:4548`), the constant's type `char [N]` (C) or `const char [N]` (C++) with `N == length` (`"a\0b"` is `char [4]`, value `"a\000b"`, length 4: an embedded zero is in the bytes and the length).

| Site | IL shape (cited from il_display) | Today's encoder (hook) | Identifiable? |
|---|---|---|---|
| argument `use("arg")` | `enk_constant` of type `const char *` whose constant is `ck_address`, `address.kind: abk_constant`, `address.offset: 0`, `constant:` the `ck_string`; the `expr` is eok_cast(const) of eok_array_to_pointer of `enk_constant ck_string` (`implicit_cast: TRUE`) [`a/cases/arg.c23.il`] | not reached (`call_without_contract` for the bodiless `use`) | yes |
| pointer local `const char *p = "loc"` | `dynamic-init` `dik_constant` -> `ck_address abk_constant` -> `ck_string` [`ptr_local.c23.il`] | `encode.cpp:13696` "a constant that is not an integer or a bool" | yes |
| pointer global `const char *g = "glob"` | variable `init_kind: initk_static`, constant `ck_address abk_constant` -> `ck_string` [`ptr_global.c23.il`] | `encode.cpp:15136-15138` "the address of a string literal or of a constant (M4.6)" (C and C++) | yes. NOTE `abk_constant` is also `abk_temporary`'s neighbour at 15136: the encoder must check the target constant is a `ck_string` |
| array local, exact fit `char s[4]="abc"` | `dynamic-init` `dik_constant` of the `ck_string` (type `char [4]`, length 4) | `encode.cpp:3698` | yes |
| array local, C `char s[3]="abc"` (no terminator) | `ck_string` of type `char [3]`, **length 3** (the FE drops nothing here: C allows it) | `:3698` | yes: length 3 = N, no terminator |
| array local, shorter `char s[8]="abc"` | `ck_string` type `char [8]`, `length: 4`, `partial_aggr_value: TRUE` | `:3698` | yes: the rest is zeros (partial_aggr_value) |
| array local, longer `char s[2]="abc"` | C: `warning #1828-D: string literal too long -- excess characters ignored`; the constant is `char [2]`, **length 2, value "ab"** (already cut); C++: `error #144` (no IL) | `:3698` (C) | yes (C: the FE cut it; the warning is dropped in system files only: in a user file it is a warning, which cerastes accepts unless `--diag_error` says otherwise: [I] check the driver's `--diag_error` list: #1828 is not in it) |
| array local, unsized `char s[]="abc"` | `char [4]`, length 4 | `:3698` | yes |
| array global `char s[]`, `char t[8]` | `variable` `init_kind: initk_static`, `constant:` the `ck_string` (C: `char [4]`; C++: `const char [4]` for the literal, the variable's own type `char [4]`) | `:16672` | yes |
| array `static` local | same as global (`initk_static`) | `:16752`, `:16852` | yes |
| `"abc"[i]`, `"abc"[1]` | `eok_subscript` of `eok_array_to_pointer` of `enk_constant ck_string` (`index_var.c23.il`, `index_const.c23.il`): **not folded** (F2) | `encode.cpp:2434-2435`, `:1801` | yes |
| adjacent `"ab" "c"` | one `ck_string` `"abc"`, length 4 (`lits.c23.il`) | `:13696` | yes (concatenated before IL) |
| embedded zero `"a\0b"` | one `ck_string` `"a\000b"`, length 4 | `:13696` | yes (length is authoritative, not strlen) |
| `u8"..."` | C23: `character_kind: char`, `literal_kind: UTF8 string literal`, bytes `"ab\303\251"` length 5; C++20: type `char8_t` (`const char8_t *` does not convert to `const char *`: error #144 in the front end) | `:13696` | yes, told apart by `literal_kind`/`character_kind` |
| `L"ab"`, `u"ab"`, `U"ab"` | `character_kind: wchar_t/char16_t/char32_t`, `literal_kind: wide/char16_t/char32_t string literal`, length 12/6/12 in BYTES, type `int [3]`/`unsigned short [3]`/`unsigned int [3]` (C) | `:13696` | yes (all stay refused: M8) |
| **no value: `assert(i > 0)`** | the expansion's `__assert_fail("i > 0", "file", line, "f")` is a call whose literal arguments are `ck_address abk_constant`; the whole conditional is matched by `glibc_assert_condition` (`encode.cpp:34170-34247`) / `sdk_assert_condition`; "the arguments ... are never encoded" (`:34386`) | accepted (`nv_assert.c`, `nv_assert.cpp` pass the hook) | yes, by matcher: only the exact system expansion; anything else stays refused |
| **no value: `static_assert(1, "msg")`** | a `static-assertion` entity in a `stmk_decl`: `condition:` constant 1, `string_literal:` the `ck_string` (a field of the entity, not an expression node) [`nv_static_assert.c23.il:9156`] | accepted | yes, by IL position (never an `enk_constant` in an expression tree) |
| **no value: `[[deprecated("old")]]`** | the attribute's argument constant (`aak_constant`, `value: "old"`, `nv_attr_dep.c23.il:487`) | accepted | yes, by position |
| `__attribute__((section("xx")))` | accepted by EDG; `error #cerastes-unsupported_attribute: ... "[[section(<aak_constant>)]]" ... can change what the code means (decision 0011 item 7)` | refused for the attribute, not for the literal | yes |
| `sizeof("abc")` | `unsupported_type: type "char [4] (an array type in sizeof ...)"` (C), `"const char [4]"` (C++) | `computed_type_reason` (decision 0592/S15 home) | the operand is an `enk_constant` ck_string with no `bound_constant` (il-inventory); stays refused |
| `(long)"abc"`, `"abc" != 0` | `encode.cpp:13696` | refused | yes |

Rows selected: items 2, 8 and 10 as written. Nothing here is a STOP: **each non-value site is either a matcher-recognized system expansion (assert) or does not appear as an expression-tree node at all (static_assert, attributes)**.
Positive identification for a value site is therefore "an `enk_constant` whose `constant` is a `ck_string` or a `ck_address` with `abk_constant` pointing at one, reached by walking an expression tree outside the assert matcher", and `literal_kind`/`character_kind` select the plain-`char` forms.

## 3. Probe (b): `<string.h>` and `<cstring>`

Draft shim: **the side session's, read at `m4.6-string` `c0b172f`** (`8cccfdc` plus a test and a CLAUDE.md clause; header unchanged between them). Copies read by me: `p93/b/shim/vlibc/string.h` (the header), `p93/b/string.c.side` (src/string.c);
the side session's report (`/home/mborland/Documents/cerastes/vlibc/build/m4.6-string-report.md`) read with `cat`. Draft contents [R]: guard `VLIBC_STRING_H`, `#include_next <string.h>`, `<stddef.h>`, `<cerastes.h>`, one `extern "C"` block holding the three helpers (`__vlibc_byte_same`, `__vlibc_byte_is`, recursive `__vlibc_bytes_equal` with `CERASTES_REQUIRES`/`CERASTES_DECREASES(__n - __i)`), then each of the six under its tag, with `(memcpy)`, `(memset)`, `(strcpy)` parenthesized (macOS: `<secure/_string.h>` makes them function-like macros in C), then the six `vlibc_` twins.
The atoms `cerastes_string`/`cerastes_strlen` are in it already (item 3's); today's `<cerastes.h>` has no such names, so for the front end I used `-D` stand-ins on the command line (`cerastes_reads_range((s),1)` and `((size_t)0)`) and, for the driver, textual substitutions of the header (`p93/b/string.H0.h` .. `string.H3.h`).

What the platform declares (glibc 2.43 `/usr/include/string.h`; libc++ 21 over it in C++) [R: `p93/b/inc.c23.E`, `inc.cpp20.E`]:

| Name | C23 (glibc) | C++20 (glibc + libc++) |
|---|---|---|
| memcpy | `extern void *memcpy (void *__restrict, const void *__restrict, size_t) __attribute__((__nothrow__)) __attribute__((__nonnull__ (1, 2)))` | the same with `noexcept(true)`; `<cstring>`: `using ::memcpy __attribute__((__using_if_exists__))` |
| memset | `(void *, int, size_t)` nothrow, nonnull(1) | `noexcept (true)`, nonnull(1) |
| memcmp | `(const void *, const void *, size_t)` nothrow, `__pure__`, nonnull(1,2) | same |
| strlen | `(const char *)` nothrow, pure, nonnull(1) | same |
| strcmp | `(const char *, const char *)` nothrow, pure, nonnull(1,2) | same |
| strcpy | `(char *__restrict, const char *__restrict)` nothrow, nonnull(1,2) | same |

- **asm labels / redirects**: none on any of the six (no `asm`, no `__REDIRECT` in either preprocessed output) [R: grep of both `.E` files]. Not the "STOP" row.
- **`noexcept` mismatch** in C++: `warning #541-D: allowing all exceptions is incompatible with previous function` at each redeclaration (as for `exit`). `scripts/check_vlibc_headers.sh` already passes `--diag_suppress=541` for C++; no new spelling. [R]
- **`__restrict`**: the redeclarations in the draft drop it (it is not part of the type, EDG accepts). The platform's own declaration keeps it, and today that is refused: in C at the first call (`unsupported_annotation: the parameters __dest, __src of "strcpy" are restrict ... (decision 0064 item 19)`), in C++ at the declaration itself, even uncalled (`unsupported_type: type "char *" (a restrict-qualified pointer)`, `encode.cpp:691` / `:4932`), so in C++ any program including `<string.h>` through the shim dies until item 13 [R: `call_strlen.cpp`]. Item 13's lift is needed in both modes.
- **`__attribute_pure__`, `__nonnull__`, `__nothrow__`**: no diagnostic anywhere [R: `call_len2.c/.cpp` verified]. [I] they are in a system file; the encoder does not read them.
- **Inline/fortified bodies**: not present by default. glibc's fortified `memcpy`/`strcpy` are `gnu_inline` functions (`extern __inline __attribute__((__always_inline__, __gnu_inline__, __artificial__))`, body calling `__builtin___memcpy_chk`) and appear only when `__USE_FORTIFY_LEVEL > 0`, i.e. `_FORTIFY_SOURCE > 0` **and** `__OPTIMIZE__`. [R: `fort.c23.E` line 1454-1456, `-E` of a file that defines both before `#include`.]
- **What does the driver pass?** `-D__CERASTES__=1`, `--clang_version`, system include dirs, `--c23|--c++20`, diag options (`verify_main.cpp:466-509`, `--cerastes_print_edg_command`). Neither `_FORTIFY_SOURCE` nor `__OPTIMIZE__` is defined (`p93/b/macros.c` `#ifdef ... #error` passes C23 and C++20); `-O2` is refused (`option "-O2" is not supported by "cerastes verify"`); **`-D_FORTIFY_SOURCE=2` and `-D__OPTIMIZE__=1` are refused by the driver itself: `cerastes: error: -D of _FORTIFY_SOURCE is not supported: it is a reserved identifier ... (decisions 0008 item 2, 0011 ...)`, exit 2** [R: `cerastes verify macros.c -D_FORTIFY_SOURCE=2`, `-D__OPTIMIZE__=1`; rule at `src/driver/edg_args.cpp`].
- **A program can still turn it on in its source**: `#define _FORTIFY_SOURCE 2` and `#define __OPTIMIZE__ 1` before `#include <string.h>` are accepted silently by today's driver; with the shim in place the fortified `strcpy` body precedes the shim's redeclaration and the call then fails **closed**: `error #cerastes-call_without_contract: the call to "strcpy" cannot be verified` [R: `p93/b/fort3.c` vs `nofort3.c` through the second build]. The side session's finding agrees: the plain redeclaration compiles after glibc's fortified forms on Linux with gcc and clang (`-O2 -D_FORTIFY_SOURCE=2/3`), and macOS needs the parenthesized spelling for `memcpy`, `memset`, `strcpy` (from Apple's Libc source, simulated on Linux, not tested on a Mac).
- **Builtin folding**: `strlen("abc")` stays a call of the routine `strlen` (`eok_call` of `enk_routine strlen`, argument `enk_constant` abk_constant) in C23 and in C++ (`std::strlen` is `using ::strlen`); **`__builtin_strlen("abc")` folds to `ck_integer 3UL`** [R: `fold.c23.il`, `fold.c++20.il`].
- **`<cstring>`** under the shim: `#include <cstring>` then `<string.h>`: fine (call_len2.cpp verified).

**Outcome rows:** plain declarations -> item 14 as written. Fortified form: not active under the driver; a program's own `#define` of the two macros yields `call_without_contract`; **recommended: no driver change** (fail closed already) [I: the record may add a pin test]. The one spelling the ordinary compilers need: the parentheses on `(memcpy)`, `(memset)`, `(strcpy)` (macOS) -> `vlibc_contracts.py` must admit exactly that spelling (F4). No asm label -> not a STOP.

## 4. Probes (c), (d), (e)

**(c) Conversions** [R: `p93/c/conv.c`, `conv.cpp`, `p93/tools/casts.py` over their il_display]:

| Form | node | compiler_generated |
|---|---|---|
| C implicit `take(c)` (`char *` -> `void *`) | `eok_cast` `char *` -> `void *` | TRUE |
| C cast `(void *)c` | same node | no |
| C `const char *` -> `const void *` at a call | `eok_cast` | TRUE |
| C implicit `char *d = v` (`void *` -> `char *`) | `eok_cast` `void *` -> `char *` | TRUE |
| C cast `(char *)v` / `(const char *)cv` | same | no |
| C++ implicit `take(c)`, `static_cast<void *>(c)`, `(void *)c` | `eok_cast` `char *` -> `void *` | TRUE for the implicit one |
| C++ `static_cast<char *>(v)`, `(char *)v`, `static_cast<const char *>(cv)` | `eok_cast` `void *` -> `char *` | no (a C++ implicit `void *` -> `char *` does not exist) |

Each node names both types (operand node's `type` and the node's `type`). Today's encoder refuses all of them: `encode.cpp:22230` "a conversion to or from a pointer type", and `void *` as a type of a user declaration at `:691`-ish (`unsupported_type`). Outcome: yes -> items 12 and 15. (The `static_cast` and C cast are indistinguishable in the IL, which is fine for the rule.)

**(d) `main`** [R: `p93/d/`]: `main(int, char **)`, `main(int, char *[])`, `main(int, char **, char **)`, `main(int)`: each `method f_main__0(p_argc__0: Int, p_argv__1: Ref ...)` in Viper (an ordinary method; `argv[0] == 0` reads `loc(block_of(argv), offset_of(argv)+0).v_ptr_schar` under `assert perm(...)`, in `m6`), no `program_start`; only the parameterless global-namespace `main` is the entry (`encode.cpp:40271` `fns_[r]->params.empty()`), and `src/vir/check.cpp:1270` (`entry()`: "no parameters, the main(argc, argv) forms are M4.6's") is the unreached backstop. The parameters are ordinary ones in C23 and C++20 (`il_display`: `main_routine` set; params are ordinary `is_parameter` variables). Outcome: item 17 as written.

**(e) CERASTES_PURE helpers in the shim.**
- Native, the header-check flags (`-Wall -Wextra -Werror`, vlibc's CI flags; C23/C++20), two units of one program (`p93/e/u1.c`, `u2.c`, `u2call.c`), gcc-16 and clang-21, -O0 and -O2: **the draft header (`CERASTES_PURE` = `inline`) compiles clean and runs in all 8 combinations when no program calls a helper** (helpers appear only in contracts, which expand to nothing). A program that CALLS a helper in C: link error `undefined reference to __vlibc_bytes_equal` with gcc and clang at -O0 and with gcc at -O2 (an `inline` definition without an external definition); clang -O2 inlines it; C++ is fine. **`static inline` in the header builds and links in all cases** (`p93/e/st/`). So the header can use `inline` (what `CERASTES_PURE` gives); nothing needs `static`, unless a native program must call a helper, which no one is meant to do.
- Through cerastes (driver, library-file rules, the second build, helpers in `p93/b/string.H3.h`): accepted and encoded: Viper has `function pf___vlibc_bytes_equal__0(...)` and its `__wf` method; `byte_same`/`byte_is` are inlined by `cerastes_forall` and need no function. `cerastes verify` of a caller (`call_len2.c`, `.cpp`): `verified (2 functions ...)` in C23 and C++20, 4 to 6 s, no diagnostic [R]. In the user-code form the three helpers verify too (section 5).
Outcome: yes -> item 14's helpers. Not a STOP.

## 5. Probe (f): the draft through today's `cerastes verify`

**How:** (1) user-code form, no build: `p93/f/strfn.c` (my_strlen, my_memcpy, my_memcmp, my_strcmp, my_strcpy, my_memset, the three helpers) with the atoms as ranges over an extra count (`len`), bodies copied from the side session's `src/string.c` in index form with `size_t` counts, `n - i` measures, the arithmetic unsigned compare, a `char` byte computation for memset; (2) library form: a **second build** `p93/cmake2` (out dir `p93/out2/`; cost: configure plus `ninja -j 8` **1m07s wall**) against a scratch clone `p93/vlibc-draft` (`git clone --shared`, local branch `p93` at `8cccfdc`, header variants H0 to H3 copied in as working-tree edits; nothing committed beyond the side session's commit). Today's `vlibc_contracts.py` refuses the draft (F4), so the second build is configured from a **copy of the sources at HEAD** (`p93/srcbase`, `git archive HEAD`) whose `scripts/vlibc_contracts.py` is a stub that writes a fixed names table (stdlib names plus the six and their twins). The stub is in the scratch tree only; the repository's script is untouched. Later edits by other agents do not reach this build.

**User-code form results** [R]:
- `strfn.c` as written: 4 refusals, all F1 (the four copy-loop invariants).
- `strfn2.c` (the same file with the four two-class `cerastes_forall` conjuncts deleted from invariants): **accepted by the encoder in C23 (`strfn2.c`) and C++20 (`strfn2.cpp`)**: `size_t` counts in ranges and quantifiers, the measures `len - i`/`n - i`, the recursive `bytes_equal` with `CERASTES_DECREASES(n - i)`, `size_t` parameters and indices, plain `char` reads/writes, `s[len] == 0`, `const char value = (char)byte`, `c % 256`, the unsigned compare written with `int` arithmetic, results `r == dest`. (Silicon was not run on these bodies: P93 asks for refusals.) So **item 1's claims hold except F1**.
- `f_void.c` / `f_void.cpp` (a user definition with `void *` parameters): `unsupported_type: type "void * (a pointer to void)"` at the parameter, C and C++ -> item 12/15 lift (the definition form of a byte-range routine).
- `f_void_param_only.c`: same refusal (`void *` parameter, no body use).
- `f_restrict.c`: `unsupported_annotation: the parameters dest, src of "my_strcpy_r" are restrict ... (decision 0064 item 19)`; `f_restrict.cpp` (`__restrict`): `unsupported_type: type "char *" (a restrict-qualified pointer)` -> item 13 lifts the library case only; a user's stays refused as the plan says.

**Library form results** (driver, second build) [R: `p93/tools/v2.sh`]:
- C23 with the draft shim (stand-in atoms substituted textually), a program calling the six (`b/decl.c`): 9 errors: `internal_inconsistency` for `memcpy`, `memset`, `memcmp` and the three `vlibc_` twins ("vlibc declares `memcpy` with a `void *` but its contract is neither an allocation ... nor a deallocation": `recognize_heap_shape`, `encode.cpp:27173`, run for every trusted routine at `:40088`); `unsupported_type` for the `void *`/`const void *` argument at each call; `unsupported_annotation: ... "strcpy" are restrict`. **All three are items 12 and 13's lifts.** (An earlier run had a `forall_argument_mismatch` that was my stand-in's `int` 0: not a refusal of the draft.)
- Without the three `void *` routines (H2/H3): `strlen`, `strcmp` accepted in C23; `strcpy` refused for `restrict` (C at the call, C++ at the declaration). C++ with `strlen` and `strcmp` only: accepted and verified.
- `src/string.c` (the side session's, `p93/vlibc-draft/src/string.c`) through the driver: each of the six `vlibc_<name>` definitions: `error #cerastes-annotation_reserved_library: vlibc_strlen is vlibc's own function: its contract comes only from vlibc's <string.h>, so a program cannot define it (decision 0048 item 5)` (`encode.cpp:27453`-`27618`) -> **item 15's lift**; the same `void *` internal inconsistencies; nothing else. The draft's bodies carry no loop annotations yet ("cerastes turns them into loop annotations" is Part V's).

**Refusal list, each with its home:**

| # | Refusal (tag, site) | Items 12 to 15 lift? |
|---|---|---|
| 1 | `internal_inconsistency` on any trusted routine with `void *` and a contract other than (A)/(D) (`encode.cpp:27173`, `:40088`) | item 12 |
| 2 | `unsupported_type` `void *`/`const void *` at a call or a parameter (`:691`-class vtype; calls: the argument conversion at `:22230`) | items 12, 15 |
| 3 | `unsupported_annotation` `restrict` on a bodiless declaration (`declared_restrict_params`, `:5385`, `:5585`, `:8490-8502`; VIR backstop `check.cpp:1541, 1856, 1918`) (C); `unsupported_type` restrict-qualified (`:691`, `:4932`) (C++) | item 13 |
| 4 | `annotation_reserved_library` on a definition of `vlibc_<name>` (`:27453-27618`) | item 15 |
| 5 | `scripts/vlibc_contracts.py` refuses the draft: `#define`, `(name)`, void* shapes, untagged helper contracts (F4) | item 14 / Part V |
| 6 | **F1** two-class narrow `forall` in an invariant (`:20977`, `:21346-21360`) | **not a lift: a Part A fix** |
| 7 | **F3** C++ `void *` to `const char *` in the contract text: a front-end error | **a record item** |
| 8 | F5 `annotation_macro_changed` for `cerastes_*` macros in a shim | no lift needed (builtins in `<cerastes.h>`) |
| 9 | `size_t` counts, quantifier, `n - i`, unsigned compare, plain `char` | none refused: item 1 holds |

## 6. My list of item 12 to 15 lifts and the encoder sites each touches [I where marked]

- **Item 12 (byte-range routine):** `recognize_heap_shape` (`encode.cpp:27173`) and its caller (`:40088`); `vtype` for `void *` parameters of a trusted routine; the argument conversion `char *` -> `void *` at a call (`:22230`, the pointer-conversion refusal) to accept exactly that conversion; the contract-text readers `range_pointee_ok` (range atom base), the quantifier/helper argument typing, `__r == __p` for `void *`; the range atom's base cast refusal (`:19426-19431`, `range_reject_base_cast.c`) [I]; the C++ explicit cast in a helper argument (F3); `scripts/vlibc_contracts.py` shapes; VIR `check.cpp` backstop for a byte-range method [I].
- **Item 13 (`restrict`):** `declared_restrict_params` and its three users (`:5385`, `:5585`, `:8490-8502`); `vtype`'s two restrict texts (`:691`, `:4932`, C++); `check.cpp:1541, 1856, 1918`.
- **Item 14 (the header):** `vlibc_contracts.py` (F4: parentheses, helper bodies/contracts without tags, `void *` shapes, the `#define` rule stays); `tests/vlibc/trusted_contracts.txt`; `check_vlibc_headers.sh` (nothing new: C23 clean, C++ with `--diag_suppress=541`); the F3 cast in C++.
- **Item 15 (vlibc sources):** `annotation_reserved_library` at `:27453`, `:27474`, `:27486`, `:27612`, `:27618`; "a file under `<vlibc>/src/` is a vlibc source file" in `verify_config`/`il_query` (`is_library_file`, `verify_config.cpp:111`) [I]; the one `void *` -> plain `char` conversion rule.
- **Not in 12 to 15, found here:** F1 (Part A, `:20977-21020`, `:21346-21360`, and `check.cpp`'s twin [I]), F2 (item 10's subscript is the only route), the literal sites for Parts A and C: `:3698`, `:16672`, `:16752`, `:16852`, `:13696`, `:15136-15138`, `:2434-2435`, `:1801`, `:188`.

## 7. Questions for the orchestrator (nothing blocks me; I stop after this report)

1. F1 is a Part A encoder change under a part that the plan sizes as "encodes nothing new": needs budgeting and a record line (item 1).
2. F3: the C++ cast in the shim's `memcmp` contract. I would take "the shim writes `(const char *)__s1` in the helper arguments and item 12 accepts that exact `eok_cast`".
3. F6: should `__func__` (a `static const char[]` local) be accepted under item 11(b) or refused? [I] it is a read-only block; the plan does not name it.
4. Fortify: leave the driver as is (fail closed) and pin `fort3.c`-style test, or add `-D_FORTIFY_SOURCE=0`? The evidence says nothing needs the driver change.

## 8. Commands and state

Commands (all from the worktree): `p93/tools/v.sh`, `il.sh`, `fe3.sh`, `fe2.sh` (the stock FE with the shim first), `v2.sh`; `build/cerastes --cerastes_print_edg_command c23|c++20`; `p93/tools/build2.sh` (cmake -S p93/srcbase -B p93/cmake2 ...; 1m07s); native compiles in section 4 (e). `src/`, `include/`, `scripts/`, `tests/`, `doc/` untouched by me (`git status` shows only the other owners' edits). No process left running by me. Scratch is 787 MB (`p93/out2`, `p93/cmake2`): safe to delete after the orchestrator has read this.
