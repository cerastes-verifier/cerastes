// expect: error invariant-preserved @ L16
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 (session 4, test-mutator-v2b, closing record 0067 item 10's groups "guard-true assert" and "bound-widened assert" of vlibc_strcpy's postcondition row over `__dest[0..strlen+1)`, where every earlier strcpy twin fails that row itself and its error merges with the designed one): a copy of vlibc's vlibc_strcpy that copies src[0] in every iteration instead of src[i]: the invariant `dest[k] == src[k] for k < i` is not preserved, at the invariant; the postcondition after the loop holds (the invariant is assumed at the exit), so the one error is at the invariant
// Written in session 4 (test-mutator-v2b, 2026-12-17) from string_src_memcpy_first_byte.c and the seeded fault of its strcpy sibling; first run on build/cerastes (the final V2 binary, 2026-12-17): passed as written, the one error at the one line (no question-160 correction)
#include <vlibc/string.h>
#include <stddef.h>

char* vlibc_strcpy(char* __dest, const char* __src)
{
    size_t i = 0U;

    // i <= strlen(src), and dest[k] == src[k] for every k < i
    CERASTES_INVARIANT(i <= cerastes_strlen(__src) && cerastes_forall(__vlibc_byte_same, __dest, __src, (size_t)0, i))  // <- here
    CERASTES_DECREASES(cerastes_strlen(__src) - i)
    while (__src[i] != '\0')
    {
        __dest[i] = __src[0];
        ++i;
    }

    __dest[i] = '\0';
    return __dest;
}
