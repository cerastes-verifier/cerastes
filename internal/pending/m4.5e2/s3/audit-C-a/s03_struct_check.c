// audit C-a: p + i, an ordering and a difference over structures in a check, and an ordering/difference of structure pointers in a contract
#include <cerastes.h>
struct P { int x; int y; };
int chk(void) {
  struct P v[3] = {{0, 0}, {0, 0}, {0, 0}}; struct P *p = v; struct P *q = v + 1;
  CERASTES_CHECK(q == p + 1);
  CERASTES_CHECK(p < q && q - p == 1);
  CERASTES_CHECK(q != p + 4);                                        // L8 must fail: out-of-bounds
  return v[0].x;
}
long ord(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && p <= q && q <= p + n)   // L12: p + n over structures in a requires
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == q - p)
{ (void)n; return q - p; }
