// expect: error postcondition @ L15
// mode: c23, c++20
// twin: tests/vlibc/string_result_discarded.c
// Pins: 0075 item 12: the positive claims `r == 1` of a cell the discarded `memset` set to 0: postcondition at the return
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: postcondition at the return [reasoned; the audit's probe b70 gives the verified twin]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

char cleared(void)
    CERASTES_ENSURES(r, r == 1)
{
  char a[4];
  (void)memset(a, 0, 4);
  return a[2];  // <- here
}
