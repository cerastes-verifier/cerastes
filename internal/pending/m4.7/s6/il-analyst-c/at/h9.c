#include <cerastes.h>
#include <stddef.h>
int *f(int c) { static int s_g; return c ? &_Generic(0, default: s_g) : NULL; }
