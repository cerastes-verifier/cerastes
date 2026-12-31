#include <cerastes.h>
#include <stdlib.h>
struct buffer { int data[4]; int len; };
CERASTES_PURE bool z(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] == 0; }
int f(const struct buffer *t, int n) CERASTES_REQUIRES(1 <= n && cerastes_reads_range(t, n) && cerastes_forall(z, t->data, 4)) CERASTES_ENSURES(r, r == 0)
{ return t[0].data[1]; }
