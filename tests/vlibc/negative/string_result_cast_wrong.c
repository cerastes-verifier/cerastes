// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/vlibc/string_result_cast.c
// Pins: 0075 item 12: the subscripted form of the positive claims `r == 1` of a cell `memset` set to 0: postcondition at the return
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: postcondition at the return [reasoned; the audit's probe b73 gives the verified twin]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

char indexed(void)
    CERASTES_ENSURES(r, r == 1)
{
  char a[4];
  return ((char *)memset(a, 0, 4))[1];  // <- here
}
