#include <cerastes.h>

void f(int *a, int *b, CERASTES_OWNING_N(b - a) int *p) { (void)a; (void)b; (void)p; }
