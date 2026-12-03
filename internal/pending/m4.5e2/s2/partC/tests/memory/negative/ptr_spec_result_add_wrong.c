// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/memory/ptr_spec_result_add.c
// Pins: 0065 item 7: the body returns p, the ensures says r == p + i: the postcondition fails at the return (i may be nonzero)
// Pre-registered from record 0065 item 7 (Part C), before any run: postcondition at the return
#include <cerastes.h>

int *at(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p + i)
{
  (void)n;
  (void)i;
  return p;  // <- here
}
