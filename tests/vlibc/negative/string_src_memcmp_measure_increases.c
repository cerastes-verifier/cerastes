// expect: error termination @ L19
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15: a copy of vlibc's vlibc_memcmp whose measure is `i`, which grows with each iteration, not `__n - i`: termination fails at the measure (a fault in its invariant or its result does not finish: record 0075 item 15's measure)
// Pre-registered from record 0075 item 15 (design build/m4.6/s3/part-v2-encoder.md) and probed without Silicon on frozen/v2p (the regeneration hook, 2026-12-16)
#include <vlibc/string.h>
#include <stddef.h>

int vlibc_memcmp(const void* __s1, const void* __s2, size_t __n)
{
    const char* s1 = (const char*)__s1;
    const char* s2 = (const char*)__s2;
    size_t i = 0U;

    // i <= n, and s1[k] == s2[k] for every k < i
    CERASTES_INVARIANT(i <= __n && cerastes_forall(__vlibc_byte_same, s1, s2, (size_t)0, i))
    CERASTES_DECREASES(i)  // <- here
    while (i < __n && s1[i] == s2[i])
    {
        ++i;
    }

    int result = 0;

    if (i < __n)
    {
        // the first bytes that differ decide, as unsigned char (C23 7.26.4p1): a negative char's is its value + 256
        int a = s1[i];
        int b = s2[i];

        if (a < 0)
        {
            a += 256;
        }

        if (b < 0)
        {
            b += 256;
        }

        result = a - b;
    }

    return result;
}
