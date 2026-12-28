# Table 2: do the front end, gcc 16 and clang 21 agree on the type of an operand?

il-analyst-2, session b1. Front end `b1/frozen/c1/cerastes-fe`, gcc-16 / g++-16, clang-21 / clang++-21, `-std=c23` and `-std=c++20`, no other flag.

## Method
`operand-types/gen.py` writes operands over globals and, per operand, one line: `typedef __typeof__(E) X;` a bit mask of the candidate
types `X` is compatible with (C `__builtin_types_compatible_p(X*, C*)`, 271 candidates; C++ `__is_same`, 287), `sizeof(E)`, `__alignof__(E)`,
C++ value category. gcc and clang: read from `-S`; front end: initializer constants in `--il_display`; a rejected line is recorded.
**27,419 C and 29,741 C++ operands.** Raw: `raw-{c,cpp}.tsv` (every operand, all three; 7th column: what the `cerastes verify` front end options
refuse), `diff-{c,cpp}.tsv`, `cache/`, groupings `rep*.txt`, null-constant tables `npc-*.txt`. Rerun a grouping: `python3 rep2.py <this dir> c`.

| | agree | all three reject | differ | hang |
|---|---|---|---|---|
| C23 | 19,609 | 4,023 | 3,786 | 1 |
| C++20 | 20,668 | 7,978 | 1,095 | 0 |

**Two artifacts of the technique, removed.** C's compatibility builtin treats an enumeration as its integer type: `gen.py` uses twin
enumerations to normalise. The front end's builtin also calls two different enumerations with the same *fixed* underlying type compatible
(gcc, clang: 0), so `fix.py` reads the real type of those 261 rows from the IL (`realtype-c.json`). The builtin is refused in evaluated code
(`enk_builtin_operation`, checked with a sentinel).

**The driver refuses part of the C differences.** `verify_main.cpp` 657 adds `--diag_error=42,144,167,513,...`: 1,250 of the 4,024 differing C
operands that the raw front end accepts are errors under `cerastes verify` (mismatched pointers in `?:`, assignment, comparison). C++: 0.
"Behind a refusal" below: the declaration that the operand needs is refused in a verified file (bit-field, union, enumerator outside `int`,
`_Alignas`). A library header's declaration (`((struct iphdr*)0)->ihl`) is not so protected.

## A. All three accept and differ (C23), reachable through `cerastes verify` as far as the front end options go

