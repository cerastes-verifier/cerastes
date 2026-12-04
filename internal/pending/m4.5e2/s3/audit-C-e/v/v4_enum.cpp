// audit C-e text: a C++ enumerator in an offset; L4
#include <cerastes.h>
enum E { N = 2 };
int f(int *p, int n) CERASTES_REQUIRES(1 <= n && cerastes_owns_range(p + (int)N, n)) CERASTES_ENSURES(r, cerastes_owns_range(p + (int)N, n)) { return p[2]; }
