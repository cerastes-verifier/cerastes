// expect: error invariant-preserved @ L16
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15: a copy of vlibc's vlibc_strlen whose loop also runs at i == 0 (`|| i == 0U`) steps past the terminator of the empty string: the invariant `i <= cerastes_strlen(__s)` is not preserved, at the invariant
// Pre-registered from record 0075 item 15 (design build/m4.6/s3/part-v2-encoder.md) and probed without Silicon on frozen/v2p (the regeneration hook, 2026-12-16)
#include <vlibc/string.h>
#include <stddef.h>

size_t vlibc_strlen(const char* __s)
{
    size_t i = 0U;

    // i <= strlen(s) (no s[k] with k < i is zero)
    CERASTES_INVARIANT(i <= cerastes_strlen(__s))  // <- here
    CERASTES_DECREASES(cerastes_strlen(__s) - i)
    while (__s[i] != '\0' || i == 0U)
    {
        ++i;
    }

    return i;
}
