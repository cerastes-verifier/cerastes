#include <cerastes.h>

int f(int *p, int *q) CERASTES_REQUIRES(p <= q) CERASTES_DECREASES(q - p) { return (int)(q - p); }
