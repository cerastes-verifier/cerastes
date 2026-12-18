// expect: error postcondition @ L17
// mode: c23, c++20
// twin: tests/memory/lit_equal3_read_range.c
// Pins: the same function with the sum claimed to be 195 (it is 194)
// Pre-registered from record 0075 item 10 (i) (Part C1), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int rd(const char *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && r == 0);

int f(void)
    CERASTES_ENSURES(r, r == 195)
{
  const char *x = "ab";
  const char *y = "ab";
  return rd("ab") + x[0] + y[0];  // <- here
}
