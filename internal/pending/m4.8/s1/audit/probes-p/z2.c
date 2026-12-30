#include <cerastes.h>
#include <stdlib.h>
struct S { int x; int y; int a[3]; };
CERASTES_PURE _Bool le(int *p, int *q) { return p <= q; }
int z(int *p, int *q) CERASTES_REQUIRES(le(p, q)) { return 0; }
int main(void) { return 0; }
