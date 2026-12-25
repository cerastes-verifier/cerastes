// expect: rejected cerastes-unsupported_expression @ L23
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 and 0078 item 3: inside a byte-range definition a cast that drops `const` at a store through the source is refused
// Pre-registered from Audit C2 (S2; its probe b03) and the guard `cx_.byte_defn == nullptr` of record 0078 item 3, before this file was first run
#include <vlibc/string.h>
#include <stddef.h>

void* vlibc_memcpy(void* __dest, const void* __src, size_t __n)
{
    char* dest = (char*)__dest;
    const char* src = (const char*)__src;
    size_t i = 0U;

    // i <= n, and dest[k] == src[k] for every k < i
    CERASTES_INVARIANT(i <= __n && cerastes_forall(__vlibc_byte_same, dest, src, (size_t)0, i))
    CERASTES_DECREASES(__n - i)
    while (i < __n)
    {
        dest[i] = src[i];
        ((char*)src)[i] = dest[i];  // <- here
        ++i;
    }

    return dest;
}
