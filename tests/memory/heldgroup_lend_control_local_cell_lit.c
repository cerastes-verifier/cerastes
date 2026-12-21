// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: control, question 668 (design c6): a local cell lent beside a literal verified before the fix and keeps its Viper
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
#include <cerastes.h>
#include <stddef.h>

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  *p = 7;
}

int f(void)
    CERASTES_ENSURES(r, r == 7)
{
  int x = 0;
  (void)"abc"[0];
  set(&x);
  return x;
}

int main(void)
{
  return 0;
}
