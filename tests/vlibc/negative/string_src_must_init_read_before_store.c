// expect: error uninitialized @ L19
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 (header's marker `must_init` on __dest): a read of `dest[0]` before the first store in a definition is `uninitialized` at the read: the marker binds the body (the copy loop that follows is the real one)
// Pre-registered from record 0075 item 15 (design build/m4.6/s3/part-v2-encoder.md) and probed without Silicon on frozen/v2p (the regeneration hook, 2026-12-16): Audit V2 (build/m4.6/s3/auditor-v2/report.md section 4, `sil/init3.c.txt`: the same fault in a macro-injected body gave `uninitialized` at the read, one error per function)
#include <vlibc/string.h>
#include <stddef.h>

void* vlibc_memcpy(void* __dest, const void* __src, size_t __n)
{
    char* dest = (char*)__dest;
    const char* src = (const char*)__src;

    char t = 0;
    if (__n > 0U)
    {
        t = dest[0];  // <- here
    }

    (void)t;
    size_t i = 0U;

    // i <= n, and dest[k] == src[k] for every k < i
    CERASTES_INVARIANT(i <= __n && cerastes_forall(__vlibc_byte_same, dest, src, (size_t)0, i))
    CERASTES_DECREASES(__n - i)
    while (i < __n)
    {
        dest[i] = src[i];
        ++i;
    }

    return dest;
}
