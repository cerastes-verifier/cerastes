# OpenSSL `master`: compiler builtins and x86 scalar intrinsics in C

**Method.** I streamed the `master` tarball into memory and regex-scanned 2,260 `.c`, `.h`, `.h.in` and `.inc` files. This replaces GitHub code search, so its indexing gaps do not apply. No files were written by my commands; the harness saved one oversized output itself.

Limits:
- It was a line-based regex scan, comments included.
- A separate pass over the `.c.in` templates used a narrower pattern (builtins, rotates, byteswaps, int128, asm, `ckd_`/`stdc_`, and a few intrinsics). It hit nothing.
- Perlasm was not read.

**Headline.** On x86-64 with gcc or clang, the only builtins used are `__builtin_{add,sub,mul}_overflow`, `__builtin_expect`, `__builtin_ffs`, `__builtin_ctz`, `__builtin_ctzll` (AVX2 file only) and `__builtin_alloca`. No general-register header intrinsic is used on that path. Rotates, byteswaps, wide multiply and divide are **inline asm**, and 128-bit arithmetic is `__int128`.

## 1. Builtins (all [read] unless noted)

**Overflow**: 1 file, `include/internal/safe_math.h` (add 33–84, sub 89–118, mul 133–200).
```c
#ifdef __has_builtin
#define has(func) __has_builtin(func)
#elif defined(__GNUC__)
#if __GNUC__ > 5
#define has(func) 1
...
#if has(__builtin_add_overflow)     /* inside OSSL_SAFE_MATH_ADDU */
        if (!__builtin_add_overflow(a, b, &r))
            return r;
        *err |= 1;
        return a + b;
```
- The whole detection sits under `#ifndef OPENSSL_NO_BUILTIN_OVERFLOW_CHECKING`, with plain C fallbacks.
- Instantiated types (number of files): `int` (7), `int64_t` (1), `short` (1), `signed char` (1), `size_t` (6), `uint64_t` (under three type names, 1 + 2 + 4), `unsigned int`, `unsigned short` and `unsigned char` (1 each).
- 17 files include the header, among them `time.h`, `ring_buf.h`, `mem_alloc_utils.h`, `stack.c`, `evp_enc.c` and QUIC code.
- Signed add and sub saturate to `a < 0 ? min : max`. Signed mul saturates by the signs of both operands. Unsigned add and mul set the error flag and return the wrapped value.
- Unsigned sub does not use a builtin. Division, modulo and negation are plain C.

**`__builtin_expect`**: `include/internal/common.h:23-24`, plus `crypto/chacha/chacha_e2k.c` (not x86).
```c
#if defined(__GNUC__) || defined(__clang__)
#define ossl_likely(x) __builtin_expect(!!(x), 1)
#define ossl_unlikely(x) __builtin_expect(!!(x), 0)
```
There are 128 textual occurrences of `ossl_likely`/`ossl_unlikely` in 23 files, including the definitions. The largest users are `evp/digest.c` (28), `evp/evp_enc.c` (22) and `bn/bn_lib.c` (14).

**`__builtin_ffs`**: `include/internal/packet_inline.h:123-124`.
```c
#if __has_builtin(__builtin_ffs)
        idx = __builtin_ffs(pkt->nsubs) - 1;
```

**`__builtin_ctz`**: 2 files. `crypto/ec/curve448/curve448.c:506` and `providers/implementations/kdfs/srtpkdf.c:154`, both under `__GNUC__` with a loop fallback.
```c
#if defined(__GNUC__)
#define NUMTRAILINGZEROS __builtin_ctz
#else
#define NUMTRAILINGZEROS numtrailingzeros
```

**`__builtin_ctzll`**: `crypto/evp/dec_b64_avx2.c:305`, inside `#ifdef HAVE_AVX2`, in a function marked `OPENSSL_TARGET_AVX2`.
```c
#ifdef __GNUC__
    pos64 = __builtin_ctzll(mask);
#else
```

**`__builtin_alloca`**: `crypto/bn/bn_exp.c:22`.
```c
#elif defined(__GNUC__)    /* after #ifdef _WIN32 */
#ifndef alloca
#define alloca(s) __builtin_alloca((s))
```

**Present, but only on the Elbrus (`__e2k__`) path, not x86-64:**
- `__builtin_clzll` and `__builtin_clz` in `bn_lib.c:137,139`. The `<x86gprintrin.h>` include there is misleading, since it sits under `__e2k__`.
```c
#ifndef __e2k__
int BN_num_bits_word(BN_ULONG l) { /* constant-time masks and shifts */ }
#else /* __e2k__ */
    return 64 - __builtin_clzll(l);
```
- `__builtin_bswap64` in `modes.h:76` and `sha512.c:410`, and `__builtin_bswap32` in `modes.h:77`.
```c
#elif defined(__e2k__)
#define BSWAP8(x) __builtin_bswap64(x)
#define BSWAP4(x) __builtin_bswap32(x)
```
- `__builtin_constant_p` in `include/crypto/md32_common.inc:125`.
```c
#  elif defined(__e2k__)
#   define ROTATE(a,n)  ( (__builtin_constant_p(n) && (n) > 16) \
                          ? __builtin_e2k_scrs((a), 32 - (n))   \
                          : __builtin_e2k_scls((a),      (n))   )
```
- Many `__builtin_e2k_*` names, in e2k asm replacements and those same guards.

