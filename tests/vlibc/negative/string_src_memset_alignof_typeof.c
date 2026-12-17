// expect: rejected cerastes-byte_range @ L14
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 (design 2.5 (iii); audit V2 S1): `alignof(typeof(__s))` of a `void *` parameter in a definition's body is refused `byte_range` like every other mention of it (an unevaluated operand is a use too); the invariant names no pointer, so this is the only cause
// Pre-registered from record 0075 item 15 (design build/m4.6/s3/part-v2-encoder.md); the encoder read these forms until the S1 fix (Audit V2 S1: `b_sizeof`, `e_sizeof_deref`, `e_sizeof_conv`, `e_alignof`). Since the S1 fix (session 3, edg-backend-m3) the regeneration hook on frozen/s3end refuses the form: rc 2, one error, `cerastes-byte_range` at L14 (checked 2026-12-17 by test-mutator-v2; the first Silicon-free pass of this file on frozen/v2c is phase 2)
#include <vlibc/string.h>
#include <stddef.h>

void* vlibc_memset(void* __s, int __c, size_t __n)
{
    char* s = (char*)__s;
    size_t z = alignof(typeof(__s));  // <- here
    size_t i = 0U;

    CERASTES_INVARIANT(i <= __n)
    CERASTES_DECREASES(__n - i)
    while (i < __n)
    {
        s[i] = 0;
        ++i;
    }

    (void)z;
    (void)__c;
    return __s;
}
