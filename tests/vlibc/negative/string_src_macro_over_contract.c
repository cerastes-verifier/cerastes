// expect: rejected cerastes-annotation_macro_changed @ L9
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 (design 1.3): a program macro over an identifier of the header's contract (`__s`, the parameter the contract names, mapped to itself so that nothing else changes) is refused at the `#define` in a vlibc source file as in any verified file (decision 0008's macro rule: the annotations depend on the identifier); the body is never verified against a contract a macro could rewrite
// Pre-registered from record 0075 item 15 (design build/m4.6/s3/part-v2-encoder.md) and probed without Silicon on frozen/v2p (the regeneration hook, 2026-12-16)
#include <cerastes.h>
#define __s __s  // <- here
#include <vlibc/string.h>
#include <stddef.h>

size_t vlibc_strlen(const char* __s)
{
    size_t i = 0U;

    // i <= strlen(s) (no s[k] with k < i is zero)
    CERASTES_INVARIANT(i <= cerastes_strlen(__s))
    CERASTES_DECREASES(cerastes_strlen(__s) - i)
    while (__s[i] != '\0')
    {
        ++i;
    }

    return i;
}
