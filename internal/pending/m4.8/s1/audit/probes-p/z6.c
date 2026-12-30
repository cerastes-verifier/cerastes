#include <cerastes.h>
#include <stdlib.h>
struct S { int x; int y; int a[3]; };
int z(int *p, int *q) CERASTES_REQUIRES(cerastes_owns_range(p, 2) && p[(p <= q) ? 0 : 1] == 0) CERASTES_ENSURES(cerastes_owns_range(p, 2)) { return 0; }
int main(void) { return 0; }
