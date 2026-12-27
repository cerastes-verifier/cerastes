This is a read-only survey; I wrote no files. In the tables, `C` is `/usr/lib/llvm-21/lib/clang/21/include` and `G` is `/usr/lib/gcc/x86_64-linux-gnu/16/include`. `R` means read on disk or probed with the installed compiler. `M` means from memory.

## Headline findings for the plan

1. **Some names need `<x86intrin.h>` in clang.** `<immintrin.h>` does not include `ia32intrin.h`; only `C/x86intrin.h:13` does. So `_bswap*`, `__bswap*`, `_popcnt32/64`, `__popcnt*`, `__bsf*/__bsr*`, `_bit_scan_*`, the rotates, `__rdtscp`, `__rdpmc`, `__crc32*` and `_cast*` are undeclared with `<immintrin.h>` alone (probed). gcc's `<immintrin.h>` does provide the ia32 names.
2. **cerastes verify has no target-feature flags.** `-m...` is refused (`src/driver/verify_main.cpp:315-319`), and `-D__BMI2__` is refused as a reserved identifier (`src/driver/edg_args.cpp`). Yet clang and gcc reject many of these calls at code generation without `-m` flags. So cerastes could verify a file that no compiler builds at baseline (table 6). `-fsyntax-only` does not catch this.
3. **gcc has no `_mulx_u32` on x86-64** (`G/bmi2intrin.h:91-101`, inside `#else /* !__x86_64__ */`). clang has it.
4. **Forms differ between compilers.** Several names are a macro in one compiler and a function in the other (`_tzcnt_u64`, `_andn_u64`, `_blsr_u64`, `_bswap`). The contract binding point therefore differs.
5. **Not checked:** whether EDG itself accepts each `__builtin_ia32_*`, `__builtin_bit_cast`, the `__target__` attributes, or answers `__has_builtin` as clang does. I did not run the front end. I found no mention of `immintrin`, `x86intrin` or `_addcarry` in `tests/` or `src/`.

## 1. Which headers

| Item | Value | Source | |
|---|---|---|---|
| Emulated compiler | clang 21.1.8 (`--clang_version=210108`), x86-64 Linux; GNU emulation refused | `/home/matt/Documents/cerastes/cerastes/build/env.sh`, `src/driver/edg_args.cpp` | R |
| C system dirs, in order | `C`, `/usr/local/include`, `/usr/include/x86_64-linux-gnu`, `/usr/include` | `build/env.sh` `EDG_CLANG_CINCL_SCRAPE` | R |
| C++ system dirs | `/usr/lib/llvm-21/include/c++/v1` (libc++) first, then the C list, so `C` comes second | `EDG_CLANG_INCL_SCRAPE` | R |
| Ahead of those in `verify` | vlibc shim `third_party/vlibc/include/vlibc`, then `third_party/vlibc/include`; `include/` comes after. `/usr/local/include` is passed as `-I`. | `verify_main.cpp:549-565` | R |
| Language modes | `--c23` or `--c++20` only | `verify_main.cpp:219` | R |
| Predefined macros | From `third_party/edg/bases/docker/dev-env/clang/lib_linux_x86_64/predefined_macros.txt` (made on Fedora clang 21.1.6). `__x86_64__` (l.461), `__LP64__` (l.278), `__SSE2__` (l.333) are defined. `__ADX__`, `__BMI__`, `__BMI2__`, `__LZCNT__`, `__POPCNT__`, `__RDRND__` are not. | same file | R |
| Installed clang/gcc defaults | Same: only `__x86_64__` and `__SSE2__` of that set | `-E -dM` | R |
| Installed versions | clang 21.1.8; gcc 15.2.0 (default `gcc`) and 16.0.1 experimental. `/usr/bin/g++-16` exists and is the net compiler. `/usr/lib/gcc/x86_64-linux-gnu/` holds `15`, `16`, `21`. | `ls`, `--version` | R |

## 2. clang's forms

Every function here is also `__always_inline__, __nodebug__`. **cx** means `constexpr` when C++11 or later, so cerastes sees constexpr in C++20. **si** means `static __inline__`. **64** means the row sits inside `#ifdef __x86_64__`.

### Carry, multiply, bit manipulation

`_addcarry*`, `_subborrow*` and `_addcarryx*` are declared `static __inline` in C and plain `__inline` inside `extern "C"` in C++. All have the shape `unsigned char f(unsigned char cf, T x, T y, T *p)`, with `T` = `unsigned int` or `unsigned long long`.

