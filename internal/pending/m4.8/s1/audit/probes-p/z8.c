#include <cerastes.h>
#include <stdlib.h>
struct S { int x; int y; int a[3]; };
CERASTES_PREDICATE _Bool ord(int *p, int *q) { return p <= q; }
int main(void) { return 0; }
