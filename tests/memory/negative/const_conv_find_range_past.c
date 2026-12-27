// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/const_conv_find_range.c
// Pins: a result past the range does not satisfy the ordering across `const`
// Pre-registered from record 0078 items 2, 3 and 13, before any run
#include <cerastes.h>
#include <stddef.h>

int *find(const int *p, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && (r == NULL || (p <= r && r < p + n)))
{
  return (int *)(p + n);  // <- here
}
