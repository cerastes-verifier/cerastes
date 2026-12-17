// Library fixture (record 0075 item 13): the `restrict` comes only from an earlier bodiless declaration without a contract (the way
// glibc declares `memcpy` and `strcpy`: the platform's first declaration carries it, vlibc's own redeclaration with the contract
// does not), and the contract's declaration has the guard-free atom: accepted.  Twin: lib_restrict_first_none.h, the same two
// declarations with no atom, is refused.
#ifndef LIB_RESTRICT_FIRST_H
#define LIB_RESTRICT_FIRST_H
#include <cerastes.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif
size_t strlen(const char *__restrict __s);
// cerastes:trusted-contract vlibc: strlen reads four bytes of s and returns less than four (fixture)
size_t strlen(const char *__s) CERASTES_REQUIRES(cerastes_reads_range(__s, 4)) CERASTES_ENSURES(__r, cerastes_reads_range(__s, 4) && __r < 4);
#ifdef __cplusplus
}
#endif

#endif
