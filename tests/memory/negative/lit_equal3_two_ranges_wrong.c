// expect: error postcondition @ L17
// mode: c23, c++20
// twin: tests/memory/lit_equal3_two_ranges.c
// Pins: the same function with the result claimed to be 98 (it is 97)
// Pre-registered from record 0075 item 10 (i) (Part C1), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int two(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2) && r == 0);

int f(void)
    CERASTES_ENSURES(r, r == 98)
{
  const char *p = "abc";
  const char *q = "abc";
  return two(p, p + 1) + q[0];  // <- here
}
