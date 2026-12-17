// expect: rejected cerastes-annotation_reserved_library @ L10
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 (design 2.2): a vlibc_strlen definition with no contract from vlibc's header (no #include <vlibc/string.h> before it) would be verified against nothing: refused at the definition
// Pre-registered from record 0075 item 15 (design build/m4.6/s3/part-v2-encoder.md) and probed without Silicon on frozen/v2p (the regeneration hook, 2026-12-16): the two annotations are dropped with the header (they name helpers it declares)
#include <stddef.h>

size_t vlibc_strlen(const char* __s)  // <- here
{
    size_t i = 0U;

    // i <= strlen(s) (no s[k] with k < i is zero)
        while (__s[i] != '\0')
    {
        ++i;
    }

    return i;
}
