// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/const_conv_compare.c
// Pins: the ordering across `const` is checked: a callee that returns `p` does not promise `p < r`
// Pre-registered from record 0078 items 2, 3 and 13, before any run
#include <cerastes.h>
#include <stddef.h>

int *next(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && p < r && r - p == 1)
{
  return (int *)p;  // <- here
}
