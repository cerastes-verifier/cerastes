#include <cerastes.h>
#include <stddef.h>
void use(int *p) CERASTES_REQUIRES(p != NULL) CERASTES_ENSURES(p != NULL);
void f(void) { static int s_g; use(&_Generic(0, default: s_g)); }
