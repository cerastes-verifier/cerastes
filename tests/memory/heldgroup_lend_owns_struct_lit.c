// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668 (design c5): `owns(*s)` of a struct lent to a callee beside a literal
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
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
}

int main(void)
{
  return 0;
}
