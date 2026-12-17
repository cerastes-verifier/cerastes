// Library fixture (record 0075 item 12): lib_byte_ok.h without `must_init` on the owned `void *` parameter: the recognizer refuses
// "`must_init` on other than exactly the parameters that `owns_range` names" (internal error, exit 3: vlibc_contracts.py
// refuses such a header before it can be pinned).  Twin: lib_byte_ok.h.
#ifndef LIB_BYTE_NOMUST_H
#define LIB_BYTE_NOMUST_H
#include <cerastes.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif
// cerastes:trusted-contract vlibc: memset owns n bytes of s and returns s (fixture)
void *memset(void *__s, int __c, size_t __n) CERASTES_REQUIRES(cerastes_owns_range(__s, __n)) CERASTES_ENSURES(__r, cerastes_owns_range(__s, __n) && __r == __s);
#ifdef __cplusplus
}
#endif

#endif
