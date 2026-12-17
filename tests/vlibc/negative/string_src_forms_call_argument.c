// expect: error postcondition @ L15
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 (design 2.5 (i) and 2.3, Audit V2 section 11, probe e_arg_conv): the one conversion of the `void *` parameter (`(char*)__dest`) may be a call argument, to another vlibc_ function through its contract (the caller-side byte rule converts the `char *` back to `void *`); the callee zeroes instead of copying, so the one error is the postcondition's `dest[k] == src[k]` at the return
// Pre-registered (the accepted form with one seeded fault (vlibc_memset in place of the copy)) in session 4 (test-mutator-v2, 2026-12-17) from record 0075 item 15 and the sibling twins; the hook (no Silicon) shows the program encoded on frozen/s3end (exit 3), the Silicon outcome is NOT run: one error expected: vlibc_memset's contract leaves __dest initialized, so the marker's promise holds and only the copy claim fails; the first run may differ (question 160)
#include <vlibc/string.h>
#include <stddef.h>

void* vlibc_memcpy(void* __dest, const void* __src, size_t __n)
{
    vlibc_memset((char*)__dest, 0, __n);

    return __dest;  // <- here
}
