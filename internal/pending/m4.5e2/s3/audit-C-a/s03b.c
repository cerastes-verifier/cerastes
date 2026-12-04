// audit C-a: an ordering and a difference of structure pointers in a contract (no p + i): verifies; the wrong twin fails
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
long ord(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_live(q) && p <= q)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && cerastes_live(q) && r == q - p)
{ (void)n; return q - p; }
long ord_wrong(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_live(q) && !(q < p))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && cerastes_live(q))
{ (void)n; return q - p; }       // L12 must fail: pointer-comparison
