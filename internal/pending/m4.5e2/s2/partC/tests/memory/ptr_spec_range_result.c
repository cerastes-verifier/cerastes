// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 7: an ordering in an ensures is a statement, "both non-null, in one object, and p before q": p <= r && r < p + n says the result points into the range; the caller's check of the substituted statement over a local array
// Pre-registered from record 0065 item 7 (Part C), before any run: verifies
#include <cerastes.h>

int *last(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p <= r && r < p + n)
{
  (void)n;
  return p + (n - 1);
}

void use(void)
{
  int a[3] = {1, 2, 3};
  int *e = last(a, 3);
  CERASTES_CHECK(a <= e && e < a + 3);
  (void)e;
}
