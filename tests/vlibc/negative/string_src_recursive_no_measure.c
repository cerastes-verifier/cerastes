// expect: rejected cerastes-missing_decreases @ L11
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 (audit V2 section 4): a definition that calls itself has no termination measure, so the loop-free recursion is refused before Viper (`missing_decreases`), as a call of the definition by another definition that calls it back is
// Pre-registered from record 0075 item 15 (design build/m4.6/s3/part-v2-encoder.md) and probed without Silicon on frozen/v2p (the regeneration hook, 2026-12-16): Audit V2 (build/m4.6/s3/auditor-v2/report.md section 4, `rec1.c`: refused at the definition's declarator, line 11 of that probe)
#include <vlibc/string.h>
#include <stddef.h>

size_t vlibc_strlen(const char* __s)  // <- here
{
    return vlibc_strlen(__s);
}
