#include <cerastes.h>
#include <stdlib.h>
CERASTES_PURE bool eq(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] == b[i]; }
CERASTES_PURE bool nn(int i, const int *b, int n) { return !(0 <= i && i < n) || b[i] >= 0; }
int f(const int *p, const int *q) CERASTES_REQUIRES(cerastes_reads_range(p, 4) && cerastes_reads_range(q, 4) && cerastes_forall(eq, p, q, 4) && cerastes_forall(nn, q, 4)) CERASTES_ENSURES(r, r >= 0)
{ return p[2]; }
int g(const int *p, const int *q) CERASTES_REQUIRES(cerastes_reads_range(p, 4) && cerastes_reads_range(q, 4) && cerastes_forall(eq, p, q, 4) && cerastes_forall(nn, q, 4)) CERASTES_ENSURES(r, r >= 0)
{ int y = q[2]; int x = p[2]; return y >= 0 ? x : 0; }
