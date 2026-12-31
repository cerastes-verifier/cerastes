#include <cerastes.h>
void f29(int *p) CERASTES_REQUIRES(cerastes_owns_range(p + (1 << 1), 2)) CERASTES_ENSURES(cerastes_owns_range(p + (1 << 1), 2)) { p[2] = 1; }
void f30(int *p) CERASTES_REQUIRES(cerastes_owns_range(p + (1 << 1), 2)) { p[1] = 1; }
