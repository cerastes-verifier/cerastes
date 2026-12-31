#include <cerastes.h>
enum { N = 1 };
void f29(int *p) CERASTES_REQUIRES(cerastes_owns_range(p + (1 << 1), 2)) { p[2] = 1; }