| Name | file:line | Form and attributes | Body | Guard | |
|---|---|---|---|---|---|
| `_addcarry_u32` / `_u64` | C/adcintrin.h:59 / 122 | fn, cx, no target | `__builtin_ia32_addcarryx_u32/u64(cf,x,y,p)` | u64: 64 | R |
| `_subborrow_u32` / `_u64` | C/adcintrin.h:90 / 152 | same | `__builtin_ia32_subborrow_u32/u64` | u64: 64 | R |
| `_addcarryx_u32` / `_u64` | C/adxintrin.h:62 / 94 | fn, cx, `__target__("adx")` | `__builtin_ia32_addcarryx_u32/u64` | u64: 64; only via immintrin | R |
| `_mulx_u32` | C/bmi2intrin.h:130 | si fn, cx, target bmi2; `unsigned (unsigned, unsigned, unsigned*)` | plain C: 64-bit product, `*P = hi`, returns lo | none | R |
| `_mulx_u64` | C/bmi2intrin.h:242 | same, `unsigned long long` | plain C with `unsigned __int128` | 64 | R |
| `_bzhi_u64` | C/bmi2intrin.h:159 | si fn, cx, bmi2; `ull(ull, ull)` | `__builtin_ia32_bzhi_di` | 64 | R |
| `_pdep_u64` / `_pext_u64` | C/bmi2intrin.h:188 / 217 | si fn, cx, bmi2 | `__builtin_ia32_pdep_di` / `pext_di` | 64 | R |
| `_lzcnt_u32` / `__lzcnt32` | C/lzcntintrin.h:70 / 54 | si fn, cx, no target; returns `unsigned int` | `__builtin_ia32_lzcnt_u32` | none | R |
| `_lzcnt_u64` | C/lzcntintrin.h:102 | si fn, cx, no target; returns ull | `__builtin_ia32_lzcnt_u64` | 64 | R |
| `__lzcnt64` (and `__lzcnt16`) | C/lzcntintrin.h:87 (39) | **macro** `__builtin_ia32_lzcnt_u64((unsigned long long)(X))` | builtin | `!_MSC_VER`; l.87 also 64 | R |
| `__tzcnt_u32` / `__tzcnt_u64` | C/bmiintrin.h:72 / 123 | si fn, cx, no target | `__builtin_ia32_tzcnt_u32/u64` | u64: 64 | R |
| `_tzcnt_u32` / `_tzcnt_u64` | C/bmiintrin.h:107 / 158 | **macro** to `__tzcnt_u32/u64` | | u64: 64 | R |
| `__andn_u64`; `_andn_u64` | C/bmiintrin.h:402; 425 | si fn, cx, bmi; **macro** alias | `~X & Y` | 64 | R |
| `__bextr_u64` | C/bmiintrin.h:445 | si fn, cx, bmi; `(ull, ull)` | `__builtin_ia32_bextr_u64` | 64 | R |
| `_bextr_u64` | C/bmiintrin.h:469 | si fn, cx, bmi; `(ull, unsigned, unsigned)` | builtin with `(Y&0xff)\|((Z&0xff)<<8)` | 64 | R |
| `__blsr_u64`; `_blsr_u64` | C/bmiintrin.h:578; 598 | si fn, cx, bmi; **macro** alias | `X & (X-1)` | 64 | R |
| `__blsi_u64`; `_blsi_u64` | C/bmiintrin.h:508; 528 | same | `X & -X` | 64 | R |
| `__blsmsk_u64`; `_blsmsk_u64` | C/bmiintrin.h:543; 563 | same | `X ^ (X-1)` | 64 | R |

The u32 `andn`, `bls*` and `bextr` forms mirror these (C/bmiintrin.h:188-383).

### Popcount, byte swap, rotate, scan

