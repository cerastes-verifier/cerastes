// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668, item 9's parenthesis (a `char` owns cell, the field of the literal's group, lent to a callee beside a literal)
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
#include <cerastes.h>
#include <stddef.h>

void set(char *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 'x')
{
  *p = 'x';
}

void f(char *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 'x')
{
  (void)"abc"[0];
  set(p);
}

int main(void)
{
  return 0;
}
