// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668 (design 2.2, an element address over a parameter's range): `p + 1` lent as an `owns` cell beside a literal
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
#include <cerastes.h>
#include <stddef.h>

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  *p = 7;
}

void f(int *p, int n)
    CERASTES_REQUIRES(2 <= n && n < 100 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[1] == 7)
{
  (void)"abc"[0];
  (void)n;
  set(p + 1);
}

int main(void)
{
  return 0;
}
