// expect: rejected cerastes-byte_range @ L13
// mode: c23, c++20
// twin: tests/vlibc/string_result_discarded.c
// Pins: 0075 item 12 (home M8): the `void *` result converted to `int *`: `byte_range` at the call (a pointer to plain `char` is the only conversion read)
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: the rejection at the call [the audit's probe b19: the result of "memset" (a `void *`) converted to `int *`: a pointer to plain `char` is the only conversion read]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void f(void)
{
  char a[4];
  int *q = (int *)memset(a, 0, 4);  // <- here
  (void)q;
}
