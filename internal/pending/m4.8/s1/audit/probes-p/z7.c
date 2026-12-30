#include <cerastes.h>
#include <stdlib.h>
struct S { int x; int y; int a[3]; };
int z(int *p, int *q, int n) CERASTES_REQUIRES(n >= 0 && cerastes_reads_range(p, n) && cerastes_forall(int i, 0 <= i && i < n, (p + i <= q) || p[i] == 0)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { return 0; }
int main(void) { return 0; }
