// expect: rejected cerastes-annotation_reserved_library @ L10
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// Pins: 0075 item 15 (0048 item 5): the exact body of vlibc's vlibc_strlen in a user file (no hook: not under vlibc's src/) is refused at the definition, as a user's own vlibc_strlen is: only a file under <vlibc>/src is a vlibc source
// Pre-registered from record 0075 item 15 (design build/m4.6/s3/part-v2-encoder.md) and probed without Silicon on frozen/v2p (the regeneration hook, 2026-12-16)
#include <vlibc/string.h>
#include <stddef.h>

size_t vlibc_strlen(const char* __s)  // <- here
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
