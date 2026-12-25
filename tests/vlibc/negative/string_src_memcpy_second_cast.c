// expect: rejected cerastes-unsupported_expression @ L15
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 and 0078 item 3: inside a byte-range definition the `const` conversions stay refused: a second step `(char*)src` over `const char* src` takes `const` off the source's local
// Pre-registered from Audit C2 (S2; its probe b02) and the guard `cx_.byte_defn == nullptr` of record 0078 item 3, before this file was first run
#include <vlibc/string.h>
#include <stddef.h>

void* vlibc_memcpy(void* __dest, const void* __src, size_t __n)
{
    char* dest = (char*)__dest;
    const char* src = (const char*)__src;
    char* s = (char*)src;  // <- here
    size_t i = 0U;

    // i <= n, and dest[k] == src[k] for every k < i
    CERASTES_INVARIANT(i <= __n && cerastes_forall(__vlibc_byte_same, dest, src, (size_t)0, i))
    CERASTES_DECREASES(__n - i)
    while (i < __n)
    {
        dest[i] = src[i];
        s[i] = dest[i];
        ++i;
    }

    return dest;
}
