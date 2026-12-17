// Library fixture (record 0075 item 12): lib_byte_ok.h with two range atoms of the one `void *` parameter in the `requires`: the
// recognizer refuses "two range atoms of one `void *` parameter in one clause" (exit 3).  Twin: lib_byte_ok.h.
#ifndef LIB_BYTE_TWOATOMS_H
#define LIB_BYTE_TWOATOMS_H
#include <cerastes.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif
// cerastes:trusted-contract vlibc: memset owns n bytes of s and returns s (fixture)
void *memset(void *__s CERASTES_MUST_INIT, int __c, size_t __n) CERASTES_REQUIRES(cerastes_owns_range(__s, __n) && cerastes_owns_range(__s, __n)) CERASTES_ENSURES(__r, cerastes_owns_range(__s, __n) && __r == __s);
#ifdef __cplusplus
}
#endif

#endif
