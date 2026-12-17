// expect: rejected cerastes-byte_range @ L27
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 (design 2.5 (ii)): returning a `const char *` as the `void *` result discards its const: refused (only the parameter, or a `char *` converted to `void *`, is a byte result)
// Pre-registered from record 0075 item 15 (design build/m4.6/s3/part-v2-encoder.md) and probed without Silicon on frozen/v2p (the regeneration hook, 2026-12-16)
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
        ++i;
    }

    return (void*)src;  // <- here
}
