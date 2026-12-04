// audit C-a item 6: *(1 + p) and *(p - 0)
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
void r26(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && *(1 + p) == 0 && *(p - 0) == 0) { (void)p; }
