// expect: error invariant-preserved @ L20
// expect: error uninitialized @ L20
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 (design 2.5 (i), Audit V2 section 11): `const` added at the conversion of a NON-const `void *` parameter (`(const char*)__dest`) is an accepted conversion (the parameter's qualifiers, const added); the body then cannot store through it, so the one cause is that the copy loop copies nothing: the invariant is not preserved (Silicon shows it as `invariant-preserved` and `uninitialized` at the invariant, since the invariant reads `dest[k]` before any store gave it a value; no error at the return)
// Pre-registered (the accepted form with one seeded fault (no store)) in session 4 (test-mutator-v2, 2026-12-17) from record 0075 item 15 and the sibling twins; the hook (no Silicon) shows the program encoded on frozen/s3end (exit 3), the Silicon outcome is NOT run: two errors are expected, as in forall_must_init_filler_nminus1.c's flag row: invariant-preserved at the loop's invariant and the marker's postcondition at the return; the first run may show one only (question 160) || Expect corrected after the first run on frozen/v2d (2026-12-17, question 160): was `error postcondition @ L29`; the first Silicon run (v2d) shows the one cause (the loop copies nothing) as two errors at the invariant, `invariant-preserved` and `uninitialized` (in `__vlibc_byte_same`: the invariant reads `dest[k]` before any store gave it a value), and no postcondition error at the return
#include <vlibc/string.h>
#include <stddef.h>

void* vlibc_memcpy(void* __dest, const void* __src, size_t __n)
{
    const char* dest = (const char*)__dest;
    const char* src = (const char*)__src;

    size_t i = 0U;

    // i <= n, and dest[k] == src[k] for every k < i
    CERASTES_INVARIANT(i <= __n && cerastes_forall(__vlibc_byte_same, dest, src, (size_t)0, i))  // <- here
    CERASTES_DECREASES(__n - i)
    while (i < __n)
    {
        ++i;
    }

    (void)dest;
    (void)src;
    return __dest;
}