| Name | file:line | Form | Body | Guard | |
|---|---|---|---|---|---|
| `_mm_popcnt_u32` / `_u64` | C/popcntintrin.h:34 / 51 | si fn, cx, target popcnt; returns `int` / `long long` | `__builtin_popcount` / `ll` | u64: 64 | R |
| `__popcntd` / `__popcntq` | C/ia32intrin.h:209 / 246 | si fn, cx, no target; returns `int` / `long long` | `__builtin_popcount` / `ll` | q: 64 | R |
| `_popcnt32` / `_popcnt64` | C/ia32intrin.h:230 / 267 | **macro** to `__popcntd/q` | | 64 for `_popcnt64` | R |
| `__bswapd` / `_bswap` | C/ia32intrin.h:74 / 89 | two si fns, cx; `int(int)` | `(int)__builtin_bswap32` | none | R |
| `__bswapq`; `_bswap64` | C/ia32intrin.h:174; 193 | si fn `long long(long long)`; **macro** | `__builtin_bswap64` | 64 | R |
| `__bsfd` / `__bsrd` | C/ia32intrin.h:42 / 59 | si fn, cx; `int(int)` | `__builtin_ctz` / `31 - __builtin_clz` | none | R |
| `__bsfq` / `__bsrq` | C/ia32intrin.h:142 / 158 | si fn, cx; `int(long long)` | `ctzll` / `63 - clzll` | 64 | R |
| `_bit_scan_forward` / `_reverse` | C/ia32intrin.h:109 / 127 | **macro** to `__bsfd/__bsrd` | | none | R |
| `__rolb` / `__rorb` | C/ia32intrin.h:555 / 573 | si fn, cx; `(unsigned char, int)` | `__builtin_rotateleft8/right8` | none | R |
| `__rolw` / `__rorw` | C/ia32intrin.h:592 / 611 | same, `unsigned short` | `rotate*16` | none | R |
| `__rold` / `__rord` | C/ia32intrin.h:630 / 649 | same, `unsigned int` | `rotate*32` | none | R |
| `__rolq` / `__rorq` | C/ia32intrin.h:668 / 686 | same, ull | `rotate*64` | 64 | R |
| `_rotl` / `_rotr` | C/ia32intrin.h:794 / 814 | **macro** to `__rold/__rord` | | `!_MSC_VER` | R |
| `_lrotl` / `_lrotr` | C/ia32intrin.h:713 / 733 (LP64), 753 / 773 (else) | **macro**; LP64 gives `__rolq/__rorq` | | `!_MSC_VER`, `__LP64__` | R |
| `_rotwl` / `_rotwr` | C/ia32intrin.h:836 / 856 | **macro** to `__rolw/__rorw` | | none | R |

### Time, random, casts, CRC

| Name | file:line | Form | Body | Guard | |
|---|---|---|---|---|---|
| `__rdtsc` | no header | **compiler builtin**, accepted with no include | | x86 | R |
| `_rdtsc` | C/ia32intrin.h:516 | **macro** `__rdtsc()` | | none | R |
| `__rdtscp` | C/ia32intrin.h:501 | si fn, not cx; `ull(unsigned*)` | `__builtin_ia32_rdtscp` | none | R |
| `__rdpmc`; `_rdpmc` | C/ia32intrin.h:486; 534 | si fn; macro | `__builtin_ia32_rdpmc` | none | R |
| `_rdrand16/32_step` | C/immintrin.h:147 / 162 | si fn, target rdrnd, not cx; returns `int` | `__builtin_ia32_rdrand*_step(p)` | none | R |
| `_rdrand64_step` | C/immintrin.h:177 | same | builtin; two rdrand32 calls if not 64 | `#ifdef` is inside the body | R |
| `_rdseed16/32/64_step` | C/rdseedintrin.h:42 / 69 / 97 | si fn, target rdseed; returns `int` | `__builtin_ia32_rdseed*_step` | u64: 64 | R |
| `_castf64_u64`, `_castu64_f64`, `_castf32_u32`, `_castu32_f32` | C/ia32intrin.h:357 / 387 / 342 / 372 | si fn; `__always_inline__` only; cx | `__builtin_bit_cast` | none | R |
| `__crc32b/w/d/q` | C/ia32intrin.h:406 / 426 / 446 / 467 | si fn, target crc32, not cx | `__builtin_ia32_crc32{qi,hi,si,di}` | q: 64 | R |
| `_mm_crc32_u64` | C/crc32intrin.h:92 | si fn, target crc32; `ull(ull, ull)` | `__builtin_ia32_crc32di` | 64; reached via immintrin | R |

### `stdckdint.h`

| Name | file:line | Form | Body | Guard | |
|---|---|---|---|---|---|
| `ckd_add` / `sub` / `mul` | C/stdckdint.h:37-39 | **macro** `(R, A, B)` | `__builtin_{add,sub,mul}_overflow((A), (B), (R))`, no `(_Bool)` cast | else-branch of `#if __STDC_HOSTED__ && __has_include_next(<stdckdint.h>)` (l.18) | R |

There is no `/usr/include/stdckdint.h` and libc++ has none, so clang's macros are the ones used. There is no C standard version guard.

## 3. gcc 16 differences

The common form is `extern __inline T __attribute__((__gnu_inline__, __always_inline__, __artificial__))`. None is `constexpr`. Where a header needs a feature, it wraps the definitions in `#ifndef __X__` / `#pragma GCC push_options` / `target("x")` / `pop_options`.

