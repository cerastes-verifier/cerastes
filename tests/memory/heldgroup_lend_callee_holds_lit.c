// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668 (design g7): the caller and the callee both read a literal; the caller lends `*p` to the callee, which gives it back with the value it stored
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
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
  CERASTES_CHECK(v == 98);
}

int main(void)
{
  return 0;
}
