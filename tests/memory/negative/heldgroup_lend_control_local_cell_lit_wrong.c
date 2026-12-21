// expect: error postcondition @ L22
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_control_local_cell_lit.c
// Pins: the function promises 8 of the cell the callee set to 7: one postcondition error at the return
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: postcondition at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  *p = 7;
}

int f(void)
    CERASTES_ENSURES(r, r == 8)
{
  int x = 0;
  (void)"abc"[0];
  set(&x);
  return x;  // <- here
}

int main(void)
{
  return 0;
}
