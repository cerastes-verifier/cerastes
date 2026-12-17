// expect: error postcondition @ L16
// c-only: C converts a `void *` result implicitly; C++ does not (a C++ spelling is string_result_cast.c and string_cxx_result_static_cast.cpp)
// twin: tests/vlibc/string_result_implicit.c
// Pins: 0075 item 12: the assignment form of the positive claims `r == 1`: the cell `memset(a, 0, 4)` wrote is 0, so the postcondition fails at the return
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: postcondition at the return [reasoned; the audit's probe b24 gives the verified twin]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

char assigned(void)
    CERASTES_ENSURES(r, r == 1)
{
  char a[4];
  char *q;
  q = memset(a, 0, 4);
  return q[2];  // <- here
}
