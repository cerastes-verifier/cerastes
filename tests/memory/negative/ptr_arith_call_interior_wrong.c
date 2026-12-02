// expect: error postcondition @ L21
// expect: error postcondition @ L30
// mode: c23, c++20
// twin: tests/memory/ptr_arith_call_interior.c
// Pins: 0065 item 2 (the error twin of ptr_arith_call_interior.c): set(a + 1) and set(a + i) write the one element the callee owns, so the caller reads 7 back from it, not the 2 it held (a[1]) or the 1 of another element: each postcondition fails at the return
// Pre-registered from record 0065 item 2 and the harness's invariant-2 check (audit round A finding 4, question 160), before any run on the next joined build
#include <cerastes.h>

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  *p = 7;
}

int fixed(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  set(a + 1);
  return a[1];  // <- here
}

int symbolic(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  set(a + i);
  return a[i];  // <- here
}
