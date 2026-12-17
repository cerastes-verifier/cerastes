// Library fixture (record 0075 item 12): a byte-range routine of `memset`'s shape (a `void *` parameter named by one range atom
// in each clause and `must_init` exactly when the atom owns, a `void *` result that is `r == s`): accepted.  The twin of the
// refusals lib_byte_nomust.h, lib_byte_noresult.h, lib_byte_twoatoms.h and lib_byte_float.h, each of which differs in one thing.
#ifndef LIB_BYTE_OK_H
#define LIB_BYTE_OK_H
#include <cerastes.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif
// cerastes:trusted-contract vlibc: memset owns n bytes of s and returns s (fixture)
void *memset(void *__s CERASTES_MUST_INIT, int __c, size_t __n) CERASTES_REQUIRES(cerastes_owns_range(__s, __n)) CERASTES_ENSURES(__r, cerastes_owns_range(__s, __n) && __r == __s);
#ifdef __cplusplus
}
#endif

#endif
