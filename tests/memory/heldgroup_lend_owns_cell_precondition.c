// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668: the lent cell's value precondition (`*p < 100`) is proved from the function's own `requires` beside a literal
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
#include <cerastes.h>
#include <stddef.h>

void bump(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p < 100)
    CERASTES_ENSURES(cerastes_owns(*p) && *p <= 100)
{
  *p = *p + 1;
}

void f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p < 100)
    CERASTES_ENSURES(cerastes_owns(*p) && *p <= 100)
{
  (void)"abc"[0];
  bump(p);
}

int main(void)
{
  return 0;
}
