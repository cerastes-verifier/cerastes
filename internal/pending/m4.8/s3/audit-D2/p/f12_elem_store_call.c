#include <cerastes.h>
#include <stdlib.h>
struct point { int x; int y; };
struct point mk(void) CERASTES_ENSURES(r, r.x == 1) { struct point p = {1, 2}; return p; }
int f(void) CERASTES_ENSURES(r, r == 1) { struct point v[2]; v[0] = mk(); return v[0].x; }
