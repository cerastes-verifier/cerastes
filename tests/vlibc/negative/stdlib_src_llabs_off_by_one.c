// expect: error postcondition @ L19
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/stdlib_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15: a copy of vlibc's vlibc_llabs that returns one too few for a negative argument: postcondition
// Pre-registered before any run of this file: postcondition at the closing brace. Corrected after the first run, with the owner's word (2026-12-23): the category was as expected, the line is the `return`'s and not the closing brace's
#include <vlibc/stdlib.h>

long long vlibc_llabs(long long __j)
{
    long long result = __j;

    if (__j < 0)
    {
        result = -(__j + 1);
    }

    return result;
}
