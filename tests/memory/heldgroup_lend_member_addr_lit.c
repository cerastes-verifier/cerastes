// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668 (design g4): `&s->a`, a member of the parameter's struct, lent as an `owns` int cell beside a literal; the other member is framed
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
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
  return b0;
}

int main(void)
{
  return 0;
}
