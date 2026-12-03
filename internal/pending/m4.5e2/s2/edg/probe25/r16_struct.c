#include <cerastes.h>
#include <stddef.h>
struct S { int x; int y; };
int f(struct S *p, int n) CERASTES_REQUIRES(n > 2 && cerastes_owns_range(p + 1, n)) { return 0; }
