// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 8 (b): a quantifier on the left of `||`, in a `requires`, a `check` and a loop invariant; flips negative/forall_reject_left_of_or.c (the plan's "Flips")
// Pre-registered from record 0086 (S19 Part B), before its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

void use(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && (cerastes_forall(nonneg, a, n) || n == 0))
    CERASTES_ENSURES(cerastes_reads_range(a, n))
{
  (void)a;
  (void)n;
}

void caller(void)
{
  int a[2] = {1, 2};
  use(a, 2);
}

int in_check(int z)
    CERASTES_REQUIRES(z != 0)
    CERASTES_ENSURES(r, r == 0)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(cerastes_forall(nonneg, a, 4) || 1 / z > 0);
  (void)z;
  return a[0] - 1;
}

int in_invariant(int c)
    CERASTES_ENSURES(r, r == 0)
{
  int a[4] = {1, 2, 3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && (cerastes_forall(nonneg, a, i) || c > 0))
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i = i + 1;
  }
  (void)c;
  return a[0] - 1;
}
