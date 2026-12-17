// Library fixture (record 0075 item 13): the atom that names the `restrict` parameter is under a guard (`s == 0 ||`): it does not
// hold on every path, so the parameter is not named by a guard-free atom and the routine is refused.  Twin: lib_restrict_ok.h.
#ifndef LIB_RESTRICT_GUARD_H
#define LIB_RESTRICT_GUARD_H
#include <cerastes.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif
// cerastes:trusted-contract vlibc: strlen reads four bytes of s unless s is null and returns less than four (fixture)
size_t strlen(const char *__restrict __s) CERASTES_REQUIRES(__s == 0 || cerastes_reads_range(__s, 4)) CERASTES_ENSURES(__r, __r < 4);
#ifdef __cplusplus
}
#endif

#endif
