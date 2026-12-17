// expect: rejected cerastes-unsupported_annotation @ L15
// c-only: C spelling (`restrict`); the C++ run is string_cxx_reject_user_restrict.cpp
// twin: tests/vlibc/string_memset_sites.c
// Pins: 0075 item 13 (B1 of Audit V1): the program's own redeclaration of `memset` (a byte-range routine, `void *restrict s`) is refused at the call, as a13's `memcmp` is: the routine's contract does not make a program's qualifier its own
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: Pre-registered for the fix of B1 (audit a15): unsupported_annotation at the call [the v1c build's probe of the audit's a15: the parameters of "memset" are `restrict`: cerastes does not model `restrict` (decision 0064 item 19)]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void *memset(void *restrict s, int c, size_t n);

void f(void)
{
  char a[4];
  memset(a, 0, 4);  // <- here
  CERASTES_CHECK(a[3] == 0);
}
