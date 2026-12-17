// Library fixture (record 0075 item 12): lib_byte_ok.h with a `void *` result and no `r == s` in the `ensures`: the recognizer
// refuses "a `void *` result with other than exactly one conjunct `r == p` of an owned `void *` parameter" (exit 3).  Twin:
// lib_byte_ok.h.
#ifndef LIB_BYTE_NORESULT_H
#define LIB_BYTE_NORESULT_H
#include <cerastes.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif
// cerastes:trusted-contract vlibc: memset owns n bytes of s (fixture)
void *memset(void *__s CERASTES_MUST_INIT, int __c, size_t __n) CERASTES_REQUIRES(cerastes_owns_range(__s, __n)) CERASTES_ENSURES(__r, cerastes_owns_range(__s, __n));
#ifdef __cplusplus
}
#endif

#endif
