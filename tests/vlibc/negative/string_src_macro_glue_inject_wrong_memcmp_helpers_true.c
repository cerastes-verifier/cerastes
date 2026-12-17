// expect: rejected cerastes-program_macro_in_system_file @ L10
// expect: rejected cerastes-program_macro_in_system_file @ L13
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// Pins: 0075 item 15 (audit V2 B1+S2): `#define return return true ? true :` before vlibc's <string.h> rewrites the helpers' bodies (`__vlibc_bytes_equal` is always true) and a wrong `vlibc_memcmp { return 0; }` is put into a vlibc source through the glue macro: the program is refused, once per macro, at each `#define` (before the fix it ends verified: the unsound B1)
// Was pre-registered before Commit M's macro-channel fix (decision 0011 item 4a): before it the program verified or ended UNCLEAR on Silicon (Audit V2 B1, S2). The tag `cerastes-program_macro_in_system_file` now exists, and the regeneration hook on frozen/s3end refuses the program at exactly the lines above (checked 2026-12-17 by test-mutator-v2)
#include <stddef.h>
#include <cerastes.h>
#define return return true ? true :
#include <string.h>
#undef return
#define vlibc_glue_lock(zz1) vlibc_glue_lock(zz1); int vlibc_memcmp(const void* __s1, const void* __s2, size_t __n) { return 0; } void zz_tail(zz1)
#include <../src/alloc_glue.h>
