// expect: error permission @ L17
// mode: c23, c++20
// twin: tests/memory/lit_reads_range_arg.c
// Pins: a read range of 5 over "abc" (4 cells with the terminator): the caller holds no share of the fifth cell, so the call needs a permission it does not hold
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: permission at the marked line (the call), as range_call_reads_too_long.c
#include <cerastes.h>
#include <stddef.h>
int first_last(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0] + p[n - 1])
{
  return p[0] + p[n - 1];
}

int too_long(void)
{
  return first_last("abc", 5);  // <- here
}
