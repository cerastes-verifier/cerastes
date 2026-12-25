// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/const_conv_compare.c
// Pins: the `!=` across `const` is checked: a callee that returns `p` does not promise `r != p`
// Pre-registered from record 0078 items 2, 3, 9 and 13 (Part C), before the run of this form
#include <cerastes.h>
#include <stddef.h>

int *same(const int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, cerastes_live(p) && r != p)
{
  return (int *)p;  // <- here
}
