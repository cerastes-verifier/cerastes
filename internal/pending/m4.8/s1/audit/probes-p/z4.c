#include <cerastes.h>
#include <stdlib.h>
struct S { int x; int y; int a[3]; };
int z(int *p, int *q) CERASTES_REQUIRES(p <= q) { int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES((p <= q) ? 3 - i : 3 - i) while (i < 3) { i++; } return 0; }
int main(void) { return 0; }
