// audit C-a item 6: a read through p + 1 in an ensures, with old
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
void r24(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3) CERASTES_ENSURES(cerastes_owns_range(p, n) && *(p + 1) == cerastes_old(*(p + 1))) { (void)p; }
