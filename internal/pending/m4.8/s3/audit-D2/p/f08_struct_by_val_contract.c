#include <cerastes.h>
#include <stdlib.h>
struct point { int x; int y; };
struct path { struct point v[2]; int n; };
int f(struct path t) CERASTES_REQUIRES(t.v[1].y == 3) CERASTES_ENSURES(r, r == 3)
{ return t.v[1].y; }
