#include <cerastes.h>
#include <stdlib.h>
struct S { int x; int y; int a[3]; };
int z(int *p, int *q) CERASTES_REQUIRES(p <= q && cerastes_owns_range(p, (p <= q) ? 1 : 2)) CERASTES_ENSURES(cerastes_owns_range(p, (p <= q) ? 1 : 2)) { return 0; }
int main(void) { return 0; }
