// expect: error precondition @ L21
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_owns_cell_precondition.c
// Pins: the function's requires is `*p <= 100`, one more than the callee accepts (`*p < 100`): one precondition error at the call
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: precondition at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

void bump(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p < 100)
    CERASTES_ENSURES(cerastes_owns(*p) && *p <= 100)
{
  *p = *p + 1;
}

void f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p <= 100)
    CERASTES_ENSURES(cerastes_owns(*p) && *p <= 100)
{
  (void)"abc"[0];
  bump(p);  // <- here
}

int main(void)
{
  return 0;
}
