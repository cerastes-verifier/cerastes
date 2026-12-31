#include <cerastes.h>
#include <stdlib.h>
struct point { int x; int y; };
struct path { struct point v[2]; int n; };
struct mat { int m[2][3]; int k; };
struct row { int n; int a[3]; };
struct rowm { struct row r[2]; int k; };
struct own { CERASTES_OWNING int *p; int k; };
struct buffer { int data[4]; int len; };
struct hp { struct path *p; struct buffer *b; };
struct row gr[2];
struct rowm grm;
struct mat gm;
int table[4];
struct point gp;
int f(struct point *p) CERASTES_REQUIRES(cerastes_owns(*p)) { struct point v[2] = {{1, 2}, {3, 4}}; struct point *q = v; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 2 && q[0].x == 1) CERASTES_DECREASES(2 - i) while (i < 2) { i = i + 1; } return p->x; }
