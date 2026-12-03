/* P86 (j): p + 1 and p < q in each annotation position */
#include <cerastes.h>
int f(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && p < q && q <= p + n)           /* j1 requires */
    CERASTES_ENSURES(r, p + 1 == q || p < q || q - p == 1 || &p[1] == q)           /* j2 ensures */
{
  int x = 0;
  CERASTES_CHECK(p + 1 != q && p <= q);                                          /* j3 check */
  CERASTES_CHECK(&p[n] == p + n);                                                /* j3b */
  int *w = p;
  CERASTES_INVARIANT(p <= w && w <= p + n && w - p >= 0) CERASTES_DECREASES(n - (w - p)) while (w < p + n) {  /* j4 invariant, measure */
    w++;
  }
  return x;
}
int main(void) { return 0; }