| Name | file:line | Difference from clang | Guard | |
|---|---|---|---|---|
| `_addcarry_*`, `_subborrow_*`, `_addcarryx_*` | G/adxintrin.h:33-77 | All six in one header with **no target pragma**. subborrow calls `__builtin_ia32_sbb_u32/u64`. | u64: 64 | R |
| bmi family | G/bmiintrin.h:50-192 | `_tzcnt_*`, `_andn_*`, `_blsr_*`, `_blsi_*`, `_blsmsk_*` are **functions**, not macros | pragma bmi | R |
| `_bzhi/_pdep/_pext_u64`, `_mulx_u64` | G/bmi2intrin.h:62 / 69 / 76 / 83 | same bodies | pragma bmi2 | R |
| `_mulx_u32` | G/bmi2intrin.h:95 | **absent on x86-64** | `#else` of 64 | R |
| `__lzcnt32`, `__lzcnt64`, `_lzcnt_*` | G/lzcntintrin.h:39-66 | all functions | pragma lzcnt | R |
| `_mm_popcnt_u32/u64` | G/popcntintrin.h:35 / 42 | same bodies | pragma popcnt | R |
| `__bsfd`, `__bsfq` | G/ia32intrin.h:31 / 191 | `__builtin_ctz/ll` | | R |
| `__bsrd`, `__bsrq` | G/ia32intrin.h:39 / 199 | `__builtin_ia32_bsrsi/di`, not `31 - clz` | | R |
| `__bswapd/q`, `__popcntd/q` | G/ia32intrin.h:47 / 207 / 92 / 234 | same builtins | q: 64 | R |
| `_bswap`, `_bswap64`, `_popcnt32`, `_popcnt64` | G/ia32intrin.h:307 / 273 / 308 / 274 | **all macros** | | R |
| `__rold/__rord/__rolq/__rorq` | G/ia32intrin.h:148 / 173 / 242 / 251 | **plain C** with `__C &= 31` or `63` | q: 64 | R |
| `__rolb/w`, `__rorb/w` | G/ia32intrin.h:132-167 | `__builtin_ia32_rol{qi,hi}` / `ror*` | | R |
| `_rot*`, `_lrot*`, `_rotw*`, `_bit_scan_*`, `_rdtsc`, `_rdpmc`, `_rdtscp` | G/ia32intrin.h:298-317 | macros; gcc also has an `_rdtscp(a)` macro | | R |
| `__rdtsc` | G/ia32intrin.h:112 | **header function**, `__builtin_ia32_rdtsc()` | | R |
| `__crc32q`; `_mm_crc32_u64` | G/ia32intrin.h:221; G/smmintrin.h:841 | same | pragma crc32 | R |
| `_rdrand16/32/64_step` | G/x86gprintrin.h:127 / 134 / 233 | in x86gprintrin itself | pragma rdrnd; 64 | R |
| `_rdseed16/32/64_step` | G/rdseedintrin.h:40 / 47 / 55 | `__builtin_ia32_rdseed_{hi,si,di}_step` | pragma rdseed | R |
| `_cast*` | none | **gcc does not declare them** (grep of `G` found nothing) | | R |
| `ckd_add/sub/mul` | G/stdckdint.h:31-33 | `((_Bool) __builtin_*_overflow(a, b, r))`, then `include_next`. C++ also has `/usr/include/c++/16/stdckdint.h` (not inspected). | | R |

## 4. glibc 2.43 `<stdbit.h>` (`/usr/include/stdbit.h`)

Each function has an `extern` declaration and also a function-like macro of the same name that calls a `static __always_inline` helper.

| Name | Line | Form | Body | Guard | |
|---|---|---|---|---|---|
| `stdc_count_ones_ui` | decl 572, macro 612 | macro to `__co32_inline(x)` | `(unsigned)__builtin_popcount` | `__GNUC_PREREQ(3,4) \|\| has_builtin(popcountll)` | R |
| `stdc_count_ones_ul` / `_ull` | 614 / 618 | macro to `__co64_inline` (def 586) | `__builtin_popcountll` | `__WORDSIZE == 64` for `_ul` | R |
| `stdc_leading_zeros_ull` | decl 65, macro 108 | `__clz64_inline` (l.76) | `x == 0 ? 64U : __builtin_clzll(x)` | same kind | R |
| `stdc_bit_width_ul` | decl 683, macro 723 | `__bw64_inline` (l.696) | `64 - __clz64_inline(x)` | same kind | R |
| `stdc_count_ones(x)` | 579-583 | type-generic macro | `__builtin_stdc_count_ones(x)`, else `stdc_count_ones_ull(x)` | `__glibc_has_builtin` | R |
| `stdc_leading_zeros(x)` | 67-73 | same | builtin, else `_ull(x) - 8*(sizeof 0ULL - sizeof x)` | same | R |
| `stdc_bit_width(x)` | 688-692 | same | builtin, else `_ull(x)` | same | R |

