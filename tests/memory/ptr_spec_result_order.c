// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 7 (merged from session 2's ptr_spec_range_result.c and ptr_spec_diff_value.c): an ordering in an ensures is a statement, "both non-null, in one object, and p before q": `p <= r && r < p + n` says the result points into the range; `p - q` in an annotation is the difference of the offsets with the one-object row an obligation of the position, so `r - p == k` is written after `p <= r`; the caller's checks of the substituted statement and difference over a local array; advance_ordered is the bodiless declaration whose contract the twin ptr_spec_diff_no_order.c writes without the ordering (its contract is read once a caller calls it)
// Pre-registered from record 0065 item 7 (Part C), before any run: verifies
#include <cerastes.h>

int *last(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p <= r && r < p + n)
{
  (void)n;
  return p + (n - 1);
}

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
  int *l = last(a, 3);
  int *e = advance(a, 3, 2);
  int *g = advance_ordered(a, 3, 1);
  CERASTES_CHECK(a <= l && l < a + 3);
  CERASTES_CHECK(e - a == 2);
  (void)l;
  (void)e;
  (void)g;
}
