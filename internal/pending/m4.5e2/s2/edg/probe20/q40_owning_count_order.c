#include <cerastes.h>

void f(int *a, int *b, CERASTES_OWNING_N(a < b ? 2 : 0) int *p) { (void)a; (void)b; (void)p; }
