// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668 with question 657's loop (design e3): an int owns cell lent in each iteration beside a const int array
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
#include <cerastes.h>
#include <stddef.h>

static const int K[2] = {1, 2};

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 1)
{
  *p = 1;
}

void f(int *p, int n, int j)
    CERASTES_REQUIRES(0 <= j && j < 2 && 0 <= n && n < 100 && cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  (void)K[j];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    set(p);
    CERASTES_CHECK(*p == 1);
    i++;
  }
}

int main(void)
{
  return 0;
}
