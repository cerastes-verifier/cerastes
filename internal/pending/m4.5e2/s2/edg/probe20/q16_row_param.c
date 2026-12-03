#include <cerastes.h>

void f(int m[][3], int n) CERASTES_REQUIRES(n > 1 && m < m + 1) { (void)m; (void)n; }
