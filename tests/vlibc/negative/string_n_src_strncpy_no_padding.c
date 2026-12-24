// expect: error postcondition @ L25
// expect: error postcondition @ L25
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_n_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15: a copy of vlibc's vlibc_strncpy that writes no zeros (its second loop removed): the zeros of the `ensures` are not there
// Pre-registered before any run of this file: postcondition at the closing brace. Corrected after the first run, with the owner's word (2026-12-23): the category was as expected, the line is the `return`'s and not the closing brace's; and the marker's own row fails too (`must_init`: the bytes past the string have no value)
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

    return __dest;
}
