// expect: rejected cerastes-byte_range @ L13
// c-only: C converts a `void *` result implicitly; C++ does not (a C++ spelling is string_result_cast.c and string_cxx_result_static_cast.cpp)
// twin: tests/vlibc/string_result_discarded.c
// Pins: 0075 item 12 (home M8): the `void *` result converted (implicitly) to `unsigned char *`: `byte_range` at the call
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: the rejection at the call [the audit's probe b20: the result of "memset" (a `void *`) converted to `unsigned char *`: a pointer to plain `char` is the only conversion read]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void f(void)
{
  char a[4];
  unsigned char *q = memset(a, 0, 4);  // <- here
  (void)q;
}
