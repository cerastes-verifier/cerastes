// Library fixture (record 0075 item 13): `strlen`, a name vlibc reserves, with a `restrict` parameter on its own declaration and a
// guard-free, offset-free atom of the `requires` that names it: accepted.  The twin of the five refusals lib_restrict_none.h,
// lib_restrict_guard.h, lib_restrict_offset.h, lib_restrict_ensures.h and lib_restrict_first_none.h, each of which differs in one thing.
#ifndef LIB_RESTRICT_OK_H
#define LIB_RESTRICT_OK_H
#include <cerastes.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif
// cerastes:trusted-contract vlibc: strlen reads four bytes of s and returns less than four (fixture)
size_t strlen(const char *__restrict __s) CERASTES_REQUIRES(cerastes_reads_range(__s, 4)) CERASTES_ENSURES(__r, cerastes_reads_range(__s, 4) && __r < 4);
#ifdef __cplusplus
}
#endif

#endif
