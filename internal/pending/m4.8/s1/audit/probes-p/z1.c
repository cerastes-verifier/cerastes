#include <cerastes.h>
#include <stdlib.h>
struct S { int x; int y; int a[3]; };
int z(int *p, int *q) CERASTES_REQUIRES(p <= q) CERASTES_ENSURES(r, r == 0 && cerastes_old(p <= q)) { return 0; }
int main(void) { return 0; }
