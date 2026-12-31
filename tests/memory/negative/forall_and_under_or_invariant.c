// expect: error invariant-entry @ L32
// expect: error out-of-bounds @ L32
// mode: c23, c++20
// twin: tests/memory/forall_and_under_or.c
// Pins: record 0086 question 2229: `x` is asked under `!g` alone: the claim is false AND the row of `b[k]` is asked though the false quantifier would hide it
// Pre-registered from record 0086 (S19 Part B), written after its code (test-mutator-4), before its first run
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int in_check(int c, int k)
    CERASTES_REQUIRES(0 <= k && k < 4)
    CERASTES_ENSURES(r, r == 0)
{
  int b[4] = {1, 2, 3, 4};
  CERASTES_CHECK(c > 0 || (cerastes_forall(nonneg, b, 4) && b[k] >= 0));
  (void)b[0];
  (void)c;
  (void)k;
  return 0;
}

int in_invariant(int c, int k)
    CERASTES_ENSURES(r, r == 0)
{
  int b[4] = {1, 2, 3, -4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && (c > 0 || (cerastes_forall(nonneg, b, 4) && b[k] >= 0)))
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i = i + 1;
  }
  (void)b[0];
  (void)c;
  (void)k;
  return 0;
}

int in_do_while(int c, int k)
    CERASTES_REQUIRES(0 <= k && k < 4)
    CERASTES_ENSURES(r, r == 0)
{
  int b[4] = {1, 2, 3, 4};
  CERASTES_INVARIANT(c > 0 || (cerastes_forall(nonneg, b, 4) && b[k] >= 0))
  do {
  } while (0);
  (void)b[0];
  (void)c;
  (void)k;
  return 0;
}
