// expect: error check @ L14
// c-only: C converts a `void *` result implicitly; C++ does not (a C++ spelling is string_result_cast.c and string_cxx_result_static_cast.cpp)
// twin: tests/vlibc/string_result_implicit.c
// Pins: 0075 item 12: the initializer form of the positive, `q[2]` is claimed to be 1 after `memset(a, 0, 4)`: check at the claim (the converted result reads the cell the call wrote)
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: check at the claim [reasoned; the audit's probe b22 gives the verified twin]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void read_const(void)
{
  char a[4];
  const char *q = memset(a, 0, 4);
  CERASTES_CHECK(q[2] == 1);  // <- here
}
