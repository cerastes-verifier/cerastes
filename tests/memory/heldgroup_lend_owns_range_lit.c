// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668 (A2/item 9's parenthesis): `owns_range(p, n)` of the parameter lent to a callee beside a literal; the callee writes p[0] and the caller reads it back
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

void f(int *p, int n)
    CERASTES_REQUIRES(1 <= n && n < 100 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[0] == 5)
{
  (void)"abc"[0];
  fill(p, n);
}

int main(void)
{
  return 0;
}