## 2. Header intrinsics on general registers

Every hit is MSVC, ICC or e2k. [read] unless noted.

| Intrinsic | Files | Guard |
|---|---|---|
| `__umulh`, `_umul128` | `bn/bn_local.h:415-422` | MSVC x64 |
| `_lrotl` | `aes_local.h`, `cast_local.h`, `rc5_local.h` | MSVC (cast also needs Win32) |
| `_lrotr` | `aes_local.h`, `des_local.h`, `rc5_local.h` | MSVC |
| `_rotl` | `rc5_local.h` | ICC |
| `_rotr` | `des_local.h`, `rc5_local.h` | ICC |
| `_rotl64` | `whrlpool/wp_block.c:104` | MSVC, Win64 |
| `_rotr64` | `sha/sha512.c:502` | MSVC, Win64 |
| `_byteswap_ulong`, `_byteswap_uint64` | `modes.h`, `openssl/byteorder.h` | MSVC |
| `_byteswap_ushort` | `byteorder.h` | MSVC |
| `__rolq`, `__rorq` | `sha512.c:411` | e2k only |

```c
#elif (defined(_M_AMD64) || defined(_M_X64)) && defined(SIXTY_FOUR_BIT)
#if defined(_MSC_VER) && _MSC_VER >= 1400
#define BN_UMULT_HIGH(a, b) __umulh((a), (b))
#define BN_UMULT_LOHI(low, high, a, b) ((low) = _umul128((a), (b), &(high)))
```

Also present, all MSVC: `_ReadWriteBarrier` (`internal/rcu/{lock,ptr}.h`) and `_InterlockedExchangeAdd*` (`refcount.h`, `tsan_assist.h`) [search hit only].

The only intrinsic headers included are `<immintrin.h>` (`aes_vaes512_intrinsics.c`, `b64_avx2_common.h`, both vector code), `<intrin.h>` (`refcount.h`), `<vecintrin.h>` (s390x) and `<x86gprintrin.h>` (e2k).

## 3. C23 library
No `stdckdint.h`, `ckd_*`, `stdbit.h` or `stdc_*` [not found].

## 4. The specific files (x86-64, gcc/clang)

- **`safe_math.h`** [read]: as above.
- **`constant_time.h`** [read]: `value_barrier`, `_32`, `_64`, `_s` (and `_8` by its use) are empty inline asm with a `volatile` fallback. Selects, swaps and lookups are plain C on top of them.
```c
#if !defined(OPENSSL_NO_ASM) && defined(__GNUC__)
    uint64_t r;
    __asm__("" : "=r"(r) : "0"(a));
#else
    volatile uint64_t r = a;
#endif
```
- **`bn_local.h`** [read]:
  - `__SIZEOF_INT128__ == 16` with a 64-bit configuration (line 374) takes precedence, so `BN_UMULT_HIGH`/`LOHI` are `uint128_t` products.
  - The x86-64 `mulq` asm branch is reached only without int128.
  - `BN_ULLONG` is typedef'd as `unsigned long long` under `SIXTY_FOUR_BIT_LONG`, where `BN_LLONG` controls its use.
```c
#if defined(__SIZEOF_INT128__) && __SIZEOF_INT128__ == 16 && (defined(SIXTY_FOUR_BIT) || defined(SIXTY_FOUR_BIT_LONG))
#define BN_UMULT_HIGH(a, b) (((uint128_t)(a) * (b)) >> 64)
```
- **`bn_lib.c`** [read]: `BN_num_bits_word` is plain constant-time C.
- **`bn_div.c`** [read]:
  - Unless `BN_DIV3W` is already defined, int128 redefines `BN_ULLONG` as `uint128_t`, and `bn_div_3_words` is a constant-time C shift-and-subtract loop.
  - The `divq` macro (lines 184–198) is guarded by `!defined(BN_DIV3W)`, so it is skipped in that case.
  - `BN_div_word` calls `bn_div_words`, implemented in `bn/asm/x86_64-gcc.c` or `bn_asm.c`.
