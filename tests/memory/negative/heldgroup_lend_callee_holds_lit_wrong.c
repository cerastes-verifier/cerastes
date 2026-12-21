// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_callee_holds_lit.c
// Pins: a check that the callee returned 97 ('a'; it returns 'b' = 98): one check error
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: check at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

int get(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p) && r == 98 && *p == 98)
{
  char c = "abc"[1];
  *p = c;
  return c;
}

void f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 98)
{
  (void)"abc"[0];
  int v = get(p);
  (void)v;
  CERASTES_CHECK(v == 97);  // <- here
}

int main(void)
{
  return 0;
}
