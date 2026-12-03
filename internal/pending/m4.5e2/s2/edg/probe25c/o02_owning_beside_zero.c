#include <cerastes.h>
#include <stddef.h>
void f(CERASTES_OWNING_N(2) int *p) CERASTES_REQUIRES(cerastes_owns_range(p + 0, 2)) { (void)p; }