- **`bn/asm/x86_64-gcc.c`** [read]: not perlasm. It is a `.c` file full of `mulq`/`addq`/`adcq`/`divq` inline asm. Whether it is built depends on `build.info`, which I did not read.
- **`modes.h`** [read]: the header is `include/crypto/modes.h`, not `modes_local.h`. `BSWAP8` and `BSWAP4` are `bswapq` and `bswapl` inline asm.
- **`md32_common.inc`** [read]: the file is `.inc`, not `.h`. `ROTATE` on x86-64 is plain C: `(((a) << (n)) | (((a) & 0xffffffff) >> (32 - (n))))`.
- **`sha512.c`** [read]: under `__GNUC__`, asm allowed and x86-64, `ROTR` is `rorq` and `PULL64` is `bswapq` (lines 346–358).
- **`sha256.c`** [selector lines]: its inline asm is RISC-V only. It uses `md32_common.inc`, and has the C path under `!SHA256_ASM`.
- **`chacha_enc.c`** [selector lines]: plain C rotate; asm is RISC-V only.
- **`poly1305.c`** [selector lines]: under `!POLY1305_ASM`, with `INT64_MAX` and `INT128_MAX` defined, it uses `u128` products and carries by `>> 64`. Carry detection elsewhere is the C macro `CONSTANT_TIME_CARRY`.
- **`curve25519.c`** [selector lines]: without `X25519_ASM` it uses `u128` arithmetic. With it, it calls assembly field routines (the guard is at line 24).
- **`ecp_nistp256.c`** [selector lines]: `uint128_t` limbs throughout.
- **`curve448`** [read]: `widemul` returns `((uint128_t)a) * b`. `word.h` picks `arch_64` when `INT128_MAX` is defined and maps `value_barrier_c448` to `value_barrier_64`.
- **`endian.h`** [read]: `__BYTE_ORDER__`, with a union-probe fallback.
- **`numbers.h`** [read]: typedefs `int128_t`/`uint128_t` under `__SIZEOF_INT128__ == 16`.
- **RDTSC/RDRAND** [hit lines]:
  - `uint32_t OPENSSL_rdtsc(void);` is declared in `include/internal/cryptlib.h:57`, with a C stub in `cpuid.c` when there is no CPUID object.
  - `OPENSSL_ia32_rdrand_bytes` and `_rdseed_bytes` are declared in `providers/implementations/rands/seeding/rand_cpu_x86.c:20-21`.
- **`ml_kem`, `ml_dsa`** [scan]: no builtins or atomics. They use the `constant_time_*` helpers.
- **Atomics** (out of scope) [search hit only]:
  - `__atomic_`: `add_fetch`, `and_fetch`, `compare_exchange_n`, `fetch_add`, `fetch_sub`, `is_lock_free`, `load`, `load_n`, `or_fetch`, `store`, `store_n`, `sub_fetch`, `thread_fence`.
  - C11 `atomic_*_explicit` is also used.
  - These are in `threads_pthread.c`, `rcu/ptr.c`, `refcount.h`, `tsan_assist.h`, `rcu/{lock,ptr}.h` and `threads_common.h`.
  - No `__sync_*`, and `mem_sec.c` uses neither.

## 5. Summary

| Builtin or intrinsic | Files | x86-64 gcc/clang | Computes | Mark |
|---|---|---|---|---|
| `__builtin_{add,sub,mul}_overflow` | 1 (17 include it) | yes | checked arithmetic | read |
| `__builtin_expect` | 2 | yes (`common.h`) | branch hint, value unchanged | read |
| `__builtin_ffs` | 1 | yes | lowest set bit, 1-based | read |
| `__builtin_ctz` | 2 | yes | trailing zeros | read |
| `__builtin_ctzll` | 1 | yes, AVX2 builds | trailing zeros of a mask | read |
| `__builtin_alloca` | 1 | yes, non-Windows | stack allocation | read |
| `__builtin_clz`, `clzll` | 1 | no (e2k) | bit length | read |
| `__builtin_bswap32`, `64` | 2 | no (e2k) | byte swap | read |
| `__builtin_constant_p` | 1 | no (e2k) | picks a rotate form | read |
| `__umulh`, `_umul128` | 1 | MSVC only | 64x64 to 128 product | read |
| `_rot*`, `_lrot*` | 6 | no (MSVC/ICC) | rotate | read |
| `_byteswap_*` | 2 | MSVC only | byte swap | read |

**Not used anywhere in the scanned C** [not found]:
- `__builtin_popcount*`, `parity*`, `rotateleft*`, `rotateright*`, `addc*`, `subc*`, `unreachable`, `prefetch` and `ia32_*`.
- `_addcarry_u64`, `_subborrow_u64`, `_addcarryx_u64`, `_mulx_u64`, `_lzcnt_u64`, `_tzcnt_u64`, `_pdep_u64`, `_pext_u64`.
- `_BitScan*`, `__popcnt*`, `_bswap`/`_bswap64` (as intrinsics), `__rdtsc`/`_rdtsc`, `_rdrand*_step`, `_rdseed*_step`, `_mm_crc32_*`.
- `ckd_add` and `stdc_count_ones`.

From your list, `__builtin_clz*`, `ctz*` and `bswap*` **are** used: `ctz` on x86-64, the other two only on e2k.

**Sizing note.** With the default assembly enabled, several C paths above (SHA, ChaCha, Poly1305, X25519) are likely replaced by perlasm on x86-64. I inferred this from the `*_ASM` guards and did not check it in `build.info`. A verifier that reads the asm-enabled configuration would meet inline asm for rotates, byteswaps and barriers. A `no-asm` configuration would mostly meet plain C and `__int128`.
