// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/const_conv_compare.c
// Pins: a written cast that takes `const` off in a contract is the identity, not a fresh value: `r == (int *)p` fails for another pointer
// Pre-registered from record 0078 items 2, 3, 9 and 13 (Part C), before the run of this form
#include <cerastes.h>
#include <stddef.h>

int *same(const int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p != q)
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q) && r == (int *)p)
{
  return q;  // <- here
}
