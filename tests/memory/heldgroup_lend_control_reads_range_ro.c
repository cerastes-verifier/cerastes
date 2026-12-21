// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: control, question 668 (design b9): a `reads_range` lend beside a const int array read with a variable index verified before the fix and keeps its Viper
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

static const int K[2] = {1, 2};

int f(int *p, int n, int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 < n && n < 100 && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0])
{
  (void)K[i];
  return sum(p, n);
}

int main(void)
{
  return 0;
}
