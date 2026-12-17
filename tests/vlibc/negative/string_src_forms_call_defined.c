// expect: error postcondition @ L15
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 (design 2.3, audit V2 section 4): a definition may call another vlibc_ function through its contract (here `vlibc_strlen` then `vlibc_memcpy`, the `char *` argument converted to `void *` by the caller-side byte rule): the body that returns `__dest` verifies, and with `return __dest + 1;` the one error is the contract's `__r == __dest`, at the return
// Pre-registered from record 0075 item 15 (design build/m4.6/s3/part-v2-encoder.md) and probed without Silicon on frozen/v2p (the regeneration hook, 2026-12-16): Audit V2 (build/m4.6/s3/auditor-v2/report.md section 4, `sil/call1.c.txt`: the correct body verified in 51 s): the Silicon outcome of THIS file is not run
#include <vlibc/string.h>
#include <stddef.h>

char* vlibc_strcpy(char* __dest, const char* __src)
{
    size_t n = vlibc_strlen(__src);
    vlibc_memcpy(__dest, __src, n + 1U);
    return __dest + 1;  // <- here
}
