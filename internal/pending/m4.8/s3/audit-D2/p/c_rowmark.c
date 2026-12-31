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
void f(int m[][3] CERASTES_MUST_INIT) CERASTES_REQUIRES(cerastes_owns_range(m, 1)) CERASTES_ENSURES(cerastes_owns_range(m, 1)) { m[0][0] = 1; m[0][1] = 1; m[0][2] = 1; }
