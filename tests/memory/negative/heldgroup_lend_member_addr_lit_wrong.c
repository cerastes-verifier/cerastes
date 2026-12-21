// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_member_addr_lit.c
// Pins: a check that the lent member is 2 after the callee set it to 1: one check error
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: check at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

struct S {
  int a;
  int b;
};

void seta(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 1)
{
  *p = 1;
}

int f(struct S *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(r, cerastes_owns(*s) && s->a == 1 && r == s->b)
{
  (void)"abc"[0];
  int b0 = s->b;
  seta(&s->a);
  CERASTES_CHECK(s->b == b0);
  CERASTES_CHECK(s->a == 2);  // <- here
  return b0;
}

int main(void)
{
  return 0;
}
