// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_callee_holds_lit.c
// Pins: the callee holds a literal and keeps the cell it is lent: one permission error at the closing brace
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: permission at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

void keep(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  (void)"abc"[1];
  (void)p;
}

void f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  (void)"abc"[0];
  keep(p);
}  // <- here

int main(void)
{
  return 0;
}
