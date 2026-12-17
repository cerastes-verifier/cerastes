// Library fixture (record 0075 item 13): the contract of lib_restrict_none.h and lib_restrict_first_none.h without any `restrict`:
// no atom names the parameter and none has to, so the declaration is accepted.  The twin that shows the refusal of those two is
// the qualifier's, not the contract's.
#ifndef LIB_RESTRICT_PLAIN_H
#define LIB_RESTRICT_PLAIN_H
#include <cerastes.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif
// cerastes:trusted-contract vlibc: strlen returns less than four (fixture)
size_t strlen(const char *__s) CERASTES_ENSURES(__r, __r < 4);
#ifdef __cplusplus
}
#endif

#endif