clang 21 lacks `__builtin_stdc_*`, so the fallback branch is the one clang takes. gcc 16 has them in C but not in C++.

## 5. Builtins without a header

Probed with `__has_builtin` on clang-21 and gcc-16, in C and C++. There is no `Builtins.td` or `Builtins.def` on disk.

| Builtin | clang 21 | gcc 16 | |
|---|---|---|---|
| `add/sub/mul_overflow`; `{s,u}{add,sub,mul}{,l,ll}_overflow` | yes | yes | R |
| `add/sub/mul_overflow_p` | **no** | yes | R |
| `addc`, `addcl`, `addcll`, `subc`, `subcl`, `subcll` | yes | yes | R |
| `addcb`, `addcs` | yes | **no** | R |
| `bswap16/32/64` | yes | yes | R |
| `bswap128` | **no** | yes | R |
| `clz/ctz/popcount` `{,l,ll,g}` | yes | yes | R |
| `clzs`, `ctzs` | yes | no | R |
| `parity`, `ffs`, `clrsb` `{,l,ll}` | yes | yes | R |
| `parityg`, `ffsg`, `clrsbg` | no | yes | R |
| `rotateleft/right8/16/32/64` | yes | **no** | R |
| `stdc_rotate_left/right`, `stdc_count_ones`, `stdc_leading_zeros`, `stdc_bit_width` | **no** | C only | R |
| `bitreverse8/16/32/64` | yes | **no** | R |
| `expect`, `expect_with_probability`, `unreachable`, `assume_aligned`, `constant_p`, `prefetch`, `trap` | yes | yes | R |
| `assume`, `unpredictable` | yes | **no** | R |
| `__builtin_ia32_addcarryx_u64` | yes | yes | R |
| `__builtin_ia32_subborrow_u64` / `sbb_u64` | subborrow only | sbb only | R |

From memory: `__builtin_addc*` take `(x, y, carry_in, T *carry_out)` with unsigned `T` and return the sum (M).

## 6. Surprises

| Surprise | Detail | |
|---|---|---|
| Baseline build fails with **both** compilers (`-O2`, no `-m`) | `_pdep_u64` (bmi2), `_blsr_u64` (bmi), `_mm_popcnt_u64`, `_rdrand64_step`, `_rdseed64_step`: "requires target feature" in clang, "target specific option mismatch" in gcc | R |
| Fails in gcc only | `_lzcnt_u64` and `_tzcnt_u64`: clang gives them no target attribute, gcc puts them under the pragma | R |
| Fails in clang only | `_addcarryx_u64` (target adx in clang; builds in gcc) | R |
| Builds at baseline in both | `_addcarry_u64` | R |
| `_addcarry_u64` pointer type | `unsigned long long *` in both. With `uint64_t` (`unsigned long`), C++ is a hard error in both compilers. | R |
| `_mulx_u32` | missing in gcc on x86-64 | R |
| Macro that casts its argument | clang `__lzcnt64` and `__lzcnt16` | R |
| Direct inclusion | clang: `ia32intrin.h`, `adxintrin.h`, `bmiintrin.h`, `bmi2intrin.h`, `lzcntintrin.h`, `rdseedintrin.h` raise `#error`; `adcintrin.h` and `popcntintrin.h` do not. No header refuses inclusion for lack of `-m`. | R |
| `constexpr` in C++ only | clang: adc, adx, bmi, bmi2, lzcnt, popcnt and most of ia32. Not rdrand, rdseed, crc32, rdtscp, rdpmc. A constexpr `_pdep_u64(1,3)` passes `clang++ -std=c++20 -fsyntax-only`, so cerastes may meet these in constant expressions. | R |
| Signed types | `_bswap`, `__bswapq`, `__bsf*`, `__bsr*` take and return signed integers | R |
| Undefined at zero | `__bsf*` and `__bsr*` go through `ctz`/`clz`. `_lzcnt*`, `_tzcnt*` and `__tzcnt*` use ia32 builtins that are defined at 0 (M for the builtin semantics). | R/M |
