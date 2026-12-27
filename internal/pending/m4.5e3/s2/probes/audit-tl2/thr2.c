#include <cerastes.h>
#include <stddef.h>
struct T { int x; int y; };
CERASTES_PURE bool xyx(int i, const struct T *p, int n) { return !(0 <= i && i < n) || (i > 3 && p[i].x > 0 && p[i].y > 0) || p[i].x < 5; }
void h(const struct T *p, const struct T *q) CERASTES_REQUIRES(cerastes_reads(q->y) && q == p && cerastes_forall(xyx, p, 1)) { (void)p; (void)q; }
