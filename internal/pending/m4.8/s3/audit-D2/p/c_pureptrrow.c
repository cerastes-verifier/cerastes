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
CERASTES_PURE int pf(const int *const *a, int n) CERASTES_REQUIRES(1 <= n && cerastes_reads_range(a, n)) { return a[0] == NULL ? 0 : 1; }
int f(void) { int x = 1; const int *t[2] = {&x, NULL}; CERASTES_CHECK(pf(t, 2) == 1); return 0; }
