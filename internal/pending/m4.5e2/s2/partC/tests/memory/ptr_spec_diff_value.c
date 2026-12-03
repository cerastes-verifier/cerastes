// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 7: p - q in an annotation is the difference of the offsets, with the one-object row an obligation of the position: r - p == k is written after p <= r (the ordering says one object); the caller's check of the substituted difference over a local array; advance_ordered is the bodiless declaration whose contract the twin ptr_spec_diff_no_order.c writes without the ordering (its contract is read once a caller calls it)
// Pre-registered from record 0065 item 7 (Part C), before any run: verifies
#include <cerastes.h>

int *advance(int *p, int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= k && k <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p <= r && r - p == k)
{
  (void)n;
  return p + k;
}

int *advance_ordered(int *p, int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= k && k <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p <= r && r - p == k);

void use(void)
{
  int a[3] = {1, 2, 3};
  int *e = advance(a, 3, 2);
  int *g = advance_ordered(a, 3, 1);
  CERASTES_CHECK(e - a == 2);
  (void)e;
  (void)g;
}
