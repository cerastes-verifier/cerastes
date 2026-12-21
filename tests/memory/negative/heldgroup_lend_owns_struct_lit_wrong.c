// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_owns_struct_lit.c
// Pins: a check that the member is 2 after the callee set it to 1: one check error
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: check at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

struct S {
  int a;
  int b;
};

void setS(struct S *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s) && s->a == 1)
{
  s->a = 1;
}

void f(struct S *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s) && s->a == 1)
{
  (void)"abc"[0];
  setS(s);
  CERASTES_CHECK(s->a == 2);  // <- here
}

int main(void)
{
  return 0;
}
