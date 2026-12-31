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
CERASTES_PURE bool z(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] == 0; }
CERASTES_PURE int s(void) CERASTES_REQUIRES(cerastes_reads(table) && cerastes_forall(z, table, 4)) { return 1; }
void f(void) CERASTES_REQUIRES(cerastes_reads(table) && s() == 1) { }