| # | group | smallest operand | front end | gcc 16 | clang 21 |
|---|---|---|---|---|---|
| A1 | **u8 literal's element type** | `u8"a"`, `*u8"a"`, `u8"a"[0]` | `char[2]`, `char` | `unsigned char` | `unsigned char` |
| A2 | **C `__typeof__` drops `const`/`volatile`** of an lvalue that is not a plain name | `*g_pcc`, `*g_pvi`, `g_s.k`, `g_cs.v`, `g_cai[0]`, `*&g_cs`, `__func__` | unqualified | qualified | qualified |
| A3 | **computed `(void*)` null arm of `?:`** | `c ? (void*)(0,0) : p`; also `(void*)(int)(float)0`, `(void*)(0 && a)`, `(void*)(0 ? a : 0)`, `(void*)((void)0, 0)` | `int*` (arm's pointee: `sizeof *` = 4) | `void*` (1) | `void*` (1) |
| A4 | `?:` of `void` pointers and function / array pointers | `c ? g_fn : g_pcv`; `c ? g_pa : g_pca` (driver refuses the second) | `const void*`; `int(*)[4]` | `const void*`; `const int(*)[4]` | `void*` |
| A5 | unary `+` keeps the enumeration | `+g_E_i`, `+g_E_n` | `enum E_i`, `enum E_n` | `unsigned`, `int` | `unsigned`, `int` |
| A6 | enumerator of a fixed-underlying enumeration | `ES1`, `EC1`, `EU1` | the enum | the enum | `short`, `char`, `unsigned char` (same size) |
| A7 | alignment of a function | `__alignof__(f)` | 1 | 1 | **4** |
| A8 | alignment through `*&` (behind a refusal: `_Alignas`) | `__alignof__(*&al32)` | 4 | **32** | 4 |

**A1 is a wrong verification today, in evaluated code, not only under `sizeof`** (`headline/p4.c`, `p4.log`):

    int f(void) CERASTES_ENSURES(r, r == -1) { __typeof__(*u8"a") x = -1; if (x < 0) { return -1; } return 1; }
    int main(void) CERASTES_ENSURES(r, r == -1) { return f(); }

`frozen/c1/cerastes verify` prints "verified (2 functions; ...)"; the gcc 16 and clang 21 binaries exit 1 (`f` returns 1). `--std=c23` default.
The C++ `u8` is `char8_t` everywhere (no difference).

**Bit-fields** (behind a refusal in a verified file; reachable through a library's bit-field):

| group | smallest operand | front end | gcc 16 | clang 21 |
|---|---|---|---|---|
| assignment and `++`/`--` keep gcc's width type | `++s.b1`, `s.b3 = 0`, `s.b3 += 1`, `s.b3++` (C) | `int`, size 4 | **size 1** | size 4 |
| the same, C++ | `s.b1++` (prefix and `=`: rejected by the front end and clang, size 1 in g++) | 4 | **1** | 4 |
| clang's prefix `++` promotes | `++s.b16`, `++s.bl8` (`long : 8`) | `short` 2, `signed char` 1 | same as front end | **`int` 4, `long` 8** |
| gcc keeps a wide width through operators | `+s.ul40`, `s.ul40 << c` (`(T)-1` is 2^40-1 in gcc, 2^64-1 in clang) | `long` / `unsigned long` | **40-bit type** | 64 bits |
| enum bit-field promotion (C) | `+s.be` | `unsigned` | `int` | `int` |
| `?:` with an unsigned bit-field (C++) | `0 ?: s.ub3`, `c ? ES1 : s.ub1` | `int` | **`unsigned`** | `int` |

**Enumerators outside `int` (C; behind the refusal of the enumeration):** `EB0` (`enum { EB0, EBX = 0x100000000 }`): `long` / `enum E_big` /
`unsigned long`; `-EBX`, `+EBX`, `~EBX`: `long` (signed) against `unsigned long` in both compilers; `EBX + s.ll63`: three answers.

**C++20, all accept:** only bit-field differences (above) and `__func__` at file scope (an artifact: the operand was generated outside a
function). No enumeration, null-constant, qualifier or literal difference.

## B. One compiler rejects (nothing runs under that compiler)

| group | smallest operand | front end | gcc 16 | clang 21 | driver |
|---|---|---|---|---|---|
| mismatched pointers in `?:` (C) | `0 ? p : "abc"` | `int*` (the first pointer's type) | error | `void*` | refuses (#42) |
| integer arm that is no constant expression (C) | `c ? k_zero : ps`, `c ? (0,0) : pi`, `(int)(float)0` | the pointer type | error | the pointer type | partly (#42 for `k_zero`) |
| arithmetic and order on `void*`, function pointers (C++) | `pv + 1`, `pfn + 1`, `pv < fn` | accepts | accepts | error | accepts |
| `sizeof` of a function (C++) | `*g_fn` | 1 | 1 | error | accepts |
| `< nullptr` | `"a" < nullptr`, `0 < nullptr` | `int` | C: accepts `"a" <` | error | accepts |
| `?:` of `0` and `nullptr` | `1 ? 0 : nullptr` | `nullptr_t` | error | C: error; C++: `nullptr_t` | accepts |
| comma over a bit-field member (C) | `(0, s).b1` under `typeof`/`sizeof` | accepts | error | error | behind a refusal |

The other way round (front end rejects, a compiler accepts; fails closed): C++ `sizeof(s.b1 = 0)` (gcc accepts), `c ? cint : s.b1`,
`__builtin_choose_expr` in C++, `g[fn_pointer]` in C++.

## Null pointer constants as an arm of `?:` over `int*`, `const int*`, `struct S*`, a function pointer (C23; `npc-c.txt`)

- **All three take it** (72 spellings): `0L 0u '\0' false (int)0 (int)0.5 Z_E EI0 sizeof(x)-sizeof(x) 0&&1 !1 1==0 1-1 -0 +0 ~-1 (0)
  __builtin_offsetof(S,m) __extension__ 0 _Generic(..) (E)0 'a'-'a'`, and `(void*)0 (void*)(0) (void*)0L (void*)false (void*)(int)0
  (void*)(int)0.0 (void*)(1-1) (void*)Z_E (void* const)0 (void*)(const int)0 (void*)(1==0)` and their kin.
- **Front end and clang take it, gcc rejects the program** (15): `(int)(float)0 (long)(double)0 k_zero k_lzero 0&&c 1||c 0?c:0 1?0:c (c,0)
  ((void)0,0) (0,0) 0*c c*0 c-c 0&c`.
- **Front end takes it, gcc and clang do not** (5, the dangerous ones; `sizeof *` 4 against 1): `(void*)(int)(float)0 (void*)(0&&c)
  (void*)(0?c:0) (void*)((void)0,0) (void*)(0,0)`.
- **Nobody** (15): `(void*)k_zero (void*)nullptr (void*)(void*)0 (void*)(int*)0 (void*)1 (void*)c (const void*)0 (volatile void*)0` ...
- C has no `__null` (all reject). C++20: no spelling is accepted by all three with a different type.

`headline/key1.c` with `key1.values` shows the sizes of A3 (`v01` to `v05`: 4 / 1 / 1), the bit-field rows and A7/A8.

## `_Alignof` of an expression against the object's alignment
All three answer the **object's** alignment for a name, also parenthesized (`al32` with `_Alignas(32)`: 32; `al16c`: 16; member `a16.c`
with `_Alignas(16)`: 16), and the type's for `al16c[0]`, `*al16c`, `al32 + 0`, `(0, al32)`, `c ? al32 : al32`, assignment, `++`, casts.
Only `*&al32` differs (gcc 32). So `alignof(expr)` is not the type's alignment: taking it from the type would be wrong for names.

## Operands that stop or crash the front end (found on the way; fail closed)
- loops for ever (no answer in 150 s): `sizeof(c ? (0x100000000 + "a") : 1.0f)` (C; an error path; `EMX + "a"`).
- SIGSEGV: see `sizeof-operand-lost.md`, `decltype(_Generic(..))`.

## Parameters (by hand, `headline/p.c`, `q.c`)
Array, function, `const`, `volatile`, structure and `register` parameters agree, except A2 (`*cs` of `const char cs[]` loses `const`).

## Not generated
`_Generic` and `__builtin_choose_expr` as operands (only as null-constant spellings), statement expressions, compound literals, calls,
`__datasizeof`, vector, `_BitInt`, `_Complex` (only the literal `1.0i`), library names, lambdas, templates and dependent operands,
`new`/`delete`, classes with constructors or conversion operators, `_Alignof(type)`, more than two levels (two levels: a random sample of
9,000, seed 20261227, plus 45 shapes over each bit-field), local variables (all operands are globals), `-std=gnu*` or other flags, x86-32 or
other targets. Candidate types lack `const void`, `volatile void*`, `char[10]` and gcc's bit-field types: such answers read "OTHER".
Whether the encoder refuses an operand that the front end accepts was not checked, except the programs in `headline/p2.c` to `p7.c`
(p2 bit-field, p3 enumerator outside `int`, p5 `_Alignas`, p6 mismatched arms, p7: refused; p4 verified).
