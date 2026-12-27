// expect: error invariant-preserved @ L16
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_n_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15: a copy of vlibc's vlibc_strncmp whose loop does not stop at n: `i <= n` is not preserved (the fault is in the loop, since a false claim about the result is not refuted in time, record 0075 item 15's listed limit)
// Pre-registered before any run of this file: invariant-preserved at the invariant
#include <vlibc/string.h>
#include <stddef.h>

int vlibc_strncmp(const char* __s1, const char* __s2, size_t __n)
{
    size_t i = 0U;

    // i <= n, i <= strlen(s1) and i <= strlen(s2), and s1[k] == s2[k] for every k < i (so s1[k] != 0)
    CERASTES_INVARIANT(i <= __n && i <= cerastes_strlen(__s1) && i <= cerastes_strlen(__s2) && cerastes_forall(__vlibc_byte_same, __s1, __s2, (size_t)0, i))
    CERASTES_DECREASES(__n - i)
    while (__s1[i] != '\0' && __s1[i] == __s2[i])
    {
        ++i;
    }

    int result = 0;

    if (i < __n)
    {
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

        result = a - b;
    }

    return result;
}
