// expect: error invariant-preserved @ L16
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15: a copy of vlibc's vlibc_strcmp whose loop does not stop at the terminator of the equal strings: `i <= cerastes_strlen(__s1)` is not preserved, at the invariant
// Pre-registered from record 0075 item 15 (design build/m4.6/s3/part-v2-encoder.md) and probed without Silicon on frozen/v2p (the regeneration hook, 2026-12-16)
#include <vlibc/string.h>
#include <stddef.h>

int vlibc_strcmp(const char* __s1, const char* __s2)
{
    size_t i = 0U;

    // i <= strlen(s1) and i <= strlen(s2), and s1[k] == s2[k] for every k < i (so s1[k] != 0)
    CERASTES_INVARIANT(i <= cerastes_strlen(__s1) && i <= cerastes_strlen(__s2) && cerastes_forall(__vlibc_byte_same, __s1, __s2, (size_t)0, i))  // <- here
    CERASTES_DECREASES(cerastes_strlen(__s1) - i)
    while (__s1[i] == __s2[i])
    {
        ++i;
    }

    // s1[i] and s2[i] differ, or both end their strings: they decide, as unsigned char (C23 7.26.4p1)
    int a = __s1[i];
    int b = __s2[i];

    if (a < 0)
    {
        a += 256;
    }

    if (b < 0)
    {
        b += 256;
    }

    return a - b;
}
