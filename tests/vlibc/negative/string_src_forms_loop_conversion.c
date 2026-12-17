// expect: error postcondition @ L26
// expect: error postcondition @ L26
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 (design 2.5 (i), Audit V2 section 11, probe b_loopconv): the one conversion of the `void *` parameter may sit inside the loop (one node, run many times); no invariant can name the converted local there (the record forbids naming the parameter), so the one cause is the weak invariant `i <= __n`: the postcondition's quantified claim is lost at the return (with the marker's promise, two errors at the return)
// Pre-registered (the accepted form with one seeded fault (the invariant says nothing about the bytes)) in session 4 (test-mutator-v2, 2026-12-17) from record 0075 item 15 and the sibling twins; the hook (no Silicon) shows the program encoded on frozen/s3end (exit 3), the Silicon outcome is NOT run: two postcondition errors at the return are expected (the forall and the must_init promise, as the audit saw for a missing last store); the first run may show one (question 160)
#include <vlibc/string.h>
#include <stddef.h>

void* vlibc_memset(void* __s, int __c, size_t __n)
{
    size_t i = 0U;

    CERASTES_INVARIANT(i <= __n)
    CERASTES_DECREASES(__n - i)
    while (i < __n)
    {
        char* s = (char*)__s;
        s[i] = 0;
        ++i;
    }

    (void)__c;
    return __s;  // <- here
}
