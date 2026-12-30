#include <cerastes.h>
#include <stdlib.h>
struct S { int x; int y; int a[3]; };
CERASTES_PURE int le(int *p, int *q) CERASTES_REQUIRES(p <= q) { return 1; }
int z(int *p, int *q) CERASTES_REQUIRES(p <= q && le(p, q) == 1) { return 0; }
int main(void) { return 0; }
