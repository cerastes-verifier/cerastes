// expect: error invariant-preserved @ L16
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 (design 2.2): a definition that repeats the header's contract token for token is accepted (EDG discards the identical repeat: the Viper is the same as without it); with the seeded fault of string_src_strlen_zero_length.c it is the only error
// Pre-registered from record 0075 item 15 (design build/m4.6/s3/part-v2-encoder.md) and probed without Silicon on frozen/v2p (the regeneration hook, 2026-12-16): Audit V2 (build/m4.6/s3/auditor-v2/report.md section 11): the repeat is invisible, so the one error is the seeded fault, at the invariant
#include <vlibc/string.h>
#include <stddef.h>

size_t vlibc_strlen(const char* __s) CERASTES_REQUIRES(cerastes_string(__s)) CERASTES_ENSURES(__r, cerastes_string(__s) && __r == cerastes_strlen(__s))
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
