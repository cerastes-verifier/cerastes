// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668 (read-only global): `owns_range(p, n)` lent beside a `static const int` array
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
#include <cerastes.h>
#include <stddef.h>

void fill(int *p, int n)
    CERASTES_REQUIRES(1 <= n && n < 100 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[0] == 5)
{
  (void)n;
  p[0] = 5;
}

static const int K[2] = {1, 2};

void f(int *p, int n, int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && 1 <= n && n < 100 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[0] == 5)
{
  (void)K[i];
  fill(p, n);
}

int main(void)
{
  return 0;
}
