#include <cerastes.h>
int first(const int m[][3], int n) CERASTES_REQUIRES(n == 2 && cerastes_reads_range(m, n)) CERASTES_ENSURES(r, cerastes_reads_range(m, n) && r == m[0][0]) { return m[0][0]; }
int use(void) CERASTES_ENSURES(r, r == 1) { int a[2][3] = {{1, 2, 3}, {4, 5, 6}}; return first((const int (*)[3])a, 2); }
