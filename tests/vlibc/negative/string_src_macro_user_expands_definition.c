// expect: rejected cerastes-annotation_reserved_library @ L11
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// Pins: 0075 item 15 (design 1.3, the other direction of audit S2): a macro of a USER file that expands to a `vlibc_strlen` definition is a definition in the user's file, refused as any user's: the macro is neither a vlibc source nor a protected file (this stays refused after the macro-channel fix)
// Pre-registered from record 0075 item 15 (design build/m4.6/s3/part-v2-encoder.md) and probed without Silicon on frozen/v2p (the regeneration hook, 2026-12-16): Audit V2 (build/m4.6/s3/auditor-v2/report.md section 3, `macro_def_user.c`)
#include <vlibc/string.h>
#include <stddef.h>

#define DEFINE_STRLEN size_t vlibc_strlen(const char* __s) { size_t i = 0U; CERASTES_INVARIANT(i <= cerastes_strlen(__s)) CERASTES_DECREASES(cerastes_strlen(__s) - i) while (__s[i] != '\0') { ++i; } return i; }
DEFINE_STRLEN  // <- here
