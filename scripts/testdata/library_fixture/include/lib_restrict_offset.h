// Library fixture (record 0075 item 13): the atom is over `s + 1`, not over `s`: an atom at an offset does not name the parameter
// itself, so the routine is refused.  Twin: lib_restrict_ok.h.
#ifndef LIB_RESTRICT_OFFSET_H
#define LIB_RESTRICT_OFFSET_H
#include <cerastes.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif
// cerastes:trusted-contract vlibc: strlen reads three bytes of s after the first and returns less than four (fixture)
size_t strlen(const char *__restrict __s) CERASTES_REQUIRES(cerastes_reads_range(__s + 1, 3)) CERASTES_ENSURES(__r, __r < 4);
#ifdef __cplusplus
}
#endif

#endif
