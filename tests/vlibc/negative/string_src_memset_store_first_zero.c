// expect: error invariant-preserved @ L35
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15: a copy of vlibc's vlibc_memset that also stores 0 at s[0] in each iteration: `s[k] == value for k < i` is not preserved (value is not 0 for every c), at the invariant
// Pre-registered from record 0075 item 15 (design build/m4.6/s3/part-v2-encoder.md) and probed without Silicon on frozen/v2p (the regeneration hook, 2026-12-16)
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
    CERASTES_INVARIANT(i <= __n && cerastes_forall(__vlibc_byte_is, s, __c, i))  // <- here
    CERASTES_DECREASES(__n - i)
    while (i < __n)
    {
        s[i] = value;
        s[0] = 0;
        ++i;
    }

    return s;
}
