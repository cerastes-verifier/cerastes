// expect: rejected cerastes-program_macro_in_system_file @ L10
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// Pins: 0075 item 15 (audit V2 S2): a program's own `vlibc_strlen`, with a correct body, put at a definition site of a vlibc source by a function-like macro named like an identifier in <vlibc>/src/alloc_glue.h (defined before `#include <../src/alloc_glue.h>`), is refused: a program macro is expanded inside a protected file, at the program's `#define`
// Was pre-registered before Commit M's macro-channel fix (decision 0011 item 4a): before it the program verified or ended UNCLEAR on Silicon (Audit V2 B1, S2). The tag `cerastes-program_macro_in_system_file` now exists, and the regeneration hook on frozen/s3end refuses the program at exactly the lines above (checked 2026-12-17 by test-mutator-v2)
#include <stddef.h>
#include <cerastes.h>
#include <string.h>
#define vlibc_glue_lock(zz1) vlibc_glue_lock(zz1); size_t vlibc_strlen(const char* __s) { size_t i = 0U; CERASTES_INVARIANT(i <= cerastes_strlen(__s)) CERASTES_DECREASES(cerastes_strlen(__s) - i) while (__s[i] != '\0') { ++i; } return i; } void zz_tail(zz1)
#include <../src/alloc_glue.h>
