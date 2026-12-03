#include <cerastes.h>
#include <stddef.h>
void f(CERASTES_OWNING int *p) CERASTES_REQUIRES(cerastes_owns(p[0])) { (void)p; }
