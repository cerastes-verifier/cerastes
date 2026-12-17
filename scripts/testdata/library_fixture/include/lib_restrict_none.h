// Library fixture (record 0075 item 13): the same declaration as lib_restrict_ok.h with the `requires` empty: the `restrict`
// parameter is named by no atom, so the routine is refused (unsupported_annotation).  Twin: lib_restrict_plain.h, the same contract
// without the qualifier, is accepted.
#ifndef LIB_RESTRICT_NONE_H
#define LIB_RESTRICT_NONE_H
#include <cerastes.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif
// cerastes:trusted-contract vlibc: strlen returns less than four (fixture)
size_t strlen(const char *__restrict __s) CERASTES_ENSURES(__r, __r < 4);
#ifdef __cplusplus
}
#endif

#endif
