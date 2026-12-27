// expect: error invariant-preserved @ L26
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_n_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15: a copy of vlibc's vlibc_strncpy that fills the rest of dest with '1' instead of zero: the second loop's invariant is not preserved
// Pre-registered before any run of this file: invariant-preserved at the second invariant (the same fault failed in the user-function probe)
#include <vlibc/string.h>
#include <stddef.h>

char* vlibc_strncpy(char* __dest, const char* __src, size_t __n)
{
    size_t i = 0U;

    // i <= n and i <= strlen(src), and dest[k] == src[k] for every k < i
    CERASTES_INVARIANT(i <= __n && i <= cerastes_strlen(__src) && cerastes_forall(__vlibc_byte_same_below, __dest, __src, cerastes_strlen(__src), i))
    CERASTES_DECREASES(__n - i)
    while (i < __n && __src[i] != '\0')
    {
        __dest[i] = __src[i];
        ++i;
    }

    // i <= n, and i == n or strlen(src) <= i; for every k < i, dest[k] == src[k] where k < strlen(src) and dest[k] == 0
    // where strlen(src) <= k
    CERASTES_INVARIANT(i <= __n && (i == __n || cerastes_strlen(__src) <= i) && cerastes_forall(__vlibc_byte_same_below, __dest, __src, cerastes_strlen(__src), i) && cerastes_forall(__vlibc_byte_zero_from, __dest, cerastes_strlen(__src), i))
    CERASTES_DECREASES(__n - i)
    while (i < __n)
    {
        __dest[i] = '1';
        ++i;
    }

    return __dest;
}
