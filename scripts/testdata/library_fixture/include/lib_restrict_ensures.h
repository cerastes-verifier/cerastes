// Library fixture (record 0075 item 13): the atom is only in the `ensures`: a `requires` with no atom, so nothing names the
// parameter before the call.  The earlier rule "an ensures with no reads_range in the requires" refuses it first.  Twin:
// lib_restrict_ok.h.
#ifndef LIB_RESTRICT_ENSURES_H
#define LIB_RESTRICT_ENSURES_H
#include <cerastes.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif
// cerastes:trusted-contract vlibc: strlen returns less than four and still reads four bytes of s (fixture)
size_t strlen(const char *__restrict __s) CERASTES_ENSURES(__r, cerastes_reads_range(__s, 4) && __r < 4);
#ifdef __cplusplus
}
#endif

#endif
