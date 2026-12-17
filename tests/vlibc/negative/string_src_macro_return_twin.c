// expect: rejected cerastes-program_macro_in_system_file @ L10
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 (audit V2 section 7.2, the twin form of B1): in a twin under the option, `#define return return true ? true :` before vlibc's <string.h>, `#undef return`, then a wrong `vlibc_memcmp { return 0; }` defined in the twin is refused at the `#define`: the option's "cannot weaken a proof" holds only if no program macro rewrites the header the twin is verified against
// Was pre-registered before Commit M's macro-channel fix (decision 0011 item 4a): before it the program verified or ended UNCLEAR on Silicon (Audit V2 B1, S2). The tag `cerastes-program_macro_in_system_file` now exists, and the regeneration hook on frozen/s3end refuses the program at exactly the lines above (checked 2026-12-17 by test-mutator-v2)
#include <stddef.h>
#include <cerastes.h>
#define return return true ? true :
#include <vlibc/string.h>
#undef return

int vlibc_memcmp(const void* __s1, const void* __s2, size_t __n)
{
    const char* s1 = (const char*)__s1;
    const char* s2 = (const char*)__s2;

    (void)s1;
    (void)s2;
    (void)__n;
    return 0;
}
