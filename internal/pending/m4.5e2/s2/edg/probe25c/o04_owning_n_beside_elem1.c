#include <cerastes.h>
#include <stddef.h>
void f(CERASTES_OWNING_N(2) int *p) CERASTES_REQUIRES(cerastes_owns(p[1])) { (void)p; }
