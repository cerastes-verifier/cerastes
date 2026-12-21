// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668 with question 657's loop (design e4): a `char` owns cell lent in each iteration beside a literal
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
#include <cerastes.h>
#include <stddef.h>


void set(char *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 'x')
{
  *p = 'x';
}

void f(char *p, int n)
    CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  (void)"abc"[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    set(p);
    CERASTES_CHECK(*p == 'x');
    i++;
  }
}

int main(void)
{
  return 0;
}
