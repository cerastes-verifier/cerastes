// Library fixture (record 0075 item 13): lib_restrict_first.h with no atom: the `restrict` of the earlier declaration is counted, the
// routine is refused.  Twin: lib_restrict_plain.h (no `restrict` anywhere), accepted.
#ifndef LIB_RESTRICT_FIRST_NONE_H
#define LIB_RESTRICT_FIRST_NONE_H
#include <cerastes.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif
size_t strlen(const char *__restrict __s);
// cerastes:trusted-contract vlibc: strlen returns less than four (fixture)
size_t strlen(const char *__s) CERASTES_ENSURES(__r, __r < 4);
#ifdef __cplusplus
}
#endif

#endif
