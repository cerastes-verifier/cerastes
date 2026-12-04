// audit C-a item 5: more on the difference
#include <cerastes.h>
long ens_diff_bodiless(int *p, int *q)                               // L3-5 must fail at the contract once called: the ensures' one-object row
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q))
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q) && r == q - p);
long caller(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0};
  long d = ens_diff_bodiless(a, b);
  CERASTES_CHECK(0 == 1);                                            // must not be the only thing reported
  return d + a[0] + b[0];
}
int in_range(int *p, int *q, int n, int k)                           // the record's example with a bounded object: verifies
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && p <= q && q <= p + n && q - p == k)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == k)
{
  CERASTES_CHECK(0 <= k && k <= n);
  return (int)(q - p);
}
int in_range_wrong(int *p, int *q, int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && p <= q && q <= p + n && q - p == k)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  CERASTES_CHECK(k < n);                                             // L24 must fail (k may be n)
  return 0;
}
void caller2(void) {
  int a[4] = {0, 0, 0, 0}; int b[4] = {0, 0, 0, 0};
  int r = in_range(a, a + 2, 4, 2);       // ok
  CERASTES_CHECK(r == 2);
  (void)in_range(a, b + 2, 4, 2);         // L31 must fail: precondition (two objects)
}
