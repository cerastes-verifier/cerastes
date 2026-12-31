#include <cerastes.h>
#include <stdlib.h>
void h15(int n) CERASTES_REQUIRES(0 < n && n < 9) { int *p CERASTES_OWNING = (int *)malloc(n * sizeof(int)); free(p); }
