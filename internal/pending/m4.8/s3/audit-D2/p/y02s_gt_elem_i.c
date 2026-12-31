#include <cerastes.h>
struct point { int x; int y; };
struct path { struct point v[2]; int n; };
struct path gt;
static struct path gs;
int take(struct point p) CERASTES_ENSURES(r, r == p.x) { return p.x; }
int f6(int i) CERASTES_REQUIRES(0 <= i && i < 2 && cerastes_reads(gt)) { return take(gt.v[i]); }
int f7(int i) CERASTES_REQUIRES(0 <= i && i < 2 && cerastes_reads(gs)) { return take(gs.v[i]) ; }
int main(void) { return take(gs.v[0]); }
