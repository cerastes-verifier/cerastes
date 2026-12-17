// expect: rejected cerastes-byte_range @ L13
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 (design 2.5 (i)): a conversion of the `void *` parameter __s to `unsigned char *` is refused: a byte parameter is converted to a pointer to plain `char` only (the invariant names no pointer, so this is the only cause)
// Pre-registered from record 0075 item 15 (design build/m4.6/s3/part-v2-encoder.md) and probed without Silicon on frozen/v2p (the regeneration hook, 2026-12-16)
#include <vlibc/string.h>
#include <stddef.h>

void* vlibc_memset(void* __s, int __c, size_t __n)
{
    unsigned char* s = (unsigned char*)__s;  // <- here
    size_t i = 0U;

    CERASTES_INVARIANT(i <= __n)
    CERASTES_DECREASES(__n - i)
    while (i < __n)
    {
        s[i] = 0;
        ++i;
    }

    (void)__c;
    return __s;
}
