// expect: error postcondition @ L28
// expect: error postcondition @ L28
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 (header's marker `must_init` on __dest): a copy loop that stops one byte early (`i + 1U < __n`) returns without the last store: the quantified claim fails and the marker's promise (the last byte's flag) is not kept, both at the return
// Pre-registered (the marker's return row for a definition) in session 4 (test-mutator-v2, 2026-12-17) from record 0075 item 15 and the sibling twins; the hook (no Silicon) shows the program encoded on frozen/s3end (exit 3), the Silicon outcome is NOT run: two errors at the return are expected (the audit's Silicon, `sil/init*.c.txt`: the marker's postcondition and the ordinary one at one line); the first run may merge them into one (question 160)
#include <vlibc/string.h>
#include <stddef.h>

void* vlibc_memcpy(void* __dest, const void* __src, size_t __n)
{
    char* dest = (char*)__dest;
    const char* src = (const char*)__src;

    size_t i = 0U;

    // i <= n, and dest[k] == src[k] for every k < i
    CERASTES_INVARIANT(i <= __n && cerastes_forall(__vlibc_byte_same, dest, src, (size_t)0, i))
    CERASTES_DECREASES(__n - i)
    while (i + 1U < __n)
    {
        dest[i] = src[i];
        ++i;
    }

    return dest;  // <- here
}
