// expect: error postcondition @ L43
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 (session 4, test-mutator-v2b, closing record 0067 item 10's groups of vlibc_memset's loop invariant row `__vlibc_byte_is` (clause-dropped, guard-true, bound-widened), whose only earlier twin fails that row itself): a copy of vlibc's vlibc_memset that returns the end of the buffer (`s + __n`) instead of `s`: the loop and its invariant are vlibc's, so the contract's `__r == __s` is what fails, at the return, and the invariant row passes
// Written in session 4 (test-mutator-v2b, 2026-12-17) from string_src_memcpy_return_end.c and string_src_memset_store_first_zero.c; first run on build/cerastes (the final V2 binary, 2026-12-17): passed as written, the one error at the one line (no question-160 correction)
#include <vlibc/string.h>
#include <stddef.h>

void* vlibc_memset(void* __s, int __c, size_t __n)
{
    char* s = (char*)__s;

    // c converted to unsigned char (C23 7.26.6.1p2) is c modulo 256, in 0 .. 255; % truncates toward zero, so the
    // remainder of a negative c is in -255 .. 0 and takes 256 more.  No int overflows, INT_MIN included.
    int byte = __c % 256;

    if (byte < 0)
    {
        byte += 256;
    }

    // the plain char that holds that byte: a byte of 128 or more is its value - 256
    if (byte > 127)
    {
        byte -= 256;
    }

    const char value = (char)byte;

    size_t i = 0U;

    // i <= n, and s[k] == value for every k < i (value is the byte the contract names)
    CERASTES_INVARIANT(i <= __n && cerastes_forall(__vlibc_byte_is, s, __c, i))
    CERASTES_DECREASES(__n - i)
    while (i < __n)
    {
        s[i] = value;
        ++i;
    }

    return s + __n;  // <- here
}
