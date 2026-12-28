// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 items 7 and 10 (F3): a pure function whose requires holds a quantified clause, applied at a named global array: in a contract (the clause is established in f__wf from the function's own quantified clause over g) and in a check
// Pre-registered from record 0082 item 10 (F3) and T-S (g_appq), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE int firstnn(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n))
    CERASTES_ENSURES(r, r >= 0)
{
  return a[0];
}

int g[4];

int head(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(nonneg, g, 4))
    CERASTES_ENSURES(r, cerastes_reads(g) && r == firstnn(g, 4) && r >= 0)
{
  return g[0];
}

void checked(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  g[0] = 1;
  g[1] = 2;
  g[2] = 3;
  g[3] = 4;
  CERASTES_CHECK(firstnn(g, 4) >= 0);
}
