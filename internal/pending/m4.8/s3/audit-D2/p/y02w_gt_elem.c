#include <cerastes.h>
struct point { int x; int y; };
struct path { struct point v[2]; int n; };
struct path gt;
int take(struct point p) CERASTES_ENSURES(r, r == p.x) { return p.x; }
int f5(void) CERASTES_REQUIRES(cerastes_reads(gt) && gt.v[1].x == 3) CERASTES_ENSURES(r, r == 4) { return take(gt.v[1]); }
int f6(int i) CERASTES_REQUIRES(cerastes_reads(gt)) { return take(gt.v[i]); }
