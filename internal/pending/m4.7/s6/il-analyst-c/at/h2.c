#include <cerastes.h>
#include <stddef.h>
void f(void) { static int s_g; int *p; p = &_Generic(0, default: s_g); }
