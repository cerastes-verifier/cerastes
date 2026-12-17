// expect: error postcondition @ L25
// expect: error postcondition @ L25
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15: a copy of vlibc's vlibc_strcpy that stores the terminator at __dest[0] instead of __dest[i]: the copied string is not the contract's `dest[k] == src[k]`, the postcondition fails at the return || Pre-registered from record 0075 item 15 (design build/m4.6/s3/part-v2-encoder.md) and probed without Silicon on frozen/v2p (the regeneration hook, 2026-12-16) || Expect corrected after the first run on frozen/v2d (2026-12-17, question 160): was one `error postcondition @ L25`; the first Silicon run (v2d) prints two at the return for the one fault (the marker's promise `returns without initializing every element of __dest[0..strlen+1)` and the contract's own postcondition, as the audit saw for a missing store); the fault, line and category are the designed ones
#include <vlibc/string.h>
#include <stddef.h>

char* vlibc_strcpy(char* __dest, const char* __src)
{
    size_t i = 0U;

    // i <= strlen(src), and dest[k] == src[k] for every k < i
    CERASTES_INVARIANT(i <= cerastes_strlen(__src) && cerastes_forall(__vlibc_byte_same, __dest, __src, (size_t)0, i))
    CERASTES_DECREASES(cerastes_strlen(__src) - i)
    while (__src[i] != '\0')
    {
        __dest[i] = __src[i];
        ++i;
    }

    __dest[0] = '\0';
    return __dest;  // <- here
}
