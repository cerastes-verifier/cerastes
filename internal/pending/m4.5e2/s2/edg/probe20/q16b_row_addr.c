#include <cerastes.h>

void f(int m[][3], int n) CERASTES_REQUIRES(n > 1 && cerastes_owns_range(m, n) && &m[1] == m) { (void)m; (void)n; }
