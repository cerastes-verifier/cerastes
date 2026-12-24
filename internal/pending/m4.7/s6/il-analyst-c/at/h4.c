#include <cerastes.h>
#include <stddef.h>
int *last;
void f(int c) { static int s_g; last = c ? &_Generic(0, default: s_g) : NULL; }
