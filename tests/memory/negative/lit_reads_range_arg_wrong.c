// expect: error postcondition @ L18
// mode: c23, c++20
// twin: tests/memory/lit_reads_range_arg.c
// Pins: the result of first_last("abc", 3) is claimed to be 97 + 98
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int first_last(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0] + p[n - 1])
{
  return p[0] + p[n - 1];
}

int bytes(void)
    CERASTES_ENSURES(r, r == 97 + 98)
{
  return first_last("abc", 3);  // <- here
}
