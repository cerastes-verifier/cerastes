// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/const_conv_compare.c
// Pins: the equality across `const` is checked: a callee that returns another pointer does not promise `r == p`
// Pre-registered from record 0078 items 2, 3 and 13 (Part C), before any run
#include <cerastes.h>
#include <stddef.h>

int *same(const int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p != q)
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q) && r == p)
{
  return q;  // <- here
}
