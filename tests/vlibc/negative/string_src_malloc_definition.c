// expect: rejected cerastes-unsupported_declaration @ L11
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 (design 2.4): a definition of vlibc_malloc, an allocation routine, in a vlibc source file is refused: only byte-range routines are verified in vlibc's sources (the allocator's sources are a later milestone)
// Pre-registered from record 0075 item 15 (design build/m4.6/s3/part-v2-encoder.md) and probed without Silicon on frozen/v2p (the regeneration hook, 2026-12-16)
#include <vlibc/stdlib.h>
#include <stddef.h>

void* vlibc_malloc(size_t __size)  // <- here
{
    (void)__size;
    return 0;
}
