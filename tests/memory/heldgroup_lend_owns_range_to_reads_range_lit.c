// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668 (design c1): `owns_range(p, n)` lent as `reads_range` to a callee beside a literal; no read amount of the caller bounds it, so the own amount is lent
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
#include <cerastes.h>
#include <stddef.h>

int sum(const int *p, int n)
    CERASTES_REQUIRES(0 < n && n < 100 && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0])
{
  (void)n;
  return p[0];
}

int f(int *p, int n)
    CERASTES_REQUIRES(0 < n && n < 100 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[0])
{
  (void)"abc"[0];
  return sum(p, n);
}

int main(void)
{
  return 0;
}
